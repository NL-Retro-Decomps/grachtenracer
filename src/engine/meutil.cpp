#include "meutil.h"
#include "engine/me3dapi.h"

// STUB: GRACHTEN 0x00469bc0
CString MENormalizeName(CString p_name)
{
    // TODO
    return p_name;
}

// STUB: GRACHTEN 0x00469e30
void MEDebugPrint(const char* p_format, ...)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00469ed0
void MEPrintLastError() // name guessed
{
    LPVOID message;
    FormatMessage(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        GetLastError(),
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPTSTR) &message,
        0,
        NULL
    );
    MEDebugPrint("GetLastError returned: %s", message);
    LocalFree(message);
}

// STUB: GRACHTEN 0x00477510
void FUN_00477510()
{
    // TODO
}

// STUB: GRACHTEN 0x0048e640
void FUN_0048e640(void* p_a, MEColor* p_color, bool p_c)
{
    // TODO
}

// STUB: GRACHTEN 0x004968b0
void FUN_004968b0()
{
    // TODO
}

// STUB: GRACHTEN 0x00498250
void FUN_00498250(float p_x, float p_y, float p_width, float p_height, undefined4* p_a, MEColor* p_color)
{
    // TODO
}

// STUB: GRACHTEN 0x004af0f0
const char* FUN_004af0f0(HRESULT p_result)
{
    // TODO
    return "";
}
