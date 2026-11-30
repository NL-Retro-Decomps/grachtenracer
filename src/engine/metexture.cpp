#include "engine/me3dapi.h"
#include "engine/megl.h"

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

// FUNCTION: GRACHTEN 0x004b5c80
MEDX5Texture::MEDX5Texture(MEDX5* p_api)
{
    m_unk0x18 = 0;
    m_api = p_api;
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
