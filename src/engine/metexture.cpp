/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/me3dapi.h"
#include "engine/megl.h"
#include "engine/medx5.h"
#include "engine/meimage.h"
#include "engine/memath.h"

#include <d3d.h>

extern MEColor g_colorKey;
bool MEDX5CheckResult(HRESULT p_result, const char* p_function);
bool MED3DCheckResult(HRESULT p_result, const char* p_function);

DECOMP_SIZE_ASSERT(METexture, 0x14)
DECOMP_SIZE_ASSERT(MED3DTexture, 0x1c)
DECOMP_SIZE_ASSERT(MEGenesisTexture, 0x20)
DECOMP_SIZE_ASSERT(MEOpenGLTexture, 0x18)
DECOMP_SIZE_ASSERT(MEDX5Texture, 0x20)

// FUNCTION: GRACHTEN 0x004b62b0
METexture::METexture() : m_width(0), m_height(0), m_memorySize(0)
{
}

// FUNCTION: GRACHTEN 0x004b62f0
METexture::~METexture()
{
}
