#include "engine/me3dapi.h"

// FUNCTION: GRACHTEN 0x004a5550
CString MEGenesis::GetName()
{
    return "Genesis";
}

// FUNCTION: GRACHTEN 0x004a5750
void MEGenesis::VTable0x74(bool p_a, bool p_b)
{
    if (p_a) {
        m_flags &= ~4;
    }
    else {
        m_flags |= 4;
    }
    if (p_b) {
        m_flags &= ~8;
    }
    else {
        m_flags |= 8;
    }
}

// FUNCTION: GRACHTEN 0x004a5790
void MEGenesis::VTable0x78(BOOL p_on)
{
    if (p_on) {
        m_flags |= 1;
    }
    else {
        m_flags &= ~1;
    }
}

// FUNCTION: GRACHTEN 0x004a57c0
void MEGenesis::SetTexture(METexture* p_texture)
{
    if (p_texture) {
        m_texture = p_texture->m_handle;
    }
    else {
        m_texture = 0;
    }
}
