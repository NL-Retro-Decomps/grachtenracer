#include "engine/meconfig.h"

#include <objbase.h>

DECOMP_SIZE_ASSERT(MEDisplayConfig, 0x2c)

// FUNCTION: GRACHTEN 0x0047c970
MEDisplayConfig::MEDisplayConfig()
    : m_api(0), m_width(640), m_height(480), m_bitDepth(16), m_unk0x10(false), m_device(GUID_NULL),
      m_glLibrary("opengl32.dll"), m_unk0x28(false)
{
}

// FUNCTION: GRACHTEN 0x0047ceb0
bool MEDisplayConfig::HasNoAPI() const
{
    if (m_api < 0 || m_api > 2) {
        return true;
    }
    return false;
}
