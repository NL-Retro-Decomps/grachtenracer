#include "engine/me3dapi.h"
#include "engine/megl.h"
#include "engine/meimage.h"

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

// FUNCTION: GRACHTEN 0x004b62b0
METexture::METexture() : m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0)
{
}

// FUNCTION: GRACHTEN 0x004b62f0
METexture::~METexture()
{
}
