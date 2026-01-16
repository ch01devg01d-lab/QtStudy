#ifndef MEMORYINFO_H
#define MEMORYINFO_H

#include <sysinfoapi.h>
struct MemoryInfo {
    double usedMB;
    double totalMB;
    double usagePercent;
};

MemoryInfo GetMemoryUsage() {
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    GlobalMemoryStatusEx(&mem);

    double total = mem.ullTotalPhys / (1024.0*1024.0*1024.0);
    double used = (mem.ullTotalPhys - mem.ullAvailPhys) / (1024.0*1024.0*1024.0);

    return {
        used,
        total,
        used*100.0/total
    };
}

#endif // MEMORYINFO_H


