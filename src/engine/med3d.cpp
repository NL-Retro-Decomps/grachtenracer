/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// The D3DMATRIX constructor of DirectX 5 needs this.
#define D3D_OVERLOADS
#include <math.h>

#include "engine/me3dapi.h"
#include <d3dtypes.h>
#include <d3dcaps.h>
#include "engine/memath.h"
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x0048fc90
MED3D::MED3D(HWND p_hwnd, int p_width, int p_height, bool p_windowed, int p_depth, GUID* p_driver, GUID* p_device)
    : ME3DAPI(p_hwnd, p_width, p_height, p_windowed, p_depth),
      m_primaryDriver(p_driver == NULL), m_videoTextures(false), m_hardware(false),
      m_ddraw(NULL), m_primary(NULL), m_surface(NULL), m_zbuffer(NULL), m_d3d(NULL), m_device(NULL)
{
    memset(&m_deviceGuid, 0, sizeof(m_deviceGuid));
    memset(&m_rgb8, 0, sizeof(m_rgb8));
    memset(&m_rgb16, 0, sizeof(m_rgb16));
    memset(&m_rgba16, 0, sizeof(m_rgba16));
    memset(&m_rgb32, 0, sizeof(m_rgb32));
    memset(&m_rgba32, 0, sizeof(m_rgba32));
    memset(&m_caps, 0, sizeof(m_caps));

    MEDebugPrint("DIRECTX: Create width = %d, height = %d, bpp = %d, windowed = %d\n",
                 p_width, p_height, p_depth, p_windowed);
    if (!IsDirectDraw7Available()) {
        MEDebugPrint("DIRECTX: DirectX 7.0 is not installed\n");
        ReleaseObjects();
        return;
    }

    if (CreateDirectDraw(p_driver) && CreateSurfaces() && CreateDevice(p_device) &&
        CreateZBuffer() && FindTextureFormats()) {
        SetDefaultStates();
        Initialize();
    }
    else {
        ReleaseObjects();
        MEDebugPrint("DIRECTX: Initialization failed.\n");
    }
}

// FUNCTION: GRACHTEN 0x0048fe90
CString MED3D::GetName()
{
    return "Direct3D";
}

// FUNCTION: GRACHTEN 0x0048fec0
bool MED3D::HasAlphaTest()
{
    return (m_caps.dpcTriCaps.dwAlphaCmpCaps & 7) != 0;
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

// FUNCTION: GRACHTEN 0x0048ff30
MED3D::~MED3D()
{
    Shutdown();
    ReleaseObjects();
}

// FUNCTION: GRACHTEN 0x0048ff90
void MED3D::ReleaseObjects()
{
    if (m_surface && m_zbuffer) {
        m_surface->DeleteAttachedSurface(0, m_zbuffer);
    }
    if (m_device) {
        m_device->SetTexture(0, 0);
    }
    if (m_ddraw) {
        m_ddraw->SetCooperativeLevel(NULL, DDSCL_NORMAL);
    }
    if (m_zbuffer) {
        m_zbuffer->Release();
        m_zbuffer = NULL;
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

// DDRAW.H of Visual C++ 6.0 is DirectX 5's: it has neither DirectDraw 7's
// interface ID nor DirectDrawCreateEx.
// GLOBAL: GRACHTEN 0x004ef1f0
extern "C" const GUID IID_IDirectDraw7 = {0x15e65ec0, 0x3b9c, 0x11d2, {0xb9, 0x2f, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b}};

typedef HRESULT(WINAPI* DirectDrawCreateExFunc)(GUID*, LPVOID*, REFIID, IUnknown*); // name guessed

// FUNCTION: GRACHTEN 0x00490070
bool MED3D::IsDirectDraw7Available()
{
    HMODULE library = LoadLibrary("DDRAW.DLL");
    if (library == NULL) {
        return false;
    }

    DirectDrawCreateExFunc create = (DirectDrawCreateExFunc) GetProcAddress(library, "DirectDrawCreateEx");
    if (create == NULL) {
        FreeLibrary(library);
        return false;
    }

    IUnknown* directDraw;
    if (create(NULL, (LPVOID*) &directDraw, IID_IDirectDraw7, NULL) != DD_OK) {
        FreeLibrary(library);
        return false;
    }

    directDraw->Release();
    FreeLibrary(library);
    return true;
}

// The game links its own copy of the class ID.
// GLOBAL: GRACHTEN 0x004ef190
extern "C" const GUID CLSID_DirectDraw = {0xd7b70ee0, 0x4340, 0x11cf, {0xb0, 0x63, 0x00, 0x20, 0xaf, 0xc2, 0xcd, 0x35}};

// DDDEVICEIDENTIFIER2 of DirectX 7, which the DDRAW.H of Visual C++ 6.0 does
// not have. names guessed
struct MEDDDeviceIdentifier2 {
    char szDriver[512];            // 0x000
    char szDescription[512];       // 0x200
    LARGE_INTEGER liDriverVersion; // 0x400
    DWORD dwVendorId;              // 0x408
    DWORD dwDeviceId;              // 0x40c
    DWORD dwSubSysId;              // 0x410
    DWORD dwRevision;              // 0x414
    GUID guidDeviceIdentifier;     // 0x418
    DWORD dwWHQLLevel;             // 0x428
};

// FUNCTION: GRACHTEN 0x004900e0
bool MED3D::CreateDirectDraw(GUID* p_driver)
{
    if (CoCreateInstance(CLSID_DirectDraw, NULL, CLSCTX_INPROC_SERVER, IID_IDirectDraw7, (void**) &m_ddraw) < 0) {
        MEDebugPrint("DIRECTX: Unable to create IDirectDraw7 interface, DirectX 7.0 is required\n");
        return false;
    }
    if (m_ddraw->Initialize(p_driver) < 0) {
        MEDebugPrint("DIRECTX: Unable to initialize IDirectDraw7 interface, DirectX 7.0 is required\n");
        return false;
    }

    MEDDDeviceIdentifier2 identifier; // name guessed
    m_ddraw->GetDeviceIdentifier(&identifier, 0);
    MEDebugPrint("DIRECTX: Driver: %s.\n", identifier.szDriver);
    MEDebugPrint("DIRECTX: Description: %s.\n", identifier.szDescription);
    MEDebugPrint("DIRECTX: Version: %x.\n", identifier.liDriverVersion);
    MEDebugPrint("DIRECTX: Vendor ID: %x.\n", identifier.dwVendorId);
    MEDebugPrint("DIRECTX: Device ID: %x.\n", identifier.dwDeviceId);
    MEDebugPrint("DIRECTX: Sub-system ID: %x.\n", identifier.dwSubSysId);
    MEDebugPrint("DIRECTX: Revision: %d.\n", identifier.dwRevision);
    MEDebugPrint("DIRECTX: WHQL Level: %d.\n", identifier.dwWHQLLevel);

    HWND hwnd = m_hwnd; // name guessed
    DWORD flags = m_windowed ? DDSCL_NORMAL : DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE; // name guessed
    if (MEDXFailed(m_ddraw->SetCooperativeLevel(hwnd, flags | DDSCL_ALLOWREBOOT), "SetCooperativeLevel")) {
        return false;
    }
    if (!m_windowed) {
        if (MEDXFailed(m_ddraw->SetDisplayMode(m_width, m_height, m_bitDepth, 0, 0), "SetDisplayMode")) {
            return false;
        }
    }
    return true;
}

// MEDX5::CreateSurfaces with the DirectDraw 7 structures, without the second
// try outside video memory, and with the free memory printed at the end.
// FUNCTION: GRACHTEN 0x004902c0
bool MED3D::CreateSurfaces()
{
    MEDDSurfaceDesc2 desc; // name guessed
    if (!m_windowed) {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
        desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_3DDEVICE;
        desc.dwBackBufferCount = 1;
        if (MEDXFailed(m_ddraw->CreateSurface((LPDDSURFACEDESC) &desc, &m_primary, NULL), "CreateSurface PrimaryBuffer")) {
            return false;
        }
        MEDDSCaps2 caps; // name guessed
        memset(&caps, 0, sizeof(caps));
        caps.dwCaps = DDSCAPS_BACKBUFFER;
        if (MEDXFailed(m_primary->GetAttachedSurface((LPDDSCAPS) &caps, &m_surface), "GetAttachedSurface")) {
            return false;
        }
    }
    else {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS;
        desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
        if (MEDXFailed(m_ddraw->CreateSurface((LPDDSURFACEDESC) &desc, &m_primary, NULL), "CreateSurface PrimaryBuffer")) {
            return false;
        }

        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
        desc.dwWidth = m_width;
        desc.dwHeight = m_height;
        desc.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_3DDEVICE;
        if (MEDXFailed(m_ddraw->CreateSurface((LPDDSURFACEDESC) &desc, &m_surface, NULL), "CreateSurface BackBuffer")) {
            return false;
        }

        LPDIRECTDRAWCLIPPER clipper; // name guessed
        if (MEDXFailed(m_ddraw->CreateClipper(0, &clipper, NULL), "CreateClipper")) {
            return false;
        }
        if (MEDXFailed(clipper->SetHWnd(0, m_hwnd), "SetHWnd")) {
            return false;
        }
        if (MEDXFailed(m_primary->SetClipper(clipper), "SetClipper")) {
            return false;
        }
        clipper->Release();
    }

    MEDDSCaps2 caps; // name guessed
    DWORD total;     // name guessed
    DWORD free;      // name guessed
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = DDSCAPS_VIDEOMEMORY;
    m_ddraw->GetAvailableVidMem((LPDDSCAPS) &caps, &total, &free);
    MEDebugPrint("DIRECTX: Total video memory: %d.\n", free);
    caps.dwCaps = DDSCAPS_TEXTURE;
    m_ddraw->GetAvailableVidMem((LPDDSCAPS) &caps, &total, &free);
    MEDebugPrint("DIRECTX: Total texture memory: %d.\n", free);
    return true;
}

// The device caps of DirectX 6 and 7 that the D3DCAPS.H of Visual C++ 6.0
// does not have; CreateDevice prints them.
#define D3DDEVCAPS_CANBLTSYSTONONLOCAL 0x00020000L
#define D3DDEVCAPS_HWRASTERIZATION 0x00080000L
#define D3DDEVCAPS_HWTRANSFORMANDLIGHT 0x00010000L
#define D3DDEVCAPS_SEPARATETEXTUREMEMORIES 0x00004000L
#define D3DTEXOPCAPS_ADD 0x00000040L
#define D3DTEXOPCAPS_ADDSIGNED 0x00000080L
#define D3DTEXOPCAPS_ADDSIGNED2X 0x00000100L
#define D3DTEXOPCAPS_ADDSMOOTH 0x00000400L
#define D3DTEXOPCAPS_BLENDCURRENTALPHA 0x00008000L
#define D3DTEXOPCAPS_BLENDDIFFUSEALPHA 0x00000800L
#define D3DTEXOPCAPS_BLENDFACTORALPHA 0x00002000L
#define D3DTEXOPCAPS_BLENDTEXTUREALPHA 0x00001000L
#define D3DTEXOPCAPS_BLENDTEXTUREALPHAPM 0x00004000L
#define D3DTEXOPCAPS_BUMPENVMAP 0x00200000L
#define D3DTEXOPCAPS_BUMPENVMAPLUMINANCE 0x00400000L
#define D3DTEXOPCAPS_DISABLE 0x00000001L
#define D3DTEXOPCAPS_DOTPRODUCT3 0x00800000L
#define D3DTEXOPCAPS_MODULATE 0x00000008L
#define D3DTEXOPCAPS_MODULATE2X 0x00000010L
#define D3DTEXOPCAPS_MODULATE4X 0x00000020L
#define D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR 0x00020000L
#define D3DTEXOPCAPS_MODULATECOLOR_ADDALPHA 0x00040000L
#define D3DTEXOPCAPS_MODULATEINVALPHA_ADDCOLOR 0x00080000L
#define D3DTEXOPCAPS_MODULATEINVCOLOR_ADDALPHA 0x00100000L
#define D3DTEXOPCAPS_PREMODULATE 0x00010000L
#define D3DTEXOPCAPS_SELECTARG1 0x00000002L
#define D3DTEXOPCAPS_SELECTARG2 0x00000004L
#define D3DTEXOPCAPS_SUBTRACT 0x00000200L
#define D3DPRASTERCAPS_TRANSLUCENTSORTINDEPENDENT 0x00080000L
#define D3DPRASTERCAPS_WBUFFER 0x00040000L
#define D3DPRASTERCAPS_WFOG 0x00100000L
#define D3DPRASTERCAPS_ZFOG 0x00200000L
#define D3DPTEXTURECAPS_ALPHAPALETTE 0x00000080L
#define D3DPTEXTURECAPS_COLORKEYBLEND 0x00001000L
#define D3DPTEXTURECAPS_CUBEMAP 0x00000800L
#define D3DPTEXTURECAPS_TEXREPEATNOTSCALEDBYSIZE 0x00000040L
#define D3DPTFILTERCAPS_MAGFAFLATCUBIC 0x08000000L
#define D3DPTFILTERCAPS_MAGFANISOTROPIC 0x04000000L
#define D3DPTFILTERCAPS_MAGFGAUSSIANCUBIC 0x10000000L
#define D3DPTFILTERCAPS_MAGFLINEAR 0x02000000L
#define D3DPTFILTERCAPS_MAGFPOINT 0x01000000L
#define D3DPTFILTERCAPS_MINFANISOTROPIC 0x00000400L
#define D3DPTFILTERCAPS_MINFLINEAR 0x00000200L
#define D3DPTFILTERCAPS_MINFPOINT 0x00000100L
#define D3DPTFILTERCAPS_MIPFLINEAR 0x00020000L
#define D3DPTFILTERCAPS_MIPFPOINT 0x00010000L

extern "C" const GUID IID_IDirect3D7;
extern "C" const GUID IID_IDirect3DRGBDevice;
extern "C" const GUID IID_IDirect3DHALDevice;
extern "C" const GUID IID_IDirect3DTnLHalDevice;

// Prints the name of p_cap when p_caps has it. name guessed
#define ME_PRINT_CAP(p_caps, p_cap) \
    if ((p_caps) & (p_cap)) { \
        MEDebugPrint(" " #p_cap); \
    }

// Makes the Direct3D device: the one p_device names, or else the first of a
// hardware device with transform and lighting, a hardware device and the
// software (RGB) device that works. Then it prints everything the device can
// do. name guessed
// FUNCTION: GRACHTEN 0x00490580
bool MED3D::CreateDevice(GUID* p_device)
{
    if (MEDXFailed(m_ddraw->QueryInterface(IID_IDirect3D7, (void**) &m_d3d), "QueryInterface IID_IDirect3D7")) {
        return false;
    }
    if (p_device != NULL && m_d3d->CreateDevice(*p_device, m_surface, &m_device) >= 0) {
        m_deviceGuid = *p_device;
    }
    else {
        m_deviceGuid = IID_IDirect3DTnLHalDevice;
        if (m_d3d->CreateDevice(m_deviceGuid, m_surface, &m_device) < 0) {
            m_deviceGuid = IID_IDirect3DHALDevice;
            if (m_d3d->CreateDevice(m_deviceGuid, m_surface, &m_device) < 0) {
                m_deviceGuid = IID_IDirect3DRGBDevice;
                if (MEDXFailed(m_d3d->CreateDevice(m_deviceGuid, m_surface, &m_device), "CreateDevice")) {
                    return false;
                }
            }
        }
    }
    m_device->GetCaps(&m_caps);
    m_videoTextures = m_deviceGuid != IID_IDirect3DRGBDevice;
    m_hardware = m_deviceGuid == IID_IDirect3DTnLHalDevice;

    MEDebugPrint("DIRECTX: Device caps:");
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_CANBLTSYSTONONLOCAL);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_CANRENDERAFTERFLIP);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_DRAWPRIMTLVERTEX);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_HWRASTERIZATION);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_HWTRANSFORMANDLIGHT);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_SEPARATETEXTUREMEMORIES);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_SORTDECREASINGZ);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_SORTEXACT);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_SORTINCREASINGZ);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_TEXTURENONLOCALVIDMEM);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_TEXTURESYSTEMMEMORY);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_TEXTUREVIDEOMEMORY);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_TLVERTEXSYSTEMMEMORY);
    ME_PRINT_CAP(m_caps.dwDevCaps, D3DDEVCAPS_TLVERTEXVIDEOMEMORY);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Render bit depth:");
    ME_PRINT_CAP(m_caps.dwDeviceRenderBitDepth, DDBD_8);
    ME_PRINT_CAP(m_caps.dwDeviceRenderBitDepth, DDBD_16);
    ME_PRINT_CAP(m_caps.dwDeviceRenderBitDepth, DDBD_24);
    ME_PRINT_CAP(m_caps.dwDeviceRenderBitDepth, DDBD_32);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Z-buffer bit depth:");
    ME_PRINT_CAP(m_caps.dwDeviceZBufferBitDepth, DDBD_8);
    ME_PRINT_CAP(m_caps.dwDeviceZBufferBitDepth, DDBD_16);
    ME_PRINT_CAP(m_caps.dwDeviceZBufferBitDepth, DDBD_24);
    ME_PRINT_CAP(m_caps.dwDeviceZBufferBitDepth, DDBD_32);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Minimal texture width: %d.\n", m_caps.dwMinTextureWidth);
    MEDebugPrint("DIRECTX: Minimal texture height: %d.\n", m_caps.dwMinTextureHeight);
    MEDebugPrint("DIRECTX: Maximum texture width: %d.\n", m_caps.dwMaxTextureWidth);
    MEDebugPrint("DIRECTX: Maximum texture height: %d.\n", m_caps.dwMaxTextureHeight);
    MEDebugPrint("DIRECTX: Maximum texture repeat: %d.\n", m_caps.dwMaxTextureRepeat);
    MEDebugPrint("DIRECTX: Maximum texture aspect: %d.\n", m_caps.dwMaxTextureAspectRatio);
    MEDebugPrint("DIRECTX: Texture operation caps:");
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_ADD);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_ADDSIGNED);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_ADDSIGNED2X);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_ADDSMOOTH);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_BLENDCURRENTALPHA);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_BLENDDIFFUSEALPHA);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_BLENDFACTORALPHA);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_BLENDTEXTUREALPHA);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_BLENDTEXTUREALPHAPM);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_BUMPENVMAP);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_BUMPENVMAPLUMINANCE);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_DISABLE);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_DOTPRODUCT3);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_MODULATE);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_MODULATE2X);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_MODULATE4X);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_MODULATECOLOR_ADDALPHA);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_MODULATEINVALPHA_ADDCOLOR);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_MODULATEINVCOLOR_ADDALPHA);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_PREMODULATE);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_SELECTARG1);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_SELECTARG2);
    ME_PRINT_CAP(m_caps.dwTextureOpCaps, D3DTEXOPCAPS_SUBTRACT);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Triangle misc caps:");
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwMiscCaps, D3DPMISCCAPS_CULLCCW);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwMiscCaps, D3DPMISCCAPS_CULLCW);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwMiscCaps, D3DPMISCCAPS_CULLNONE);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Triangle raster caps:");
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_ANISOTROPY);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_ANTIALIASEDGES);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_ANTIALIASSORTDEPENDENT);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_ANTIALIASSORTINDEPENDENT);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_DITHER);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_FOGRANGE);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_FOGTABLE);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_FOGVERTEX);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_MIPMAPLODBIAS);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_TRANSLUCENTSORTINDEPENDENT);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_WBUFFER);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_WFOG);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_ZBIAS);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_ZBUFFERLESSHSR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_ZFOG);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwRasterCaps, D3DPRASTERCAPS_ZTEST);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Triangle Z-buffer caps:");
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwZCmpCaps, D3DPCMPCAPS_ALWAYS);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwZCmpCaps, D3DPCMPCAPS_EQUAL);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwZCmpCaps, D3DPCMPCAPS_GREATER);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwZCmpCaps, D3DPCMPCAPS_GREATEREQUAL);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwZCmpCaps, D3DPCMPCAPS_LESS);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwZCmpCaps, D3DPCMPCAPS_LESSEQUAL);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwZCmpCaps, D3DPCMPCAPS_NEVER);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwZCmpCaps, D3DPCMPCAPS_NOTEQUAL);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Triangle src blend caps:");
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_BOTHINVSRCALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_BOTHSRCALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_DESTALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_DESTCOLOR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_INVDESTALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_INVDESTCOLOR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_INVSRCALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_INVSRCCOLOR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_ONE);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_SRCALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_SRCALPHASAT);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_SRCCOLOR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwSrcBlendCaps, D3DPBLENDCAPS_ZERO);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Triangle dest blend caps:");
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_BOTHINVSRCALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_BOTHSRCALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_DESTALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_DESTCOLOR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_INVDESTALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_INVDESTCOLOR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_INVSRCALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_INVSRCCOLOR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_ONE);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_SRCALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_SRCALPHASAT);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_SRCCOLOR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwDestBlendCaps, D3DPBLENDCAPS_ZERO);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Triangle alpha caps:");
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwAlphaCmpCaps, D3DPCMPCAPS_ALWAYS);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwAlphaCmpCaps, D3DPCMPCAPS_EQUAL);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwAlphaCmpCaps, D3DPCMPCAPS_GREATER);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwAlphaCmpCaps, D3DPCMPCAPS_GREATEREQUAL);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwAlphaCmpCaps, D3DPCMPCAPS_LESS);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwAlphaCmpCaps, D3DPCMPCAPS_LESSEQUAL);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwAlphaCmpCaps, D3DPCMPCAPS_NEVER);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwAlphaCmpCaps, D3DPCMPCAPS_NOTEQUAL);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Triangle texture caps:");
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureCaps, D3DPTEXTURECAPS_ALPHA);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureCaps, D3DPTEXTURECAPS_ALPHAPALETTE);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureCaps, D3DPTEXTURECAPS_COLORKEYBLEND);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureCaps, D3DPTEXTURECAPS_CUBEMAP);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureCaps, D3DPTEXTURECAPS_PERSPECTIVE);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureCaps, D3DPTEXTURECAPS_SQUAREONLY);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureCaps, D3DPTEXTURECAPS_TEXREPEATNOTSCALEDBYSIZE);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureCaps, D3DPTEXTURECAPS_TRANSPARENCY);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Triangle texture filter caps:");
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_LINEAR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_LINEARMIPLINEAR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_LINEARMIPNEAREST);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MIPLINEAR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MIPNEAREST);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_NEAREST);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MAGFAFLATCUBIC);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MAGFANISOTROPIC);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MAGFGAUSSIANCUBIC);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MAGFLINEAR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MAGFPOINT);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MINFANISOTROPIC);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MINFLINEAR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MINFPOINT);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MIPFLINEAR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureFilterCaps, D3DPTFILTERCAPS_MIPFPOINT);
    MEDebugPrint(".\n");
    MEDebugPrint("DIRECTX: Triangle texture addressing mode caps:");
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureAddressCaps, D3DPTADDRESSCAPS_BORDER);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureAddressCaps, D3DPTADDRESSCAPS_CLAMP);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureAddressCaps, D3DPTADDRESSCAPS_INDEPENDENTUV);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureAddressCaps, D3DPTADDRESSCAPS_MIRROR);
    ME_PRINT_CAP(m_caps.dpcTriCaps.dwTextureAddressCaps, D3DPTADDRESSCAPS_WRAP);
    MEDebugPrint(".\n");
    return true;
}

HRESULT CALLBACK MEFindZBufferFormat(DDPIXELFORMAT* p_format, void* p_context);

// FUNCTION: GRACHTEN 0x00491560
bool MED3D::CreateZBuffer()
{
    MEDDSurfaceDesc2 desc; // name guessed
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    if (m_videoTextures) {
        desc.ddsCaps.dwCaps = DDSCAPS_VIDEOMEMORY;
    }
    else {
        desc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY;
    }
    desc.ddsCaps.dwCaps |= DDSCAPS_ZBUFFER;
    desc.ddpfPixelFormat.dwZBufferBitDepth = m_bitDepth;
    desc.dwWidth = m_width;
    desc.dwHeight = m_height;
    if (m_d3d->EnumZBufferFormats(m_deviceGuid, MEFindZBufferFormat, &desc.ddpfPixelFormat) < 0 ||
        desc.ddpfPixelFormat.dwSize != sizeof(DDPIXELFORMAT)) {
        desc.ddpfPixelFormat.dwZBufferBitDepth = 16;
        if (MEDXFailed(m_d3d->EnumZBufferFormats(m_deviceGuid, MEFindZBufferFormat, &desc.ddpfPixelFormat), "EnumZBufferFormats")) {
            return false;
        }
        if (desc.ddpfPixelFormat.dwSize != sizeof(DDPIXELFORMAT)) {
            MEDebugPrint("DIRECTX: Z-Buffer enumeration failed.\n");
            return false;
        }
    }

    if (MEDXFailed(m_ddraw->CreateSurface((LPDDSURFACEDESC) &desc, &m_zbuffer, NULL), "Creating Z-Buffer Surface")) {
        return false;
    }
    if (MEDXFailed(m_surface->AddAttachedSurface(m_zbuffer), "Attaching Z-Buffer")) {
        return false;
    }
    if (MEDXFailed(m_device->SetRenderTarget(m_surface, 0), "SetRenderTarget")) {
        return false;
    }
    return true;
}

// Pixel format flags of DirectDraw 6 and later, which the DDRAW.H of Visual
// C++ 6.0 does not have.
#define ME_DDPF_LUMINANCE 0x00020000
#define ME_DDPF_BUMPLUMINANCE 0x00040000
#define ME_DDPF_BUMPDUDV 0x00080000

// Callbacks for EnumZBufferFormats and EnumTextureFormats: each copies a
// suitable format into p_context. Returning DDENUMRET_CANCEL stops the search.

// FUNCTION: GRACHTEN 0x00491710
HRESULT CALLBACK MEFindZBufferFormat(DDPIXELFORMAT* p_format, void* p_context) // name guessed: one of the depth the context asks for
{
    if (p_format->dwFlags == DDPF_ZBUFFER && p_format->dwZBufferBitDepth == ((DDPIXELFORMAT*) p_context)->dwZBufferBitDepth) {
        *(DDPIXELFORMAT*) p_context = *p_format;
        return DDENUMRET_CANCEL;
    }
    return DDENUMRET_OK;
}

HRESULT CALLBACK MEFindPalettedFormat(DDPIXELFORMAT* p_format, void* p_context);
HRESULT CALLBACK MEFind16BitFormat(DDPIXELFORMAT* p_format, void* p_context);
HRESULT CALLBACK MEFind16BitAlphaFormat(DDPIXELFORMAT* p_format, void* p_context);
HRESULT CALLBACK MEFind24BitFormat(DDPIXELFORMAT* p_format, void* p_context);
HRESULT CALLBACK MEFind32BitAlphaFormat(DDPIXELFORMAT* p_format, void* p_context);

// FUNCTION: GRACHTEN 0x00491750
bool MED3D::FindTextureFormats()
{
    m_device->EnumTextureFormats(MEFindPalettedFormat, &m_rgb8);
    m_device->EnumTextureFormats(MEFind16BitFormat, &m_rgb16);
    m_device->EnumTextureFormats(MEFind16BitAlphaFormat, &m_rgba16);
    m_device->EnumTextureFormats(MEFind24BitFormat, &m_rgb32);
    m_device->EnumTextureFormats(MEFind32BitAlphaFormat, &m_rgba32);

    if (m_rgb16.dwSize <= 0) {
        MEDebugPrint("DIRECTX: No RGB16 texture mode found.\n");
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
        MEDebugPrint("DIRECTX: No RGB8 texture mode found.\n");
        m_rgb8 = m_rgb16;
    }
    if (m_rgba16.dwSize <= 0) {
        MEDebugPrint("DIRECTX: No RGBA16 texture mode found.\n");
        if (m_rgba32.dwSize == sizeof(DDPIXELFORMAT)) {
            m_rgba16 = m_rgba32;
        }
        else {
            m_rgba16 = m_rgb16;
        }
    }
    if (m_rgb32.dwSize <= 0) {
        MEDebugPrint("DIRECTX: No RGB32 texture mode found.\n");
        m_rgb32 = m_rgb16;
    }
    if (m_rgba32.dwSize <= 0) {
        MEDebugPrint("DIRECTX: No RGBA32 texture mode found.\n");
        m_rgba32 = m_rgba16;
    }

    MEDebugPrint("DIRECTX: RGB8 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgb8.dwRBitMask, m_rgb8.dwGBitMask, m_rgb8.dwBBitMask, m_rgb8.dwRGBAlphaBitMask);
    MEDebugPrint("DIRECTX: RGB16 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgb16.dwRBitMask, m_rgb16.dwGBitMask, m_rgb16.dwBBitMask, m_rgb16.dwRGBAlphaBitMask);
    MEDebugPrint("DIRECTX: RGBA16 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgba16.dwRBitMask, m_rgba16.dwGBitMask, m_rgba16.dwBBitMask, m_rgba16.dwRGBAlphaBitMask);
    MEDebugPrint("DIRECTX: RGB32 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgb32.dwRBitMask, m_rgb32.dwGBitMask, m_rgb32.dwBBitMask, m_rgb32.dwRGBAlphaBitMask);
    MEDebugPrint("DIRECTX: RGBA32 -> R: %08x, G: %08x, B: %08x, A: %08x\n", m_rgba32.dwRBitMask, m_rgba32.dwGBitMask, m_rgba32.dwBBitMask, m_rgba32.dwRGBAlphaBitMask);

    m_maxTextureWidth = m_caps.dwMaxTextureWidth;
    m_maxTextureHeight = m_caps.dwMaxTextureHeight;
    return true;
}

// FUNCTION: GRACHTEN 0x004919b0
HRESULT CALLBACK MEFindPalettedFormat(DDPIXELFORMAT* p_format, void* p_context) // name guessed: 8 bits with a palette
{
    if (!p_format || !p_context) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & DDPF_ALPHAPIXELS) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_BUMPLUMINANCE | ME_DDPF_BUMPDUDV)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_LUMINANCE | DDPF_ALPHA)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_format->dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (!(p_format->dwFlags & DDPF_PALETTEINDEXED8)) {
        return DDENUMRET_OK;
    }
    *(DDPIXELFORMAT*) p_context = *p_format;
    return DDENUMRET_CANCEL;
}

// FUNCTION: GRACHTEN 0x00491a00
HRESULT CALLBACK MEFind16BitFormat(DDPIXELFORMAT* p_format, void* p_context) // name guessed: RGB without alpha, 16 bits if there is one
{
    if (!p_format || !p_context) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & DDPF_ALPHAPIXELS) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_BUMPLUMINANCE | ME_DDPF_BUMPDUDV)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_LUMINANCE | DDPF_ALPHA)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_format->dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & DDPF_PALETTEINDEXED8) {
        return DDENUMRET_OK;
    }
    *(DDPIXELFORMAT*) p_context = *p_format;
    return p_format->dwRGBBitCount != 16;
}

// FUNCTION: GRACHTEN 0x00491a60
HRESULT CALLBACK MEFind16BitAlphaFormat(DDPIXELFORMAT* p_format, void* p_context) // name guessed: RGB with more than one alpha bit, 16 bits if there is one
{
    if (!p_format || !p_context) {
        return DDENUMRET_OK;
    }
    if (!(p_format->dwFlags & DDPF_ALPHAPIXELS)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_BUMPLUMINANCE | ME_DDPF_BUMPDUDV)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_LUMINANCE | DDPF_ALPHA)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_format->dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & DDPF_PALETTEINDEXED8) {
        return DDENUMRET_OK;
    }
    if (MECountBits(p_format->dwRGBAlphaBitMask) > 1 && p_format->dwRGBBitCount == 16) {
        *(DDPIXELFORMAT*) p_context = *p_format;
        return DDENUMRET_CANCEL;
    }
    if (((DDPIXELFORMAT*) p_context)->dwRGBBitCount != 16) {
        *(DDPIXELFORMAT*) p_context = *p_format;
    }
    return DDENUMRET_OK;
}

// FUNCTION: GRACHTEN 0x00491ae0
HRESULT CALLBACK MEFind24BitFormat(DDPIXELFORMAT* p_format, void* p_context) // name guessed: RGB without alpha, 24 bits or more
{
    if (!p_format || !p_context) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & DDPF_ALPHAPIXELS) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_BUMPLUMINANCE | ME_DDPF_BUMPDUDV)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_LUMINANCE | DDPF_ALPHA)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_format->dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & DDPF_PALETTEINDEXED8) {
        return DDENUMRET_OK;
    }
    if (p_format->dwRGBBitCount < 24) {
        return DDENUMRET_OK;
    }
    *(DDPIXELFORMAT*) p_context = *p_format;
    return DDENUMRET_CANCEL;
}

// FUNCTION: GRACHTEN 0x00491b40
HRESULT CALLBACK MEFind32BitAlphaFormat(DDPIXELFORMAT* p_format, void* p_context) // name guessed: 32 bits with alpha, 8 alpha bits if there is one
{
    if (!p_format || !p_context) {
        return DDENUMRET_OK;
    }
    if (!(p_format->dwFlags & DDPF_ALPHAPIXELS)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_BUMPLUMINANCE | ME_DDPF_BUMPDUDV)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (ME_DDPF_LUMINANCE | DDPF_ALPHA)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & (DDPF_YUV | DDPF_FOURCC)) {
        return DDENUMRET_OK;
    }
    if (!(p_format->dwFlags & DDPF_RGB)) {
        return DDENUMRET_OK;
    }
    if (p_format->dwFlags & DDPF_PALETTEINDEXED8) {
        return DDENUMRET_OK;
    }
    if (p_format->dwRGBBitCount != 32) {
        return DDENUMRET_OK;
    }
    if (MECountBits(p_format->dwRGBAlphaBitMask) == 8) {
        *(DDPIXELFORMAT*) p_context = *p_format;
        return DDENUMRET_CANCEL;
    }
    *(DDPIXELFORMAT*) p_context = *p_format;
    return DDENUMRET_OK;
}

// The render and texture stage states the constructor starts with, and
// warnings in the log for what the device can't do. names guessed
// FUNCTION: GRACHTEN 0x00491bb0
void MED3D::SetDefaultStates()
{
    m_device->SetRenderState(0x88, 1); // D3DRENDERSTATE_CLIPPING
    m_device->SetRenderState(0x8a, 0); // D3DRENDERSTATE_EXTENTS
    m_device->SetRenderState(0x98, 0); // D3DRENDERSTATE_CLIPPLANEENABLE
    m_device->SetRenderState(0x34, 0); // D3DRENDERSTATE_STENCILENABLE
    m_device->SetRenderState(9, 2);    // D3DRENDERSTATE_SHADEMODE: D3DSHADE_GOURAUD
    m_device->SetRenderState(8, 3);    // D3DRENDERSTATE_FILLMODE: D3DFILL_SOLID
    m_device->SetRenderState(0x21, 0); // D3DRENDERSTATE_STIPPLEDALPHA
    m_device->SetRenderState(0x8d, 1); // D3DRENDERSTATE_COLORVERTEX
    if (m_caps.dpcTriCaps.dwRasterCaps & 1) {
        m_device->SetRenderState(0x1a, 1); // D3DRENDERSTATE_DITHERENABLE
    }
    else {
        m_device->SetRenderState(0x1a, 0);
    }
    m_device->SetRenderState(2, 0);    // D3DRENDERSTATE_ANTIALIAS
    m_device->SetRenderState(0x28, 0); // D3DRENDERSTATE_EDGEANTIALIAS
    m_device->SetRenderState(0x97, 0); // D3DRENDERSTATE_VERTEXBLEND
    m_device->SetRenderState(0x89, 0); // D3DRENDERSTATE_LIGHTING
    m_device->SetRenderState(0x1c, 0); // D3DRENDERSTATE_FOGENABLE
    m_device->SetRenderState(0x23, 0); // D3DRENDERSTATE_FOGTABLEMODE
    m_device->SetRenderState(0x30, 0); // D3DRENDERSTATE_RANGEFOGENABLE
    m_device->SetRenderState(0x16, 3); // D3DRENDERSTATE_CULLMODE: D3DCULL_CCW
    if (!HasAlphaTest()) {
        MEDebugPrint("DIRECTX: No alpha test supported, using color keying instead.\n");
    }
    m_device->SetRenderState(0x0f, HasAlphaTest() ? 1 : 0); // D3DRENDERSTATE_ALPHATESTENABLE
    m_device->SetRenderState(0x19, 8);            // D3DRENDERSTATE_ALPHAFUNC: D3DCMP_ALWAYS
    if (!HasAlphaTest() && !(bool) ((m_caps.dwDevCaps >> 10) & 1)) {
        MEDebugPrint("DIRECTX: Color keying and alpha test not supported, things will look really weird.\n");
    }
    m_device->SetRenderState(0x90, 0); // D3DRENDERSTATE_COLORKEYBLENDENABLE
    m_device->SetRenderState(0x29, 0); // D3DRENDERSTATE_COLORKEYENABLE
    m_device->SetRenderState(0x1b, 1); // D3DRENDERSTATE_ALPHABLENDENABLE
    m_device->SetRenderState(0x2f, 0); // D3DRENDERSTATE_ZBIAS
    if (!m_zbuffer) {
        m_device->SetRenderState(7, 0); // D3DRENDERSTATE_ZENABLE: off
    }
    else if (m_caps.dpcTriCaps.dwRasterCaps & 0x40000) {
        m_device->SetRenderState(7, 2); // D3DZB_USEW
    }
    else {
        m_device->SetRenderState(7, 1); // D3DZB_TRUE
    }
    if (m_caps.dpcTriCaps.dwTextureFilterCaps & 0x4000000) {
        m_device->SetTextureStageState(0, 0x10, 5); // D3DTSS_MAGFILTER: anisotropic
    }
    else if (m_caps.dpcTriCaps.dwTextureFilterCaps & 0x2000000) {
        m_device->SetTextureStageState(0, 0x10, 2); // linear
    }
    else {
        m_device->SetTextureStageState(0, 0x10, 1); // point
    }
    if (m_caps.dpcTriCaps.dwTextureFilterCaps & 0x400) {
        m_device->SetTextureStageState(0, 0x11, 3); // D3DTSS_MINFILTER: anisotropic
    }
    else if (m_caps.dpcTriCaps.dwTextureFilterCaps & 0x200) {
        m_device->SetTextureStageState(0, 0x11, 2); // linear
    }
    else {
        m_device->SetTextureStageState(0, 0x11, 1); // point
    }
    if (m_caps.dpcTriCaps.dwTextureFilterCaps & 0x20) {
        m_device->SetTextureStageState(0, 0x12, 3); // D3DTSS_MIPFILTER: linear
    }
    else {
        m_device->SetTextureStageState(0, 0x12, 2); // point
    }
    m_device->SetTextureStageState(0, 0x0c, 1); // D3DTSS_ADDRESS: D3DTADDRESS_WRAP
    m_device->SetTextureStageState(1, 1, 1);    // D3DTSS_COLOROP: D3DTOP_DISABLE, stages 1 to 7
    m_device->SetTextureStageState(2, 1, 1);
    m_device->SetTextureStageState(3, 1, 1);
    m_device->SetTextureStageState(4, 1, 1);
    m_device->SetTextureStageState(5, 1, 1);
    m_device->SetTextureStageState(6, 1, 1);
    m_device->SetTextureStageState(7, 1, 1);
    if (!(m_caps.dpcTriCaps.dwTextureCaps & 1)) {
        MEDebugPrint("DIRECTX: Perspective correct texturing not supported, things will look really weird.\n");
    }
    m_device->SetRenderState(4, 1); // D3DRENDERSTATE_TEXTUREPERSPECTIVE
    if (m_caps.dpcTriCaps.dwTextureCaps & 0x20) {
        MEDebugPrint("DIRECTX: Device accepts only square textures, scaling textures, things will look less good.\n");
    }
}

// FUNCTION: GRACHTEN 0x00491f80
bool MED3D::RestoreSurfaces()
{
    MEDebugPrint("DIRECTX: Resources lost, restoring everything.\n");
    ShowWindow(m_hwnd, SW_SHOWNORMAL);
    HWND hwnd = m_hwnd; // name guessed
    DWORD flags = m_windowed ? DDSCL_NORMAL : DDSCL_FULLSCREEN | DDSCL_EXCLUSIVE;
    HRESULT result = m_ddraw->SetCooperativeLevel(hwnd, flags | DDSCL_ALLOWREBOOT);
    if (MEDXFailed(result, "SetCooperativeLevel")) {
        return false;
    }
    if (!m_windowed) {
        result = m_ddraw->SetDisplayMode(m_width, m_height, m_bitDepth, 0, 0);
        if (MEDXFailed(result, "SetDisplayMode")) {
            return false;
        }
    }
    MEReleaseAllTextures();
    result = m_ddraw->RestoreAllSurfaces();
    if (MEDXFailed(result, "RestoreAllSurfaces")) {
        return false;
    }
    MELoadAllTextures();
    return true;
}

// FUNCTION: GRACHTEN 0x00492070
METexture* MED3D::CreateTexture()
{
    return new MED3DTexture(this);
}

// FUNCTION: GRACHTEN 0x004920d0
MEVertexBuffer* MED3D::CreateVertexBuffer(int p_count)
{
    return new MED3DVertexBuffer(this, p_count);
}

// FUNCTION: GRACHTEN 0x00492140
void MED3D::Disable8BitTextures()
{
    m_rgb8 = m_rgb16;
}

// FUNCTION: GRACHTEN 0x00492160
void MED3D::SetViewport(const RECT* p_viewport)
{
    ME3DAPI::SetViewport(p_viewport);
    MED3DViewport viewport;
    viewport.m_x = m_viewport.left;
    viewport.m_y = m_viewport.top;
    viewport.m_width = m_viewport.right - m_viewport.left;
    viewport.m_height = m_viewport.bottom - m_viewport.top;
    viewport.m_minZ = 0.0f;
    viewport.m_maxZ = 1.0f;
    MEDXFailed(m_device->SetViewport(&viewport), "SetViewPort");
}

// FUNCTION: GRACHTEN 0x004921e0
void MED3D::ToD3DMatrix(const METransform& p_transform, float* p_matrix)
{
    D3DMATRIX matrix(
        p_transform.Get(0, 0), p_transform.Get(1, 0), p_transform.Get(2, 0), 0.0f,
        p_transform.Get(0, 1), p_transform.Get(1, 1), p_transform.Get(2, 1), 0.0f,
        p_transform.Get(0, 2), p_transform.Get(1, 2), p_transform.Get(2, 2), 0.0f,
        p_transform.Get(0, 3), p_transform.Get(1, 3), p_transform.Get(2, 3), 1.0f
    );
    *(D3DMATRIX*) p_matrix = matrix;
}

// FUNCTION: GRACHTEN 0x00492280
void MED3D::SetPerspective(float p_near, float p_far, float p_fovX)
{
    ME3DAPI::SetPerspective(p_near, p_far, p_fovX);
    float q = p_far / (p_far - p_near);
    float matrix[4][4];
    matrix[0][0] = 1.0 / tan(m_fovX * 0.5f);
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = 1.0 / tan(m_fovY * 0.5f);
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    matrix[2][2] = q;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = -q * p_near;
    matrix[3][3] = 0.0f;
    matrix[2][3] = 1.0f;
    m_device->SetTransform(3, &matrix[0][0]); // D3DTRANSFORMSTATE_PROJECTION
}

// FUNCTION: GRACHTEN 0x00492360
void MED3D::SetOrthographic(float p_near, float p_far, float p_halfWidth)
{
    ME3DAPI::SetOrthographic(p_near, p_far, p_halfWidth);
    float matrix[4][4];
    matrix[0][0] = 1.0f / m_halfWidth;
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = 0.0f;
    matrix[1][0] = 0.0f;
    matrix[1][1] = 1.0f / m_halfHeight;
    matrix[1][2] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    float depth = p_far - p_near;
    matrix[2][2] = 1.0f / depth;
    matrix[2][3] = 0.0f;
    matrix[3][0] = 0.0f;
    matrix[3][1] = 0.0f;
    matrix[3][2] = -(p_near / depth);
    matrix[3][3] = 1.0f;
    m_device->SetTransform(3, &matrix[0][0]);
}

// FUNCTION: GRACHTEN 0x00492440
void MED3D::SetViewTransform(const METransform& p_view)
{
    SetView(p_view);
    float matrix[16];
    ToD3DMatrix(p_view, matrix);
    m_device->SetTransform(2, matrix); // D3DTRANSFORMSTATE_VIEW
}

// FUNCTION: GRACHTEN 0x004924d0
void MED3D::SetModelTransform(const METransform& p_transform)
{
    ME3DAPI::SetModelTransform(p_transform);
    float matrix[16];
    ToD3DMatrix(p_transform, matrix);
    m_device->SetTransform(1, matrix); // D3DTRANSFORMSTATE_WORLD
}

// FUNCTION: GRACHTEN 0x00492530
void MED3D::ClearDepth()
{
    if (m_zbuffer) {
        RECT rect;
        rect.left = m_viewport.left;
        rect.top = m_viewport.top;
        rect.right = m_viewport.right;
        rect.bottom = m_viewport.bottom;
        MEDXFailed(m_device->Clear(1, &rect, 2, 0, 1.0f, 0), "Clearing Z-Buffer"); // D3DCLEAR_ZBUFFER
    }
}

// FUNCTION: GRACHTEN 0x004925a0
void MED3D::Clear(const MEColor& p_color)
{
    if (m_surface) {
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = m_width;
        rect.bottom = m_height;
        DWORD color = *(const DWORD*) &p_color;
        // D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER
        MEDXFailed(m_device->Clear(1, &rect, 3, color, 1.0f, 0), "Clearing Screen");
    }
}

// FUNCTION: GRACHTEN 0x00492620
void MED3D::ClearViewport(const MEColor& p_color)
{
    if (m_surface) {
        RECT rect;
        rect.left = m_viewport.left;
        rect.top = m_viewport.top;
        rect.right = m_viewport.right;
        rect.bottom = m_viewport.bottom;
        DWORD color = *(const DWORD*) &p_color;
        // D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER
        MEDXFailed(m_device->Clear(1, &rect, 3, color, 1.0f, 0), "Clearing Viewport");
    }
}

// FUNCTION: GRACHTEN 0x004926a0
bool MED3D::SetDialogMode(bool p_on)
{
    if (m_windowed) {
        return true;
    }
    if (p_on) {
        MEDXFailed(m_ddraw->FlipToGDISurface(), "FlipToGDISurface");
        return true;
    }
    return RestoreSurfaces();
}

// FUNCTION: GRACHTEN 0x00492700
bool MED3D::BeginScene()
{
    ME3DAPI::BeginScene();
    if (FAILED(m_device->BeginScene())) {
        if (!RestoreSurfaces()) {
            return false;
        }
        if (MEDXFailed(m_device->BeginScene(), "BeginScene")) {
            return false;
        }
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00492760
bool MED3D::EndScene()
{
    ME3DAPI::EndScene();
    return !MEDXFailed(m_device->EndScene(), "EndScene");
}

// FUNCTION: GRACHTEN 0x004927c0
void MED3D::Flip()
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
            MEDXFailed(m_primary->Blt(&target, m_surface, &source, DDBLT_WAIT, NULL), "Blitting BackBuffer to PrimaryBuffer");
        }
    }
    else {
        if (FAILED(m_primary->Flip(NULL, DDFLIP_WAIT))) {
            RestoreSurfaces();
            MEDXFailed(m_primary->Flip(NULL, DDFLIP_WAIT), "Flip");
        }
    }
}

// FUNCTION: GRACHTEN 0x00492970
void MED3D::DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    m_device->DrawIndexedPrimitiveVB(
        2, // D3DPT_LINELIST
        ((MED3DVertexBuffer*) p_buffer)->m_buffer,
        p_firstVertex,
        p_vertexCount,
        p_list->m_indices + p_firstIndex,
        p_indexCount,
        0
    );
}

// FUNCTION: GRACHTEN 0x004929b0
void MED3D::DrawTriangles(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
    m_device->DrawIndexedPrimitiveVB(
        4, // D3DPT_TRIANGLELIST
        ((MED3DVertexBuffer*) p_buffer)->m_buffer,
        p_firstVertex,
        p_vertexCount,
        p_list->m_indices + p_firstIndex,
        p_indexCount,
        0
    );
}

// Prints a failed DirectX call. Probably a static function of this file in
// the original (medx5.cpp has its own copy); it is not static here because
// nothing in our source calls it yet. Name guessed.
// FUNCTION: GRACHTEN 0x004929f0
bool MED3DCheckResult(HRESULT p_result, const char* p_function)
{
    if (p_result == DD_OK) {
        return false;
    }
    MEDebugPrint("DIRECTX: Error %x in %s: %s\n", p_result, p_function, MEGetDirectXErrorText(p_result));
    return true;
}

// FUNCTION: GRACHTEN 0x00492a20
void MED3D::SetTexture(METexture* p_texture)
{
    if (p_texture) {
        m_device->SetTexture(0, static_cast<MED3DTexture*>(p_texture)->m_handle);
    }
    else {
        m_device->SetTexture(0, 0);
    }
}

// FUNCTION: GRACHTEN 0x00492a60
void MED3D::SetDepthMode(bool p_test, bool p_write)
{
    m_device->SetRenderState(0x17, p_test ? 4 : 8); // D3DRENDERSTATE_ZFUNC: D3DCMP_LESSEQUAL or D3DCMP_ALWAYS
    m_device->SetRenderState(0x0e, p_write);         // D3DRENDERSTATE_ZWRITEENABLE
}

// FUNCTION: GRACHTEN 0x00492aa0
void MED3D::SetBlendMode(int p_mode)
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

// FUNCTION: GRACHTEN 0x00492b20
void MED3D::SetCullMode(int p_mode)
{
    // D3DRENDERSTATE_CULLMODE: D3DCULL_NONE, D3DCULL_CCW, D3DCULL_CW
    switch (p_mode) {
    case 0:
        m_device->SetRenderState(0x16, 1);
        break;
    case 1:
        m_device->SetRenderState(0x16, 3);
        break;
    case 2:
        m_device->SetRenderState(0x16, 2);
        break;
    }
}

// FUNCTION: GRACHTEN 0x00492b70
void MED3D::SetAlphaTest(bool p_on, float p_ref)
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
        else if ((bool) ((m_caps.dwDevCaps >> 10) & 1)) {
            m_device->SetRenderState(0x29, TRUE); // D3DRENDERSTATE_COLORKEYENABLE
        }
    }
    else {
        if (HasAlphaTest()) {
            m_device->SetRenderState(0x19, 8); // D3DRENDERSTATE_ALPHAFUNC: D3DCMP_ALWAYS
        }
        else if ((bool) ((m_caps.dwDevCaps >> 10) & 1)) {
            m_device->SetRenderState(0x29, FALSE); // D3DRENDERSTATE_COLORKEYENABLE
        }
    }
}

// FUNCTION: GRACHTEN 0x00492c60
void MED3D::ApplyFog(const MEFog& p_fog)
{
    if (p_fog.m_mode) {
        float start = (m_far - m_near) * p_fog.m_start + m_near;
        float end = (m_far - m_near) * p_fog.m_end + m_near;
        float density = p_fog.m_density;
        switch (p_fog.m_mode) {
        case 1:
            m_device->SetRenderState(0x8c, 3); // D3DRENDERSTATE_FOGVERTEXMODE: D3DFOG_LINEAR
            break;
        case 2:
            m_device->SetRenderState(0x8c, 1); // D3DFOG_EXP
            break;
        case 3:
            m_device->SetRenderState(0x8c, 2); // D3DFOG_EXP2
            break;
        }
        m_device->SetRenderState(0x24, *(DWORD*) &start);   // D3DRENDERSTATE_FOGSTART
        m_device->SetRenderState(0x25, *(DWORD*) &end);     // D3DRENDERSTATE_FOGEND
        m_device->SetRenderState(0x26, *(DWORD*) &density); // D3DRENDERSTATE_FOGDENSITY
        m_device->SetRenderState(0x22, *(DWORD*) &p_fog.m_color); // D3DRENDERSTATE_FOGCOLOR
        m_device->SetRenderState(0x1c, TRUE); // D3DRENDERSTATE_FOGENABLE
    }
    else {
        m_device->SetRenderState(0x1c, FALSE);
    }
}
