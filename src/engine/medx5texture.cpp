/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/me3dapi.h"
#include "engine/megl.h"
#include "engine/medx5.h"
#include "engine/meimage.h"
#include "engine/memath.h"
#include "engine/mecontrol.h"

#include <d3d.h>

extern MEColor g_colorKey;
bool MEDX5CheckResult(HRESULT p_result, const char* p_function);
bool MED3DCheckResult(HRESULT p_result, const char* p_function);

// The game links its own copy of the interface ID instead of dxguid.lib's.
// GLOBAL: GRACHTEN 0x004ef660
extern "C" const GUID IID_IDirect3DTexture2 = {0x93281502, 0x8cf8, 0x11d0, {0x89, 0xab, 0x00, 0xa0, 0xc9, 0x05, 0x41, 0x29}};

// FUNCTION: GRACHTEN 0x004b5c80
MEDX5Texture::MEDX5Texture(MEDX5* p_api) : m_surface(NULL), m_api(p_api)
{
}

// FUNCTION: GRACHTEN 0x004b5cd0
MEDX5Texture::~MEDX5Texture()
{
    if (m_surface) {
        m_surface->Release();
        m_surface = NULL;
    }
}

// FUNCTION: GRACHTEN 0x004b5d30
bool MEDX5Texture::Create(std::vector<MEImage*>& p_images, const METextureOptions& p_options)
{
    m_memorySize = 0;
    MEImage* image = p_images[0]; // name guessed
    m_width = image->m_width;
    m_height = image->m_height;
    if (m_api->m_deviceDesc.dpcTriCaps.dwTextureCaps & 0x20) {
        if (m_width > m_height) {
            m_height = m_width;
        }
        else {
            m_width = m_height;
        }
    }
    if (m_api->m_deviceDesc.dwMinTextureWidth > m_width) {
        m_width = m_api->m_deviceDesc.dwMinTextureWidth;
    }
    if (m_api->m_deviceDesc.dwMinTextureHeight > m_height) {
        m_height = m_api->m_deviceDesc.dwMinTextureHeight;
    }

    DDSURFACEDESC desc; // name guessed
    memset(&desc, 0, sizeof(desc));
    desc.dwWidth = m_width;
    desc.dwHeight = m_height;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE;
    if (p_options.m_colorKey && !m_api->HasAlphaTest()) {
        desc.ddpfPixelFormat = m_api->m_rgb16;
        desc.dwFlags |= DDSD_CKSRCBLT;
    }
    else if (image->m_hasAlpha) {
        desc.ddpfPixelFormat = m_api->m_rgba16;
    }
    else if (image->m_indices) {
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

    DWORD key = ((g_colorKey.m_red >> redLoss) << redShift) + ((g_colorKey.m_green >> greenLoss) << greenShift) +
                ((g_colorKey.m_blue >> blueLoss) << blueShift) +
                ((g_colorKey.m_alpha >> alphaLoss) << alphaShift); // name guessed
    desc.ddckCKSrcBlt.dwColorSpaceLowValue = key;
    desc.ddckCKSrcBlt.dwColorSpaceHighValue = key;

    if (m_api->m_ddraw->CreateSurface(&desc, &m_surface, NULL) < 0) {
        return false;
    }

    if (desc.ddpfPixelFormat.dwRGBBitCount == 8) {
        PALETTEENTRY entries[256]; // name guessed
        for (int i = 0; i < 256; i++) {
            MEColor color = image->m_palette[(BYTE) i]; // name guessed
            entries[i].peRed = color.m_red;
            entries[i].peGreen = color.m_green;
            entries[i].peBlue = color.m_blue;
            entries[i].peFlags = 0;
        }
        LPDIRECTDRAWPALETTE palette = NULL; // name guessed
        m_api->m_ddraw->CreatePalette(DDPCAPS_8BIT | DDPCAPS_ALLOW256, entries, &palette, NULL);
        m_surface->SetPalette(palette);
        palette->Release();
    }

    LPDIRECTDRAWSURFACE surface = m_surface; // name guessed
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.ddpfPixelFormat.dwSize = sizeof(desc.ddpfPixelFormat);
    if (MEDX5CheckResult(surface->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL), "Lock Mip")) {
        return false;
    }

    int width = m_width; // name guessed
    m_memorySize = width * m_height * (desc.ddpfPixelFormat.dwRGBBitCount >> 3);
    image->Resize(width, m_height);
    for (int y = 0; y < m_height; y++) {
        switch (desc.ddpfPixelFormat.dwRGBBitCount) {
        case 8:
            memcpy((BYTE*) desc.lpSurface + desc.lPitch * y, image->m_indices + image->m_width * y, m_width);
            break;
        case 16: {
            MEColor* source = image->m_pixels + image->m_width * y;              // name guessed
            WORD* target = (WORD*) ((BYTE*) desc.lpSurface + desc.lPitch * y); // name guessed
            for (int x = 0; x < m_width; x++) {
                *target++ = ((WORD) (BYTE) (source->m_alpha >> alphaLoss) << alphaShift) +
                            ((WORD) (BYTE) (source->m_green >> greenLoss) << greenShift) +
                            ((WORD) (BYTE) (source->m_red >> redLoss) << redShift) +
                            ((WORD) (BYTE) (source->m_blue >> blueLoss) << blueShift);
                source++;
            }
            break;
        }
        case 32: {
            MEColor* source = image->m_pixels + image->m_width * y;                // name guessed
            DWORD* target = (DWORD*) ((BYTE*) desc.lpSurface + desc.lPitch * y); // name guessed
            for (int x = 0; x < m_width; x++) {
                *target++ = ((source->m_red >> redLoss) << redShift) + ((source->m_green >> greenLoss) << greenShift) +
                            ((source->m_alpha >> alphaLoss) << alphaShift) +
                            ((source->m_blue >> blueLoss) << blueShift);
                source++;
            }
            break;
        }
        }
    }

    m_surface->Unlock(NULL);
    LPDIRECT3DTEXTURE2 texture; // name guessed
    m_surface->QueryInterface(IID_IDirect3DTexture2, (void**) &texture);
    texture->GetHandle((LPDIRECT3DDEVICE2) m_api->m_device, (D3DTEXTUREHANDLE*) &m_handle);
    texture->Release();
    return true;
}
