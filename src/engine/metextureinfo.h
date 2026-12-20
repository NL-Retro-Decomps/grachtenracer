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
    METextureInfo(); // 0x0046f0d0, name guessed
    METextureInfo(const METextureInfo& p_info); // 0x004704b0, name guessed
    METextureInfo& operator=(const METextureInfo& p_info); // 0x004715f0, name guessed

    int GetMipCount() const;               // name guessed
    int GetMipWidth(int p_level) const;    // name guessed
    int GetMipHeight(int p_level) const;   // name guessed
    int GetLevelSize(int p_level) const;   // name guessed: in bytes, in the cache file
    int GetLevelOffset(int p_level) const; // name guessed: from the texture's first level
    int GetDataSize() const;               // name guessed: all levels, and the palette

    CString m_name;       // 0x00, name guessed
    undefined4 m_unk0x04; // 0x04, 2 for a palette texture, 1 for one with alpha
    int m_width;          // 0x08, name guessed
    int m_height;         // 0x0c, name guessed
    FILETIME m_time;      // 0x10, name guessed: when the bitmap was last written
    undefined4 m_unk0x18; // 0x18, where its levels start in the cache file
};

// The texture cache (g_textureCache, 0x00522810): what it knows about each
// texture, by name. 0x0046ed10 reads it from a stream. The class name and all
// member names are guesses.
class METextureCache { // SIZE 0x20
public:
    METextureCache(); // 0x0046eb80
    void FUN_0046f1a0(); // not decompiled yet; the level editor calls it on entering
    void FUN_0046f3f0(const CString& p_folder); // 0x0046f3f0, name guessed: adds the folder's bitmaps
    void FUN_0046f680(const CString& p_folder); // 0x0046f680, name guessed: adds the bitmaps of the folders below
    void AddFolder(const CString& p_folder);
    METextureInfo* Find(const CString& p_name); // 0x0046f870, name guessed: NULL when the cache doesn't know the texture
    bool Add(const CString& p_name, METextureInfo* p_info); // 0x0046f960, name guessed: puts a bitmap in the cache file
    bool Load(METextureInfo* p_info, std::vector<MEImage*>* p_images); // 0x00470020, name guessed: the texture's images from the cache file

    CString m_unk0x00; // 0x00
    CString m_unk0x04; // 0x04
    CString m_unk0x08; // 0x08
    std::map<CString, METextureInfo> m_textures; // 0x0c, name guessed
};

extern METextureCache g_textureCache; // name guessed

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

// The map's node allocator, which the insert at 0x004704f0 calls; see the
// tree holder in metextureinfo.cpp. name guessed
// TEMPLATE: GRACHTEN 0x004716a0
// ?_Buynode@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@IAEPAU_Node@12@PAU312@D@Z

// The map's insert(value), kept by the holder in metextureinfo.cpp.
// TEMPLATE: GRACHTEN 0x004704f0
// ?insert@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@QAE?AU?$pair@Viteratoc22d5a34

// _Insert, which the map's insert (0x004704f0) calls; the holder at the end
// of metextureinfo.cpp keeps it. The name is the PDB's: past 255 characters
// it ends in a hash.
// TEMPLATE: GRACHTEN 0x00471000
// ?_Insert@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMETextureInfo@@@std@@U_Kfn@?$map@VCString@@UMETextureInfo@@U?$less@VCString@@@std@@V?$allocator@UMETextureInfo@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMETextureInfo@@@3@@std@@IAE?AViterator@12@PA0c8d9e08

// the value's scalar deleting destructor
// TEMPLATE: GRACHTEN 0x00471960
// ??_G?$pair@$$CBVCString@@UMETextureInfo@@@std@@QAEPAXI@Z

// the value's destructor
// TEMPLATE: GRACHTEN 0x0046f150
// ??1?$pair@$$CBVCString@@UMETextureInfo@@@std@@QAE@XZ

// The size of the texture cache's list of these. The exe keeps it out of
// line (0x00471720, called by the insert at 0x004709b0); the holder in
// metextureinfo.cpp keeps the copy in our build. names guessed
// TEMPLATE: GRACHTEN 0x00471720
// std::vector<METextureInfo,std::allocator<METextureInfo> >::size

// The list's destructor: the exe keeps it out of line (its EH cleanup thunks
// jump to it) and nothing decompiled calls it yet; the holder in
// metextureinfo.cpp keeps the copy in our build. name guessed
// TEMPLATE: GRACHTEN 0x00470470
// ??1?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@QAE@XZ

// The vector's insert overloads, erase and their helpers. See the holder
// in metextureinfo.cpp. names guessed
// TEMPLATE: GRACHTEN 0x004709b0
// ?insert@?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@QAEPAUMETextureInfo@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x004712a0
// ?insert@?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@QAEXPAUMETextureInfo@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00471980
// ?erase@?$vector@UMETextureInfo@@V?$allocator@UMETextureInfo@@@std@@@std@@QAEPAUMETextureInfo@@PAU3@0@Z

// The map's _Consval keeps the value's construction out of line (0x00471870,
// called by the _Insert at 0x00471000); nothing decompiled calls it yet.
// name guessed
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
