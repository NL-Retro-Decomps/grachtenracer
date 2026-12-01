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

// FUNCTION: GRACHTEN 0x004a6c30
void MEDX5::FUN_004a6c30()
{
    if (m_surface && m_zbuffer) {
        m_surface->DeleteAttachedSurface(0, m_zbuffer);
    }
    if (m_ddraw) {
        m_ddraw->SetCooperativeLevel(NULL, DDSCL_NORMAL);
    }
    if (m_zbuffer) {
        m_zbuffer->Release();
        m_zbuffer = NULL;
    }
    if (m_d3dViewport) {
        m_d3dViewport->Release();
        m_d3dViewport = NULL;
    }
    if (m_device) {
        m_device->Release();
        m_device = NULL;
    }
    if (m_unk0x48c) {
        m_unk0x48c->Release();
        m_unk0x48c = NULL;
    }
    if (m_surface) {
        m_surface->Release();
        m_surface = NULL;
    }
    if (m_unk0x480) {
        m_unk0x480->Release();
        m_unk0x480 = NULL;
    }
    if (m_ddraw) {
        m_ddraw->Release();
        m_ddraw = NULL;
    }
    m_unk0x04 = false;
}

// STUB: GRACHTEN 0x004a8160
bool MEDX5::FUN_004a8160()
{
    // TODO
    return false;
}

// FUNCTION: GRACHTEN 0x004a8290
void MEDX5::VTable0x28()
{
    if (m_zbuffer) {
        RECT rect;
        rect.left = m_viewport.left;
        rect.top = m_viewport.top;
        rect.right = m_viewport.right;
        rect.bottom = m_viewport.bottom;
        MEDX5Failed(m_d3dViewport->VTable0x30(1, &rect, 2), "Clearing Z-Buffer"); // D3DCLEAR_ZBUFFER
    }
}

// FUNCTION: GRACHTEN 0x004a8300
void MEDX5::VTable0x20(const MEColor& p_color)
{
    if (m_surface) {
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = m_width;
        rect.bottom = m_height;
        MEDX5Failed(m_d3dViewport->VTable0x30(1, &rect, 3), "Clearing Screen"); // D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER
    }
}

// FUNCTION: GRACHTEN 0x004a8370
void MEDX5::VTable0x24(const MEColor& p_color)
{
    if (m_surface) {
        RECT rect;
        rect.left = m_viewport.left;
        rect.top = m_viewport.top;
        rect.right = m_viewport.right;
        rect.bottom = m_viewport.bottom;
        MEDX5Failed(m_d3dViewport->VTable0x30(1, &rect, 3), "Clearing Viewport"); // D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER
    }
}

// FUNCTION: GRACHTEN 0x004a83e0
bool MEDX5::VTable0x44(bool p_unk)
{
    if (m_unk0x18) {
        return true;
    }
    if (p_unk) {
        MEDX5Failed(m_ddraw->FlipToGDISurface(), "FlipToGDISurface");
        return true;
    }
    return FUN_004a8160();
}

// FUNCTION: GRACHTEN 0x004a8440
bool MEDX5::VTable0x38()
{
    ME3DAPI::VTable0x38();
    if (FAILED(m_device->VTable0x28())) {
        if (!FUN_004a8160()) {
            return false;
        }
        if (MEDX5Failed(m_device->VTable0x28(), "BeginScene")) {
            return false;
        }
    }
    return true;
}

// FUNCTION: GRACHTEN 0x004a84a0
bool MEDX5::VTable0x3c()
{
    ME3DAPI::VTable0x3c();
    return !MEDX5Failed(m_device->VTable0x2c(), "EndScene");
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

// FUNCTION: GRACHTEN 0x004a8750
void MEDX5::VTable0x78(int p_mode)
{
    // D3DRENDERSTATE_SRCBLEND and D3DRENDERSTATE_DESTBLEND
    switch (p_mode) {
    case 1:
        m_device->VTable0x5c(0x13, 2); // D3DBLEND_ONE
        m_device->VTable0x5c(0x14, 2); // D3DBLEND_ONE
        break;
    case 2:
        m_device->VTable0x5c(0x13, 1); // D3DBLEND_ZERO
        m_device->VTable0x5c(0x14, 4); // D3DBLEND_INVSRCCOLOR
        break;
    default:
        m_device->VTable0x5c(0x13, 5); // D3DBLEND_SRCALPHA
        m_device->VTable0x5c(0x14, 6); // D3DBLEND_INVSRCALPHA
        break;
    }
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

// Prints a failed DirectDraw call, like MED3DCheckResult in med3d.cpp.
// Not static for the same reason. Name guessed.
// FUNCTION: GRACHTEN 0x004a89b0
bool MEDX5CheckResult(HRESULT p_result, const char* p_function)
{
    if (p_result == DD_OK) {
        return false;
    }
    MEDebugPrint("DX5: Error %x in %s: %s\n", p_result, p_function, FUN_004af0f0(p_result));
    return true;
}
