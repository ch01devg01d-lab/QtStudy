#ifndef CPUINFO_H
#define CPUINFO_H
#include <windows.h>


static ULONGLONG FileTimeToULL(const FILETIME& ft)
{
    return (((ULONGLONG)ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}
double GetCpuUsage()
{
    static ULONGLONG prevIdle = 0, prevKernel = 0, prevUser = 0;

    FILETIME idle, kernel, user;
    GetSystemTimes(&idle, &kernel, &user);

    ULONGLONG idleTime = FileTimeToULL(idle);
    ULONGLONG kernelTime = FileTimeToULL(kernel);
    ULONGLONG userTime = FileTimeToULL(user);

    ULONGLONG idleDiff   = idleTime   - prevIdle;
    ULONGLONG kernelDiff = kernelTime - prevKernel;
    ULONGLONG userDiff   = userTime   - prevUser;

    ULONGLONG total = kernelDiff + userDiff;

    prevIdle = idleTime;
    prevKernel = kernelTime;
    prevUser = userTime;

    if (total == 0) return 0.0;
    return (double)(total - idleDiff) * 100.0 / total;
}
#endif // CPUINFO_H
