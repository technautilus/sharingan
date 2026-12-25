// Research sampler: one short text line per interval, the form the watch could receive. Writes to stdout only.
// clang -O2 -Wall sampler.c -framework IOKit -framework CoreFoundation -o sampler && ./sampler [interval ms] [count]
// At the end it prints its own CPU use to stderr.
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <mach/mach.h>
#include <net/if.h>
#include <net/route.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/sysctl.h>
#include <time.h>
#include <unistd.h>

typedef struct {
    uint32_t key;
    struct { uint8_t major, minor, build, reserved; uint16_t release; } vers;
    struct { uint16_t version, length; uint32_t cpu, gpu, mem; } limit;
    struct { uint32_t size, type; uint8_t attributes; } info;
    uint8_t result, status, data8;
    uint32_t data32;
    uint8_t bytes[32];
} Smc;
static io_connect_t smc;
static int call(Smc* in, Smc* out)
{
    size_t n = sizeof *out;
    return !IOConnectCallStructMethod(smc, 2, in, sizeof *in, out, &n) && !out->result;
}
static uint32_t code(const char* k) { return (uint32_t)k[0] << 24 | k[1] << 16 | k[2] << 8 | (uint8_t)k[3]; }
static double readFloat(uint32_t key)  // keys of type "flt " only; -1 if missing
{
    Smc in = {.key = key, .info.size = 4, .data8 = 5}, out = {0};
    float f = -1;
    if (call(&in, &out)) memcpy(&f, out.bytes, 4);
    return f;
}

typedef struct { uint32_t key[128]; int n; } Group;
static Group cpuTemps, gpuTemps;
static void findSensors(void)  // once: the names of the sensors differ between chips
{
    Smc in = {.key = code("#KEY"), .info.size = 4, .data8 = 5}, out = {0};
    if (!call(&in, &out)) return;
    const int n = out.bytes[0] << 24 | out.bytes[1] << 16 | out.bytes[2] << 8 | out.bytes[3];
    for (int i = 0; i < n; ++i) {
        Smc a = {.data8 = 8, .data32 = i}, b = {0}, c = {0};
        if (!call(&a, &b) || b.key >> 24 != 'T') continue;
        const char kind = b.key >> 16;
        Group* g = kind == 'p' || kind == 'e' ? &cpuTemps : kind == 'g' ? &gpuTemps : NULL;
        Smc q = {.key = b.key, .data8 = 9};
        if (!g || g->n == 128 || !call(&q, &c) || c.info.type != code("flt ")) continue;
        g->key[g->n++] = b.key;
    }
}
static void temperature(const Group* g, double* mean, double* max)
{
    double sum = 0; int n = 0; *max = 0;
    for (int i = 0; i < g->n; ++i) {
        const double v = readFloat(g->key[i]);
        if (v < 10 || v > 130) continue;
        sum += v; ++n; if (v > *max) *max = v;
    }
    *mean = n ? sum / n : 0;
}

static void cpuTicks(uint64_t* busy, uint64_t* total)
{
    host_cpu_load_info_data_t t; mach_msg_type_number_t n = HOST_CPU_LOAD_INFO_COUNT;
    static mach_port_t host; if (!host) host = mach_host_self();
    host_statistics(host, HOST_CPU_LOAD_INFO, (host_info_t)&t, &n);
    *busy  = (uint64_t)t.cpu_ticks[CPU_STATE_USER] + t.cpu_ticks[CPU_STATE_SYSTEM] + t.cpu_ticks[CPU_STATE_NICE];
    *total = *busy + t.cpu_ticks[CPU_STATE_IDLE];
}
static double memoryUsedGB(void)
{
    vm_statistics64_data_t v; mach_msg_type_number_t n = HOST_VM_INFO64_COUNT;
    static mach_port_t host; if (!host) host = mach_host_self();
    host_statistics64(host, HOST_VM_INFO64, (host_info64_t)&v, &n);
    return ((double)v.internal_page_count - v.purgeable_count + v.wire_count + v.compressor_page_count) * vm_page_size / (1 << 30);
}
static int gpuPercent(io_registry_entry_t gpu)
{
    int64_t u = -1;
    CFDictionaryRef p = IORegistryEntryCreateCFProperty(gpu, CFSTR("PerformanceStatistics"), NULL, 0);
    if (!p) return -1;
    CFNumberRef v = CFDictionaryGetValue(p, CFSTR("Device Utilization %"));
    if (v) CFNumberGetValue(v, kCFNumberSInt64Type, &u);
    CFRelease(p);
    return (int)u;
}
static void netBytes(uint64_t* in, uint64_t* out)
{
    int mib[] = {CTL_NET, PF_ROUTE, 0, 0, NET_RT_IFLIST2, 0};
    static char buf[65536]; size_t n = sizeof buf; *in = *out = 0;
    if (sysctl(mib, 6, buf, &n, NULL, 0)) return;
    for (char* p = buf; p < buf + n; p += ((struct if_msghdr*)p)->ifm_msglen) {
        struct if_msghdr2* m = (struct if_msghdr2*)p; char name[IF_NAMESIZE];
        if (m->ifm_type != RTM_IFINFO2 || !if_indextoname(m->ifm_index, name) || strncmp(name, "en", 2)) continue;
        *in += m->ifm_data.ifi_ibytes; *out += m->ifm_data.ifi_obytes;
    }
}
static double cpuSeconds(void)
{
    struct rusage r; getrusage(RUSAGE_SELF, &r);
    return r.ru_utime.tv_sec + r.ru_stime.tv_sec + (r.ru_utime.tv_usec + r.ru_stime.tv_usec) / 1e6;
}
static double now(void) { return clock_gettime_nsec_np(CLOCK_MONOTONIC) / 1e9; }

int main(int argc, char** argv)
{
    const int interval = argc > 1 ? atoi(argv[1]) : 1000, count = argc > 2 ? atoi(argv[2]) : 5;
    io_service_t s = IOServiceGetMatchingService(kIOMainPortDefault, IOServiceMatching("AppleSMC"));
    IOServiceOpen(s, mach_task_self(), 0, &smc);
    io_service_t gpu = IOServiceGetMatchingService(kIOMainPortDefault, IOServiceMatching("IOAccelerator"));
    findSensors();
    const double setup = cpuSeconds(), begin = now();

    uint64_t busy0, total0, in0, out0, busy, total, in, out;
    cpuTicks(&busy0, &total0); netBytes(&in0, &out0);
    double last = begin; size_t bytes = 0;
    for (int i = 0; i < count; ++i) {
        usleep(interval * 1000);
        double cpuMean, cpuMax, gpuMean, gpuMax;
        cpuTicks(&busy, &total); netBytes(&in, &out);
        const double t = now(), dt = t - last;
        temperature(&cpuTemps, &cpuMean, &cpuMax); temperature(&gpuTemps, &gpuMean, &gpuMax);
        bytes += printf("cpu=%.0f gpu=%d ct=%.0f/%.0f gt=%.0f/%.0f mem=%.1f w=%.1f fan=%.0f,%.0f rx=%.0f tx=%.0f\n",
                        total > total0 ? 100.0 * (busy - busy0) / (total - total0) : 0, gpuPercent(gpu), cpuMean, cpuMax, gpuMean, gpuMax,
                        memoryUsedGB(), readFloat(code("PSTR")), readFloat(code("F0Ac")), readFloat(code("F1Ac")),
                        (in - in0) / dt / 1024, (out - out0) / dt / 1024);
        fflush(stdout);
        busy0 = busy; total0 = total; in0 = in; out0 = out; last = t;
    }
    struct rusage r; getrusage(RUSAGE_SELF, &r);
    fprintf(stderr, "sensors: %d cpu, %d gpu; setup %.0f ms CPU; own CPU %.3f%% of one core; %.1f bytes/line; peak memory %.1f MB\n",
            cpuTemps.n, gpuTemps.n, setup * 1000, 100 * (cpuSeconds() - setup) / (now() - begin), (double)bytes / count, r.ru_maxrss / 1048576.0);
}
