/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/me3dapi.h"

// The port's version of src/engine/metexture.cpp: the base class of the
// textures. The original file also has the textures of its own renderers; the
// port's are in platform/meframe.cpp.

// 0x004b62b0
METexture::METexture() : m_width(0), m_height(0), m_memorySize(0)
{
}

// 0x004b62f0
METexture::~METexture()
{
}
