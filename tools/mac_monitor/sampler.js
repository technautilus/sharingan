// Research sampler without any compiled program: only osascript, which every Mac has.
// osascript -l JavaScript sampler.js [interval ms] [count]
ObjC.import('Foundation');
ObjC.import('IOKit');

const fourcc = (k) => [...k].reduce((v, c) => v * 256 + c.charCodeAt(0), 0);
const bind = (name, ret, args) => ObjC.bindFunction(name, [ret, args]);
bind('IOServiceGetMatchingService', 'unsigned int', ['unsigned int', 'void *']);
bind('IOServiceMatching', 'void *', ['char *']);
bind('IOServiceOpen', 'int', ['unsigned int', 'unsigned int', 'unsigned int', 'void *']);
bind('IOConnectCallStructMethod', 'int', ['unsigned int', 'unsigned int', 'void *', 'unsigned long', 'void *', 'void *']);
bind('IORegistryEntryCreateCFProperty', 'id', ['unsigned int', 'id', 'void *', 'unsigned int']);
bind('mach_host_self', 'unsigned int', []);
bind('mach_task_self', 'unsigned int', []);
bind('host_statistics', 'int', ['unsigned int', 'int', 'void *', 'void *']);
bind('host_statistics64', 'int', ['unsigned int', 'int', 'void *', 'void *']);

const u32 = Ref('unsigned int'), f32 = Ref('float');
const buffer = (n) => $.NSMutableData.dataWithLength(n);
const get = (d, at) => { d.getBytesRange(u32, $.NSMakeRange(at, 4)); return u32[0]; };
const getFloat = (d, at) => { d.getBytesRange(f32, $.NSMakeRange(at, 4)); return f32[0]; };
const put = (d, at, v) => { u32[0] = v; d.replaceBytesInRangeWithBytes($.NSMakeRange(at, 4), u32); };
const swap = (v) => ((v & 255) * 16777216 + ((v >>> 8) & 255) * 65536 + ((v >>> 16) & 255) * 256 + (v >>> 24));

// SMC message: key at 0, data size at 28, type at 32, result at 40, command at 42, index at 44, value at 48.
const input = buffer(80), output = buffer(80), size = buffer(8);
let smc = 0;
function call(command, key, length, index) {
    put(input, 0, key); put(input, 28, length); put(input, 40, command * 65536); put(input, 44, index);
    put(size, 0, 80);
    return $.IOConnectCallStructMethod(smc, 2, input.mutableBytes, 80, output.mutableBytes, size.mutableBytes) === 0
        && (get(output, 40) & 255) === 0;
}
const value = (key) => (call(5, key, 4, 0) ? getFloat(output, 48) : -1);

function run(args) {
    const interval = Number(args[0] || 1000), count = Number(args[1] || 5);
    const task = $.mach_task_self(), host = $.mach_host_self();
    const service = $.IOServiceGetMatchingService(0, $.IOServiceMatching('AppleSMC'));
    const gpu = $.IOServiceGetMatchingService(0, $.IOServiceMatching('IOAccelerator'));
    const port = Ref('unsigned int');
    if ($.IOServiceOpen(service, task, 0, port)) return 'cannot open the SMC';
    smc = port[0];

    const cpuKeys = [], gpuKeys = [], flt = fourcc('flt ');
    call(5, fourcc('#KEY'), 4, 0);
    const keys = swap(get(output, 48));
    for (let i = 0; i < keys; ++i) {
        if (!call(8, 0, 0, i)) continue;
        const key = get(output, 0), name = String.fromCharCode(key >>> 24, (key >>> 16) & 255);
        const list = name === 'Tp' || name === 'Te' ? cpuKeys : name === 'Tg' ? gpuKeys : null;
        if (list && call(9, key, 0, 0) && get(output, 32) === flt) list.push(key);
    }
    const mean = (list) => {
        const v = list.map(value).filter((x) => x > 10 && x < 130);
        return v.reduce((a, b) => a + b, 0) / v.length;
    };
    const ticks = () => {
        const d = buffer(16), n = buffer(4); put(n, 0, 4);
        $.host_statistics(host, 3, d.mutableBytes, n.mutableBytes);
        return [0, 4, 8, 12].map((at) => get(d, at));  // user, system, idle, nice
    };
    const out = $.NSFileHandle.fileHandleWithStandardOutput;
    let last = ticks();
    for (let i = 0; i < count; ++i) {
        delay(interval / 1000);
        const t = ticks(), d = t.map((v, k) => v - last[k]), total = d.reduce((a, b) => a + b, 0);
        last = t;
        const stats = ObjC.deepUnwrap($.IORegistryEntryCreateCFProperty(gpu, $('PerformanceStatistics'), null, 0));
        const line = `cpu=${(100 * (total - d[2]) / total).toFixed(0)} gpu=${stats['Device Utilization %']} `
            + `ct=${mean(cpuKeys).toFixed(0)} gt=${mean(gpuKeys).toFixed(0)} w=${value(fourcc('PSTR')).toFixed(1)} `
            + `fan=${value(fourcc('F0Ac')).toFixed(0)},${value(fourcc('F1Ac')).toFixed(0)}\n`;
        out.writeData($(line).dataUsingEncoding(4));
    }
    return `sensors: ${cpuKeys.length} cpu, ${gpuKeys.length} gpu`;
}
