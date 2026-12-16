#include "engine/metextureinfo.h"
#include "engine/meimage.h"
#include "engine/memath.h"
#include "engine/meutil.h" // MENormalizeName
#include "game/gameinfo.h" // the IFF reader and the chunk IDs

#include <stdio.h>
#include <string.h>
#include <vector>

// The texture file's own copy of the TDBE chunk ID (0x00522904, defined in
// iffids/ids_0046e5c0.cpp). name guessed
extern MEIffID g_idTDBE_tex;

// FUNCTION: GRACHTEN 0x0046ec40
int METextureInfo::GetMipCount() const
{
    int size = m_height;
    if (m_width > size) {
        size = m_width;
    }
    return MEHighestBit(size) + 1;
}

// FUNCTION: GRACHTEN 0x0046ec60
int METextureInfo::GetMipWidth(int p_level) const
{
    int width = m_width >> p_level;
    if (width < 1) {
        width = 1;
    }
    return width;
}

// FUNCTION: GRACHTEN 0x0046ec80
int METextureInfo::GetMipHeight(int p_level) const
{
    int height = m_height >> p_level;
    if (height < 1) {
        height = 1;
    }
    return height;
}

// Reads one texture's info out of the file's TDBE chunk; it leaves p_info
// alone when the chunk is not a TDBE. names guessed
// FUNCTION: GRACHTEN 0x0046eca0
void ReadTdbeChunk(CGameInfoParams& p_params, CGameInfoFile& p_file, METextureInfo* p_info)
{
    if (p_file.m_unk0x04.m_id == g_idTDBE_tex.m_id) {
        ReadParamToken(p_params, p_info->m_name);
        ReadParamULong(p_params, (unsigned long*) &p_info->m_unk0x04);
        ReadParamLong(p_params, (long*) &p_info->m_width);
        ReadParamLong(p_params, (long*) &p_info->m_height);
        ReadParamULong(p_params, (unsigned long*) &p_info->m_unk0x10);
        ReadParamULong(p_params, (unsigned long*) &p_info->m_unk0x14);
        ReadParamULong(p_params, (unsigned long*) &p_info->m_unk0x18);
    }
}

// The constructor 0x0046ed10 starts with; it empties the struct. name guessed
// FUNCTION: GRACHTEN 0x0046f0d0
METextureInfo::METextureInfo()
{
    m_unk0x04 = 0;
    m_width = 0;
    m_height = 0;
    m_unk0x18 = 0;
    memset(&m_unk0x10, 0, 8);
}

// The loader (0x0046ed10) copies the infos it read out of line; the STL
// helpers copy their elements inline. name guessed
// FUNCTION: GRACHTEN 0x004704b0
METextureInfo::METextureInfo(const METextureInfo& p_info)
    : m_name(p_info.m_name), m_unk0x04(p_info.m_unk0x04), m_width(p_info.m_width),
      m_height(p_info.m_height), m_unk0x10(p_info.m_unk0x10), m_unk0x14(p_info.m_unk0x14),
      m_unk0x18(p_info.m_unk0x18)
{
}

// The vector code at 0x004712a0 assigns the value it fills with through
// this; the exe keeps the copy out of line. name guessed
// FUNCTION: GRACHTEN 0x004715f0
METextureInfo& METextureInfo::operator=(const METextureInfo& p_info)
{
    m_name = p_info.m_name;
    m_unk0x04 = p_info.m_unk0x04;
    m_width = p_info.m_width;
    m_height = p_info.m_height;
    m_unk0x10 = p_info.m_unk0x10;
    m_unk0x14 = p_info.m_unk0x14;
    m_unk0x18 = p_info.m_unk0x18;
    return *this;
}

DECOMP_SIZE_ASSERT(METextureInfo, 0x1c)
DECOMP_SIZE_ASSERT(METextureCache, 0x20)

// GLOBAL: GRACHTEN 0x00522810
METextureCache g_textureCache; // name guessed

// FUNCTION: GRACHTEN 0x0046eb80
METextureCache::METextureCache()
{
}

// Looks the texture up by its name, relative to m_unk0x00's folder.
// FUNCTION: GRACHTEN 0x0046f870
METextureInfo* METextureCache::Find(const CString& p_name)
{
    CString name = MENormalizeName(p_name); // name guessed
    MakeRelativePath(name, m_unk0x00);
    std::map<CString, METextureInfo>::iterator it = m_textures.find(name); // name guessed
    METextureInfo* info; // name guessed
    if (it == m_textures.end()) {
        info = NULL;
    }
    else {
        info = &(*it).second;
    }
    return info;
}


// The holder below is not in the exe, names guessed. The exe keeps the
// texture cache's list of these out of line: its size at 0x00471720, called
// by the insert at 0x004709b0 (the cache adds what 0x0046ed10 reads from
// the stream); those callers are not decompiled yet. Keep turns the inline
// depth off for one statement, which keeps the call as a call and makes VC6
// emit the member; the derived class is only there so the protected
// _Destroy can be named. Delete all of it once the callers are decompiled.
struct CTextureInfoVectorHolder : std::vector<METextureInfo> {
    static void Keep(); // name guessed
};

#pragma inline_depth(0)
void CTextureInfoVectorHolder::Keep() // name guessed
{
    CTextureInfoVectorHolder v;
    if (v.size() == 0) {
        v._Destroy(v.begin(), v.end());
    }
}
#pragma inline_depth()

// The cache's insert (0x004709b0), its erase (0x00471980, called by
// 0x0046ed10) and the helpers they call are out of line in the exe too.
// name guessed
#pragma inline_depth(0)
void FUN_texture_info_holder(std::vector<METextureInfo>& p_list, const METextureInfo& p_info) // name guessed
{
    p_list.insert(p_list.end(), p_info);
    p_list.erase(p_list.begin(), p_list.end());
}
#pragma inline_depth()

// The map's node allocator (0x004716a0) is out of line in the exe too: the
// insert at 0x004704f0 (not decompiled yet) calls it. The derived class is
// only there so the protected member can be named. names guessed
struct CTextureTreeHolder : std::map<CString, METextureInfo>::_Imp { // name guessed
    static void Keep(CTextureTreeHolder* p_tree); // name guessed
};

#pragma inline_depth(0)
void CTextureTreeHolder::Keep(CTextureTreeHolder* p_tree) // name guessed
{
    p_tree->_Buynode(NULL, _Red);
}
#pragma inline_depth()

// The exe also keeps the map iterator's decrement out of line (0x004716c0,
// called by the insert at 0x004704f0, not decompiled yet); this unused call
// keeps our build emitting that copy. name guessed
#pragma inline_depth(0)
void FUN_texture_info_dec_holder(std::map<CString, METextureInfo>& p_map) // name guessed
{
    std::map<CString, METextureInfo>::iterator it = p_map.begin();
    it._Dec();
}
#pragma inline_depth()

// The exe also keeps the map value's construction out of line (0x00471870,
// the _Insert at 0x00471000 calls it); this unused call keeps our build
// emitting that copy. name guessed
#pragma inline_depth(0)
void FUN_texture_info_map_holder(std::map<CString, METextureInfo>::value_type* p_pair, const std::map<CString, METextureInfo>::value_type& p_value) // name guessed
{
    std::_Construct(p_pair, p_value);
}
#pragma inline_depth()

// The exe keeps the list's destructor out of line (0x00470470): its EH
// cleanup thunks jump to it. This unused call keeps our build emitting that
// copy; delete it once the loader (0x0046ed10) is decompiled. name guessed
#pragma inline_depth(0)
void FUN_texture_info_dtor_holder(std::vector<METextureInfo>* p_list) // name guessed
{
    p_list->~vector();
}
#pragma inline_depth()

// The cache adds a texture to its map through insert (0x004704f0, not
// claimed: the game's tree insert differs from ours), which calls _Insert
// (0x00471000); the loader is not decompiled yet, so this unused call keeps
// _Insert in the build. name guessed
#pragma inline_depth(0)
void FUN_texture_info_insert_holder(std::map<CString, METextureInfo>& p_map, const std::map<CString, METextureInfo>::value_type& p_value) // name guessed
{
    p_map.insert(p_value);
}
#pragma inline_depth()

// The size of one level in the cache file: a byte per pixel with a palette,
// else four. name guessed
inline int GetLevelSize(const METextureInfo* p_info, int p_level)
{
    if (p_info->m_unk0x04 == 2) {
        return p_info->GetMipWidth(p_level) * p_info->GetMipHeight(p_level);
    }
    return p_info->GetMipWidth(p_level) * p_info->GetMipHeight(p_level) * 4;
}

// Reads the texture's levels from the cache file, and for a texture with a
// palette also that, and makes an image of each. names guessed
// Still different: the exe calls std::copy (0x0047bd20) in the two erases,
// where our build inlines it.
// FUNCTION: GRACHTEN 0x00470020
bool METextureCache::Load(METextureInfo* p_info, std::vector<MEImage*>* p_images)
{
    if (!p_info) {
        return false;
    }
    FILE* file = fopen(m_unk0x08, "rb"); // name guessed
    if (!file) {
        MEDebugPrint("TexDB: Unable to open database.\n");
        return false;
    }
    if (fseek(file, p_info->m_unk0x18, SEEK_SET) != 0) {
        fclose(file);
        MEDebugPrint("TexDB: Unable to seek to %s.\n", (const char*) p_info->m_name);
        return false;
    }
    std::vector<BYTE*> levels; // name guessed
    int i;
    for (i = 0; i < p_info->GetMipCount(); i++) {
        int size = GetLevelSize(p_info, i); // name guessed
        BYTE* level = new BYTE[size];       // name guessed
        levels.push_back(level);
        if (fread(levels.back(), size, 1, file) != 1) {
            while (!levels.empty()) {
                delete[] levels.back();
                levels.back() = NULL;
                levels.erase(levels.end() - 1);
            }
            fclose(file);
            MEDebugPrint("TexDB: Unable to read %s.\n", (const char*) p_info->m_name);
            return false;
        }
    }
    if (p_info->m_unk0x04 == 2) {
        MEColor* palette = new MEColor[256]; // name guessed
        if (fread(palette, 256 * sizeof(MEColor), 1, file) != 1) {
            while (!levels.empty()) {
                delete[] levels.back();
                levels.back() = NULL;
                levels.erase(levels.end() - 1);
            }
            fclose(file);
            MEDebugPrint("TexDB: Unable to read %s.\n", (const char*) p_info->m_name);
            return false;
        }
        for (i = 0; i < p_info->GetMipCount(); i++) {
            MEColor* copy = new MEColor[256]; // name guessed
            memcpy(copy, palette, 256 * sizeof(MEColor));
            p_images->push_back(new MEImage(p_info->GetMipWidth(i), p_info->GetMipHeight(i), levels[i], copy));
        }
        delete[] palette;
    }
    else {
        for (i = 0; i < p_info->GetMipCount(); i++) {
            p_images->push_back(new MEImage(p_info->GetMipWidth(i), p_info->GetMipHeight(i), (MEColor*) levels[i], p_info->m_unk0x04 == 1));
        }
    }
    fclose(file);
    return true;
}
