#include "meutil.h"
#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"
#include "game/unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)
#include "game/menu.h" // CMenuControlHolder
#include "game/gameinfo.h" // GetModulePath, MakeRelativePath, NormalizePath

#include <direct.h>

static inline void ChangeToParentDirectory(LPCTSTR p_path) // name guessed
{
    _chdir(MEGetFolder(p_path));
}

// FUNCTION: GRACHTEN 0x00469550
void MESetWorkingDirectory() // name guessed
{
    ChangeToParentDirectory(GetModulePath());
}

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

// Normalizes the path and strips the base folder only at the start. Names guessed.
// FUNCTION: GRACHTEN 0x00469940
void MakeRelativePath(CString& p_path, const CString& p_base)
{
    CString base = p_base; // name guessed
    base = NormalizePath(base);
    if (!base.IsEmpty() && base[base.GetLength() - 1] != '\\') {
        base += '\\';
    }
    p_path = NormalizePath(p_path);
    int pos = p_path.Find(base); // name guessed
    if (pos == 0) {
        p_path = p_path.Right(p_path.GetLength() - base.GetLength());
    }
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

// The folder containing the executable, without the last separator. Name guessed.
// FUNCTION: GRACHTEN 0x00469ae0
CString GetModulePath()
{
    CString path; // name guessed
    GetModuleFileName(NULL, path.GetBufferSetLength(MAX_PATH), MAX_PATH);
    path.ReleaseBuffer();
    for (int i = path.GetLength() - 1; i >= 0; i--) {
        char c = path[i]; // name guessed
        if (c == '\\' || c == '/' || c == ':') {
            path = path.Left(i);
            break;
        }
    }
    return path;
}

// FUNCTION: GRACHTEN 0x00469bc0
CString MENormalizeName(CString p_name)
{
    CString path; // name guessed
    if (p_name.GetLength() > 2 && p_name[1] == ':') {
        path = p_name;
    }
    else if (p_name.GetLength() > 2 && p_name[0] == '\\' && p_name[1] == '\\') {
        path = p_name;
    }
    else if (p_name.GetLength() > 2 && p_name[0] == '.' && (p_name[1] == '/' || p_name[1] == '\\')) {
        path = GetModulePath() + p_name.Right(p_name.GetLength() - 1);
    }
    else if (p_name.GetLength() > 1 && (p_name[0] == '/' || p_name[0] == '\\')) {
        path = GetModulePath() + p_name;
    }
    else {
        path = GetModulePath() + "\\" + p_name;
    }
    return NormalizePath(path);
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

// FUNCTION: GRACHTEN 0x00469f20
bool FUN_00469f20(CString& p_path, CString& p_out) // name guessed
{
    DWORD drives = GetLogicalDrives(); // name guessed
    for (int i = 0; i < 26; i++) {
        if ((drives >> i) & 1) {
            char root[] = "X:\\"; // name guessed
            root[0] = 'A' + i;
            if (GetDriveType(root) == DRIVE_CDROM) {
                CString path = root + p_path; // name guessed
                if (MEFileExists(path)) {
                    p_out = path;
                    return true;
                }
            }
        }
    }
    p_out = g_unk0x520028;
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

// The twelve edges of the box from p_min to p_max as lines of one colour, with
// zero normals, drawn once: the four corners at p_min's height, the four at
// p_max's, and the four uprights. name guessed
// 69.55%: the original calls the count copy with the zero normal built
// inline; under the pragma our MEVector3 constructor is a call too. It also
// keeps 0 in ebp for the indices where ours uses esi.
// FUNCTION: GRACHTEN 0x0048dd80
void FUN_0048dd80(MEVector3* p_min, MEVector3* p_max, MEColor* p_color) // name guessed
{
    MEFace face;
    face.m_unk0x00 = true;
    g_unk0x522e6c->FUN_0047a9d0(&face, 8, 24, 0);
    face.m_vertices->m_vertices[face.m_vertexStart].m_position = MEVector3(p_min->m_x, p_min->m_y, p_min->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 1].m_position = MEVector3(p_max->m_x, p_min->m_y, p_min->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 2].m_position = MEVector3(p_max->m_x, p_min->m_y, p_max->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 3].m_position = MEVector3(p_min->m_x, p_min->m_y, p_max->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 4].m_position = MEVector3(p_min->m_x, p_max->m_y, p_min->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 5].m_position = MEVector3(p_max->m_x, p_max->m_y, p_min->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 6].m_position = MEVector3(p_max->m_x, p_max->m_y, p_max->m_z);
    face.m_vertices->m_vertices[face.m_vertexStart + 7].m_position = MEVector3(p_min->m_x, p_max->m_y, p_max->m_z);
    // The counts are calls to the copy at 0x00484680; m_ptr keeps
    // MERefPtr's operator-> out of the pragma.
#pragma inline_depth(0)
    face.m_vertices.m_ptr->SetColor(*p_color, face.m_vertexStart, face.GetVertexCount());
    face.m_vertices.m_ptr->SetNormal(MEVector3(0.0f, 0.0f, 0.0f), face.m_vertexStart, face.GetVertexCount());
#pragma inline_depth()
    face.m_indices->m_indices[face.m_start] = 0;
    face.m_indices->m_indices[face.m_start + 1] = 1;
    face.m_indices->m_indices[face.m_start + 2] = 1;
    face.m_indices->m_indices[face.m_start + 3] = 2;
    face.m_indices->m_indices[face.m_start + 4] = 2;
    face.m_indices->m_indices[face.m_start + 5] = 3;
    face.m_indices->m_indices[face.m_start + 6] = 3;
    face.m_indices->m_indices[face.m_start + 7] = 0;
    face.m_indices->m_indices[face.m_start + 8] = 4;
    face.m_indices->m_indices[face.m_start + 9] = 5;
    face.m_indices->m_indices[face.m_start + 10] = 5;
    face.m_indices->m_indices[face.m_start + 11] = 6;
    face.m_indices->m_indices[face.m_start + 12] = 6;
    face.m_indices->m_indices[face.m_start + 13] = 7;
    face.m_indices->m_indices[face.m_start + 14] = 7;
    face.m_indices->m_indices[face.m_start + 15] = 4;
    face.m_indices->m_indices[face.m_start + 16] = 0;
    face.m_indices->m_indices[face.m_start + 17] = 4;
    face.m_indices->m_indices[face.m_start + 18] = 1;
    face.m_indices->m_indices[face.m_start + 19] = 5;
    face.m_indices->m_indices[face.m_start + 20] = 2;
    face.m_indices->m_indices[face.m_start + 21] = 6;
    face.m_indices->m_indices[face.m_start + 22] = 3;
    face.m_indices->m_indices[face.m_start + 23] = 7;
    g_unk0x522e6c->DrawFaceOnce(&face);
}

// A circle of 32 edges around p_center, at right angles to p_axis, and the
// two diameters through it, drawn once. 52.2%: the original inlines the
// vector operators but calls their constructor (0x00413490) every time;
// written out under inline_depth(0) the products keep the angle's sine on the
// FPU the other way round and every temporary gets its own slot. Defining
// Cross under inline_depth(0) in the header broke seven matched functions.
// names guessed
// FUNCTION: GRACHTEN 0x0048e1d0
void FUN_0048e1d0(MEVector3* p_center, float p_radius, MEVector3* p_axis, MEColor* p_color) // name guessed
{
    MEVector3 u = p_axis->Perpendicular(); // name guessed
    // The original calls the vector constructor (0x00413490) everywhere in
    // this function; the pragmas keep it a call.
#pragma inline_depth(0)
    MEVector3 v(
        u.m_z * p_axis->m_y - u.m_y * p_axis->m_z,
        u.m_x * p_axis->m_z - u.m_z * p_axis->m_x,
        u.m_y * p_axis->m_x - u.m_x * p_axis->m_y
    ); // name guessed
#pragma inline_depth()
    u.m_x *= p_radius;
    u.m_y *= p_radius;
    u.m_z *= p_radius;
    v.m_x *= p_radius;
    v.m_y *= p_radius;
    v.m_z *= p_radius;
    MEFace face;
    face.m_unk0x00 = true;
    g_unk0x522e6c->FUN_0047a9d0(&face, 36, 68, 0);
    int i;
    for (i = 0; i < 32; i++) {
        float angle = i * (2.0f * 3.1415927f / 32.0f); // name guessed
        float s = (float) sin(angle);
#pragma inline_depth(0)
        MEVector3 side(s * v.m_x, s * v.m_y, s * v.m_z); // name guessed
#pragma inline_depth()
        float c = (float) cos(angle);
#pragma inline_depth(0)
        MEVector3 out(c * u.m_x, c * u.m_y, c * u.m_z); // name guessed
        MEVector3 point(out.m_x + p_center->m_x, out.m_y + p_center->m_y, out.m_z + p_center->m_z); // name guessed
        MEVector3 position(side.m_x + point.m_x, side.m_y + point.m_y, side.m_z + point.m_z); // name guessed
#pragma inline_depth()
        face.m_vertices->m_vertices[face.m_vertexStart + i].m_position = position;
    }
#pragma inline_depth(0)
    face.m_vertices.m_ptr->m_vertices[face.m_vertexStart + 32].m_position =
        MEVector3(p_center->m_x - u.m_x, p_center->m_y - u.m_y, p_center->m_z - u.m_z);
    face.m_vertices.m_ptr->m_vertices[face.m_vertexStart + 33].m_position =
        MEVector3(u.m_x + p_center->m_x, u.m_y + p_center->m_y, u.m_z + p_center->m_z);
    face.m_vertices.m_ptr->m_vertices[face.m_vertexStart + 34].m_position =
        MEVector3(p_center->m_x - v.m_x, p_center->m_y - v.m_y, p_center->m_z - v.m_z);
    face.m_vertices.m_ptr->m_vertices[face.m_vertexStart + 35].m_position =
        MEVector3(v.m_x + p_center->m_x, v.m_y + p_center->m_y, v.m_z + p_center->m_z);
    face.m_vertices.m_ptr->SetColor(*p_color, face.m_vertexStart, face.GetVertexCount());
#pragma inline_depth()
    MEVector3 normal(0.0f, 0.0f, 0.0f); // name guessed
#pragma inline_depth(0)
    face.m_vertices.m_ptr->SetNormal(normal, face.m_vertexStart, face.GetVertexCount());
#pragma inline_depth()
    for (i = 0; i < 32; i++) {
        face.m_indices->m_indices[face.m_start + i * 2] = i;
        face.m_indices->m_indices[face.m_start + i * 2 + 1] = (i + 1) % 32;
    }
    face.m_indices->m_indices[face.m_start + 64] = 32;
    face.m_indices->m_indices[face.m_start + 65] = 33;
    face.m_indices->m_indices[face.m_start + 66] = 34;
    face.m_indices->m_indices[face.m_start + 67] = 35;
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

// A square of p_width by p_height facing the camera at p_position, with the
// whole texture on it in p_color: the light controls draw their glow with it.
// The four vertices copy their members through out-of-line constructors
// (0x00419e20, 0x00404520, 0x0043ad50), the CThreeDwords question of
// engine/methreedwords.h. names guessed
// FUNCTION: GRACHTEN 0x00498640
void FUN_00498640(const MEVector3& p_position, float p_width, float p_height, MERefPtr<MEReferencable>* p_texture, MEColor* p_color)
{
    g_unk0x522e6c->FUN_00479850();
    METransform transform = g_unk0x522e6c->m_unk0x300; // name guessed
    transform.SetPosition(p_position);
    g_unk0x522e6c->VTable0x18(transform);

    MEFace face; // name guessed
#pragma inline_depth(0)
    if (face.m_unk0x04.m_ptr != p_texture->m_ptr) {
        ((MERefPtr<MEReferencable>*) &face.m_unk0x04)->Clear();
        ((CRefHolder*) &face.m_unk0x04)->m_unk0x00 = p_texture->m_ptr;
        ((CRefHolder*) &face.m_unk0x04)->AddRefHolder();
    }
#pragma inline_depth()
    g_unk0x522e6c->FUN_0047a9d0(&face, 4, 6, 0);

    p_width *= 0.5f;
    p_height *= 0.5f;
    face.m_vertices->m_vertices[face.m_vertexStart] =
        MEVertex(MEVector3(-p_width, p_height, 0.0f), *p_color, MEVector2(0.0f, 0.0f));
    face.m_vertices->m_vertices[face.m_vertexStart + 1] =
        MEVertex(MEVector3(p_width, p_height, 0.0f), *p_color, MEVector2(1.0f, 0.0f));
    face.m_vertices->m_vertices[face.m_vertexStart + 2] =
        MEVertex(MEVector3(p_width, -p_height, 0.0f), *p_color, MEVector2(1.0f, 1.0f));
    face.m_vertices->m_vertices[face.m_vertexStart + 3] =
        MEVertex(MEVector3(-p_width, -p_height, 0.0f), *p_color, MEVector2(0.0f, 1.0f));
    face.m_indices->m_indices[face.m_start] = 0;
    face.m_indices->m_indices[face.m_start + 1] = 1;
    face.m_indices->m_indices[face.m_start + 2] = 3;
    face.m_indices->m_indices[face.m_start + 3] = 1;
    face.m_indices->m_indices[face.m_start + 4] = 2;
    face.m_indices->m_indices[face.m_start + 5] = 3;
    g_unk0x522e6c->DrawFace(&face);
    g_unk0x522e6c->FUN_00479870();
}

// STUB: GRACHTEN 0x004af0f0
const char* FUN_004af0f0(HRESULT p_result)
{
    // TODO
    return "";
}
