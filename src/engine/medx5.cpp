#include "engine/medx5.h"

// FUNCTION: GRACHTEN 0x004a6b30
CString MEDX5::GetName()
{
    return "DX5";
}

// FUNCTION: GRACHTEN 0x004a6b60
BOOL MEDX5::VTable0x60()
{
    return (m_unk0x510 & 7) != 0;
}

// FUNCTION: GRACHTEN 0x004a6b70
HDC MEDX5::GetDC()
{
    HDC dc;
    m_surface->GetDC(&dc);
    return dc;
}

// FUNCTION: GRACHTEN 0x004a6b90
void MEDX5::ReleaseDC(HDC p_dc)
{
    m_surface->ReleaseDC(p_dc);
}

// FUNCTION: GRACHTEN 0x004a6bd0
MEDX5::~MEDX5()
{
    FUN_00478f60();
    FUN_004a6c30();
}

// STUB: GRACHTEN 0x004a6c30
void MEDX5::FUN_004a6c30()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004a86b0
METexture* MEDX5::CreateTexture()
{
    return new MEDX5Texture(this);
}

// FUNCTION: GRACHTEN 0x004a8710
void MEDX5::VTable0x74(bool p_a, bool p_b)
{
    m_device->VTable0x5c(0x17, p_a ? 4 : 8); // D3DRENDERSTATE_ZFUNC: D3DCMP_LESSEQUAL or D3DCMP_ALWAYS
    m_device->VTable0x5c(0x0e, p_b);         // D3DRENDERSTATE_ZWRITEENABLE
}

// FUNCTION: GRACHTEN 0x004a87d0
void MEDX5::SetTexture(METexture* p_texture)
{
    if (p_texture) {
        m_device->VTable0x5c(1, p_texture->m_handle);
    }
    else {
        m_device->VTable0x5c(1, 0);
    }
}
