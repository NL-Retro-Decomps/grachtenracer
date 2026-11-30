#include "gameinfo.h"

DECOMP_SIZE_ASSERT(CKeyDef, 0x10)

// The game code calls these instead of inlining them.

// FUNCTION: GRACHTEN 0x0048d010
CKeyDef::CKeyDef(const unsigned char* p_key)
{
    m_unk0x00 = *p_key;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
}
