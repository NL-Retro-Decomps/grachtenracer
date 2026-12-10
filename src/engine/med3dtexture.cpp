#include "engine/me3dapi.h"
#include "engine/megl.h"
#include "engine/medx5.h"
#include "engine/meimage.h"
#include "engine/memath.h"

#include <d3d.h>

extern MEColor g_unk0x522d50;
bool MEDX5CheckResult(HRESULT p_result, const char* p_function);
bool MED3DCheckResult(HRESULT p_result, const char* p_function);

// FUNCTION: GRACHTEN 0x004af870
MED3DTexture::MED3DTexture(MED3D* p_api)
{
    m_handle = 0;
    m_api = p_api;
}

// FUNCTION: GRACHTEN 0x004af8c0
MED3DTexture::~MED3DTexture()
{
    if (m_handle) {
        ((IUnknown*) m_handle)->Release(); // the handle is a Direct3D object here
        m_handle = 0;
    }
}

// 99.7%: the only difference is reccmp's reading of DDSCAPS_TEXTURE |
// DDSCAPS_MIPMAP (0x00401000): that number is also the address of the first
// function in both exes, which it names differently on each side.
// FUNCTION: GRACHTEN 0x004af920
bool MED3DTexture::VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options)
{
    m_unk0x10 = 0;
    int levels; // name guessed
    if (p_options.m_mipmaps) {
        levels = p_images.size();
    }
    else {
        levels = 1;
    }
    m_unk0x08 = p_images[0]->m_width;
    m_unk0x0c = p_images[0]->m_height;
    if (m_api->m_caps.dpcTriCaps.dwTextureCaps & 0x20) {
        if (m_unk0x08 > m_unk0x0c) {
            m_unk0x0c = m_unk0x08;
        }
        else {
            m_unk0x08 = m_unk0x0c;
        }
    }
    if (m_api->m_caps.dwMinTextureWidth > m_unk0x08) {
        m_unk0x08 = m_api->m_caps.dwMinTextureWidth;
    }
    if (m_api->m_caps.dwMinTextureHeight > m_unk0x0c) {
        m_unk0x0c = m_api->m_caps.dwMinTextureHeight;
    }

    MEDDSurfaceDesc2 desc; // name guessed
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = (levels > 1 ? DDSD_MIPMAPCOUNT : 0) | 0x100000 | DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    desc.ddsCaps.dwCaps = (m_api->m_videoTextures ? 0 : DDSCAPS_SYSTEMMEMORY) |
                          (levels > 1 ? DDSCAPS_MIPMAP | DDSCAPS_COMPLEX : 0) | DDSCAPS_TEXTURE;
    desc.ddsCaps.dwCaps2 = m_api->m_videoTextures ? 0x20000 : 0;
    desc.dwWidth = m_unk0x08;
    desc.dwHeight = m_unk0x0c;
    desc.dwMipMapCount = levels;
    if (p_options.m_colorKey && !m_api->VTable0x60()) {
        desc.ddpfPixelFormat = m_api->m_rgb16;
        desc.dwFlags |= DDSD_CKSRCBLT;
    }
    else if (p_images[0]->m_hasAlpha) {
        desc.ddpfPixelFormat = m_api->m_rgba16;
    }
    else if (p_images[0]->m_indices) {
        desc.ddpfPixelFormat = m_api->m_rgb8;
    }
    else {
        desc.ddpfPixelFormat = m_api->m_rgb16;
    }

    // How far each channel is cut down and where it goes. names guessed
    int redLoss = 8 - MECountBits(desc.ddpfPixelFormat.dwRBitMask);
    int redShift = MELowestBit(desc.ddpfPixelFormat.dwRBitMask);
    int greenLoss = 8 - MECountBits(desc.ddpfPixelFormat.dwGBitMask);
    int greenShift = MELowestBit(desc.ddpfPixelFormat.dwGBitMask);
    int blueLoss = 8 - MECountBits(desc.ddpfPixelFormat.dwBBitMask);
    int blueShift = MELowestBit(desc.ddpfPixelFormat.dwBBitMask);
    int alphaLoss = 8 - MECountBits(desc.ddpfPixelFormat.dwRGBAlphaBitMask);
    int alphaShift = MELowestBit(desc.ddpfPixelFormat.dwRGBAlphaBitMask);

    DWORD key = ((g_unk0x522d50.m_alpha >> alphaLoss) << alphaShift) + ((g_unk0x522d50.m_blue >> blueLoss) << blueShift) +
                ((g_unk0x522d50.m_green >> greenLoss) << greenShift) +
                ((g_unk0x522d50.m_red >> redLoss) << redShift); // name guessed
    desc.ddckCKSrcBlt.dwColorSpaceLowValue = key;
    desc.ddckCKSrcBlt.dwColorSpaceHighValue = key;

    if (m_api->m_ddraw->CreateSurface((LPDDSURFACEDESC) &desc, (LPDIRECTDRAWSURFACE*) &m_handle, NULL) < 0) {
        return false;
    }

    LPDIRECTDRAWPALETTE palette = NULL; // name guessed
    if (desc.ddpfPixelFormat.dwRGBBitCount == 8) {
        PALETTEENTRY entries[256]; // name guessed
        for (int i = 0; i < 256; i++) {
            MEColor color = p_images[0]->m_palette[(BYTE) i]; // name guessed
            entries[i].peRed = color.m_red;
            entries[i].peGreen = color.m_green;
            entries[i].peBlue = color.m_blue;
            entries[i].peFlags = 0;
        }
        m_api->m_ddraw->CreatePalette(DDPCAPS_8BIT | DDPCAPS_ALLOW256, entries, &palette, NULL);
    }

    LPDIRECTDRAWSURFACE surface = (LPDIRECTDRAWSURFACE) m_handle; // name guessed
    for (int level = 0; level < levels; level++) {
        if (palette) {
            surface->SetPalette(palette);
        }
        if (!CopyLevel(p_images[level], level, surface)) {
            return false;
        }
        MEDDSCaps2 caps; // name guessed
        memset(&caps, 0, sizeof(caps));
        caps.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_MIPMAP;
        if (surface->GetAttachedSurface((LPDDSCAPS) &caps, &surface) >= 0) {
            surface->Release();
        }
    }
    if (palette) {
        palette->Release();
    }
    return true;
}

// FUNCTION: GRACHTEN 0x004afd10
bool MED3DTexture::CopyLevel(MEImage* p_image, int p_level, IDirectDrawSurface* p_surface)
{
    MEDDSurfaceDesc2 desc; // name guessed
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.ddpfPixelFormat.dwSize = sizeof(desc.ddpfPixelFormat);
    if (MED3DCheckResult(p_surface->Lock(NULL, (LPDDSURFACEDESC) &desc, DDLOCK_WAIT, NULL), "Lock Mip")) {
        return false;
    }

    m_unk0x10 += (desc.ddpfPixelFormat.dwRGBBitCount >> 3) * desc.dwWidth * desc.dwHeight;
    p_image->Resize(desc.dwWidth, desc.dwHeight);

    // How far each channel is cut down and where it goes. names guessed
    int redLoss = 8 - MECountBits(desc.ddpfPixelFormat.dwRBitMask);
    int redShift = MELowestBit(desc.ddpfPixelFormat.dwRBitMask);
    int greenLoss = 8 - MECountBits(desc.ddpfPixelFormat.dwGBitMask);
    int greenShift = MELowestBit(desc.ddpfPixelFormat.dwGBitMask);
    int blueLoss = 8 - MECountBits(desc.ddpfPixelFormat.dwBBitMask);
    int blueShift = MELowestBit(desc.ddpfPixelFormat.dwBBitMask);
    int alphaLoss = 8 - MECountBits(desc.ddpfPixelFormat.dwRGBAlphaBitMask);
    int alphaShift = MELowestBit(desc.ddpfPixelFormat.dwRGBAlphaBitMask);

    for (DWORD y = 0; y < desc.dwHeight; y++) {
        switch (desc.ddpfPixelFormat.dwRGBBitCount) {
        case 8:
            memcpy((BYTE*) desc.lpSurface + desc.lPitch * y, p_image->m_indices + p_image->m_width * y, desc.dwWidth);
            break;
        case 16: {
            MEColor* source = p_image->m_pixels + p_image->m_width * y;           // name guessed
            WORD* target = (WORD*) ((BYTE*) desc.lpSurface + desc.lPitch * y); // name guessed
            for (DWORD x = 0; x < desc.dwWidth; x++) {
                *target++ = ((WORD) (BYTE) (source->m_alpha >> alphaLoss) << alphaShift) +
                            ((WORD) (BYTE) (source->m_green >> greenLoss) << greenShift) +
                            ((WORD) (BYTE) (source->m_red >> redLoss) << redShift) +
                            ((WORD) (BYTE) (source->m_blue >> blueLoss) << blueShift);
                source++;
            }
            break;
        }
        case 32: {
            MEColor* source = p_image->m_pixels + p_image->m_width * y;             // name guessed
            DWORD* target = (DWORD*) ((BYTE*) desc.lpSurface + desc.lPitch * y); // name guessed
            for (DWORD x = 0; x < desc.dwWidth; x++) {
                *target++ = ((source->m_red >> redLoss) << redShift) + ((source->m_green >> greenLoss) << greenShift) +
                            ((source->m_alpha >> alphaLoss) << alphaShift) +
                            ((source->m_blue >> blueLoss) << blueShift);
                source++;
            }
            break;
        }
        }
    }
    p_surface->Unlock(NULL);
    return true;
}
