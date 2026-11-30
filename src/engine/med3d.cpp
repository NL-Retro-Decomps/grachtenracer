#include "engine/me3dapi.h"

// FUNCTION: GRACHTEN 0x0048fe90
CString MED3D::GetName()
{
    return "Direct3D";
}

// FUNCTION: GRACHTEN 0x0048fec0
BOOL MED3D::VTable0x60()
{
    return (m_unk0x4b0 & 7) != 0;
}

// FUNCTION: GRACHTEN 0x0048fed0
HDC MED3D::GetDC()
{
    HDC dc;
    m_surface->GetDC(&dc);
    return dc;
}

// FUNCTION: GRACHTEN 0x0048fef0
void MED3D::ReleaseDC(HDC p_dc)
{
    m_surface->ReleaseDC(p_dc);
}

// FUNCTION: GRACHTEN 0x00492140
void MED3D::VTable0x68()
{
    m_unk0x548 = m_unk0x568;
}

// FUNCTION: GRACHTEN 0x00492a20
void MED3D::SetTexture(METexture* p_texture)
{
    if (p_texture) {
        m_device->VTable0x8c(0, p_texture->m_handle);
    }
    else {
        m_device->VTable0x8c(0, 0);
    }
}
