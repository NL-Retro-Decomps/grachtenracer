#include "meutil.h"
#include "engine/me3dapi.h"
#include "engine/mematerial.h" // MEMaterial::m_unk0x50, the texture 0x00498250 reads
#include "engine/mecontrol.h" // MEControlUnk0x50, the sphere tree node
#include "engine/mevertexbuffer.h"
#include "engine/methreedwords.h"
#include "game/unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)
#include "game/menu.h" // CMenuControlHolder
#include "game/gameinfo.h" // GetModulePath, MakeRelativePath, NormalizePath

#include <d3d.h> // the DDERR_ and D3DERR_ codes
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

// Deletes .\log.txt. Declared in grachtenapp.cpp because an extra name
// in meutil.h costs the track and championship menus (docs/COMPILER.md).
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
// Only this file calls it, so meutil.h does not declare it: a new name
// there costs two menus (docs/COMPILER.md).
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

// Draws the node's sphere as three circles at right angles to each other
// when it is a leaf or when p_c is false, then recurses into every child.
// names guessed
// FUNCTION: GRACHTEN 0x0048e640
void FUN_0048e640(MEControlUnk0x50* p_node, MEColor* p_color, bool p_c)
{
    if (p_node->m_children.size() == 0 || !p_c) {
        float radius = p_node->m_radius;
        FUN_0048e1d0(&p_node->m_center, radius, &MEVector3(1.0f, 0.0f, 0.0f), p_color);
        FUN_0048e1d0(&p_node->m_center, radius, &MEVector3(0.0f, 1.0f, 0.0f), p_color);
        FUN_0048e1d0(&p_node->m_center, radius, (MEVector3*) &CThreeDwords(0.0f, 0.0f, 1.0f), p_color);
    }
    for (int i = 0; i < p_node->m_children.size(); i++) {
        FUN_0048e640(&p_node->m_children[i], p_color, p_c);
    }
}

// 0x00498300 draws the rectangle; it is defined below this function.
void FUN_00498300(float p_x, float p_y, float p_width, float p_height,
                  MEVector2* p_uvOffset, MEVector2* p_uvScale,
                  MERefPtr<MEReferencable>* p_texture, MEColor* p_color);

// Read each dimension separately for the first and last texel centres.
// The reference keeps both integer loads in the caller. Names guessed.
static inline float NearTexel(const int& p_size)
{
    return 0.5f / p_size;
}

// Names guessed.
static inline float FarTexel(const int& p_size)
{
    return (p_size - 0.5f) / p_size;
}

// A textured rectangle at p_x, p_y of p_width by p_height: it works out how much
// of the texture to use (a little less than the whole thing, so the texel
// centres fall inside the rectangle) and hands that to 0x00498300 together with
// its own arguments. Build the far corner before the near one so the U
// coordinates stay on the FPU stack until both pairs are ready. Names guessed.
// FUNCTION: GRACHTEN 0x00498250
void FUN_00498250(float p_x, float p_y, float p_width, float p_height,
                  MERefPtr<MEReferencable>* p_texture, MEColor* p_color)
{
    float fNearU = 0.0f; // name guessed
    float fFarU = 1.0f;  // name guessed
    float fNearV = 0.0f; // name guessed
    float fFarV = 1.0f;  // name guessed
    MEMaterial* material = (MEMaterial*) p_texture->m_ptr; // name guessed
    METexture* texture = material ? (METexture*) material->m_unk0x50.m_ptr : NULL; // name guessed
    if (texture) {
        fNearU = NearTexel(texture->m_unk0x08);
        fFarU = FarTexel(texture->m_unk0x08);
        fNearV = NearTexel(texture->m_unk0x0c);
        fFarV = FarTexel(texture->m_unk0x0c);
    }
    MEVector2 uvScale(fFarU, fFarV); // name guessed
    MEVector2 uvOffset(fNearU, fNearV); // name guessed
    FUN_00498300(p_x, p_y, p_width, p_height, &uvOffset, &uvScale, p_texture, p_color);
}

// The 8-byte vector with the out-of-line copy constructor 0x0043ad50,
// declared as in game/unknowns.cpp, which defines it. name guessed
class CTwoDwords { // SIZE 0x08, name guessed
public:
    CTwoDwords(const CTwoDwords& p_other);

    float m_unk0x00; // 0x00
    float m_unk0x04; // 0x04
};

// MEVertex's layout, built the way the two sprite functions' inline budgets leave
// MEVertex's constructor: each member through its out-of-line constructor,
// the position's and the normal's CThreeDwords ones (0x00419e20, 0x00404520)
// and the texture coordinate's copy (0x0043ad50). The casts
// rely on the vector types being plain floats. names guessed
struct CSpriteVertex { // SIZE 0x24
    CSpriteVertex(const CThreeDwords& p_position, const MEColor& p_color, const CTwoDwords& p_texCoord)
        : m_position(p_position), m_color(p_color), m_texCoord(p_texCoord)
    {
    }

    CThreeDwords m_position; // 0x00
    CThreeDwords m_normal;   // 0x0c
    MEColor m_color;         // 0x18
    CTwoDwords m_texCoord;   // 0x1c
};

DECOMP_SIZE_ASSERT(CSpriteVertex, 0x24)

// Draws the rectangle of FUN_00498250 flat on the screen: p_x, p_y to
// p_x + p_width, p_y + p_height in p_color, with the texture from p_uvOffset
// to p_uvScale. names guessed
// FUNCTION: GRACHTEN 0x00498300
void FUN_00498300(float p_x, float p_y, float p_width, float p_height,
                  MEVector2* p_uvOffset, MEVector2* p_uvScale,
                  MERefPtr<MEReferencable>* p_texture, MEColor* p_color)
{
    MEFace face; // name guessed
#pragma inline_depth(0)
    if (face.m_unk0x04.m_ptr != p_texture->m_ptr) {
        ((MERefPtr<MEReferencable>*) &face.m_unk0x04)->Clear();
        ((CRefHolder*) &face.m_unk0x04)->m_unk0x00 = p_texture->m_ptr;
        ((CRefHolder*) &face.m_unk0x04)->AddRefHolder();
    }
#pragma inline_depth()
    g_unk0x522e6c->FUN_00478ce0(1, 1);
    g_unk0x522e6c->FUN_0047a9d0(&face, 4, 6, 0);

    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart] = CSpriteVertex((const CThreeDwords&) MEVector3(p_x, p_y, 0.0f), *p_color, (const CTwoDwords&) MEVector2(p_uvOffset->m_x, p_uvOffset->m_y));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 1] = CSpriteVertex((const CThreeDwords&) MEVector3(p_x + p_width, p_y, 0.0f), *p_color, (const CTwoDwords&) MEVector2(p_uvScale->m_x, p_uvOffset->m_y));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 2] = CSpriteVertex((const CThreeDwords&) MEVector3(p_x + p_width, p_y + p_height, 0.0f), *p_color, (const CTwoDwords&) MEVector2(p_uvScale->m_x, p_uvScale->m_y));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 3] = CSpriteVertex((const CThreeDwords&) MEVector3(p_x, p_y + p_height, 0.0f), *p_color, (const CTwoDwords&) MEVector2(p_uvOffset->m_x, p_uvScale->m_y));
    face.m_indices->m_indices[face.m_start] = 0;
    face.m_indices->m_indices[face.m_start + 1] = 1;
    face.m_indices->m_indices[face.m_start + 2] = 3;
    face.m_indices->m_indices[face.m_start + 3] = 1;
    face.m_indices->m_indices[face.m_start + 4] = 2;
    face.m_indices->m_indices[face.m_start + 5] = 3;
    g_unk0x522e6c->DrawFaceOnce(&face);
    g_unk0x522e6c->FUN_00478ce0(0, 1);
}

// A square of p_width by p_height facing the camera at p_position, with the
// whole texture on it in p_color: the light controls draw their glow with it.
// names guessed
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
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart] = CSpriteVertex((const CThreeDwords&) MEVector3(-p_width, p_height, 0.0f), *p_color, (const CTwoDwords&) MEVector2(0.0f, 0.0f));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 1] = CSpriteVertex((const CThreeDwords&) MEVector3(p_width, p_height, 0.0f), *p_color, (const CTwoDwords&) MEVector2(1.0f, 0.0f));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 2] = CSpriteVertex((const CThreeDwords&) MEVector3(p_width, -p_height, 0.0f), *p_color, (const CTwoDwords&) MEVector2(1.0f, 1.0f));
    ((CSpriteVertex*) face.m_vertices->m_vertices)[face.m_vertexStart + 3] = CSpriteVertex((const CThreeDwords&) MEVector3(-p_width, -p_height, 0.0f), *p_color, (const CTwoDwords&) MEVector2(0.0f, 1.0f));
    face.m_indices->m_indices[face.m_start] = 0;
    face.m_indices->m_indices[face.m_start + 1] = 1;
    face.m_indices->m_indices[face.m_start + 2] = 3;
    face.m_indices->m_indices[face.m_start + 3] = 1;
    face.m_indices->m_indices[face.m_start + 4] = 2;
    face.m_indices->m_indices[face.m_start + 5] = 3;
    g_unk0x522e6c->DrawFace(&face);
    g_unk0x522e6c->FUN_00479870();
}

// The text of a DirectDraw or Direct3D error code, for the debug output of
// the drivers (MED3D, MEDX5). NULL for DD_OK. name guessed
// FUNCTION: GRACHTEN 0x004af0f0
const char* FUN_004af0f0(HRESULT p_result)
{
    const char* text = NULL; // name guessed
    switch (p_result) {
    case DD_OK:
        break;
    case DDERR_NOTINITIALIZED:
        text = "An attempt was made to call an interface method of a DirectDraw object created by CoCreateInstance before the object was initialized.";
        break;
    case DDERR_GENERIC:
        text = "There is an undefined error condition.";
        break;
    case DDERR_UNSUPPORTED:
        text = "The operation is not supported.";
        break;
    case DDERR_OUTOFMEMORY:
        text = "DirectDraw does not have enough memory to perform the operation.";
        break;
    case DDERR_ALREADYINITIALIZED:
        text = "The object has already been initialized.";
        break;
    case DDERR_INVALIDPARAMS:
        text = "One or more of the parameters passed to the method are incorrect.";
        break;
    case DDERR_CANNOTATTACHSURFACE:
        text = "A surface cannot be attached to another requested surface.";
        break;
    case DDERR_CANNOTDETACHSURFACE:
        text = "A surface cannot be detached from another requested surface.";
        break;
    case DDERR_CURRENTLYNOTAVAIL:
        text = "No support is currently available.";
        break;
    case DDERR_EXCEPTION:
        text = "An exception was encountered while performing the requested operation.";
        break;
    case DDERR_HEIGHTALIGN:
        text = "The height of the provided rectangle is not a multiple of the required alignment.";
        break;
    case DDERR_INCOMPATIBLEPRIMARY:
        text = "The primary surface creation request does not match with the existing primary surface.";
        break;
    case DDERR_INVALIDCAPS:
        text = "One or more of the capability bits passed to the callback function are incorrect.";
        break;
    case DDERR_INVALIDCLIPLIST:
        text = "DirectDraw does not support the provided clip list.";
        break;
    case DDERR_INVALIDMODE:
        text = "DirectDraw does not support the requested mode.";
        break;
    case DDERR_INVALIDOBJECT:
        text = "DirectDraw received a pointer that was an invalid DirectDraw object.";
        break;
    case DDERR_INVALIDPIXELFORMAT:
        text = "The pixel format was invalid as specified.";
        break;
    case DDERR_INVALIDRECT:
        text = "The provided rectangle was invalid.";
        break;
    case DDERR_LOCKEDSURFACES:
        text = "One or more surfaces are locked, causing the failure of the requested operation.";
        break;
    case DDERR_NO3D:
        text = "No 3D hardware or emulation is present.";
        break;
    case DDERR_NOALPHAHW:
        text = "No alpha acceleration hardware is present or available, causing the failure of the requested operation.";
        break;
    case DDERR_NOCLIPLIST:
        text = "No clip list is available.";
        break;
    case DDERR_NOCOLORCONVHW:
        text = "The operation cannot be carried out because no color-conversion hardware is present or available.";
        break;
    case DDERR_NOCOLORKEY:
        text = "The surface does not currently have a color key.";
        break;
    case DDERR_NOCOOPERATIVELEVELSET:
        text = "A create function is called without the IDirectDraw2::SetCooperativeLevel method being called.";
        break;
    case DDERR_NOCOLORKEYHW:
        text = "The operation cannot be carried out because there is no hardware support for the destination color key.";
        break;
    case DDERR_COLORKEYNOTSET:
        text = "No source color key is specified for this operation.";
        break;
    case DDERR_NODIRECTDRAWSUPPORT:
        text = "DirectDraw support is not possible with the current display driver.";
        break;
    case DDERR_NOEXCLUSIVEMODE:
        text = "The operation requires the application to have exclusive mode, but the application does not have exclusive mode.";
        break;
    case DDERR_NOFLIPHW:
        text = "Flipping visible surfaces is not supported.";
        break;
    case DDERR_NOGDI:
        text = "No GDI is present.";
        break;
    case DDERR_NOMIRRORHW:
        text = "The operation cannot be carried out because no mirroring hardware is present or available.";
        break;
    case DDERR_NOOVERLAYHW:
        text = "The operation cannot be carried out because no overlay hardware is present or available.";
        break;
    case DDERR_NORASTEROPHW:
        text = "The operation cannot be carried out because no appropriate raster operation hardware is present or available.";
        break;
    case DDERR_NOROTATIONHW:
        text = "The operation cannot be carried out because no rotation hardware is present or available.";
        break;
    case DDERR_NOSTRETCHHW:
        text = "The operation cannot be carried out because there is no hardware support for stretching.";
        break;
    case DDERR_NOT4BITCOLOR:
        text = "The DirectDrawSurface object is not using a 4-bit color palette and the requested operation requires a 4-bit color palette.";
        break;
    case DDERR_NOT4BITCOLORINDEX:
        text = "The DirectDrawSurface object is not using a 4-bit color index palette and the requested operation requires a 4-bit color index palette.";
        break;
    case DDERR_NOT8BITCOLOR:
        text = "The DirectDrawSurface object is not using an 8-bit color palette and the requested operation requires an 8-bit color palette.";
        break;
    case DDERR_NOTEXTUREHW:
        text = "The operation cannot be carried out because no texture-mapping hardware is present or available.";
        break;
    case DDERR_NOTFOUND:
        text = "The requested item was not found.";
        break;
    case DDERR_NOVSYNCHW:
        text = "The operation cannot be carried out because there is no hardware support for vertical blank synchronized operations.";
        break;
    case DDERR_NOZBUFFERHW:
        text = "The operation to create a z-buffer in display memory or to perform a blit using a z-buffer cannot be carried out because there is no hardware support for z-buffers.";
        break;
    case DDERR_NOZOVERLAYHW:
        text = "The overlay surfaces cannot be z-layered based on the z-order because the hardware does not support z-ordering of overlays.";
        break;
    case DDERR_OUTOFCAPS:
        text = "The hardware needed for the requested operation has already been allocated.";
        break;
    case DDERR_OUTOFVIDEOMEMORY:
        text = "DirectDraw does not have enough display memory to perform the operation.";
        break;
    case DDERR_OVERLAYCANTCLIP:
        text = "The hardware does not support clipped overlays.";
        break;
    case DDERR_OVERLAYCOLORKEYONLYONEACTIVE:
        text = "An attempt was made to have more than one color key active on an overlay.";
        break;
    case DDERR_PALETTEBUSY:
        text = "Access to this palette is refused because the palette is locked by another thread.";
        break;
    case DDERR_SURFACEALREADYATTACHED:
        text = "An attempt was made to attach a surface to another surface to which it is already attached.";
        break;
    case DDERR_SURFACEALREADYDEPENDENT:
        text = "An attempt was made to make a surface a dependency of another surface to which it is already dependent.";
        break;
    case DDERR_CANTLOCKSURFACE:
        text = "Access to this surface is refused because an attempt was made to lock the primary surface without DCI support.";
        break;
    case DDERR_CLIPPERISUSINGHWND:
        text = "An attempt was made to set a clip list for a DirectDrawClipper object that is already monitoring a window handle.";
        break;
    case DDERR_DIRECTDRAWALREADYCREATED:
        text = "A DirectDraw object representing this driver has already been created for this process.";
        break;
    case DDERR_HWNDALREADYSET:
        text = "The DirectDraw cooperative level window handle has already been set. It cannot be reset while the process has surfaces or palettes created.";
        break;
    case DDERR_HWNDSUBCLASSED:
        text = "DirectDraw is prevented from restoring state because the DirectDraw cooperative level window handle has been subclassed.";
        break;
    case DDERR_INVALIDDIRECTDRAWGUID:
        text = "The globally unique identifier (GUID) passed to the DirectDrawCreate function is not a valid DirectDraw driver identifier.";
        break;
    case DDERR_NOCLIPPERATTACHED:
        text = "No DirectDrawClipper object is attached to the surface object.";
        break;
    case DDERR_NODIRECTDRAWHW:
        text = "Hardware-only DirectDraw object creation is not possible; the driver does not support any hardware.";
        break;
    case DDERR_NOEMULATION:
        text = "Software emulation is not available.";
        break;
    case DDERR_NOHWND:
        text = "Clipper notification requires a window handle, or no window handle has been previously set as the cooperative level window handle.";
        break;
    case DDERR_NOPALETTEATTACHED:
        text = "No palette object is attached to this surface.";
        break;
    case DDERR_PRIMARYSURFACEALREADYEXISTS:
        text = "This process has already created a primary surface.";
        break;
    case DDERR_REGIONTOOSMALL:
        text = "The region passed to the IDirectDrawClipper::GetClipList method is too small.";
        break;
    case DDERR_SURFACEBUSY:
        text = "Access to the surface is refused because the surface is locked by another thread.";
        break;
    case DDERR_SURFACEISOBSCURED:
        text = "Access to the surface is refused because the surface is obscured.";
        break;
    case DDERR_SURFACELOST:
        text = "Access to the surface is refused because the surface memory is gone. The DirectDrawSurface object representing this surface should have the IDirectDrawSurface2::Restore method called on it.";
        break;
    case DDERR_SURFACENOTATTACHED:
        text = "The requested surface is not attached.";
        break;
    case DDERR_TOOBIGHEIGHT:
        text = "The height requested by DirectDraw is too large.";
        break;
    case DDERR_TOOBIGSIZE:
        text = "The size requested by DirectDraw is too large. However, the individual height and width are OK.";
        break;
    case DDERR_TOOBIGWIDTH:
        text = "The width requested by DirectDraw is too large.";
        break;
    case DDERR_UNSUPPORTEDFORMAT:
        text = "The FourCC format requested is not supported by DirectDraw.";
        break;
    case DDERR_UNSUPPORTEDMASK:
        text = "The bitmask in the pixel format requested is not supported by DirectDraw.";
        break;
    case DDERR_VERTICALBLANKINPROGRESS:
        text = "A vertical blank is in progress.";
        break;
    case DDERR_WASSTILLDRAWING:
        text = "The previous blit operation that is transferring information to or from this surface is incomplete.";
        break;
    case DDERR_XALIGN:
        text = "The provided rectangle was not horizontally aligned on a required boundary.";
        break;
    case DDERR_NOPALETTEHW:
        text = "There is no hardware support for 16- or 256-color palettes.";
        break;
    case DDERR_BLTFASTCANTCLIP:
        text = "A DirectDrawClipper object is attached to a source surface that has passed into a call to the IDirectDrawSurface2::BltFast method.";
        break;
    case DDERR_CANTCREATEDC:
        text = "Windows cannot create any more device contexts (DCs).";
        break;
    case DDERR_CANTDUPLICATE:
        text = "Primary and 3D surfaces, or surfaces that are implicitly created, cannot be duplicated.";
        break;
    case DDERR_DCALREADYCREATED:
        text = "A device context (DC) has already been returned for this surface. Only one DC can be retrieved for each surface.";
        break;
    case DDERR_EXCLUSIVEMODEALREADYSET:
        text = "An attempt was made to set the cooperative level when it was already set to exclusive.";
        break;
    case DDERR_IMPLICITLYCREATED:
        text = "The surface cannot be restored because it is an implicitly created surface.";
        break;
    case DDERR_INVALIDPOSITION:
        text = "The position of the overlay on the destination is no longer legal.";
        break;
    case DDERR_INVALIDSURFACETYPE:
        text = "The requested operation could not be performed because the surface was of the wrong type.";
        break;
    case DDERR_NOBLTHW:
        text = "No blitter hardware is present.";
        break;
    case DDERR_NODC:
        text = "No DC has ever been created for this surface.";
        break;
    case DDERR_NODDROPSHW:
        text = "No DirectDraw raster operation (ROP) hardware is available.";
        break;
    case DDERR_NOMIPMAPHW:
        text = "The operation cannot be carried out because no mipmap texture mapping hardware is present or available.";
        break;
    case DDERR_NOOVERLAYDEST:
        text = "The IDirectDrawSurface2::GetOverlayPosition method is called on an overlay that the IDirectDrawSurface2::UpdateOverlay method has not been called on to establish a destination.";
        break;
    case DDERR_NOTAOVERLAYSURFACE:
        text = "An overlay component is called for a non-overlay surface.";
        break;
    case DDERR_NOTFLIPPABLE:
        text = "An attempt has been made to flip a surface that cannot be flipped.";
        break;
    case DDERR_NOTLOCKED:
        text = "An attempt is made to unlock a surface that was not locked.";
        break;
    case DDERR_NOTPALETTIZED:
        text = "The surface being used is not a palette-based surface.";
        break;
    case DDERR_OVERLAYNOTVISIBLE:
        text = "The IDirectDrawSurface2::GetOverlayPosition method is called on a hidden overlay.";
        break;
    case DDERR_UNSUPPORTEDMODE:
        text = "The display is currently in an unsupported mode.";
        break;
    case DDERR_WRONGMODE:
        text = "This surface cannot be restored because it was created in a different mode.";
        break;
    case DDERR_CANTPAGELOCK:
        text = "An attempt to page lock a surface failed. Page lock will not work on a display-memory surface or an emulated primary surface.";
        break;
    case DDERR_NOTPAGELOCKED:
        text = "An attempt is made to page unlock a surface with no outstanding page locks.";
        break;
    case DDERR_CANTPAGEUNLOCK:
        text = "An attempt to page unlock a surface failed. Page unlock will not work on a display-memory surface or an emulated primary surface.";
        break;
    default:
        text = "Unknown DDraw error";
        break;
    }
    return text;
}
