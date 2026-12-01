#include "engine/medx5.h"
#include "engine/memath.h"
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x004a6b30
CString MEDX5::GetName()
{
    return "DX5";
}

// FUNCTION: GRACHTEN 0x004a6b60
bool MEDX5::VTable0x60()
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
    if (m_d3d) {
        m_d3d->Release();
        m_d3d = NULL;
    }
    if (m_surface) {
        m_surface->Release();
        m_surface = NULL;
    }
    if (m_primary) {
        m_primary->Release();
        m_primary = NULL;
    }
    if (m_ddraw) {
        m_ddraw->Release();
        m_ddraw = NULL;
    }
    m_unk0x04 = false;
}

// FUNCTION: GRACHTEN 0x004a7860
bool MEDX5::CreateViewport()
{
    if (FAILED(m_d3d->CreateViewport(&m_d3dViewport, NULL))) {
        MEDebugPrint("DX5: Unable to create viewport\n");
        return false;
    }
    m_device->AddViewport(m_d3dViewport);

    D3DVIEWPORT2 viewport;
    memset(&viewport, 0, sizeof(viewport));
    viewport.dwSize = sizeof(viewport);
    viewport.dwX = 0;
    viewport.dwY = 0;
    viewport.dwWidth = m_width;
    viewport.dwHeight = m_height;
    viewport.dvClipX = -1.0f;
    viewport.dvClipY = -1.0f;
    viewport.dvClipWidth = 2.0f;
    viewport.dvClipHeight = 2.0f;
    viewport.dvMinZ = 0.0f;
    viewport.dvMaxZ = 1.0f;
    m_d3dViewport->SetViewport2(&viewport);
    m_device->SetCurrentViewport(m_d3dViewport);
    return true;
}

HRESULT WINAPI MEDX5FindPalettedFormat(DDSURFACEDESC* p_desc, void* p_context);
HRESULT WINAPI MEDX5Find16BitFormat(DDSURFACEDESC* p_desc, void* p_context);
HRESULT WINAPI MEDX5Find16BitAlphaFormat(DDSURFACEDESC* p_desc, void* p_context);
HRESULT WINAPI MEDX5Find24BitFormat(DDSURFACEDESC* p_desc, void* p_context);
HRESULT WINAPI MEDX5Find32BitAlphaFormat(DDSURFACEDESC* p_desc, void* p_context);

// FUNCTION: GRACHTEN 0x004a7bb0
bool MEDX5::FindTextureFormats()
{
    m_device->EnumTextureFormats(MEDX5FindPalettedFormat, &m_rgb8);
    m_device->EnumTextureFormats(MEDX5Find16BitFormat, &m_rgb16);
    m_device->EnumTextureFormats(MEDX5Find16BitAlphaFormat, &m_rgba16);
    m_device->EnumTextureFormats(MEDX5Find24BitFormat, &m_rgb32);
    m_device->EnumTextureFormats(MEDX5Find32BitAlphaFormat, &m_rgba32);

    if (m_rgb16.dwSize <= 0) {
        MEDebugPrint("DX5: No RGB16 texture mode found.\n");
        if (m_rgb32.dwSize == sizeof(DDPIXELFORMAT)) {
            m_rgb16 = m_rgb32;
        }
        else if (m_rgb8.dwSize == sizeof(DDPIXELFORMAT)) {
            m_rgb16 = m_rgb8;
        }
        else {
            return false;
        }
    }
    if (m_rgb8.dwSize <= 0) {
        MEDebugPrint("DX5: No RGB8 texture mode found.\n");
        m_rgb8 = m_rgb16;
    }
    if (m_rgba16.dwSize <= 0) {
        MEDebugPrint("DX5: No RGBA16 texture mode found.\n");
        if (m_rgba32.dwSize == sizeof(DDPIXELFORMAT)) {
            m_rgba16 = m_rgba32;
        }
        else {
            m_rgba16 = m_rgb16;
        }
    }
    if (m_rgb32.dwSize <= 0) {
        MEDebugPrint("DX5: No RGB32 texture mode found.\n");
        m_rgb32 = m_rgb16;
    }
    if (m_rgba32.dwSize <= 0) {
        MEDebugPrint("DX5: No RGBA32 texture mode found.\n");
        m_rgba32 = m_rgba16;
    }

    MEDebugPrint("DX5: RGB8 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgb8.dwRBitMask, m_rgb8.dwGBitMask, m_rgb8.dwBBitMask, m_rgb8.dwRGBAlphaBitMask);
    MEDebugPrint("DX5: RGB16 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgb16.dwRBitMask, m_rgb16.dwGBitMask, m_rgb16.dwBBitMask, m_rgb16.dwRGBAlphaBitMask);
    MEDebugPrint("DX5: RGBA16 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgba16.dwRBitMask, m_rgba16.dwGBitMask, m_rgba16.dwBBitMask, m_rgba16.dwRGBAlphaBitMask);
    MEDebugPrint("DX5: RGB32 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgb32.dwRBitMask, m_rgb32.dwGBitMask, m_rgb32.dwBBitMask, m_rgb32.dwRGBAlphaBitMask);
    MEDebugPrint("DX5: RGBA32 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgba32.dwRBitMask, m_rgba32.dwGBitMask, m_rgba32.dwBBitMask, m_rgba32.dwRGBAlphaBitMask);

    m_unk0x390 = m_unk0x548;
    m_unk0x394 = m_unk0x54c;
    return true;
}

// The callbacks of EnumTextureFormats, as in engine/med3d.cpp but for the
// DirectX 5 device, which hands over a whole surface description.

// FUNCTION: GRACHTEN 0x004a7e10
HRESULT WINAPI MEDX5FindPalettedFormat(DDSURFACEDESC* p_desc, void* p_context) // name guessed: 8 bits with a palette
{
    if (!p_desc || !p_context) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & (DDPF_ALPHAPIXELS | DDPF_ALPHA)) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_desc->ddpfPixelFormat.dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (!(p_desc->ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED8)) {
        return DDENUMRET_OK;
    }
    *(DDPIXELFORMAT*) p_context = p_desc->ddpfPixelFormat;
    return DDENUMRET_CANCEL;
}

// FUNCTION: GRACHTEN 0x004a7e60
HRESULT WINAPI MEDX5Find16BitFormat(DDSURFACEDESC* p_desc, void* p_context) // name guessed: RGB without alpha, 16 bits if there is one
{
    if (!p_desc || !p_context) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & (DDPF_ALPHAPIXELS | DDPF_ALPHA)) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_desc->ddpfPixelFormat.dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED8) {
        return DDENUMRET_OK;
    }
    *(DDPIXELFORMAT*) p_context = p_desc->ddpfPixelFormat;
    return p_desc->ddpfPixelFormat.dwRGBBitCount != 16;
}

// FUNCTION: GRACHTEN 0x004a7eb0
HRESULT WINAPI MEDX5Find16BitAlphaFormat(DDSURFACEDESC* p_desc, void* p_context) // name guessed: RGB with more than one alpha bit, 16 bits if there is one
{
    if (!p_desc || !p_context) {
        return DDENUMRET_OK;
    }
    if (!(p_desc->ddpfPixelFormat.dwFlags & DDPF_ALPHAPIXELS)) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & DDPF_ALPHA) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_desc->ddpfPixelFormat.dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED8) {
        return DDENUMRET_OK;
    }
    if (MECountBits(p_desc->ddpfPixelFormat.dwRGBAlphaBitMask) > 1 && p_desc->ddpfPixelFormat.dwRGBBitCount == 16) {
        *(DDPIXELFORMAT*) p_context = p_desc->ddpfPixelFormat;
        return DDENUMRET_CANCEL;
    }
    if (((DDPIXELFORMAT*) p_context)->dwRGBBitCount != 16) {
        *(DDPIXELFORMAT*) p_context = p_desc->ddpfPixelFormat;
    }
    return DDENUMRET_OK;
}

// FUNCTION: GRACHTEN 0x004a7f30
HRESULT WINAPI MEDX5Find24BitFormat(DDSURFACEDESC* p_desc, void* p_context) // name guessed: RGB without alpha, 24 bits or more
{
    if (!p_desc || !p_context) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & (DDPF_ALPHAPIXELS | DDPF_ALPHA)) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_desc->ddpfPixelFormat.dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED8) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwRGBBitCount < 24) {
        return DDENUMRET_OK;
    }
    *(DDPIXELFORMAT*) p_context = p_desc->ddpfPixelFormat;
    return DDENUMRET_CANCEL;
}

// FUNCTION: GRACHTEN 0x004a7f80
HRESULT WINAPI MEDX5Find32BitAlphaFormat(DDSURFACEDESC* p_desc, void* p_context) // name guessed: 32 bits with alpha, 8 alpha bits if there is one
{
    if (!p_desc || !p_context) {
        return DDENUMRET_OK;
    }
    if (!(p_desc->ddpfPixelFormat.dwFlags & DDPF_ALPHAPIXELS)) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & DDPF_ALPHA) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_desc->ddpfPixelFormat.dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwFlags & DDPF_PALETTEINDEXED8) {
        return DDENUMRET_OK;
    }
    if (p_desc->ddpfPixelFormat.dwRGBBitCount != 32) {
        return DDENUMRET_OK;
    }
    if (MECountBits(p_desc->ddpfPixelFormat.dwRGBAlphaBitMask) == 8) {
        *(DDPIXELFORMAT*) p_context = p_desc->ddpfPixelFormat;
        return DDENUMRET_CANCEL;
    }
    *(DDPIXELFORMAT*) p_context = p_desc->ddpfPixelFormat;
    return DDENUMRET_OK;
}

// FUNCTION: GRACHTEN 0x004a7ff0
void MEDX5::SetRenderStates()
{
    if (m_unk0x500 & 1) {
        m_device->VTable0x5c(0x1a, TRUE); // D3DRENDERSTATE_DITHERENABLE
    }
    else {
        m_device->VTable0x5c(0x1a, FALSE);
    }
    m_device->VTable0x5c(0x09, 2); // D3DRENDERSTATE_SHADEMODE: D3DSHADE_GOURAUD
    m_device->VTable0x5c(0x08, 3); // D3DRENDERSTATE_FILLMODE: D3DFILL_SOLID
    if (!VTable0x60()) {
        MEDebugPrint("DX5: No alpha test supported, using color keying instead.\n");
    }
    m_device->VTable0x5c(0x0f, VTable0x60() != FALSE); // D3DRENDERSTATE_ALPHATESTENABLE
    m_device->VTable0x5c(0x19, 8);                     // D3DRENDERSTATE_ALPHAFUNC: D3DCMP_ALWAYS
    if (!VTable0x60() && !(bool) ((m_unk0x4a0 >> 10) & 1)) {
        MEDebugPrint("DX5: Color keying and alpha test not supported, things will look really weird.\n");
    }
    m_device->VTable0x5c(0x29, FALSE); // D3DRENDERSTATE_COLORKEYENABLE
    m_device->VTable0x5c(0x1b, TRUE);  // D3DRENDERSTATE_ALPHABLENDENABLE
    m_device->VTable0x5c(0x07, TRUE);  // D3DRENDERSTATE_ZENABLE
    m_device->VTable0x5c(0x2f, 0);     // D3DRENDERSTATE_ZBIAS
    if (!(m_unk0x518 & 1)) {
        MEDebugPrint("DX5: Perspective correct texturing not supported, things will look really weird.\n");
    }
    m_device->VTable0x5c(0x04, TRUE); // D3DRENDERSTATE_TEXTUREPERSPECTIVE
    m_device->VTable0x5c(0x15, 2);    // D3DRENDERSTATE_TEXTUREMAPBLEND: D3DTBLEND_MODULATE
    m_device->VTable0x5c(0x11, 2);    // D3DRENDERSTATE_TEXTUREMAG: D3DFILTER_LINEAR
    m_device->VTable0x5c(0x12, 2);    // D3DRENDERSTATE_TEXTUREMIN: D3DFILTER_LINEAR
    if (m_unk0x518 & 0x20) {
        MEDebugPrint("DX5: Device accepts only square textures, scaling textures, things will look less good.\n");
    }
}

// Like MED3D's, this differs from the original only in the registers that
// hold the window and the vtable at SetCooperativeLevel.
// FUNCTION: GRACHTEN 0x004a8160
bool MEDX5::RestoreSurfaces()
{
    MEDebugPrint("DX5: Resources lost, restoring everything.\n");
    ShowWindow(m_hwnd, SW_SHOWNORMAL);
    DWORD flags = m_unk0x18 ? DDSCL_NORMAL : DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE;
    HRESULT result = m_ddraw->SetCooperativeLevel(m_hwnd, flags | DDSCL_ALLOWREBOOT);
    if (MEDX5Failed(result, "SetCooperativeLevel")) {
        return false;
    }
    if (!m_unk0x18) {
        result = m_ddraw->SetDisplayMode(m_width, m_height, m_unk0x14);
        if (MEDX5Failed(result, "SetDisplayMode")) {
            return false;
        }
    }
    FUN_00477550();
    result = m_primary->Restore();
    if (MEDX5Failed(result, "Restore primary")) {
        return false;
    }
    result = m_surface->Restore();
    if (MEDX5Failed(result, "Restore back")) {
        return false;
    }
    result = m_zbuffer->Restore();
    if (MEDX5Failed(result, "Restore Z")) {
        return false;
    }
    FUN_00477510();
    return true;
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
    return RestoreSurfaces();
}

// FUNCTION: GRACHTEN 0x004a8440
bool MEDX5::VTable0x38()
{
    ME3DAPI::VTable0x38();
    if (FAILED(m_device->VTable0x28())) {
        if (!RestoreSurfaces()) {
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

// FUNCTION: GRACHTEN 0x004a8500
void MEDX5::VTable0x40()
{
    if (m_unk0x18) {
        if (m_unk0x398) {
            HDC dc = GetDC();
            BitBlt(
                m_unk0x398 ? m_unk0x398 : m_hdc,
                m_viewport.left,
                m_viewport.top,
                m_viewport.right - m_viewport.left,
                m_viewport.bottom - m_viewport.top,
                dc,
                m_viewport.left,
                m_viewport.top,
                SRCCOPY
            );
            ReleaseDC(dc);
            return;
        }
        RECT source;
        source.left = m_viewport.left;
        source.right = m_viewport.right;
        source.top = m_viewport.top;
        source.bottom = m_viewport.bottom;
        RECT client;
        GetClientRect(m_hwnd, &client);
        ClientToScreen(m_hwnd, (POINT*) &client.left);
        ClientToScreen(m_hwnd, (POINT*) &client.right);
        RECT target;
        target.left = m_viewport.left + client.left;
        target.top = m_viewport.top + client.top;
        target.right = m_viewport.right - m_viewport.left + target.left;
        target.bottom = m_viewport.bottom - m_viewport.top + target.top;
        if (FAILED(m_primary->Blt(&target, m_surface, &source, DDBLT_WAIT, NULL))) {
            RestoreSurfaces();
            MEDX5Failed(m_primary->Blt(&target, m_surface, &source, DDBLT_WAIT, NULL), "Blitting BackBuffer to PrimaryBuffer");
        }
    }
    else {
        if (FAILED(m_primary->Flip(NULL, DDFLIP_WAIT))) {
            RestoreSurfaces();
            MEDX5Failed(m_primary->Flip(NULL, DDFLIP_WAIT), "Flip");
        }
    }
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

// FUNCTION: GRACHTEN 0x004a8800
void MEDX5::VTable0x7c(bool p_on, float p_ref)
{
    if (p_on) {
        if (VTable0x60()) {
            if (p_ref < 0.0f) {
                p_ref = 0.0f;
            }
            else if (p_ref > 1.0f) {
                p_ref = 1.0f;
            }
            m_device->VTable0x5c(0x19, 7);                    // D3DRENDERSTATE_ALPHAFUNC: D3DCMP_GREATEREQUAL
            m_device->VTable0x5c(0x18, (DWORD) (p_ref * 255.0f)); // D3DRENDERSTATE_ALPHAREF
        }
        else if ((bool) ((m_unk0x4a0 >> 10) & 1)) {
            m_device->VTable0x5c(0x29, TRUE); // D3DRENDERSTATE_COLORKEYENABLE
        }
    }
    else {
        if (VTable0x60()) {
            m_device->VTable0x5c(0x19, 8); // D3DRENDERSTATE_ALPHAFUNC: D3DCMP_ALWAYS
        }
        else if ((bool) ((m_unk0x4a0 >> 10) & 1)) {
            m_device->VTable0x5c(0x29, FALSE); // D3DRENDERSTATE_COLORKEYENABLE
        }
    }
}

// A transformed and lit vertex, D3DTLVERTEX's layout. name guessed
struct MEDX5Vertex {
    ~MEDX5Vertex() {}

    float m_x;          // 0x00
    float m_y;          // 0x04
    float m_z;          // 0x08
    float m_rhw;        // 0x0c
    DWORD m_color;      // 0x10, an MEColor's bytes
    DWORD m_specular;   // 0x14
    float m_texCoord[2]; // 0x18
};

DECOMP_SIZE_ASSERT(MEDX5Vertex, 0x20)

// GLOBAL: GRACHTEN 0x004ef7f4
static const float g_maxDepth = 16000.0f; // name guessed: the depth the vertices are scaled into

// FUNCTION: GRACHTEN 0x004a88f0
void MEDX5::DrawPolygon(MEPolygon* p_polygon)
{
    // This array, its guard byte and the function atexit gets are local to the
    // function and not in our PDB, so reccmp cannot pair those labels; the
    // instructions are the same.
    // GLOBAL: GRACHTEN 0x00524380
    static MEDX5Vertex g_vertices[20];

    for (int i = 0; i < p_polygon->m_count; i++) {
        g_vertices[i].m_x = p_polygon->m_vertices[i].m_position.m_x;
        g_vertices[i].m_y = p_polygon->m_vertices[i].m_position.m_y;
        g_vertices[i].m_z = p_polygon->m_vertices[i].m_position.m_z / g_maxDepth;
        g_vertices[i].m_rhw = 1.0f / p_polygon->m_vertices[i].m_position.m_z;
        g_vertices[i].m_texCoord[0] = p_polygon->m_vertices[i].m_texCoord[0];
        g_vertices[i].m_texCoord[1] = p_polygon->m_vertices[i].m_texCoord[1];
        g_vertices[i].m_color = *(DWORD*) &p_polygon->m_vertices[i].m_color;
        g_vertices[i].m_specular = 0;
    }
    m_device->DrawPrimitive(6, 3, g_vertices, p_polygon->m_count, 0xc); // D3DPT_TRIANGLEFAN, D3DVT_TLVERTEX, D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS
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
