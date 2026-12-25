// Research probe: what a normal user can read on this Mac, without sudo. Not part of the firmware.
// clang -O2 -Wall probe.c -framework IOKit -framework CoreFoundation -lIOReport -o probe && ./probe [all]
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <ifaddrs.h>
#include <mach/mach.h>
#include <net/if.h>
#include <net/if_var.h>
#include <net/route.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysctl.h>
#include <time.h>
#include <unistd.h>

// ---- Private: IOReport
typedef struct IOReportSubscription* IOReportSubscriptionRef;
CFMutableDictionaryRef IOReportCopyChannelsInGroup(CFStringRef, CFStringRef, uint64_t, uint64_t, uint64_t);
void IOReportMergeChannels(CFMutableDictionaryRef, CFMutableDictionaryRef, CFTypeRef);
IOReportSubscriptionRef IOReportCreateSubscription(void*, CFMutableDictionaryRef, CFMutableDictionaryRef*, uint64_t,
                                                   CFTypeRef);
CFDictionaryRef IOReportCreateSamples(IOReportSubscriptionRef, CFMutableDictionaryRef, CFTypeRef);
CFDictionaryRef IOReportCreateSamplesDelta(CFDictionaryRef, CFDictionaryRef, CFTypeRef);
CFStringRef IOReportChannelGetGroup(CFDictionaryRef);
CFStringRef IOReportChannelGetSubGroup(CFDictionaryRef);
CFStringRef IOReportChannelGetChannelName(CFDictionaryRef);
CFStringRef IOReportChannelGetUnitLabel(CFDictionaryRef);
int64_t IOReportSimpleGetIntegerValue(CFDictionaryRef, int);
int IOReportStateGetCount(CFDictionaryRef);
CFStringRef IOReportStateGetNameForIndex(CFDictionaryRef, int);
int64_t IOReportStateGetResidency(CFDictionaryRef, int);

// ---- Private: HID temperature sensors
typedef struct __IOHIDEvent* IOHIDEventRef;
typedef struct __IOHIDServiceClient* IOHIDServiceClientRef;
typedef struct __IOHIDEventSystemClient* IOHIDEventSystemClientRef;
IOHIDEventSystemClientRef IOHIDEventSystemClientCreate(CFAllocatorRef);
int IOHIDEventSystemClientSetMatching(IOHIDEventSystemClientRef, CFDictionaryRef);
CFArrayRef IOHIDEventSystemClientCopyServices(IOHIDEventSystemClientRef);
CFTypeRef IOHIDServiceClientCopyProperty(IOHIDServiceClientRef, CFStringRef);
IOHIDEventRef IOHIDServiceClientCopyEvent(IOHIDServiceClientRef, int64_t, int32_t, int64_t);
double IOHIDEventGetFloatValue(IOHIDEventRef, int32_t);

static void text(CFStringRef s, char* out, size_t n)
{
    out[0] = 0;
    if (s) CFStringGetCString(s, out, n, kCFStringEncodingUTF8);
}

// ---- SMC: undocumented keys through the AppleSMC driver
typedef struct {
    uint32_t key;
    struct { uint8_t major, minor, build, reserved; uint16_t release; } vers;
    struct { uint16_t version, length; uint32_t cpu, gpu, mem; } limit;
    struct { uint32_t size, type; uint8_t attributes; } info;
    uint8_t result, status, data8;
    uint32_t data32;
    uint8_t bytes[32];
} Smc;
_Static_assert(sizeof(Smc) == 80, "SMC layout");
static io_connect_t smc;

static int smcCall(Smc* in, Smc* out)
{
    size_t n = sizeof(*out);
    return IOConnectCallStructMethod(smc, 2, in, sizeof(*in), out, &n) == KERN_SUCCESS && out->result == 0;
}
static uint32_t fourcc(const char* k) { return (uint32_t)k[0] << 24 | k[1] << 16 | k[2] << 8 | (uint8_t)k[3]; }
static int smcRead(uint32_t key, double* value)
{
    Smc in = {.key = key, .data8 = 9}, out = {0};
    if (!smcCall(&in, &out)) return 0;
    const uint32_t type = out.info.type;
    in.info.size = out.info.size;
    in.data8     = 5;
    if (!smcCall(&in, &out)) return 0;
    if (type == fourcc("flt ")) { float f; memcpy(&f, out.bytes, 4); *value = f; return 1; }
    if (type == fourcc("ui8 ")) { *value = out.bytes[0]; return 1; }
    if (type == fourcc("ui32")) { *value = out.bytes[0] << 24 | out.bytes[1] << 16 | out.bytes[2] << 8 | out.bytes[3]; return 1; }
    return 0;
}

typedef struct { uint64_t busy, total; } Load;
static int cpuLoads(Load* loads, int max)
{
    natural_t cpus; processor_info_array_t info; mach_msg_type_number_t n;
    if (host_processor_info(mach_host_self(), PROCESSOR_CPU_LOAD_INFO, &cpus, &info, &n)) return 0;
    for (int i = 0; i < (int)cpus && i < max; ++i) {
        const integer_t* t = info + i * CPU_STATE_MAX;
        loads[i].busy  = (uint32_t)t[CPU_STATE_USER] + (uint64_t)(uint32_t)t[CPU_STATE_SYSTEM] + (uint32_t)t[CPU_STATE_NICE];
        loads[i].total = loads[i].busy + (uint32_t)t[CPU_STATE_IDLE];
    }
    vm_deallocate(mach_task_self(), (vm_address_t)info, n * sizeof(integer_t));
    return cpus;
}

static void netBytes(uint64_t* in, uint64_t* out)  // 64-bit counters of the physical interfaces (en*)
{
    int mib[] = {CTL_NET, PF_ROUTE, 0, 0, NET_RT_IFLIST2, 0};
    size_t n = 0; *in = *out = 0;
    if (sysctl(mib, 6, NULL, &n, NULL, 0)) return;
    n += 4096;
    char* buf = malloc(n);
    if (!sysctl(mib, 6, buf, &n, NULL, 0))
        for (char* p = buf; p < buf + n; p += ((struct if_msghdr*)p)->ifm_msglen) {
            struct if_msghdr2* m = (struct if_msghdr2*)p;
            char name[IF_NAMESIZE] = "";
            if (m->ifm_type != RTM_IFINFO2 || !if_indextoname(m->ifm_index, name) || strncmp(name, "en", 2)) continue;
            *in += m->ifm_data.ifi_ibytes; *out += m->ifm_data.ifi_obytes;
        }
    free(buf);
}

int main(int argc, char** argv)
{
    const int all = argc > 1;
    const double seconds = 2;
    CFMutableDictionaryRef channels = IOReportCopyChannelsInGroup(CFSTR("Energy Model"), NULL, 0, 0, 0);
    CFMutableDictionaryRef gpu = IOReportCopyChannelsInGroup(CFSTR("GPU Stats"), CFSTR("GPU Performance States"), 0, 0, 0);
    CFMutableDictionaryRef subscribed = NULL;
    IOReportSubscriptionRef sub = NULL;
    if (channels && gpu) {
        IOReportMergeChannels(channels, gpu, NULL);
        sub = IOReportCreateSubscription(NULL, channels, &subscribed, 0, NULL);
    }
    printf("IOReport subscription: %s\n", sub ? "ok" : "FAILED");

    Load a[64], b[64]; uint64_t in0, out0, in1, out1;
    const int cpus = cpuLoads(a, 64);
    netBytes(&in0, &out0);
    CFDictionaryRef s0 = sub ? IOReportCreateSamples(sub, subscribed, NULL) : NULL;
    usleep(seconds * 1e6);
    cpuLoads(b, 64);
    netBytes(&in1, &out1);
    CFDictionaryRef s1 = sub ? IOReportCreateSamples(sub, subscribed, NULL) : NULL;

    // CPU
    double busy = 0, total = 0;
    printf("CPU cores %%:");
    for (int i = 0; i < cpus; ++i) {
        const double x = b[i].busy - a[i].busy, t = b[i].total - a[i].total;
        busy += x; total += t;
        printf(" %.0f", t ? 100 * x / t : 0);
    }
    printf("\nCPU total: %.1f%%\n", 100 * busy / total);

    // Memory
    vm_statistics64_data_t vm; mach_msg_type_number_t n = HOST_VM_INFO64_COUNT;
    host_statistics64(mach_host_self(), HOST_VM_INFO64, (host_info64_t)&vm, &n);
    uint64_t mem; size_t len = sizeof mem; sysctlbyname("hw.memsize", &mem, &len, NULL, 0);
    struct xsw_usage swap; len = sizeof swap; sysctlbyname("vm.swapusage", &swap, &len, NULL, 0);
    int pressure = 0; len = sizeof pressure; sysctlbyname("kern.memorystatus_vm_pressure_level", &pressure, &len, NULL, 0);
    const double gb = 1 << 30;
    printf("Memory: used %.1f of %.0f GB (app %.1f, wired %.1f, compressed %.1f), swap %.1f GB, pressure level %d\n",
           ((double)vm.internal_page_count - vm.purgeable_count + vm.wire_count + vm.compressor_page_count) * vm_page_size / gb, mem / gb,
           ((double)vm.internal_page_count - vm.purgeable_count) * vm_page_size / gb, (double)vm.wire_count * vm_page_size / gb,
           (double)vm.compressor_page_count * vm_page_size / gb, swap.xsu_used / gb, pressure);
    printf("Network: down %.1f KB/s, up %.1f KB/s\n", (in1 - in0) / 1024.0 / seconds, (out1 - out0) / 1024.0 / seconds);

    // GPU from the registry
    io_iterator_t it; io_registry_entry_t e;
    IOServiceGetMatchingServices(kIOMainPortDefault, IOServiceMatching("IOAccelerator"), &it);
    while ((e = IOIteratorNext(it))) {
        CFDictionaryRef p = IORegistryEntryCreateCFProperty(e, CFSTR("PerformanceStatistics"), NULL, 0);
        CFNumberRef v = p ? CFDictionaryGetValue(p, CFSTR("Device Utilization %")) : NULL; int64_t u = -1;
        if (v) CFNumberGetValue(v, kCFNumberSInt64Type, &u);
        printf("GPU (IORegistry): %lld%%\n", u);
        if (p) CFRelease(p);
        IOObjectRelease(e);
    }

    // IOReport: energy and GPU residency
    if (s0 && s1) {
        CFDictionaryRef d = IOReportCreateSamplesDelta(s0, s1, NULL);
        CFArrayRef list = CFDictionaryGetValue(d, CFSTR("IOReportChannels"));
        for (CFIndex i = 0; i < CFArrayGetCount(list); ++i) {
            CFDictionaryRef c = CFArrayGetValueAtIndex(list, i);
            char group[64], name[64], unit[16];
            text(IOReportChannelGetGroup(c), group, 64); text(IOReportChannelGetChannelName(c), name, 64);
            text(IOReportChannelGetUnitLabel(c), unit, 16);
            if (!strcmp(group, "Energy Model")) {
                const double scale = strstr(unit, "nJ") ? 1e-9 : strstr(unit, "uJ") ? 1e-6 : 1e-3;
                const double w = IOReportSimpleGetIntegerValue(c, 0) * scale / seconds;
                if (all ? w > 0 : (!strcmp(name, "CPU Energy") || !strcmp(name, "GPU Energy") || !strcmp(name, "ANE") || !strncmp(name, "DRAM", 4)))
                    printf("Power %s: %.3f W [%s]\n", name, w, unit);
            } else if (!strcmp(name, "GPUPH")) {
                int64_t off = 0, sum = 0;
                for (int k = 0; k < IOReportStateGetCount(c); ++k) {
                    char st[32]; text(IOReportStateGetNameForIndex(c, k), st, 32);
                    const int64_t r = IOReportStateGetResidency(c, k);
                    sum += r; if (!strcmp(st, "OFF")) off += r;
                }
                printf("GPU (IOReport, time not off): %.1f%%\n", sum ? 100.0 * (sum - off) / sum : 0);
            }
        }
    }

    // Temperatures, HID
    IOHIDEventSystemClientRef hid = IOHIDEventSystemClientCreate(NULL);
    int page = 0xff00, usage = 5;
    const void* keys[] = {CFSTR("PrimaryUsagePage"), CFSTR("PrimaryUsage")};
    const void* vals[] = {CFNumberCreate(NULL, kCFNumberIntType, &page), CFNumberCreate(NULL, kCFNumberIntType, &usage)};
    IOHIDEventSystemClientSetMatching(hid, CFDictionaryCreate(NULL, keys, vals, 2, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks));
    CFArrayRef services = IOHIDEventSystemClientCopyServices(hid);
    int count = 0;
    for (CFIndex i = 0; services && i < CFArrayGetCount(services); ++i) {
        IOHIDServiceClientRef s = (IOHIDServiceClientRef)CFArrayGetValueAtIndex(services, i);
        char name[64]; text(IOHIDServiceClientCopyProperty(s, CFSTR("Product")), name, 64);
        IOHIDEventRef ev = IOHIDServiceClientCopyEvent(s, 15, 0, 0);
        if (!ev) continue;
        ++count;
        if (all) printf("HID %-28s %.1f C\n", name, IOHIDEventGetFloatValue(ev, 15 << 16));
    }
    printf("HID temperature sensors: %d\n", count);

    // SMC
    io_service_t service = IOServiceGetMatchingService(kIOMainPortDefault, IOServiceMatching("AppleSMC"));
    printf("SMC open: %s\n", IOServiceOpen(service, mach_task_self(), 0, &smc) ? "FAILED" : "ok");
    const char* named[] = {"FNum", "F0Ac", "F0Mn", "F0Mx", "F1Ac", "F1Mx", "PSTR", "PDTR", "PPBR", "TB0T"};
    for (int i = 0; i < 10; ++i) { double v; if (smcRead(fourcc(named[i]), &v)) printf("SMC %s = %.2f\n", named[i], v); }
    double nkeys = 0; smcRead(fourcc("#KEY"), &nkeys);
    struct { double sum, max; int n; } g[3] = {{0}};
    for (int i = 0; i < (int)nkeys; ++i) {
        Smc in = {.data8 = 8, .data32 = i}, out = {0};
        if (!smcCall(&in, &out)) continue;
        const char k[5] = {out.key >> 24, out.key >> 16, out.key >> 8, out.key, 0};
        double v;
        if (k[0] != 'T' || !smcRead(out.key, &v) || v < 10 || v > 130) continue;
        const int which = k[1] == 'p' ? 0 : k[1] == 'e' ? 1 : k[1] == 'g' ? 2 : -1;
        if (which >= 0) { g[which].sum += v; g[which].n++; if (v > g[which].max) g[which].max = v; }
        if (all && which >= 0) printf("SMC %s %.1f\n", k, v);
    }
    const char* label[] = {"Tp* (P cores)", "Te* (E cores)", "Tg* (GPU)"};
    printf("SMC keys: %.0f\n", nkeys);
    for (int i = 0; i < 3; ++i) if (g[i].n) printf("SMC %s: %d sensors, mean %.1f, max %.1f C\n", label[i], g[i].n, g[i].sum / g[i].n, g[i].max);
}
