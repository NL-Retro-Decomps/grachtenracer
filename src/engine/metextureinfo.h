#ifndef METEXTUREINFO_H
#define METEXTUREINFO_H

#include <afx.h>

#include "decomp.h"

// What the texture cache (around 0x0046ea20) knows about one texture.
// 0x0046eca0 reads it from a stream. The struct name and all member names are
// guesses.
struct METextureInfo { // SIZE 0x1c
    METextureInfo(); // 0x0046f0d0, name guessed

    int GetMipCount() const;               // name guessed
    int GetMipWidth(int p_level) const;    // name guessed
    int GetMipHeight(int p_level) const;   // name guessed

    CString m_name;       // 0x00, name guessed
    undefined4 m_unk0x04; // 0x04
    int m_width;          // 0x08, name guessed
    int m_height;         // 0x0c, name guessed
    undefined4 m_unk0x10; // 0x10
    undefined4 m_unk0x14; // 0x14
    undefined4 m_unk0x18; // 0x18
};

// The size of the texture cache's list of these. The exe keeps it out of
// line (0x00471720, called by the insert at 0x004709b0); the holder in
// metextureinfo.cpp keeps the copy in our build. names guessed
// TEMPLATE: GRACHTEN 0x00471720
// std::vector<METextureInfo,std::allocator<METextureInfo> >::size

#endif // METEXTUREINFO_H
