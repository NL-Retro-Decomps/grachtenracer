/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// The D3DMATRIX constructor of DirectX 5 needs this.
#define D3D_OVERLOADS
#include <math.h>

#include "engine/medx5.h"
#include "engine/memath.h"
#include "engine/mevertexbuffer.h"

inline bool MEDX5::CreateZBuffer()
{
    DDSURFACEDESC desc; // name guessed
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT | DDSD_ZBUFFERBITDEPTH;
    desc.dwWidth = m_width;
    desc.dwHeight = m_height;
    desc.ddsCaps.dwCaps = DDSCAPS_ZBUFFER | DDSCAPS_VIDEOMEMORY;
    desc.dwZBufferBitDepth = 16;
    if (MEDX5Failed(m_ddraw->CreateSurface(&desc, &m_zbuffer, NULL), "CreateSurface Z buffer")) {
        return false;
    }
    if (MEDX5Failed(m_surface->AddAttachedSurface(m_zbuffer), "AddAttachedSurface Z buffer")) {
        return false;
    }
    return true;
}

inline void MEDX5::ResetTransforms()
{
    D3DMATRIX identity( // name guessed
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    );
    m_device->SetTransform(D3DTRANSFORMSTATE_VIEW, &identity);
    m_device->SetTransform(D3DTRANSFORMSTATE_WORLD, &identity);
    m_device->SetTransform(D3DTRANSFORMSTATE_PROJECTION, &identity);
}

// FUNCTION: GRACHTEN 0x004a6840
MEDX5::MEDX5(HWND p_hwnd, int p_width, int p_height, bool p_windowed, int p_depth, GUID* p_driver)
    : ME3DSWAPI(p_hwnd, p_width, p_height, p_windowed, p_depth),
      m_ddraw(NULL), m_primary(NULL), m_surface(NULL), m_zbuffer(NULL),
      m_d3d(NULL), m_device(NULL), m_d3dViewport(NULL)
{
    memset(&m_rgb8, 0, sizeof(m_rgb8));
    memset(&m_rgb16, 0, sizeof(m_rgb16));
    memset(&m_rgba16, 0, sizeof(m_rgba16));
    memset(&m_rgb32, 0, sizeof(m_rgb32));
    memset(&m_rgba32, 0, sizeof(m_rgba32));
    memset(&m_deviceDesc, 0, sizeof(m_deviceDesc));

    MEDebugPrint("DX5: Create width = %d, height = %d, bpp = %d, windowed = %d\n", p_width, p_height, p_depth, p_windowed);
    if (!CreateDirectDraw(p_driver) || !CreateSurfaces() || !CreateZBuffer() ||
        !CreateDevice() || !CreateViewport() || !FindTextureFormats()) {
        ReleaseObjects();
        MEDebugPrint("DX5: Initialization failed.\n");
        return;
    }

    ResetTransforms();
    SetRenderStates();
    Initialize();
    m_ok = true;
}

// FUNCTION: GRACHTEN 0x004a6b30
CString MEDX5::GetName()
{
    return "DX5";
}

// FUNCTION: GRACHTEN 0x004a6b60
bool MEDX5::HasAlphaTest()
{
    return (m_deviceDesc.dpcTriCaps.dwAlphaCmpCaps & 7) != 0;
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
    Shutdown();
    ReleaseObjects();
}

// FUNCTION: GRACHTEN 0x004a6c30
void MEDX5::ReleaseObjects()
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
    m_ok = false;
}

// The interface IDs the game links in itself.
// GLOBAL: GRACHTEN 0x004ef1c0
extern "C" const GUID IID_IDirectDraw = {0x6c14db80, 0xa733, 0x11ce, {0xa5, 0x21, 0x00, 0x20, 0xaf, 0x0b, 0xe5, 0x60}};

// FUNCTION: GRACHTEN 0x004a6d10
bool MEDX5::CreateDirectDraw(GUID* p_driver)
{
    if (CoCreateInstance(CLSID_DirectDraw, NULL, CLSCTX_INPROC_SERVER, IID_IDirectDraw, (void**) &m_ddraw) < 0) {
        MEDebugPrint("DX5: Unable to create IDirectDraw interface, DirectX 5.0 is required\n");
        return false;
    }
    if (m_ddraw->Initialize(p_driver) < 0) {
        MEDebugPrint("DX5: Unable to initialize IDirectDraw interface\n");
        return false;
    }
    HWND hwnd = m_hwnd; // name guessed
    DWORD flags = m_windowed ? DDSCL_NORMAL : DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE; // name guessed
    if (MEDX5Failed(m_ddraw->SetCooperativeLevel(hwnd, flags | DDSCL_ALLOWREBOOT), "SetCooperativeLevel")) {
        return false;
    }
    if (!m_windowed) {
        if (MEDX5Failed(m_ddraw->SetDisplayMode(m_width, m_height, m_bitDepth), "SetDisplayMode")) {
            return false;
        }
    }
    return true;
}

// GLOBAL: GRACHTEN 0x004ef570
extern "C" const GUID IID_IDirect3D2 = {0x6aae1ec1, 0x662a, 0x11d0, {0x88, 0x9d, 0x00, 0xaa, 0x00, 0xbb, 0xb7, 0x6a}};

// GLOBAL: GRACHTEN 0x004ef5c0
extern "C" const GUID IID_IDirect3DHALDevice = {0x84e63de0, 0x46aa, 0x11cf, {0x81, 0x6f, 0x00, 0x00, 0xc0, 0x20, 0x15, 0x6e}};

// FUNCTION: GRACHTEN 0x004a6e10
bool MEDX5::CreateDevice()
{
    if (m_ddraw->QueryInterface(IID_IDirect3D2, (void**) &m_d3d) < 0) {
        MEDebugPrint("DX5: Unable to query IDirect3D2 interface\n");
        return false;
    }
    if (MEDX5Failed(m_d3d->CreateDevice(IID_IDirect3DHALDevice, m_surface, &m_device), "CreateDevice")) {
        return false;
    }

    D3DDEVICEDESC software; // name guessed
    memset(&software, 0, sizeof(software));
    m_deviceDesc.dwSize = sizeof(m_deviceDesc);
    software.dwSize = sizeof(software);
    m_device->GetCaps(&m_deviceDesc, &software);

    MEDebugPrint("DX5: Device caps:");
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_CANRENDERAFTERFLIP) {
        MEDebugPrint(" D3DDEVCAPS_CANRENDERAFTERFLIP");
    }
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_DRAWPRIMTLVERTEX) {
        MEDebugPrint(" D3DDEVCAPS_DRAWPRIMTLVERTEX");
    }
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_SORTDECREASINGZ) {
        MEDebugPrint(" D3DDEVCAPS_SORTDECREASINGZ");
    }
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_SORTEXACT) {
        MEDebugPrint(" D3DDEVCAPS_SORTEXACT");
    }
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_SORTINCREASINGZ) {
        MEDebugPrint(" D3DDEVCAPS_SORTINCREASINGZ");
    }
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_TEXTURENONLOCALVIDMEM) {
        MEDebugPrint(" D3DDEVCAPS_TEXTURENONLOCALVIDMEM");
    }
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_TEXTURESYSTEMMEMORY) {
        MEDebugPrint(" D3DDEVCAPS_TEXTURESYSTEMMEMORY");
    }
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_TEXTUREVIDEOMEMORY) {
        MEDebugPrint(" D3DDEVCAPS_TEXTUREVIDEOMEMORY");
    }
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_TLVERTEXSYSTEMMEMORY) {
        MEDebugPrint(" D3DDEVCAPS_TLVERTEXSYSTEMMEMORY");
    }
    if (m_deviceDesc.dwDevCaps & D3DDEVCAPS_TLVERTEXVIDEOMEMORY) {
        MEDebugPrint(" D3DDEVCAPS_TLVERTEXVIDEOMEMORY");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Render bit depth:");
    if (m_deviceDesc.dwDeviceRenderBitDepth & DDBD_8) {
        MEDebugPrint(" DDBD_8");
    }
    if (m_deviceDesc.dwDeviceRenderBitDepth & DDBD_16) {
        MEDebugPrint(" DDBD_16");
    }
    if (m_deviceDesc.dwDeviceRenderBitDepth & DDBD_24) {
        MEDebugPrint(" DDBD_24");
    }
    if (m_deviceDesc.dwDeviceRenderBitDepth & DDBD_32) {
        MEDebugPrint(" DDBD_32");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Z-buffer bit depth:");
    if (m_deviceDesc.dwDeviceZBufferBitDepth & DDBD_8) {
        MEDebugPrint(" DDBD_8");
    }
    if (m_deviceDesc.dwDeviceZBufferBitDepth & DDBD_16) {
        MEDebugPrint(" DDBD_16");
    }
    if (m_deviceDesc.dwDeviceZBufferBitDepth & DDBD_24) {
        MEDebugPrint(" DDBD_24");
    }
    if (m_deviceDesc.dwDeviceZBufferBitDepth & DDBD_32) {
        MEDebugPrint(" DDBD_32");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Minimal texture width: %d.\n", m_deviceDesc.dwMinTextureWidth);
    MEDebugPrint("DX5: Minimal texture height: %d.\n", m_deviceDesc.dwMinTextureHeight);
    MEDebugPrint("DX5: Maximum texture width: %d.\n", m_deviceDesc.dwMaxTextureWidth);
    MEDebugPrint("DX5: Maximum texture height: %d.\n", m_deviceDesc.dwMaxTextureHeight);
    MEDebugPrint("DX5: Triangle misc caps:");
    if (m_deviceDesc.dpcTriCaps.dwMiscCaps & D3DPMISCCAPS_CULLCCW) {
        MEDebugPrint(" D3DPMISCCAPS_CULLCCW");
    }
    if (m_deviceDesc.dpcTriCaps.dwMiscCaps & D3DPMISCCAPS_CULLCW) {
        MEDebugPrint(" D3DPMISCCAPS_CULLCW");
    }
    if (m_deviceDesc.dpcTriCaps.dwMiscCaps & D3DPMISCCAPS_CULLNONE) {
        MEDebugPrint(" D3DPMISCCAPS_CULLNONE");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Triangle raster caps:");
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ANISOTROPY) {
        MEDebugPrint(" D3DPRASTERCAPS_ANISOTROPY");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ANTIALIASEDGES) {
        MEDebugPrint(" D3DPRASTERCAPS_ANTIALIASEDGES");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ANTIALIASSORTDEPENDENT) {
        MEDebugPrint(" D3DPRASTERCAPS_ANTIALIASSORTDEPENDENT");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ANTIALIASSORTINDEPENDENT) {
        MEDebugPrint(" D3DPRASTERCAPS_ANTIALIASSORTINDEPENDENT");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_DITHER) {
        MEDebugPrint(" D3DPRASTERCAPS_DITHER");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_FOGRANGE) {
        MEDebugPrint(" D3DPRASTERCAPS_FOGRANGE");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_FOGTABLE) {
        MEDebugPrint(" D3DPRASTERCAPS_FOGTABLE");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_FOGVERTEX) {
        MEDebugPrint(" D3DPRASTERCAPS_FOGVERTEX");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_MIPMAPLODBIAS) {
        MEDebugPrint(" D3DPRASTERCAPS_MIPMAPLODBIAS");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ZBIAS) {
        MEDebugPrint(" D3DPRASTERCAPS_ZBIAS");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ZBUFFERLESSHSR) {
        MEDebugPrint(" D3DPRASTERCAPS_ZBUFFERLESSHSR");
    }
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_ZTEST) {
        MEDebugPrint(" D3DPRASTERCAPS_ZTEST");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Triangle Z-buffer caps:");
    if (m_deviceDesc.dpcTriCaps.dwZCmpCaps & D3DPCMPCAPS_ALWAYS) {
        MEDebugPrint(" D3DPCMPCAPS_ALWAYS");
    }
    if (m_deviceDesc.dpcTriCaps.dwZCmpCaps & D3DPCMPCAPS_EQUAL) {
        MEDebugPrint(" D3DPCMPCAPS_EQUAL");
    }
    if (m_deviceDesc.dpcTriCaps.dwZCmpCaps & D3DPCMPCAPS_GREATER) {
        MEDebugPrint(" D3DPCMPCAPS_GREATER");
    }
    if (m_deviceDesc.dpcTriCaps.dwZCmpCaps & D3DPCMPCAPS_GREATEREQUAL) {
        MEDebugPrint(" D3DPCMPCAPS_GREATEREQUAL");
    }
    if (m_deviceDesc.dpcTriCaps.dwZCmpCaps & D3DPCMPCAPS_LESS) {
        MEDebugPrint(" D3DPCMPCAPS_LESS");
    }
    if (m_deviceDesc.dpcTriCaps.dwZCmpCaps & D3DPCMPCAPS_LESSEQUAL) {
        MEDebugPrint(" D3DPCMPCAPS_LESSEQUAL");
    }
    if (m_deviceDesc.dpcTriCaps.dwZCmpCaps & D3DPCMPCAPS_NEVER) {
        MEDebugPrint(" D3DPCMPCAPS_NEVER");
    }
    if (m_deviceDesc.dpcTriCaps.dwZCmpCaps & D3DPCMPCAPS_NOTEQUAL) {
        MEDebugPrint(" D3DPCMPCAPS_NOTEQUAL");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Triangle src blend caps:");
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_BOTHINVSRCALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_BOTHINVSRCALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_BOTHSRCALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_BOTHSRCALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_DESTALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_DESTALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_DESTCOLOR) {
        MEDebugPrint(" D3DPBLENDCAPS_DESTCOLOR");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_INVDESTALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_INVDESTALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_INVDESTCOLOR) {
        MEDebugPrint(" D3DPBLENDCAPS_INVDESTCOLOR");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_INVSRCALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_INVSRCALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_INVSRCCOLOR) {
        MEDebugPrint(" D3DPBLENDCAPS_INVSRCCOLOR");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_ONE) {
        MEDebugPrint(" D3DPBLENDCAPS_ONE");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_SRCALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_SRCALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_SRCALPHASAT) {
        MEDebugPrint(" D3DPBLENDCAPS_SRCALPHASAT");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_SRCCOLOR) {
        MEDebugPrint(" D3DPBLENDCAPS_SRCCOLOR");
    }
    if (m_deviceDesc.dpcTriCaps.dwSrcBlendCaps & D3DPBLENDCAPS_ZERO) {
        MEDebugPrint(" D3DPBLENDCAPS_ZERO");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Triangle dest blend caps:");
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_BOTHINVSRCALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_BOTHINVSRCALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_BOTHSRCALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_BOTHSRCALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_DESTALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_DESTALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_DESTCOLOR) {
        MEDebugPrint(" D3DPBLENDCAPS_DESTCOLOR");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_INVDESTALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_INVDESTALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_INVDESTCOLOR) {
        MEDebugPrint(" D3DPBLENDCAPS_INVDESTCOLOR");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_INVSRCALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_INVSRCALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_INVSRCCOLOR) {
        MEDebugPrint(" D3DPBLENDCAPS_INVSRCCOLOR");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_ONE) {
        MEDebugPrint(" D3DPBLENDCAPS_ONE");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_SRCALPHA) {
        MEDebugPrint(" D3DPBLENDCAPS_SRCALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_SRCALPHASAT) {
        MEDebugPrint(" D3DPBLENDCAPS_SRCALPHASAT");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_SRCCOLOR) {
        MEDebugPrint(" D3DPBLENDCAPS_SRCCOLOR");
    }
    if (m_deviceDesc.dpcTriCaps.dwDestBlendCaps & D3DPBLENDCAPS_ZERO) {
        MEDebugPrint(" D3DPBLENDCAPS_ZERO");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Triangle alpha caps:");
    if (m_deviceDesc.dpcTriCaps.dwAlphaCmpCaps & D3DPCMPCAPS_ALWAYS) {
        MEDebugPrint(" D3DPCMPCAPS_ALWAYS");
    }
    if (m_deviceDesc.dpcTriCaps.dwAlphaCmpCaps & D3DPCMPCAPS_EQUAL) {
        MEDebugPrint(" D3DPCMPCAPS_EQUAL");
    }
    if (m_deviceDesc.dpcTriCaps.dwAlphaCmpCaps & D3DPCMPCAPS_GREATER) {
        MEDebugPrint(" D3DPCMPCAPS_GREATER");
    }
    if (m_deviceDesc.dpcTriCaps.dwAlphaCmpCaps & D3DPCMPCAPS_GREATEREQUAL) {
        MEDebugPrint(" D3DPCMPCAPS_GREATEREQUAL");
    }
    if (m_deviceDesc.dpcTriCaps.dwAlphaCmpCaps & D3DPCMPCAPS_LESS) {
        MEDebugPrint(" D3DPCMPCAPS_LESS");
    }
    if (m_deviceDesc.dpcTriCaps.dwAlphaCmpCaps & D3DPCMPCAPS_LESSEQUAL) {
        MEDebugPrint(" D3DPCMPCAPS_LESSEQUAL");
    }
    if (m_deviceDesc.dpcTriCaps.dwAlphaCmpCaps & D3DPCMPCAPS_NEVER) {
        MEDebugPrint(" D3DPCMPCAPS_NEVER");
    }
    if (m_deviceDesc.dpcTriCaps.dwAlphaCmpCaps & D3DPCMPCAPS_NOTEQUAL) {
        MEDebugPrint(" D3DPCMPCAPS_NOTEQUAL");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Triangle texture caps:");
    if (m_deviceDesc.dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_ALPHA) {
        MEDebugPrint(" D3DPTEXTURECAPS_ALPHA");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_PERSPECTIVE) {
        MEDebugPrint(" D3DPTEXTURECAPS_PERSPECTIVE");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_SQUAREONLY) {
        MEDebugPrint(" D3DPTEXTURECAPS_SQUAREONLY");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_TRANSPARENCY) {
        MEDebugPrint(" D3DPTEXTURECAPS_TRANSPARENCY");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Triangle texture filter caps:");
    if (m_deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_LINEAR) {
        MEDebugPrint(" D3DPTFILTERCAPS_LINEAR");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_LINEARMIPLINEAR) {
        MEDebugPrint(" D3DPTFILTERCAPS_LINEARMIPLINEAR");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_LINEARMIPNEAREST) {
        MEDebugPrint(" D3DPTFILTERCAPS_LINEARMIPNEAREST");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MIPLINEAR) {
        MEDebugPrint(" D3DPTFILTERCAPS_MIPLINEAR");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_MIPNEAREST) {
        MEDebugPrint(" D3DPTFILTERCAPS_MIPNEAREST");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureFilterCaps & D3DPTFILTERCAPS_NEAREST) {
        MEDebugPrint(" D3DPTFILTERCAPS_NEAREST");
    }
    MEDebugPrint(".\n");
    MEDebugPrint("DX5: Triangle texture addressing mode caps:");
    if (m_deviceDesc.dpcTriCaps.dwTextureAddressCaps & D3DPTADDRESSCAPS_BORDER) {
        MEDebugPrint(" D3DPTADDRESSCAPS_BORDER");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureAddressCaps & D3DPTADDRESSCAPS_CLAMP) {
        MEDebugPrint(" D3DPTADDRESSCAPS_CLAMP");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureAddressCaps & D3DPTADDRESSCAPS_INDEPENDENTUV) {
        MEDebugPrint(" D3DPTADDRESSCAPS_INDEPENDENTUV");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureAddressCaps & D3DPTADDRESSCAPS_MIRROR) {
        MEDebugPrint(" D3DPTADDRESSCAPS_MIRROR");
    }
    if (m_deviceDesc.dpcTriCaps.dwTextureAddressCaps & D3DPTADDRESSCAPS_WRAP) {
        MEDebugPrint(" D3DPTADDRESSCAPS_WRAP");
    }
    MEDebugPrint(".\n");

    return true;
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

// Full screen asks for a flipping chain, first in video memory and then
// anywhere; in a window the back buffer is a plain surface and the primary
// gets a clipper for the window.
// FUNCTION: GRACHTEN 0x004a7930
bool MEDX5::CreateSurfaces()
{
    DDSURFACEDESC desc; // name guessed
    if (!m_windowed) {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
        desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_3DDEVICE | DDSCAPS_VIDEOMEMORY;
        desc.dwBackBufferCount = 1;
        if (m_ddraw->CreateSurface(&desc, &m_primary, NULL) < 0) {
            desc.ddsCaps.dwCaps &= ~DDSCAPS_VIDEOMEMORY;
            if (MEDX5Failed(m_ddraw->CreateSurface(&desc, &m_primary, NULL), "CreateSurface")) {
                return false;
            }
        }
        DDSCAPS caps; // name guessed
        caps.dwCaps = DDSCAPS_BACKBUFFER;
        if (MEDX5Failed(m_primary->GetAttachedSurface(&caps, &m_surface), "GetAttachedSurface")) {
            return false;
        }
    }
    else {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS;
        desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
        if (MEDX5Failed(m_ddraw->CreateSurface(&desc, &m_primary, NULL), "CreateSurface PrimaryBuffer")) {
            return false;
        }

        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
        desc.dwWidth = m_width;
        desc.dwHeight = m_height;
        desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_3DDEVICE;
        if (MEDX5Failed(m_ddraw->CreateSurface(&desc, &m_surface, NULL), "CreateSurface BackBuffer")) {
            return false;
        }

        LPDIRECTDRAWCLIPPER clipper; // name guessed
        if (MEDX5Failed(m_ddraw->CreateClipper(0, &clipper, NULL), "CreateClipper")) {
            return false;
        }
        if (MEDX5Failed(clipper->SetHWnd(0, m_hwnd), "SetHWnd")) {
            return false;
        }
        if (MEDX5Failed(m_primary->SetClipper(clipper), "SetClipper")) {
            return false;
        }
        clipper->Release();
    }
    return true;
}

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

    m_maxTextureWidth = m_deviceDesc.dwMaxTextureWidth;
    m_maxTextureHeight = m_deviceDesc.dwMaxTextureHeight;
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
    if (m_deviceDesc.dpcTriCaps.dwRasterCaps & 1) {
        m_device->SetRenderState(0x1a, TRUE); // D3DRENDERSTATE_DITHERENABLE
    }
    else {
        m_device->SetRenderState(0x1a, FALSE);
    }
    m_device->SetRenderState(0x09, 2); // D3DRENDERSTATE_SHADEMODE: D3DSHADE_GOURAUD
    m_device->SetRenderState(0x08, 3); // D3DRENDERSTATE_FILLMODE: D3DFILL_SOLID
    if (!HasAlphaTest()) {
        MEDebugPrint("DX5: No alpha test supported, using color keying instead.\n");
    }
    m_device->SetRenderState(0x0f, HasAlphaTest() != FALSE); // D3DRENDERSTATE_ALPHATESTENABLE
    m_device->SetRenderState(0x19, 8);                     // D3DRENDERSTATE_ALPHAFUNC: D3DCMP_ALWAYS
    if (!HasAlphaTest() && !(bool) ((m_deviceDesc.dwDevCaps >> 10) & 1)) {
        MEDebugPrint("DX5: Color keying and alpha test not supported, things will look really weird.\n");
    }
    m_device->SetRenderState(0x29, FALSE); // D3DRENDERSTATE_COLORKEYENABLE
    m_device->SetRenderState(0x1b, TRUE);  // D3DRENDERSTATE_ALPHABLENDENABLE
    m_device->SetRenderState(0x07, TRUE);  // D3DRENDERSTATE_ZENABLE
    m_device->SetRenderState(0x2f, 0);     // D3DRENDERSTATE_ZBIAS
    if (!(m_deviceDesc.dpcTriCaps.dwTextureCaps & 1)) {
        MEDebugPrint("DX5: Perspective correct texturing not supported, things will look really weird.\n");
    }
    m_device->SetRenderState(0x04, TRUE); // D3DRENDERSTATE_TEXTUREPERSPECTIVE
    m_device->SetRenderState(0x15, 2);    // D3DRENDERSTATE_TEXTUREMAPBLEND: D3DTBLEND_MODULATE
    m_device->SetRenderState(0x11, 2);    // D3DRENDERSTATE_TEXTUREMAG: D3DFILTER_LINEAR
    m_device->SetRenderState(0x12, 2);    // D3DRENDERSTATE_TEXTUREMIN: D3DFILTER_LINEAR
    if (m_deviceDesc.dpcTriCaps.dwTextureCaps & 0x20) {
        MEDebugPrint("DX5: Device accepts only square textures, scaling textures, things will look less good.\n");
    }
}

// FUNCTION: GRACHTEN 0x004a8160
bool MEDX5::RestoreSurfaces()
{
    MEDebugPrint("DX5: Resources lost, restoring everything.\n");
    ShowWindow(m_hwnd, SW_SHOWNORMAL);
    HWND hwnd = m_hwnd; // name guessed
    DWORD flags = m_windowed ? DDSCL_NORMAL : DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE;
    HRESULT result = m_ddraw->SetCooperativeLevel(hwnd, flags | DDSCL_ALLOWREBOOT);
    if (MEDX5Failed(result, "SetCooperativeLevel")) {
        return false;
    }
    if (!m_windowed) {
        result = m_ddraw->SetDisplayMode(m_width, m_height, m_bitDepth);
        if (MEDX5Failed(result, "SetDisplayMode")) {
            return false;
        }
    }
    MEReleaseAllTextures();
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
    MELoadAllTextures();
    return true;
}

// FUNCTION: GRACHTEN 0x004a8290
void MEDX5::ClearDepth()
{
    if (m_zbuffer) {
        RECT rect;
        rect.left = m_viewport.left;
        rect.top = m_viewport.top;
        rect.right = m_viewport.right;
        rect.bottom = m_viewport.bottom;
        MEDX5Failed(m_d3dViewport->Clear(1, &rect, 2), "Clearing Z-Buffer"); // D3DCLEAR_ZBUFFER
    }
}

// FUNCTION: GRACHTEN 0x004a8300
void MEDX5::Clear(const MEColor& p_color)
{
    if (m_surface) {
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = m_width;
        rect.bottom = m_height;
        MEDX5Failed(m_d3dViewport->Clear(1, &rect, 3), "Clearing Screen"); // D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER
    }
}

// FUNCTION: GRACHTEN 0x004a8370
void MEDX5::ClearViewport(const MEColor& p_color)
{
    if (m_surface) {
        RECT rect;
        rect.left = m_viewport.left;
        rect.top = m_viewport.top;
        rect.right = m_viewport.right;
        rect.bottom = m_viewport.bottom;
        MEDX5Failed(m_d3dViewport->Clear(1, &rect, 3), "Clearing Viewport"); // D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER
    }
}

// FUNCTION: GRACHTEN 0x004a83e0
bool MEDX5::SetDialogMode(bool p_on)
{
    if (m_windowed) {
        return true;
    }
    if (p_on) {
        MEDX5Failed(m_ddraw->FlipToGDISurface(), "FlipToGDISurface");
        return true;
    }
    return RestoreSurfaces();
}

// FUNCTION: GRACHTEN 0x004a8440
bool MEDX5::BeginScene()
{
    ME3DAPI::BeginScene();
    if (FAILED(m_device->BeginScene())) {
        if (!RestoreSurfaces()) {
            return false;
        }
        if (MEDX5Failed(m_device->BeginScene(), "BeginScene")) {
            return false;
        }
    }
    return true;
}

// FUNCTION: GRACHTEN 0x004a84a0
bool MEDX5::EndScene()
{
    ME3DAPI::EndScene();
    return !MEDX5Failed(m_device->EndScene(), "EndScene");
}

// FUNCTION: GRACHTEN 0x004a8500
void MEDX5::Flip()
{
    if (m_windowed) {
        if (m_targetDC) {
            HDC dc = GetDC();
            BitBlt(
                m_targetDC ? m_targetDC : m_hdc,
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
void MEDX5::SetDepthMode(bool p_test, bool p_write)
{
    m_device->SetRenderState(0x17, p_test ? 4 : 8); // D3DRENDERSTATE_ZFUNC: D3DCMP_LESSEQUAL or D3DCMP_ALWAYS
    m_device->SetRenderState(0x0e, p_write);         // D3DRENDERSTATE_ZWRITEENABLE
}

// FUNCTION: GRACHTEN 0x004a8750
void MEDX5::SetBlendMode(int p_mode)
{
    // D3DRENDERSTATE_SRCBLEND and D3DRENDERSTATE_DESTBLEND
    switch (p_mode) {
    case 1:
        m_device->SetRenderState(0x13, 2); // D3DBLEND_ONE
        m_device->SetRenderState(0x14, 2); // D3DBLEND_ONE
        break;
    case 2:
        m_device->SetRenderState(0x13, 1); // D3DBLEND_ZERO
        m_device->SetRenderState(0x14, 4); // D3DBLEND_INVSRCCOLOR
        break;
    default:
        m_device->SetRenderState(0x13, 5); // D3DBLEND_SRCALPHA
        m_device->SetRenderState(0x14, 6); // D3DBLEND_INVSRCALPHA
        break;
    }
}

// FUNCTION: GRACHTEN 0x004a87d0
void MEDX5::SetTexture(METexture* p_texture)
{
    if (p_texture) {
        m_device->SetRenderState(1, static_cast<MEDX5Texture*>(p_texture)->m_handle);
    }
    else {
        m_device->SetRenderState(1, 0);
    }
}

// FUNCTION: GRACHTEN 0x004a8800
void MEDX5::SetAlphaTest(bool p_on, float p_ref)
{
    if (p_on) {
        if (HasAlphaTest()) {
            if (p_ref < 0.0f) {
                p_ref = 0.0f;
            }
            else if (p_ref > 1.0f) {
                p_ref = 1.0f;
            }
            m_device->SetRenderState(0x19, 7);                    // D3DRENDERSTATE_ALPHAFUNC: D3DCMP_GREATEREQUAL
            m_device->SetRenderState(0x18, (DWORD) (p_ref * 255.0f)); // D3DRENDERSTATE_ALPHAREF
        }
        else if ((bool) ((m_deviceDesc.dwDevCaps >> 10) & 1)) {
            m_device->SetRenderState(0x29, TRUE); // D3DRENDERSTATE_COLORKEYENABLE
        }
    }
    else {
        if (HasAlphaTest()) {
            m_device->SetRenderState(0x19, 8); // D3DRENDERSTATE_ALPHAFUNC: D3DCMP_ALWAYS
        }
        else if ((bool) ((m_deviceDesc.dwDevCaps >> 10) & 1)) {
            m_device->SetRenderState(0x29, FALSE); // D3DRENDERSTATE_COLORKEYENABLE
        }
    }
}

// The fog and the line are empty in the exe: their slots hold functions with
// only a `ret 4`. The cull mode is the empty one of ME3DSWAPI.
void MEDX5::ApplyFog(const MEFog& p_fog)
{
}

void MEDX5::DrawLine(MEVertex* p_vertices)
{
}

// A transformed and lit vertex, D3DTLVERTEX's layout. name guessed
struct MEDX5Vertex {
    float m_x;          // 0x00
    float m_y;          // 0x04
    float m_z;          // 0x08
    float m_rhw;        // 0x0c
    DWORD m_color;      // 0x10, an MEColor's bytes
    DWORD m_specular;   // 0x14
    float m_texCoord[2]; // 0x18
};

// The most vertices DrawPolygon handles. The empty destructor is why the exe
// registers a cleanup that only returns (0x004a89a0); an array of a class
// with one would loop over its elements there. names guessed
struct MEDX5PolygonVertices {
    ~MEDX5PolygonVertices() {}

    MEDX5Vertex m_vertices[20]; // 0x00
};

DECOMP_SIZE_ASSERT(MEDX5, 0x634)
DECOMP_SIZE_ASSERT(MEDX5Vertex, 0x20)
DECOMP_SIZE_ASSERT(MEDX5PolygonVertices, 0x280)

// GLOBAL: GRACHTEN 0x004ef7f4
const float g_maxDepth = 16000.0f;

// DrawPolygon's vertices and the guard byte of its first-use
// construction, by their mangled names: reccmp pairs a function's static only
// by name. Making this virtual method inline gives them public PDB symbols.
// GLOBAL: GRACHTEN 0x00524380
// ?g_vertices@?1??DrawPolygon@MEDX5@@UAEXPAUMEPolygon@@@Z@4UMEDX5PolygonVertices@@A

// GLOBAL: GRACHTEN 0x00524600
// ??_B?1??DrawPolygon@MEDX5@@UAEXPAUMEPolygon@@@Z@51

// FUNCTION: GRACHTEN 0x004a88f0
inline void MEDX5::DrawPolygon(MEPolygon* p_polygon)
{
    static MEDX5PolygonVertices g_vertices;

    for (int i = 0; i < p_polygon->m_count; i++) {
        g_vertices.m_vertices[i].m_x = p_polygon->m_vertices[i].m_position.m_x;
        g_vertices.m_vertices[i].m_y = p_polygon->m_vertices[i].m_position.m_y;
        g_vertices.m_vertices[i].m_z = p_polygon->m_vertices[i].m_position.m_z / g_maxDepth;
        g_vertices.m_vertices[i].m_rhw = 1.0f / p_polygon->m_vertices[i].m_position.m_z;
        g_vertices.m_vertices[i].m_texCoord[0] = p_polygon->m_vertices[i].m_texCoord[0];
        g_vertices.m_vertices[i].m_texCoord[1] = p_polygon->m_vertices[i].m_texCoord[1];
        g_vertices.m_vertices[i].m_color = *(DWORD*) &p_polygon->m_vertices[i].m_color;
        g_vertices.m_vertices[i].m_specular = 0;
    }
    m_device->DrawPrimitive(6, 3, g_vertices.m_vertices, p_polygon->m_count, 0xc); // D3DPT_TRIANGLEFAN, D3DVT_TLVERTEX, D3DDP_DONOTCLIP | D3DDP_DONOTUPDATEEXTENTS
}

// The atexit thunk for g_vertices; it has a name because DrawPolygon is inline.
// SYNTHETIC: GRACHTEN 0x004a89a0
// ?g_vertices@?1??DrawPolygon@MEDX5@@UAEXPAUMEPolygon@@@Z@$AUMEDX5PolygonVertices@@A

// Prints a failed DirectDraw call, like MED3DCheckResult in med3d.cpp.
// Not static for the same reason. Name guessed.
// FUNCTION: GRACHTEN 0x004a89b0
bool MEDX5CheckResult(HRESULT p_result, const char* p_function)
{
    if (p_result == DD_OK) {
        return false;
    }
    MEDebugPrint("DX5: Error %x in %s: %s\n", p_result, p_function, MEGetDirectXErrorText(p_result));
    return true;
}
