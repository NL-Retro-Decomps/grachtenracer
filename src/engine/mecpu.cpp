#include <afx.h>
#include <mmsystem.h>

#include "decomp.h"

// The clock speed in MHz, measured once. name guessed
// GLOBAL: GRACHTEN 0x005229c4
unsigned int g_cpuSpeed;

unsigned int MEReadTimeStamp();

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
// STUB: GRACHTEN 0x00472f40
unsigned int MEReadTimeStamp()
{
    return 0;
}
