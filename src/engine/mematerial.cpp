#include <string.h>

#include "engine/mematerial.h"
#include "game/gameinfo.h"
#include "engine/memath.h"

DECOMP_SIZE_ASSERT(MEMaterial, 0x54)
DECOMP_SIZE_ASSERT(METextureCacheEntry, 0x14)

extern char g_unk0x520028[];

// The folder MELoadTexture looks in; CInGameInfoControl::SetUpMap sets it to
// the level's folder. name guessed
// GLOBAL: GRACHTEN 0x00522d48
CString g_unk0x522d48;

// The default for MEMaterial::m_unk0x34. Its type and name are not known.
// GLOBAL: GRACHTEN 0x00522d4c
undefined4 g_unk0x522d4c;

// FUNCTION: GRACHTEN 0x00475690
MEMaterial::MEMaterial() : m_unk0x08(0, 0, 0), m_unk0x0c(0, 0, 0), m_unk0x10(0, 0, 0)
{
    Reset();
}

// FUNCTION: GRACHTEN 0x00475750
MEMaterial::~MEMaterial()
{
}

// FUNCTION: GRACHTEN 0x004757d0
void MEMaterial::Reset()
{
    m_unk0x08 = g_colorWhite;
    m_unk0x0c = g_colorWhite;
    m_unk0x10 = g_colorWhite;
    m_unk0x14 = 0.0f;
    m_unk0x18 = 0.0f;
    m_unk0x1c = true;
    m_unk0x1d = false;
    m_unk0x1e = false;
    m_unk0x20 = g_unk0x520028;
    m_unk0x24 = g_unk0x520028;
    m_unk0x28 = 1;
    m_unk0x2c = 0;
    m_unk0x38 = false;
    m_unk0x30 = true;
    m_unk0x34 = g_unk0x522d4c;
    m_unk0x39 = true;
    m_unk0x3a = true;
    m_unk0x3b = false;
    m_unk0x3c = 0.5f;
    m_unk0x44 = 1;
    m_unk0x48 = 1.5697963f;
    m_unk0x40 = false;
    m_unk0x4c = true;
    m_unk0x50.Clear();
}

// Whether the two materials look the same; the two floats near 0x3c and 0x48
// only need to be close. name guessed
// FUNCTION: GRACHTEN 0x00475880
BOOL MEMaterial::IsSame(const MEMaterial& p_other) const
{
    if (m_unk0x08 == p_other.m_unk0x08 && m_unk0x0c == p_other.m_unk0x0c && m_unk0x10 == p_other.m_unk0x10
        && m_unk0x14 == p_other.m_unk0x14 && m_unk0x18 == p_other.m_unk0x18 && m_unk0x1c == p_other.m_unk0x1c
        && m_unk0x1d == p_other.m_unk0x1d && m_unk0x1e == p_other.m_unk0x1e
        && strcmp(m_unk0x20, p_other.m_unk0x20) == 0 && strcmp(m_unk0x24, p_other.m_unk0x24) == 0
        && m_unk0x28 == p_other.m_unk0x28 && m_unk0x2c == p_other.m_unk0x2c && m_unk0x38 == p_other.m_unk0x38
        && m_unk0x30 == p_other.m_unk0x30 && m_unk0x34 == p_other.m_unk0x34 && m_unk0x39 == p_other.m_unk0x39
        && m_unk0x3a == p_other.m_unk0x3a && m_unk0x3b == p_other.m_unk0x3b
        && MEExponent(m_unk0x3c - p_other.m_unk0x3c) <= -15 && m_unk0x44 == p_other.m_unk0x44
        && MEExponent(m_unk0x48 - p_other.m_unk0x48) <= -15 && m_unk0x40 == p_other.m_unk0x40) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: GRACHTEN 0x00475a40
void MEMaterial::SetColor(MEColor p_color)
{
    m_unk0x18 = 0.8f;
    m_unk0x08 = p_color;
    m_unk0x0c = p_color;
    m_unk0x14 = 1.0f;
    m_unk0x10 = MEColor(0xff, 0xff, 0xff);
}

// The code is the same as the original's, but the original's size in
// data/functions.csv (39 bytes) stops before the jump table, so reccmp
// compares our table against nothing and reports 76%.
// FUNCTION: GRACHTEN 0x00476530
int MEMaterial::GetUnk0x28Kind() const
{
    switch (m_unk0x28) {
    case 2:
        return 1;
    case 3:
        return 2;
    case 4:
    case 5:
    case 6:
    case 7:
        return 3;
    default:
        return 0;
    }
}

// Reads a MATR chunk into p_material; ReadFace (0x004969a0) calls it for the
// face's material. Not decompiled yet. name guessed
// STUB: GRACHTEN 0x00476570
void ReadMaterial(CGameInfoParams& p_params, CGameInfoFile& p_file, MERefPtr<MEModelPartUnk0x10>* p_material)
{
    // TODO
}

// GLOBAL: GRACHTEN 0x00522d38
std::vector<MERefPtr<MEMaterial> > g_materials;

// GLOBAL: GRACHTEN 0x00522c08
std::vector<METextureCacheEntry> g_textures;

// The state byte of the two caches, next to the texture list: bit 0 goes with
// the material cleanup (0x00476d50, not decompiled yet), bit 1 with this one.
// Its type and both names are guesses.
// GLOBAL: GRACHTEN 0x00522c18
char g_unk0x522c18; // name guessed

// Drops every cached texture and frees the list's buffer; the _atexit thunk
// at 0x00476dd0 registers it, and the state byte keeps it from running twice.
// name guessed
// FUNCTION: GRACHTEN 0x00476e00
void FUN_00476e00() // name guessed
{
    if ((g_unk0x522c18 & 2) != 0) {
        return;
    }
    g_unk0x522c18 |= 2;
    g_textures.~vector();
}

// STUB: GRACHTEN 0x00476e60
MERefPtr<MEReferencable> MELoadTexture(const MEMaterial& p_material)
{
    // TODO
    return MERefPtr<MEReferencable>();
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00477160
void FUN_00477160(MEMaterial* p_material)
{
    // TODO
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x00477510
void FUN_00477510()
{
    for (int i = 0; i < (int) g_materials.size(); i++) {
        g_materials[i]->FUN_00475fc0();
        FUN_00477160(g_materials[i]);
    }
}

// FUNCTION: GRACHTEN 0x00477550
void FUN_00477550()
{
    g_textures.clear();
    for (int i = 0; i < (int) g_materials.size(); i++) {
        if (g_materials[i]) {
            g_materials[i]->m_unk0x50.Clear();
        }
    }
}

// STUB: GRACHTEN 0x004775e0
void FUN_004775e0()
{
    // TODO
}

// Drops the materials and textures nothing but the caches holds any more.
// name guessed
// 49.80%: the original calls the material list's _Destroy (0x004778b0) and
// the texture entry's assignment (0x00477e10) out of line where ours inlines
// them; the rest follows from that.
// FUNCTION: GRACHTEN 0x004776c0
void FUN_004776c0()
{
    for (int i = 0; i < (int) g_materials.size(); i++) {
        if (g_materials[i]->m_refCount == 1) {
            g_materials.erase(g_materials.begin() + i);
            i--;
        }
    }
    for (int j = 0; j < (int) g_textures.size(); j++) {
        if (g_textures[j].m_texture->m_refCount == 1) {
            g_textures.erase(g_textures.begin() + j);
            j--;
        }
    }
}

// FUNCTION: GRACHTEN 0x00477810
int FUN_00477810()
{
    int total = 0; // name guessed
    for (int i = 0; i < (int) g_textures.size(); i++) {
        METexture* texture = (METexture*) (MEReferencable*) g_textures[i].m_texture; // name guessed
        if (texture) {
            total += texture->m_unk0x10;
        }
    }
    return total;
}

// The exe keeps std::vector<MEMaterial>'s insert and the helpers it calls
// (0x004ac260 to 0x004acae0): a loader not decompiled yet (0x004ab070)
// keeps a list of materials by value. These unused functions insert into
// such lists, so that the build emits the inserts; remove them once that
// loader is decompiled. names guessed
#pragma inline_depth(0)
void FUN_material_vector_holder(std::vector<MEMaterial>& p_list, const MEMaterial& p_material) // name guessed
{
    p_list.insert(p_list.end(), 2, p_material);
}

// The same loader's list of points (0x004ac560). name guessed
void FUN_point_vector_holder(std::vector<MEVector3>& p_list, const MEVector3& p_point) // name guessed
{
    p_list.insert(p_list.end(), 2, p_point);
}

// MELoadTexture (0x004775e0, not decompiled yet) adds its entries to
// g_textures; the exe keeps that list's insert (0x00477920) and the entry's
// copy (0x00477d90) out of line. name guessed
void FUN_texture_vector_holder(const METextureCacheEntry& p_entry) // name guessed
{
    g_textures.insert(g_textures.end(), 2, p_entry);
}

// The loader also copies its lists with std::copy (0x004ac850, 0x004ac960,
// 0x004ac9a0). names guessed
void FUN_list_copy_holder(MEMaterial* p_materials, MEVector3* p_points, MEVector2* p_coords, int p_count) // name guessed
{
    std::copy(p_materials, p_materials + p_count, p_materials + p_count);
    std::copy(p_points, p_points + p_count, p_points + p_count);
    std::copy(p_coords, p_coords + p_count, p_coords + p_count);
}

// And it frees its list of materials: the destructor (0x004ac1e0) and the
// protected _Destroy (0x004ac230). name guessed
struct CMaterialVectorHolder : std::vector<MEMaterial> {
    static void Keep(); // name guessed
};

void CMaterialVectorHolder::Keep() // name guessed
{
    CMaterialVectorHolder list; // name guessed
    list._Destroy(list.begin(), list.end());
}
#pragma inline_depth()
