#include <afx.h>
#include <mmsystem.h>

#include "decomp.h"
#include "meutil.h"

// The clock speed in MHz, measured once. name guessed
// GLOBAL: GRACHTEN 0x005229c4
unsigned int g_cpuSpeed;

unsigned int MEReadTimeStamp();

// The original identifies the CPU with cpuid and caches the answers in
// 0x52294c..0x5229c0; that needs inline assembly, which this project does not
// use, so it stays a stub. name guessed
#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00472670
int MEGetCPUInfo(int p_which) // name guessed
{
    return 0;
}
#pragma auto_inline(on)

// The second scope of MEGetCPUInfo tests whether an SSE instruction runs.
// The entry at 0x004ee404 points to this filter and the handler at 0x00472d60.
// As with MEReadTimeStampFilter, VC6 generated the filter. Name guessed.
// FUNCTION: GRACHTEN 0x00472d5a
int MEGetCPUInfoSSEFilter()
{
    return EXCEPTION_EXECUTE_HANDLER;
}

// The original measures over one second with timeGetTime. name guessed
// FUNCTION: GRACHTEN 0x00472ed0
unsigned int MEGetCPUSpeed()
{
    if (g_cpuSpeed == 0) {
        int start = timeGetTime();
        int now = timeGetTime();
        while (now - start <= 1) {
            now = timeGetTime();
        }
        unsigned int cycles = MEReadTimeStamp();
        while ((int) (timeGetTime() - now) <= 1000) {
        }
        g_cpuSpeed = (MEReadTimeStamp() - cycles) / 1000000;
    }
    return g_cpuSpeed;
}

// The original reads the time stamp counter with cpuid and rdtsc inside a
// __try block. That needs inline assembly, which this project does not use,
// so it stays a stub. name guessed
#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00472f40
unsigned int MEReadTimeStamp()
{
    return 0;
}
#pragma auto_inline(on)

// The `__except` filter of the __try block in MEReadTimeStamp. The scope
// table at 0x004ee410 points at it; the filter is the compiler's own copy
// for a filter expression that is the constant 1, so this is not a function
// the original developers wrote. name guessed
// FUNCTION: GRACHTEN 0x00472f97
int MEReadTimeStampFilter() // name guessed
{
    return 1;
}

// Writes the CPU's vendor, name, classification, speed and features to the
// log. names guessed
// FUNCTION: GRACHTEN 0x00472fc0
void MEDebugCPUInfo() // name guessed
{
    MEDebugPrint("CPU: Vendor: %s\n", MEGetCPUInfo(2));

    const char* vendor; // name guessed
    switch (MEGetCPUInfo(0)) {
    case 1:
        vendor = "AMD";
        break;
    case 2:
        vendor = "Intel";
        break;
    default:
        vendor = "Unknown";
        break;
    }
    MEDebugPrint("CPU: Vendor classified as: %s\n", vendor);

    // The same measurement as MEGetCPUSpeed above; the original keeps its own
    // copy here instead of calling it.
    if (g_cpuSpeed == 0) {
        int start = timeGetTime();
        int now = timeGetTime();
        while (now - start <= 1) {
            now = timeGetTime();
        }
        unsigned int cycles = MEReadTimeStamp();
        while ((int) (timeGetTime() - now) <= 1000) {
        }
        g_cpuSpeed = (MEReadTimeStamp() - cycles) / 1000000;
    }
    MEDebugPrint("CPU: Speed: %d MHz\n", g_cpuSpeed);

    MEDebugPrint("CPU: Name: %s\n", MEGetCPUInfo(3));

    const char* type; // name guessed
    switch (MEGetCPUInfo(1)) {
    case 1:
        type = "AMD 486";
        break;
    case 2:
        type = "AMD K5";
        break;
    case 3:
        type = "AMD K6";
        break;
    case 4:
        type = "AMD K6-2";
        break;
    case 5:
        type = "AMD K6-3";
        break;
    case 6:
        type = "AMD Athlon";
        break;
    case 7:
        type = "AMD Unknown New";
        break;
    case 8:
        type = "Intel 486";
        break;
    case 9:
        type = "Intel Pentium";
        break;
    case 10:
        type = "Intel Pentium MMX";
        break;
    case 11:
        type = "Intel Pentium Pro";
        break;
    case 12:
        type = "Intel Pentium II";
        break;
    case 13:
        type = "Intel Celeron";
        break;
    case 14:
        type = "Intel Pentium III";
        break;
    case 15:
        type = "Intel Unknown New";
        break;
    default:
        type = "Unknown";
        break;
    }
    MEDebugPrint("CPU: Classified as: %s\n", type);

    MEDebugPrint("CPU: Has MMX: %s\n", MEGetCPUInfo(23) ? "True" : "False");
    MEDebugPrint("CPU: Has 3DNOW: %s\n", MEGetCPUInfo(26) ? "True" : "False");
}
