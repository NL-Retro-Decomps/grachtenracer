#include "meutil.h"
#include "engine/me3dapi.h"
#include "game/menu.h" // CMenuControlHolder

// As in MEDebugPrint, the conversion of the normalized name is a call to
// the shared one-instruction getter (0x0042bc20). name guessed
// FUNCTION: GRACHTEN 0x004695d0
bool MEFileExists(const char* p_path)
{
    HANDLE file = CreateFile(
        (char*) ((CMenuControlHolder&) MENormalizeName(p_path)).Get(),
        GENERIC_READ,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    ); // name guessed
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    CloseHandle(file);
    return true;
}

// STUB: GRACHTEN 0x00469730
CString MEGetFolder(CString p_path) // name guessed
{
    // TODO
    return p_path;
}

// STUB: GRACHTEN 0x004697d0
CString MEGetFileName(CString p_path) // name guessed
{
    // TODO
    return p_path;
}

// STUB: GRACHTEN 0x00469bc0
CString MENormalizeName(CString p_name)
{
    // TODO
    return p_name;
}

// FUNCTION: GRACHTEN 0x00469df0
void MEDeleteLog() // name guessed
{
    DeleteFile(MENormalizeName(".\\log.txt"));
}

// Appends to .\log.txt. name guessed
// FUNCTION: GRACHTEN 0x00469e30
void MEDebugPrint(const char* p_format, ...)
{
    // The exe links one copy of a one-instruction pointer getter (0x0042bc20)
    // that serves both the CString to char* conversion here and
    // CMenuControlHolder::Get; the original calls it for the conversion.
    // The cast to that holder type is ours, name guessed.
    FILE* file = fopen((char*) ((CMenuControlHolder&) MENormalizeName(".\\log.txt")).Get(), "a");
    if (file) {
        va_list args;
        va_start(args, p_format);
        vfprintf(file, p_format, args);
        fclose(file);
    }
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

// A colour constant (red 0x7a, green 0xa1, blue 0xb3) of the file that holds
// 0x00477510; the material code at 0x00475fc0 reads it. Name not known.
// GLOBAL: GRACHTEN 0x00522d50
MEColor g_unk0x522d50(0x7a, 0xa1, 0xb3);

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
void FUN_00498250(float p_x, float p_y, float p_width, float p_height, MERefPtr<MEReferencable>* p_texture, MEColor* p_color)
{
    // TODO
}

// STUB: GRACHTEN 0x004af0f0
const char* FUN_004af0f0(HRESULT p_result)
{
    // TODO
    return "";
}
