#include "engine/me3dapi.h"
#include "engine/megl.h"
#include "engine/medx5.h"
#include "engine/meimage.h"
#include "engine/memath.h"

#include <d3d.h>

extern MEColor g_unk0x522d50;
bool MEDX5CheckResult(HRESULT p_result, const char* p_function);
bool MED3DCheckResult(HRESULT p_result, const char* p_function);

// DDSURFACEDESC2 and DDSCAPS2 of DirectX 7, which the DDRAW.H of Visual C++ 6.0
// does not have. names guessed
struct MEDDSCaps2 {
    DWORD dwCaps;  // 0x00
    DWORD dwCaps2; // 0x04
    DWORD dwCaps3; // 0x08
    DWORD dwCaps4; // 0x0c
};

struct MEDDSurfaceDesc2 { // SIZE 0x7c
    DWORD dwSize;                 // 0x00
    DWORD dwFlags;                // 0x04
    DWORD dwHeight;               // 0x08
    DWORD dwWidth;                // 0x0c
    LONG lPitch;                  // 0x10
    DWORD dwBackBufferCount;      // 0x14
    DWORD dwMipMapCount;          // 0x18
    DWORD dwAlphaBitDepth;        // 0x1c
    DWORD dwReserved;             // 0x20
    LPVOID lpSurface;             // 0x24
    DDCOLORKEY ddckCKDestOverlay; // 0x28
    DDCOLORKEY ddckCKDestBlt;     // 0x30
    DDCOLORKEY ddckCKSrcOverlay;  // 0x38
    DDCOLORKEY ddckCKSrcBlt;      // 0x40
    DDPIXELFORMAT ddpfPixelFormat; // 0x48
    MEDDSCaps2 ddsCaps;           // 0x68
    DWORD dwTextureStage;         // 0x78
};

// The game links its own copy of the interface ID instead of dxguid.lib's.
// GLOBAL: GRACHTEN 0x004ef660
extern "C" const GUID IID_IDirect3DTexture2 = {0x93281502, 0x8cf8, 0x11d0, {0x89, 0xab, 0x00, 0xa0, 0xc9, 0x05, 0x41, 0x29}};

// The textures sit next to their 3D APIs in the original; they share a file
// here until more of them is known.

DECOMP_SIZE_ASSERT(METexture, 0x18)
DECOMP_SIZE_ASSERT(MED3DTexture, 0x1c)
DECOMP_SIZE_ASSERT(MEGenesisTexture, 0x20)
DECOMP_SIZE_ASSERT(MEOpenGLTexture, 0x18)
DECOMP_SIZE_ASSERT(MEDX5Texture, 0x20)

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
    if (m_api->m_unk0x4b8 & 0x20) {
        if (m_unk0x08 > m_unk0x0c) {
            m_unk0x0c = m_unk0x08;
        }
        else {
            m_unk0x08 = m_unk0x0c;
        }
    }
    if (m_api->m_minTextureWidth > m_unk0x08) {
        m_unk0x08 = m_api->m_minTextureWidth;
    }
    if (m_api->m_minTextureHeight > m_unk0x0c) {
        m_unk0x0c = m_api->m_minTextureHeight;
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

// FUNCTION: GRACHTEN 0x004b21c0
MEGenesisTexture::MEGenesisTexture(MEGenesis* p_api)
{
    m_handle = 0;
    m_unk0x18 = 0;
    m_api = p_api;
}

// FUNCTION: GRACHTEN 0x004b2210
MEGenesisTexture::~MEGenesisTexture()
{
    if (m_handle) {
        m_api->m_driver->m_unk0x38(m_handle);
    }
    if (m_unk0x18) {
        m_api->m_driver->m_unk0x38(m_unk0x18);
    }
}

// FUNCTION: GRACHTEN 0x004b2280
bool MEGenesisTexture::VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options)
{
    m_unk0x10 = 0;
    void* bits; // name guessed
    int levels; // name guessed
    if (p_options.m_mipmaps) {
        int count = p_images.size(); // name guessed
        levels = count < 4 ? count : 4;
    }
    else {
        levels = 1;
    }
    m_unk0x08 = p_images[0]->m_width;
    m_unk0x0c = p_images[0]->m_height;

    if (p_options.m_unk0x28 == 2) {
        for (int i = 0; i < levels; i++) {
            p_images[i]->ToRGBA();
            MEImage* image = p_images[i]; // name guessed
            delete[] image->m_indices;
            image->m_indices = NULL;
            delete[] image->m_palette;
            image->m_palette = NULL;
            image = p_images[i];
            image->m_pixels[0].m_alpha = 0;
            image->m_hasAlpha = true;
            MEColor* pixel = p_images[i]->m_pixels; // name guessed
            MEColor* end = pixel + p_images[i]->m_width * p_images[i]->m_height; // name guessed
            for (; pixel < end; pixel++) {
                pixel->m_alpha = pixel->m_blue;
            }
        }
    }

    if (p_images[0]->m_hasAlpha) {
        MEGenesisPixelFormat format; // name guessed
        format.m_format = 7;
        format.m_flags = 0x10002;
        m_handle = m_api->m_driver->m_createTexture(m_unk0x08, m_unk0x0c, levels, &format);
        if (m_handle == 0) {
            return false;
        }
        for (int i = 0; i < levels; i++) {
            m_api->m_driver->m_lock(m_handle, i, &bits);
            for (int y = 0; y < p_images[i]->m_height; y++) {
                DWORD* source = (DWORD*) p_images[i]->m_pixels + p_images[i]->m_width * y; // name guessed
                WORD* target = (WORD*) bits + p_images[i]->m_width * y;                     // name guessed
                for (int x = 0; x < p_images[i]->m_width; x++) {
                    DWORD color = *source++; // name guessed
                    *target++ = ((color >> 8) & 0xf0) + ((color >> 4) & 0x0f) + ((color >> 16) & 0xf000) +
                                ((color >> 12) & 0x0f00);
                }
            }
            m_api->m_driver->m_unlock(m_handle, i);
            m_unk0x10 += p_images[i]->m_width * p_images[i]->m_height * 2;
        }
        return true;
    }
    else if (p_images[0]->m_indices == NULL) {
        MEGenesisPixelFormat format; // name guessed
        format.m_format = 7;
        format.m_flags = 2;
        m_handle = m_api->m_driver->m_createTexture(m_unk0x08, m_unk0x0c, levels, &format);
        if (m_handle == 0) {
            return false;
        }
        for (int i = 0; i < levels; i++) {
            m_api->m_driver->m_lock(m_handle, i, &bits);
            for (int y = 0; y < p_images[i]->m_height; y++) {
                DWORD* source = (DWORD*) p_images[i]->m_pixels + p_images[i]->m_width * y; // name guessed
                WORD* target = (WORD*) bits + p_images[i]->m_width * y;                     // name guessed
                for (int x = 0; x < p_images[i]->m_width; x++) {
                    DWORD color = *source++; // name guessed
                    *target++ = 0xf000 + ((color >> 12) & 0x0f00) + ((color >> 8) & 0xf0) + ((color >> 4) & 0x0f);
                }
            }
            m_api->m_driver->m_unlock(m_handle, i);
            m_unk0x10 += p_images[i]->m_width * p_images[i]->m_height * 2;
        }
        return true;
    }
    else {
        MEGenesisPixelFormat format; // name guessed
        format.m_format = 0xf;
        format.m_flags = 8;
        m_unk0x18 = m_api->m_driver->m_createTexture(256, 1, 1, &format);
        if (m_unk0x18 == 0) {
            return false;
        }
        p_images[0]->ToIndexed();
        m_api->m_driver->m_lock(m_unk0x18, 0, &bits);
        for (int i = 0; i < 256; i++) {
            MEColor color = p_images[0]->m_palette[(BYTE) i]; // name guessed
            ((DWORD*) bits)[i] = (((((color.m_alpha << 8) + color.m_blue) << 8) + color.m_green) << 8) + color.m_red;
        }
        m_api->m_driver->m_unlock(m_unk0x18, 0);

        format.m_format = 1;
        format.m_flags = 2;
        m_handle = m_api->m_driver->m_createTexture(m_unk0x08, m_unk0x0c, levels, &format);
        if (m_handle == 0) {
            return false;
        }
        for (int level = 0; level < levels; level++) {
            p_images[level]->ToIndexed();
            m_api->m_driver->m_lock(m_handle, level, &bits);
            for (int y = 0; y < p_images[level]->m_height; y++) {
                memcpy(
                    (BYTE*) bits + p_images[level]->m_width * y, p_images[level]->m_indices + p_images[level]->m_width * y,
                    p_images[level]->m_width
                );
            }
            m_api->m_driver->m_unlock(m_handle, level);
            m_unk0x10 += p_images[level]->m_width * p_images[level]->m_height;
        }
        m_api->m_driver->m_setPalette(m_handle, m_unk0x18);
    }
    return true;
}

// FUNCTION: GRACHTEN 0x004b5910
MEOpenGLTexture::MEOpenGLTexture()
{
    m_handle = 0;
}

// FUNCTION: GRACHTEN 0x004b5950
MEOpenGLTexture::~MEOpenGLTexture()
{
    if (m_handle) {
        g_glDeleteTextures(1, &m_handle);
    }
}

// FUNCTION: GRACHTEN 0x004b59b0
bool MEOpenGLTexture::VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options)
{
    int levels = 0; // name guessed
    m_unk0x10 = 0;
    if (p_options.m_mipmaps) {
        levels = p_images.size();
    }
    else {
        levels = 1;
    }
    m_unk0x08 = p_images[0]->m_width;
    m_unk0x0c = p_images[0]->m_height;
    g_glGenTextures(1, (GLuint*) &m_handle);
    g_glBindTexture(GL_TEXTURE_2D, m_handle);
    g_glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    g_glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    g_glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
    g_glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
    g_glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    g_glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    g_glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    g_glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, levels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    for (int i = 0; i < levels; i++) {
        MEImage* image = p_images[i]; // name guessed
        image->ToRGBA();
        g_glTexImage2D(
            GL_TEXTURE_2D, i, image->m_hasAlpha ? GL_RGBA16 : GL_RGB16, image->m_width, image->m_height, 0,
            GL_BGRA_EXT, GL_UNSIGNED_BYTE, image->m_pixels
        );
        m_unk0x10 += image->m_width * image->m_height * 2;
    }
    return true;
}

// FUNCTION: GRACHTEN 0x004b5c80
MEDX5Texture::MEDX5Texture(MEDX5* p_api) : m_unk0x18(NULL), m_api(p_api)
{
}

// FUNCTION: GRACHTEN 0x004b5cd0
MEDX5Texture::~MEDX5Texture()
{
    if (m_unk0x18) {
        m_unk0x18->Release();
        m_unk0x18 = NULL;
    }
}

// FUNCTION: GRACHTEN 0x004b5d30
bool MEDX5Texture::VTable0x04(std::vector<MEImage*>& p_images, const METextureOptions& p_options)
{
    m_unk0x10 = 0;
    MEImage* image = p_images[0]; // name guessed
    m_unk0x08 = image->m_width;
    m_unk0x0c = image->m_height;
    if (m_api->m_deviceDesc.dpcTriCaps.dwTextureCaps & 0x20) {
        if (m_unk0x08 > m_unk0x0c) {
            m_unk0x0c = m_unk0x08;
        }
        else {
            m_unk0x08 = m_unk0x0c;
        }
    }
    if (m_api->m_deviceDesc.dwMinTextureWidth > m_unk0x08) {
        m_unk0x08 = m_api->m_deviceDesc.dwMinTextureWidth;
    }
    if (m_api->m_deviceDesc.dwMinTextureHeight > m_unk0x0c) {
        m_unk0x0c = m_api->m_deviceDesc.dwMinTextureHeight;
    }

    DDSURFACEDESC desc; // name guessed
    memset(&desc, 0, sizeof(desc));
    desc.dwWidth = m_unk0x08;
    desc.dwHeight = m_unk0x0c;
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    desc.ddsCaps.dwCaps = DDSCAPS_TEXTURE;
    if (p_options.m_colorKey && !m_api->VTable0x60()) {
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

    DWORD key = ((g_unk0x522d50.m_red >> redLoss) << redShift) + ((g_unk0x522d50.m_green >> greenLoss) << greenShift) +
                ((g_unk0x522d50.m_blue >> blueLoss) << blueShift) +
                ((g_unk0x522d50.m_alpha >> alphaLoss) << alphaShift); // name guessed
    desc.ddckCKSrcBlt.dwColorSpaceLowValue = key;
    desc.ddckCKSrcBlt.dwColorSpaceHighValue = key;

    if (m_api->m_ddraw->CreateSurface(&desc, &m_unk0x18, NULL) < 0) {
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
        m_unk0x18->SetPalette(palette);
        palette->Release();
    }

    LPDIRECTDRAWSURFACE surface = m_unk0x18; // name guessed
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.ddpfPixelFormat.dwSize = sizeof(desc.ddpfPixelFormat);
    if (MEDX5CheckResult(surface->Lock(NULL, &desc, DDLOCK_WAIT | DDLOCK_WRITEONLY, NULL), "Lock Mip")) {
        return false;
    }

    m_unk0x10 = m_unk0x08 * m_unk0x0c * (desc.ddpfPixelFormat.dwRGBBitCount >> 3);
    image->Resize(m_unk0x08, m_unk0x0c);
    for (int y = 0; y < m_unk0x0c; y++) {
        switch (desc.ddpfPixelFormat.dwRGBBitCount) {
        case 8:
            memcpy((BYTE*) desc.lpSurface + desc.lPitch * y, image->m_indices + image->m_width * y, m_unk0x08);
            break;
        case 16: {
            MEColor* source = image->m_pixels + image->m_width * y;              // name guessed
            WORD* target = (WORD*) ((BYTE*) desc.lpSurface + desc.lPitch * y); // name guessed
            for (int x = 0; x < m_unk0x08; x++) {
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
            for (int x = 0; x < m_unk0x08; x++) {
                *target++ = ((source->m_red >> redLoss) << redShift) + ((source->m_green >> greenLoss) << greenShift) +
                            ((source->m_alpha >> alphaLoss) << alphaShift) +
                            ((source->m_blue >> blueLoss) << blueShift);
                source++;
            }
            break;
        }
        }
    }

    m_unk0x18->Unlock(NULL);
    LPDIRECT3DTEXTURE2 texture; // name guessed
    m_unk0x18->QueryInterface(IID_IDirect3DTexture2, (void**) &texture);
    texture->GetHandle((LPDIRECT3DDEVICE2) m_api->m_device, (D3DTEXTUREHANDLE*) &m_handle);
    texture->Release();
    return true;
}

// FUNCTION: GRACHTEN 0x004b62b0
METexture::METexture() : m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0)
{
}

// FUNCTION: GRACHTEN 0x004b62f0
METexture::~METexture()
{
}
