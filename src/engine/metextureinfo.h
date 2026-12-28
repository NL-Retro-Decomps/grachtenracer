/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef METEXTUREINFO_H
#define METEXTUREINFO_H

#include <afx.h>
#include <map>
#include <vector>

#include "decomp.h"

class MEImage;

// What the texture cache (around 0x0046ea20) knows about one texture.
// 0x0046eca0 reads it from a stream. The struct name and all member names are
// guesses.
struct METextureInfo { // SIZE 0x1c
    METextureInfo();                                       // 0x0046f0d0
    METextureInfo(const METextureInfo& p_info);            // 0x004704b0
    METextureInfo& operator=(const METextureInfo& p_info); // 0x004715f0

    int GetMipCount() const;
    int GetMipWidth(int p_level) const;
    int GetMipHeight(int p_level) const;
    int GetLevelSize(int p_level) const;   // in bytes, in the cache file
    int GetLevelOffset(int p_level) const; // from the texture's first level
    int GetDataSize() const;               // all levels, and the palette

    CString m_name;      // 0x00
    undefined4 m_format; // 0x04, 0 plain colours, 1 with alpha, 2 with a palette
    int m_width;         // 0x08
    int m_height;        // 0x0c
    FILETIME m_time;     // 0x10, when the bitmap was last written
    undefined4 m_offset; // 0x18, where its levels start in the cache file
};

// The texture cache (g_textureCache, 0x00522810): what it knows about each
// texture, by name. 0x0046ed10 reads it from a stream. The class name and all
// member names are guesses.
class METextureCache { // SIZE 0x20
public:
    METextureCache(); // 0x0046eb80
    bool LoadIndex(const CString& p_indexPath, const CString& p_dataPath);
    void Rebuild();                              // 0x0046f1a0, the level editor scans the texture folders and writes the index
    void AddBitmaps(const CString& p_folder);    // 0x0046f3f0, adds the folder's bitmaps
    void AddSubfolders(const CString& p_folder); // 0x0046f680, adds the bitmaps of the folders below
    // Adds the bitmaps of a folder and of the folders below it.
    void AddFolder(const CString& p_folder)
    {
        AddBitmaps(p_folder);
        AddSubfolders(p_folder);
    }
    METextureInfo* Find(const CString& p_name);                        // 0x0046f870, NULL when the cache doesn't know the texture
    bool Add(const CString& p_name, METextureInfo* p_info);            // 0x0046f960, puts a bitmap in the cache file
    bool Load(METextureInfo* p_info, std::vector<MEImage*>* p_images); // 0x00470020, the texture's images from the cache file

    CString m_rootFolder;                        // 0x00, the names are relative to it
    CString m_indexPath;                         // 0x04, of TextureDB.idx
    CString m_dataPath;                          // 0x08, of TextureDB.dat
    std::map<CString, METextureInfo> m_textures; // 0x0c
};

extern METextureCache g_textureCache; // name guessed

// The implicit destructor sits right behind the exit code of g_textureCache
// (0x0046ea40).
// SYNTHETIC: GRACHTEN 0x0046ea50
// ??1METextureCache@@QAE@XZ

// The members of the cache's map that its destructor calls. names guessed

// erase(iterator)
// TEMPLATE: GRACHTEN 0x00470be0
// ?erase@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@QAE?AViterator@12@V312@@Z

// erase(first, last)
// TEMPLATE: GRACHTEN 0x004707d0
// ?erase@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@QAE?AViterator@12@V312@0@Z

// _Erase
// TEMPLATE: GRACHTEN 0x00470fc0
// ?_Erase@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@IAEXPAU_Node@12@@Z

// _Lbound, which the cache's Find (0x0046f870) calls
// TEMPLATE: GRACHTEN 0x00471630
// ?_Lbound@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@IBEPAU_Node@12@ABVCS3b595f56

// const_iterator::_Inc
// TEMPLATE: GRACHTEN 0x00470960
// ?_Inc@const_iterator@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@QAEXXZ

// const_iterator::_Dec
// TEMPLATE: GRACHTEN 0x004716c0
// ?_Dec@const_iterator@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@QAEXXZ

// The map's node allocator, called by the insert at 0x004704f0.
// TEMPLATE: GRACHTEN 0x004716a0
// ?_Buynode@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@IAEPAU_Node@12@PAU312@D@Z

// LoadIndex inserts each entry in the map by name.
// TEMPLATE: GRACHTEN 0x004704f0
// ?insert@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@QAE?AU?$pair@Viteratoc22d5a34

// The map's insert (0x004704f0) calls _Insert. The PDB name ends in a
// hash past 255 characters.
// TEMPLATE: GRACHTEN 0x00471000
// ?_Insert@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@IAE?AViterator@12@PA0c8d9e08

// Destructor of the pair passed to m_textures.insert in LoadIndex.
// TEMPLATE: GRACHTEN 0x0046f100
// ??1?$pair@VCString@@UMETextureInfo@@@std@@QAE@XZ

// the value's scalar deleting destructor
// TEMPLATE: GRACHTEN 0x00471960
// ??_G?$pair@$$CBVCString@@UMETextureInfo@@@std@@QAEPAXI@Z

// the value's destructor
// TEMPLATE: GRACHTEN 0x0046f150
// ??1?$pair@$$CBVCString@@UMETextureInfo@@@std@@QAE@XZ

// The single insert at 0x004709b0 calls size out of line.
// TEMPLATE: GRACHTEN 0x00471720
// std::vector<METextureInfo,std::allocator<METextureInfo> >::size

// The exception cleanup for the texture index writer uses this destructor.
// TEMPLATE: GRACHTEN 0x00470470
// ??1?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@QAE@XZ

// The reader calls the single insert and the writer calls the count insert,
// both through push_back. See FUN_texture_info_holder in metextureinfo.cpp.
// TEMPLATE: GRACHTEN 0x004709b0
// ?insert@?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@QAEPAUMETextureInfo@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x004712a0
// ?insert@?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@QAEXPAUMETextureInfo@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00471980
// ?erase@?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@QAEPAUMETextureInfo@@PAU3@0@Z

// The map's _Consval keeps the value's construction out of line in _Insert.
// TEMPLATE: GRACHTEN 0x00471870
// ?_Construct@std@@YAXPAU?$pair@$$CBVCString@@UMETextureInfo@@@1@ABU21@@Z

// TEMPLATE: GRACHTEN 0x00470bb0
// ?_Destroy@?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@IAEXPAUMETextureInfo@@0@Z

// TEMPLATE: GRACHTEN 0x00471750
// ?_Ucopy@?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@IAEPAUMETextureInfo@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x00471790
// ?_Ufill@?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@IAEXPAUMETextureInfo@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x004717c0
// ?fill@std@@YAXPAUMETextureInfo@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x00471810
// ?copy_backward@std@@YAPAUMETextureInfo@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x004718f0
// ?_Construct@std@@YAXPAUMETextureInfo@@ABU2@@Z

#endif // METEXTUREINFO_H
