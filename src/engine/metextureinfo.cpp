#include "engine/metextureinfo.h"
#include "engine/memath.h"

#include <string.h>
#include <vector>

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

DECOMP_SIZE_ASSERT(METextureInfo, 0x1c)
DECOMP_SIZE_ASSERT(METextureCache, 0x20)

// GLOBAL: GRACHTEN 0x00522810
METextureCache g_textureCache; // name guessed

// FUNCTION: GRACHTEN 0x0046eb80
METextureCache::METextureCache()
{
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
