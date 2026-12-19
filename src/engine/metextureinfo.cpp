#include "engine/metextureinfo.h"
#include "engine/meimage.h"
#include "engine/memath.h"
#include "engine/meutil.h" // MENormalizeName
#include "game/gameinfo.h" // the IFF reader and the chunk IDs
#include "game/appfile.h"

#include <stdio.h>
#include <string.h>
#include <vector>

// The texture file's own copy of the TDBE chunk ID (0x00522904, defined in
// iffids/ids_0046e5c0.cpp). name guessed
extern MEIffID g_idTDBE_tex;

// The file's LIST chunk ID (0x005228fc, also there). name guessed
extern MEIffID g_idLIST_tex;

// The folder the textures are under (0x00520028, in game/module.cpp).
// name guessed
extern char g_unk0x520028[];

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
        ReadParamULong(p_params, (unsigned long*) &p_info->m_time.dwLowDateTime);
        ReadParamULong(p_params, (unsigned long*) &p_info->m_time.dwHighDateTime);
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
    memset(&m_time, 0, 8);
}

// The loader (0x0046ed10) copies the infos it read out of line; the STL
// helpers copy their elements inline. name guessed
// FUNCTION: GRACHTEN 0x004704b0
METextureInfo::METextureInfo(const METextureInfo& p_info)
    : m_name(p_info.m_name), m_unk0x04(p_info.m_unk0x04), m_width(p_info.m_width),
      m_height(p_info.m_height), m_time(p_info.m_time),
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
    m_time = p_info.m_time;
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

// Adds the bitmaps of a folder and of the folders below it. name guessed
inline void METextureCache::AddFolder(const CString& p_folder)
{
    FUN_0046f3f0(p_folder);
    FUN_0046f680(p_folder);
}

// Writes one texture's info as a TDBE chunk: what ReadTdbeChunk reads.
// names guessed
inline void WriteTdbeChunk(CGameInfoParams& p_params, METextureInfo* p_info)
{
    CGameInfoChunk chunk(p_params, g_idTDBE_tex, false); // name guessed
    WriteParamString(p_params, p_info->m_name);
    WriteParamInt(p_params, p_info->m_unk0x04);
    WriteParamLong(p_params, p_info->m_width);
    WriteParamLong(p_params, p_info->m_height);
    WriteParamInt(p_params, p_info->m_time.dwLowDateTime);
    WriteParamInt(p_params, p_info->m_time.dwHighDateTime);
    WriteParamInt(p_params, p_info->m_unk0x18);
    chunk.End();
}

// Writes the infos to a file as a LIST group of TDBE chunks. names guessed
inline bool SaveTextureList(const char* p_path, std::vector<METextureInfo>& p_infos)
{
    CAppFile file(p_path, false); // name guessed
    if (!file.good()) {
        return false;
    }
    CGameInfoParams& params = (CGameInfoParams&) file; // name guessed
    CGameInfoChunk list(params, g_idLIST_tex, true); // name guessed
    for (std::vector<METextureInfo>::iterator info = p_infos.begin(); info != p_infos.end(); info++) {
        WriteTdbeChunk(params, info);
    }
    list.End();
    return true;
}

// Looks for new bitmaps under the texture folder and writes the list of all
// the cache knows to the list file (m_unk0x04). names guessed
// FUNCTION: GRACHTEN 0x0046f1a0
void METextureCache::FUN_0046f1a0()
{
    AddFolder(g_unk0x520028);

    std::vector<METextureInfo> infos; // name guessed
    for (std::map<CString, METextureInfo>::iterator it = m_textures.begin(); it != m_textures.end(); it++) {
        infos.push_back((*it).second);
    }

    SaveTextureList(m_unk0x04, infos);
}

// Puts the bitmaps of every folder below p_folder in the cache, all the way
// down. names guessed
// FUNCTION: GRACHTEN 0x0046f680
void METextureCache::FUN_0046f680(const CString& p_folder)
{
    WIN32_FIND_DATA data; // name guessed
    memset(&data, 0, sizeof(data));
    HANDLE find = FindFirstFile(MENormalizeName(p_folder + "*.*"), &data); // name guessed
    if (find != INVALID_HANDLE_VALUE) {
        do {
            if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                CString name(data.cFileName); // name guessed
                name.MakeUpper();
                if (strcmp(name, ".") != 0 && strcmp(name, "..") != 0) {
                    AddFolder(p_folder + name + "\\");
                }
            }
        } while (FindNextFile(find, &data));
        FindClose(find);
    }
}

// Puts every bitmap in p_folder in the cache, all but the alpha masks; the
// cache file (Add) learns the ones it didn't know. p_folder ends in a
// backslash. names guessed
// FUNCTION: GRACHTEN 0x0046f3f0
void METextureCache::FUN_0046f3f0(const CString& p_folder)
{
    WIN32_FIND_DATA data; // name guessed
    memset(&data, 0, sizeof(data));
    HANDLE find = FindFirstFile(MENormalizeName(p_folder + "*.BMP"), &data); // name guessed
    if (find != INVALID_HANDLE_VALUE) {
        do {
            CString name(data.cFileName); // name guessed
            name.MakeUpper();
            if (name.Find("ALPHA.BMP") < 0) {
                METextureInfo info; // name guessed
                if (Add(p_folder + name, &info)) {
                    m_textures[info.m_name] = info;
                }
            }
        } while (FindNextFile(find, &data));
        FindClose(find);
    }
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

// The cache's destructor (0x0046ed10, not decompiled yet) calls the tree's
// erase of a range out of line; this unused call keeps our build emitting
// that copy. It goes to the tree itself: the map's own erase would wrap it
// in one more copy of the first iterator. name guessed
#pragma inline_depth(0)
void FUN_texture_info_erase_holder(std::map<CString, METextureInfo>::_Imp& p_tree) // name guessed
{
    p_tree.erase(p_tree.begin(), p_tree.end());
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

// A byte per pixel with a palette, else four. name guessed
inline int METextureInfo::GetLevelSize(int p_level) const
{
    if (m_unk0x04 == 2) {
        return GetMipWidth(p_level) * GetMipHeight(p_level);
    }
    return GetMipWidth(p_level) * GetMipHeight(p_level) * 4;
}

// name guessed
inline int METextureInfo::GetLevelOffset(int p_level) const
{
    int offset = 0; // name guessed
    for (int i = 0; i < p_level; i++) {
        offset += GetLevelSize(i);
    }
    return offset;
}

// The palette comes after the levels. name guessed
inline int METextureInfo::GetDataSize() const
{
    int size = 0; // name guessed
    int i;
    if (m_unk0x04 == 2) {
        for (i = 0; i < GetMipCount(); i++) {
            size += GetMipWidth(i) * GetMipHeight(i);
        }
        size += 256 * sizeof(MEColor);
    }
    else {
        for (i = 0; i < GetMipCount(); i++) {
            size += GetMipWidth(i) * GetMipHeight(i) * 4;
        }
    }
    return size;
}

// name guessed
inline BYTE GetImageIndex(const MEImage* p_image, int p_x, int p_y)
{
    return p_image->m_indices[p_y * p_image->m_width + p_x];
}

// name guessed
inline MEColor GetImagePixel(const MEImage* p_image, int p_x, int p_y)
{
    return p_image->m_pixels[p_y * p_image->m_width + p_x];
}

// Puts the bitmap p_name, with its alpha bitmap if it has one, in the cache
// file and describes it in p_info; false when the cache already has it as new
// as this or the bitmap can't be read. names guessed
// Still different: the choice of registers from the "TexDB: %s %s" message on.
// FUNCTION: GRACHTEN 0x0046f960
bool METextureCache::Add(const CString& p_name, METextureInfo* p_info)
{
    CString path = MENormalizeName(p_name); // name guessed
    p_info->m_name = p_name;
    bool hasAlpha = false; // name guessed
    CString alphaPath = path; // name guessed
    alphaPath.Replace(".BMP", "_ALPHA.BMP");
    if (MEFileExists(alphaPath)) {
        hasAlpha = true;
    }
    else {
        alphaPath = path;
        alphaPath.Replace(".BMP", "ALPHA.BMP");
        if (MEFileExists(alphaPath)) {
            hasAlpha = true;
        }
    }
    FILETIME time = MEGetFileTime(path); // name guessed
    FILETIME alphaTime = MEGetFileTime(alphaPath); // name guessed
    const FILETIME& newest = CompareFileTime(&time, &alphaTime) < 0 ? alphaTime : time; // name guessed
    p_info->m_time = newest;

    METextureInfo* old = Find(path); // name guessed
    const char* action; // name guessed
    if (old) {
        if (CompareFileTime(&p_info->m_time, &old->m_time) <= 0) {
            MEDebugPrint("TexDB: No update required for %s\n", (const char*) p_name);
            return false;
        }
        action = "Replacing";
    }
    else {
        action = "Adding";
    }
    MEDebugPrint("TexDB: %s %s\n", action, (const char*) p_name);

    MEImage* image; // name guessed
    if (hasAlpha) {
        image = new MEImage(path, alphaPath);
    }
    else {
        image = new MEImage(path);
    }
    if (!image || !image->m_ok) {
        MEDebugPrint("TexDB: Unable to load %s\n", (const char*) p_name);
        delete image;
        return false;
    }
    if (hasAlpha) {
        MEDebugPrint("TexDB: Alpha file found: %s\n", (const char*) alphaPath);
    }
    image->ResizeToPowerOfTwo();
    p_info->m_width = image->GetWidth();
    p_info->m_height = image->GetHeight();
    if (hasAlpha) {
        p_info->m_unk0x04 = 1;
    }
    else if (image->m_indices) {
        p_info->m_unk0x04 = 2;
    }
    else {
        p_info->m_unk0x04 = 0;
    }

    FILE* file = fopen(m_unk0x08, "ab"); // name guessed
    if (!file) {
        delete image;
        return false;
    }
    fseek(file, 0, SEEK_END);
    p_info->m_unk0x18 = ftell(file);
    fseek(file, 0, SEEK_SET);
    int size = p_info->GetDataSize(); // name guessed
    BYTE* data = new BYTE[size];      // name guessed
    for (int i = 0; i < p_info->GetMipCount(); i++) {
        int width = p_info->GetMipWidth(i);   // name guessed
        int height = p_info->GetMipHeight(i); // name guessed
        image->Resize(width, height);
        if (p_info->m_unk0x04 == 2) {
            BYTE* dest = data + p_info->GetLevelOffset(i); // name guessed
            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    dest[y * width + x] = GetImageIndex(image, x, y);
                }
            }
        }
        else {
            MEColor* dest = (MEColor*) (data + p_info->GetLevelOffset(i)); // name guessed
            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    dest[y * width + x] = GetImagePixel(image, x, y);
                }
            }
        }
    }
    if (p_info->m_unk0x04 == 2) {
        MEColor* palette = (MEColor*) (data + p_info->GetDataSize() - 256 * sizeof(MEColor)); // name guessed
        for (int j = 0; j < 256; j++) {
            palette[j] = image->m_palette[(BYTE) j];
        }
    }
    fwrite(data, size, 1, file);
    fclose(file);
    delete[] data;
    delete image;
    switch (p_info->m_unk0x04) {
    case 0:
        MEDebugPrint("TexDB: Converting %s to 32-bit RGB\n", (const char*) p_name);
        break;
    case 1:
        MEDebugPrint("TexDB: Converting %s to 32-bit RGBA\n", (const char*) p_name);
        break;
    case 2:
        MEDebugPrint("TexDB: Converting %s to 8-bit palettized\n", (const char*) p_name);
        break;
    }
    return true;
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
        int size = p_info->GetLevelSize(i); // name guessed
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
