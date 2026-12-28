/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <afx.h>
#include <mmsystem.h>

#include "decomp.h"
#include "meutil.h"

// The clock speed in MHz, measured once. name guessed
// GLOBAL: GRACHTEN 0x005229c4
unsigned int g_cpuSpeed;

unsigned int MEReadTimeStamp();

// What cpuid reported. MEGetCPUInfo fills these on its first call. The vendor
// and the name are zero-terminated because the globals start as zeros.
// names guessed
// GLOBAL: GRACHTEN 0x0052294c
char g_cpuName[49];
// GLOBAL: GRACHTEN 0x00522980
char g_cpuVendor[13];
// GLOBAL: GRACHTEN 0x00522994
unsigned int g_cpuFeatures;
// GLOBAL: GRACHTEN 0x00522998
unsigned int g_cpuExtFeatures;
// GLOBAL: GRACHTEN 0x0052299c
unsigned int g_cpuSignature;
// The answers to cpuid 0x80000005 and 0x80000006 (AMD: the L1 and L2 caches).
// Nothing reads them. names guessed
// GLOBAL: GRACHTEN 0x005229a0
unsigned int g_cpuCacheL1[4];
// GLOBAL: GRACHTEN 0x005229b0
unsigned int g_cpuCacheL2[4];
// 0: not asked yet, 1: identified, -1: the CPU has no cpuid.
// GLOBAL: GRACHTEN 0x005229c0
int g_cpuIdentified;

// Asks cpuid for everything and always answers 1; on a CPU without cpuid it
// raises an exception. Always inlined into MEGetCPUInfo: its __try cannot hold
// the labels itself (C2705). See the note there on the inline assembly.
// name guessed
inline int MEIdentifyCPU()
{
    int identified;
    __asm { // MEGetCPUInfo: cpuid block, approved by maintainer berobloom
        mov eax, 0
        cpuid
        mov dword ptr g_cpuVendor[0], ebx
        mov dword ptr g_cpuVendor[4], edx
        mov dword ptr g_cpuVendor[8], ecx
        test eax, eax
        mov eax, 1
        je done
        mov eax, 1
        cpuid
        mov g_cpuSignature, eax
        mov g_cpuFeatures, edx
        mov eax, 0x80000000
        cpuid
        cmp eax, 0x80000001
        jb done
        cmp eax, 0x80000004
        jb features
        cmp eax, 0x80000005
        jb brand
        cmp eax, 0x80000006
        jb cache
        mov eax, 0x80000006
        cpuid
        mov dword ptr g_cpuCacheL2[0], eax
        mov dword ptr g_cpuCacheL2[4], ebx
        mov dword ptr g_cpuCacheL2[8], ecx
        mov dword ptr g_cpuCacheL2[12], edx
    cache:
        mov eax, 0x80000005
        cpuid
        mov dword ptr g_cpuCacheL1[0], eax
        mov dword ptr g_cpuCacheL1[4], ebx
        mov dword ptr g_cpuCacheL1[8], ecx
        mov dword ptr g_cpuCacheL1[12], edx
    brand:
        mov eax, 0x80000002
        cpuid
        mov dword ptr g_cpuName[0], eax
        mov dword ptr g_cpuName[4], ebx
        mov dword ptr g_cpuName[8], ecx
        mov dword ptr g_cpuName[12], edx
        mov eax, 0x80000003
        cpuid
        mov dword ptr g_cpuName[16], eax
        mov dword ptr g_cpuName[20], ebx
        mov dword ptr g_cpuName[24], ecx
        mov dword ptr g_cpuName[28], edx
        mov eax, 0x80000004
        cpuid
        mov dword ptr g_cpuName[32], eax
        mov dword ptr g_cpuName[36], ebx
        mov dword ptr g_cpuName[40], ecx
        mov dword ptr g_cpuName[44], edx
    features:
        mov eax, 0x80000001
        cpuid
        mov g_cpuExtFeatures, edx
        mov eax, 1
    done:
        mov identified, eax
    }
    int answer = identified; // the original has this second copy too
    return answer;
}

// Answers one question about the CPU: 0 the vendor, 1 the model, 2 and 3 the
// vendor and name strings (as an int), 4 and up a feature flag.
//
// INLINE ASSEMBLY EXCEPTION: this project does not allow inline assembly. The
// maintainer (berobloom) explicitly approved it on 2026-12-23 for two places
// only: the cpuid block, inlined here from MEIdentifyCPU, and the orps that
// tests SSE. The original must have used it too: VC6 SP4 has no cpuid
// intrinsic, and its back end rejects both __m128 (C1600) and the opcode name
// orps (C1601), which leaves its bytes. tools/lint_allowed.txt lists both lines.
// The labels and all names are guessed.
// FUNCTION: GRACHTEN 0x00472670
int MEGetCPUInfo(int p_which) // name guessed
{
    int result = 0;
    if (g_cpuIdentified == 0) {
        __try {
            g_cpuIdentified = MEIdentifyCPU();
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            g_cpuIdentified = -1;
        }
    }
    if (g_cpuIdentified == -1) {
        return 0;
    }

    switch (p_which) {
    case 2:
        result = (int) g_cpuVendor;
        break;
    case 3:
        result = (int) g_cpuName;
        break;
    case 0:
        if (strncmp(g_cpuVendor, "AuthenticAMD", 12) == 0) {
            result = 1;
        }
        else if (strncmp(g_cpuVendor, "GenuineIntel", 12) == 0) {
            result = 2;
        }
        else if (strncmp(g_cpuVendor, "CyrixInstead", 12) == 0) {
            result = 3;
        }
        else {
            result = strncmp(g_cpuVendor, "CentaurHauls", 12) == 0 ? 4 : 0;
        }
        break;
    case 1:
        result = 0;
        switch (MEGetCPUInfo(0)) {
        case 2:
            result = 15;
            switch ((g_cpuSignature >> 8) & 0xf) {
            case 6:
                switch ((g_cpuSignature >> 4) & 0xf) {
                case 1:
                    result = 11;
                    break;
                case 3:
                case 5:
                    result = 12;
                    break;
                case 6:
                    result = 13;
                    break;
                case 7:
                    result = 14;
                    break;
                }
                break;
            case 5:
                switch ((g_cpuSignature >> 4) & 0xf) {
                case 1:
                    result = 9;
                    break;
                case 2:
                    result = 9;
                    break;
                case 3:
                    result = 9;
                    break;
                case 4:
                    result = 10;
                    break;
                }
                break;
            case 4:
                result = 8;
                break;
            }
            break;
        case 1:
            result = 7;
            switch ((g_cpuSignature >> 8) & 0xf) {
            case 4:
                result = 1;
                break;
            case 5:
                switch ((g_cpuSignature >> 4) & 0xf) {
                case 0:
                case 1:
                case 2:
                case 3:
                    result = 2;
                    break;
                case 4:
                case 5:
                case 6:
                case 7:
                    result = 3;
                    break;
                case 8:
                    result = 4;
                    break;
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    result = 5;
                    break;
                }
                break;
            case 6:
                result = 6;
                break;
            }
            break;
        }
        break;
    case 4:
        result = 1;
        break;
    case 5:
        result = g_cpuFeatures & 1;
        break;
    case 6:
        result = (g_cpuFeatures >> 1) & 1;
        break;
    case 7:
        result = (g_cpuFeatures >> 2) & 1;
        break;
    case 8:
        result = (g_cpuFeatures >> 3) & 1;
        break;
    case 9:
        result = (g_cpuFeatures >> 4) & 1;
        break;
    case 10:
        result = (g_cpuFeatures >> 5) & 1;
        break;
    case 11:
        result = (g_cpuFeatures >> 6) & 1;
        break;
    case 12:
        result = (g_cpuFeatures >> 7) & 1;
        break;
    case 13:
        result = (g_cpuFeatures >> 8) & 1;
        break;
    case 14:
        result = (g_cpuFeatures >> 9) & 1;
        break;
    case 15:
        result = (g_cpuFeatures >> 11) & 1;
        break;
    case 16:
        result = (g_cpuFeatures >> 12) & 1;
        break;
    case 17:
        result = (g_cpuFeatures >> 13) & 1;
        break;
    case 18:
        result = (g_cpuFeatures >> 14) & 1;
        break;
    case 19:
        result = (g_cpuFeatures >> 15) & 1;
        break;
    case 20:
        result = (g_cpuFeatures >> 16) & 1;
        break;
    case 21:
        result = (g_cpuFeatures >> 17) & 1;
        break;
    case 23:
        result = (g_cpuFeatures >> 23) & 1;
        break;
    case 24:
        result = (g_cpuFeatures >> 24) & 1;
        break;
    case 28:
        result = (g_cpuFeatures >> 25) & 1;
        break;
    case 29:
        // The CPU has SSE; running one instruction tests whether Windows
        // supports it too.
        if (MEGetCPUInfo(28)) {
            __try {
                __asm _emit 0x0f __asm _emit 0x56 __asm _emit 0xc0 // MEGetCPUInfo: orps xmm0, xmm0, approved by maintainer berobloom
                result = 1;
            }
            __except (EXCEPTION_EXECUTE_HANDLER) {
                result = 0;
            }
        }
        break;
    case 27:
        result = (g_cpuExtFeatures >> 22) & 1;
        break;
    case 22:
        result = ((g_cpuFeatures >> 25) & 1) | ((g_cpuExtFeatures >> 22) & 1);
        break;
    case 25:
        result = (g_cpuExtFeatures >> 30) & 1;
        break;
    case 26:
        result = (g_cpuExtFeatures >> 31) & 1;
        break;
    }
    return result;
}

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

// The low half of the CPU's time stamp counter, or 0 on a CPU without one. The
// cpuid makes the CPU finish earlier instructions first.
//
// INLINE ASSEMBLY EXCEPTION: this project does not allow inline assembly. The
// maintainer (berobloom) explicitly approved it on 2026-12-23 for this block,
// on the condition that the original really used it. It must have: VC6 SP4 has
// no intrinsic for cpuid or rdtsc (C4163), and nothing in C++ would clear ebx,
// ecx and edx here. tools/lint_allowed.txt lists the line. names guessed
// FUNCTION: GRACHTEN 0x00472f40
unsigned int MEReadTimeStamp()
{
    unsigned int cycles;
    __try {
        __asm { // MEReadTimeStamp: cpuid and rdtsc, approved by maintainer berobloom
            xor eax, eax
            xor ebx, ebx
            xor ecx, ecx
            xor edx, edx
            cpuid
            rdtsc
            mov cycles, eax
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
    return cycles;
}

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
