/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. The texture cache's map builds
// its tree inline in the constructor (0x0046eb80), so its _Init gets the
// newer order.
template<>
inline void _Tree<CString, pair<const CString, METextureInfo>,
    map<CString, METextureInfo, less<CString>, allocator<METextureInfo> >::_Kfn,
    less<CString>, allocator<METextureInfo> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}

// Load inlines erase in both error paths, but keeps copy and _Destroy
// as calls. Read end() before limiting the inline depth. Names guessed.
template<>
inline vector<BYTE*>::iterator vector<BYTE*>::erase(iterator p_pos)
{
    iterator last = end(); // name guessed
#pragma inline_depth(0)
    copy(p_pos + 1, last, p_pos);
    _Destroy(_Last - 1, _Last);
#pragma inline_depth()
    --_Last;
    return p_pos;
}
}

DECOMP_SIZE_ASSERT(METextureInfo, 0x1c)
DECOMP_SIZE_ASSERT(METextureCache, 0x20)

// GLOBAL: GRACHTEN 0x00522810
METextureCache g_textureCache; // name guessed

// FUNCTION: GRACHTEN 0x0046eb80
METextureCache::METextureCache()
{
}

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
void ReadTdbeChunk(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, METextureInfo* p_info)
{
    if (p_chunk.m_id.m_id == g_idTDBE_tex.m_id) {
        ReadIffString(p_reader, p_info->m_name);
        ReadIffULong(p_reader, (unsigned long*) &p_info->m_format);
        ReadIffInt(p_reader, (long*) &p_info->m_width);
        ReadIffInt(p_reader, (long*) &p_info->m_height);
        ReadIffULong(p_reader, (unsigned long*) &p_info->m_time.dwLowDateTime);
        ReadIffULong(p_reader, (unsigned long*) &p_info->m_time.dwHighDateTime);
        ReadIffULong(p_reader, (unsigned long*) &p_info->m_offset);
    }
}

// The constructor 0x0046ed10 starts with; it empties the struct. name guessed
// FUNCTION: GRACHTEN 0x0046f0d0
METextureInfo::METextureInfo()
{
    m_format = 0;
    m_width = 0;
    m_height = 0;
    m_offset = 0;
    memset(&m_time, 0, 8);
}

// Puts every bitmap in p_folder in the cache, all but the alpha masks; the
// cache file (Add) learns the ones it didn't know. p_folder ends in a
// backslash. names guessed
// FUNCTION: GRACHTEN 0x0046f3f0
void METextureCache::AddBitmaps(const CString& p_folder)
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

// Looks the texture up by its name, relative to m_rootFolder.
// FUNCTION: GRACHTEN 0x0046f870
METextureInfo* METextureCache::Find(const CString& p_name)
{
    CString name = MENormalizeName(p_name); // name guessed
    MakeRelativePath(name, m_rootFolder);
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

// The index reader and writer use these operations in metexturelist.cpp.
// Keep the copies in this file so VC6 sees the copy constructor and
// assignment when it compiles the insert, erase and copy loops. Name guessed.
#pragma inline_depth(0)
void FUN_texture_info_holder(std::vector<METextureInfo>& p_list, const METextureInfo& p_info) // name guessed
{
    p_list.insert(p_list.end(), p_info);
    p_list.insert(p_list.end(), 2, p_info);
    p_list.erase(p_list.begin(), p_list.end());
}
#pragma inline_depth()

// A byte per pixel with a palette, else four. name guessed
inline int METextureInfo::GetLevelSize(int p_level) const
{
    if (m_format == 2) {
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
    if (m_format == 2) {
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

// VC6 passes a CString through ... as its single data pointer. Keeping the
// three conversion messages here affects which mip helpers inline. name guessed
static inline void PrintConversion(const char* p_format, const CString& p_name)
{
    MEDebugPrint(p_format, p_name);
}

// Puts the bitmap p_name, with its alpha bitmap if it has one, in the cache
// file and describes it in p_info; false when the cache already has it as new
// as this or the bitmap can't be read. names guessed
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
    MEDebugPrint("TexDB: %s %s\n", action, p_name);

    MEImage* image; // name guessed
    if (hasAlpha) {
        image = new MEImage(path, alphaPath);
    }
    else {
        image = new MEImage(path);
    }
    if (!image || !image->m_ok) {
        MEDebugPrint("TexDB: Unable to load %s\n", p_name);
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
        p_info->m_format = 1;
    }
    else if (image->m_indices) {
        p_info->m_format = 2;
    }
    else {
        p_info->m_format = 0;
    }

    FILE* file = fopen(m_dataPath, "ab"); // name guessed
    if (!file) {
        delete image;
        return false;
    }
    fseek(file, 0, SEEK_END);
    p_info->m_offset = ftell(file);
    fseek(file, 0, SEEK_SET);
    int size = p_info->GetDataSize(); // name guessed
    BYTE* data = new BYTE[size];      // name guessed
    for (int i = 0; i < p_info->GetMipCount(); i++) {
        int width = p_info->GetMipWidth(i);   // name guessed
        int height = p_info->GetMipHeight(i); // name guessed
        image->Resize(width, height);
        if (p_info->m_format == 2) {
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
    if (p_info->m_format == 2) {
        MEColor* palette = (MEColor*) (data + p_info->GetDataSize() - 256 * sizeof(MEColor)); // name guessed
        for (int j = 0; j < 256; j++) {
            palette[j] = image->m_palette[(BYTE) j];
        }
    }
    fwrite(data, size, 1, file);
    fclose(file);
    delete[] data;
    delete image;
    switch (p_info->m_format) {
    case 0:
        PrintConversion("TexDB: Converting %s to 32-bit RGB\n", p_name);
        break;
    case 1:
        PrintConversion("TexDB: Converting %s to 32-bit RGBA\n", p_name);
        break;
    case 2:
        PrintConversion("TexDB: Converting %s to 8-bit palettized\n", p_name);
        break;
    }
    return true;
}

// Reads the texture's levels from the cache file, and for a texture with a
// palette also that, and makes an image of each. names guessed
// FUNCTION: GRACHTEN 0x00470020
bool METextureCache::Load(METextureInfo* p_info, std::vector<MEImage*>* p_images)
{
    if (!p_info) {
        return false;
    }
    FILE* file = fopen(m_dataPath, "rb"); // name guessed
    if (!file) {
        MEDebugPrint("TexDB: Unable to open database.\n");
        return false;
    }
    if (fseek(file, p_info->m_offset, SEEK_SET) != 0) {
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
    if (p_info->m_format == 2) {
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
            p_images->push_back(new MEImage(p_info->GetMipWidth(i), p_info->GetMipHeight(i), (MEColor*) levels[i], p_info->m_format == 1));
        }
    }
    fclose(file);
    return true;
}

// The loader (0x0046ed10) copies the infos it read out of line; the STL
// helpers copy their elements inline. name guessed
// FUNCTION: GRACHTEN 0x004704b0
METextureInfo::METextureInfo(const METextureInfo& p_info)
    : m_name(p_info.m_name), m_format(p_info.m_format), m_width(p_info.m_width),
      m_height(p_info.m_height), m_time(p_info.m_time),
      m_offset(p_info.m_offset)
{
}

// The vector code at 0x004712a0 assigns the value it fills with through
// this; the exe keeps the copy out of line. name guessed
// FUNCTION: GRACHTEN 0x004715f0
METextureInfo& METextureInfo::operator=(const METextureInfo& p_info)
{
    m_name = p_info.m_name;
    m_format = p_info.m_format;
    m_width = p_info.m_width;
    m_height = p_info.m_height;
    m_time = p_info.m_time;
    m_offset = p_info.m_offset;
    return *this;
}
