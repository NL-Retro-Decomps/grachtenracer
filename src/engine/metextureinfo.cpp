#include "engine/metextureinfo.h"
#include "engine/memath.h"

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

DECOMP_SIZE_ASSERT(METextureInfo, 0x1c)

