#include "engine/me3dapi.h"

// The port's version of src/engine/metexture.cpp: the base class of the
// textures. The original file also has the textures of its own renderers; the
// port's are in platform/mesdlgpu.cpp.

// 0x004b62b0
METexture::METexture() : m_width(0), m_height(0), m_memorySize(0)
{
}

// 0x004b62f0
METexture::~METexture()
{
}
