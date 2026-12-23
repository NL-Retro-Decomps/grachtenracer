#include "engine/meconfig.h"
#include "engine/me3dapi.h"
#include "engine/medx5.h"

#include <objbase.h>

DECOMP_SIZE_ASSERT(MEDisplayConfig, 0x2c)

// FUNCTION: GRACHTEN 0x0047c970
MEDisplayConfig::MEDisplayConfig()
    : m_api(0), m_width(640), m_height(480), m_bitDepth(16), m_windowed(false), m_device(GUID_NULL),
      m_glLibrary("opengl32.dll"), m_use8BitTextures(false)
{
}

// Makes the 3D API the choices ask for; each one sets g_unk0x522e6c itself.
// When it does not start, the choices fall back to Direct3D at 640x480x16 on
// the default device, then to OpenGL, then to MEGenesis at 320x240.
// FUNCTION: GRACHTEN 0x0047cb00
void MEDisplayConfig::CreateAPI(HWND p_hwnd)
{
    switch (m_api) {
    case ME_API_D3D:
        new MED3D(p_hwnd, m_width, m_height, m_windowed, m_bitDepth, m_device == GUID_NULL ? NULL : &m_device, (GUID*) &IID_IDirect3DTnLHalDevice);
        break;
    case ME_API_DX5:
        new MEDX5(p_hwnd, m_width, m_height, m_windowed, m_bitDepth, m_device == GUID_NULL ? NULL : &m_device);
        break;
    case ME_API_OPENGL:
        new MEOpenGL(p_hwnd, m_width, m_height, m_windowed, m_bitDepth, m_glLibrary);
        break;
    case ME_API_GENESIS:
        new MEGenesis(p_hwnd, m_width, m_height, m_windowed);
        break;
    case ME_API_GDI:
        new MEGDI(p_hwnd);
        break;
    }

    if (!g_unk0x522e6c->m_unk0x04) {
        delete g_unk0x522e6c;
        g_unk0x522e6c = NULL;
        m_api = ME_API_D3D;
        m_width = 640;
        m_height = 480;
        m_bitDepth = 16;
        m_device = GUID_NULL;
        m_windowed = false;
        new MED3D(p_hwnd, m_width, m_height, m_windowed, m_bitDepth, m_device == GUID_NULL ? NULL : &m_device, (GUID*) &IID_IDirect3DTnLHalDevice);
        if (!g_unk0x522e6c->m_unk0x04) {
            delete g_unk0x522e6c;
            g_unk0x522e6c = NULL;
            m_api = ME_API_OPENGL;
            m_glLibrary = "opengl32.dll";
            new MEOpenGL(p_hwnd, m_width, m_height, m_windowed, m_bitDepth, m_glLibrary);
            if (!g_unk0x522e6c->m_unk0x04) {
                delete g_unk0x522e6c;
                g_unk0x522e6c = NULL;
                m_api = ME_API_GENESIS;
                m_width = 320;
                m_height = 240;
                new MEGenesis(p_hwnd, m_width, m_height, m_windowed);
                if (!g_unk0x522e6c->m_unk0x04) {
                    return;
                }
            }
        }
    }

    if (m_use8BitTextures) {
        g_unk0x522e6c->VTable0x68();
    }
    if (m_noMipMapping) {
        g_unk0x522e6c->m_unk0x3b8 = true;
    }
}

// FUNCTION: GRACHTEN 0x0047ceb0
bool MEDisplayConfig::IsSoftwareMode() const
{
    if (m_api < 0 || m_api > 2) {
        return true;
    }
    return false;
}
