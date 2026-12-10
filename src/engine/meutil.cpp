#include "meutil.h"
#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"
#include "game/menu.h" // CMenuControlHolder
#include "game/gameinfo.h" // GetModulePath, MakeRelativePath, NormalizePath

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

// FUNCTION: GRACHTEN 0x00469670
FILETIME MEGetFileTime(const char* p_path)
{
    FILETIME time; // name guessed
    time.dwLowDateTime = 0;
    time.dwHighDateTime = 0;
    HANDLE file = CreateFile(
        (char*) ((CMenuControlHolder&) MENormalizeName(p_path)).Get(),
        GENERIC_READ,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    ); // name guessed
    if (file != INVALID_HANDLE_VALUE) {
        GetFileTime(file, NULL, NULL, &time);
        CloseHandle(file);
    }
    return time;
}

// FUNCTION: GRACHTEN 0x00469730
CString MEGetFolder(CString p_path) // name guessed
{
    for (int i = p_path.GetLength() - 1; i >= 0; i--) {
        char c = p_path[i]; // name guessed
        if (c == '\\' || c == ':' || c == '/') {
            return p_path.Left(i + 1);
        }
    }
    return p_path;
}

// FUNCTION: GRACHTEN 0x004697d0
CString MEGetFileName(CString p_path) // name guessed
{
    int start = 0; // name guessed
    int length = p_path.GetLength(); // name guessed
    const char* text = p_path; // name guessed
    for (int i = 0; i < length; i++) {
        if (text[i] == '\\' || text[i] == ':' || text[i] == '/') {
            start = i + 1;
        }
    }
    if (start > 0) {
        return p_path.Right(length - start);
    }
    return p_path;
}

// The text after the last dot of the file name; empty without one.
// FUNCTION: GRACHTEN 0x00469880
CString MEGetExtension(const CString& p_path)
{
    CString extension; // name guessed
    for (int i = p_path.GetLength() - 1; i >= 0; i--) {
        char c = p_path[i]; // name guessed
        if (c == '.') {
            extension = p_path.Right(p_path.GetLength() - i - 1);
            break;
        }
        if (c == ':' || c == '\\' || c == '/') {
            break;
        }
    }
    return extension;
}

// STUB: GRACHTEN 0x00469940
void MakeRelativePath(CString& p_path, const CString& p_base)
{
    // TODO
}

// Upper-cases the path and turns '/' into '\\'. name guessed
// FUNCTION: GRACHTEN 0x00469a50
CString NormalizePath(const CString& p_path)
{
    CString path = p_path; // name guessed
    path.MakeUpper();
    path.Replace('/', '\\');
    return path;
}

// STUB: GRACHTEN 0x00469ae0
CString GetModulePath()
{
    // TODO
    return CString();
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

// STUB: GRACHTEN 0x00469f20
bool FUN_00469f20(CString& p_path, CString& p_out) // name guessed
{
    // TODO: walks the fixed drives (GetLogicalDrives / GetDriveTypeA),
    // builds "<drive>:\" + p_path and tries to open the result; on the
    // first hit copies the full path into p_out and returns true, else
    // sets p_out to "" and returns false. Called by FUN_00408400.
    return false;
}

// A colour constant (red 0x7a, green 0xa1, blue 0xb3) of the file that holds
// 0x00477510; the material code at 0x00475fc0 reads it. Name not known.
// GLOBAL: GRACHTEN 0x00522d50
MEColor g_unk0x522d50(0x7a, 0xa1, 0xb3);

// A coloured line from p_a to p_b: a two-vertex face with zero normals,
// drawn once. CPathNode::DrawEdge (0x0045e7a0) calls it. name guessed
// FUNCTION: GRACHTEN 0x0048dc40
void FUN_0048dc40(MEVector3* p_a, MEVector3* p_b, MEColor* p_color) // name guessed
{
    MEFace face;
    face.m_unk0x00 = true;
    g_unk0x522e6c->FUN_0047a9d0(&face, 2, 2, 0);
    face.m_vertices->m_vertices[face.m_vertexStart].m_position = *p_a;
    face.m_vertices->m_vertices[face.m_vertexStart + 1].m_position = *p_b;
    face.m_vertices->SetColor(*p_color, face.m_vertexStart,
        face.m_vertexCount > 0 ? face.m_vertexCount : face.m_vertices->m_count - face.m_vertexStart);
    MEVector3 normal(0.0f, 0.0f, 0.0f);
    face.m_vertices->SetNormal(normal, face.m_vertexStart,
        face.m_vertexCount > 0 ? face.m_vertexCount : face.m_vertices->m_count - face.m_vertexStart);
    face.m_indices->m_indices[face.m_start] = 0;
    face.m_indices->m_indices[face.m_start + 1] = 1;
    g_unk0x522e6c->DrawFaceOnce(&face);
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

// A textured rectangle at p_x, p_y of p_width by p_height: it works out how much
// of the texture to use (a little less than the whole thing, so the texel
// centres fall inside the rectangle) and hands that to 0x00498300 together with
// its own arguments. Two MEVector2 locals, both kept on the stack; the four
// values are built from the texture's width and height at 0x08 and 0x0c, and
// stay partly on the FPU stack when there is no texture (1.0 and 0.0). Best try:
// 41.79% (2026-12-04). All names guessed.
// STUB: GRACHTEN 0x00498250
void FUN_00498250(float p_x, float p_y, float p_width, float p_height,
                  MERefPtr<MEReferencable>* p_texture, MEColor* p_color)
{
    // TODO
}

// Takes the rectangle of FUN_00498250 and the two texture vectors; 828 bytes,
// not decompiled yet. names guessed
// STUB: GRACHTEN 0x00498300
void FUN_00498300(float p_x, float p_y, float p_width, float p_height,
                  MEVector2* p_uvOffset, MEVector2* p_uvScale,
                  MERefPtr<MEReferencable>* p_texture, MEColor* p_color)
{
    // TODO
}

// STUB: GRACHTEN 0x004af0f0
const char* FUN_004af0f0(HRESULT p_result)
{
    // TODO
    return "";
}
