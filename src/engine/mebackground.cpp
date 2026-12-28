/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mecontrol.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"

// FUNCTION: GRACHTEN 0x0048aec0
MEBackground::MEBackground(MEColor p_color, const char* p_texture) : m_color(p_color)
{
    MEMaterial material;
    material.m_textureFilename = p_texture;
    material.m_depthTest = false;
    material.m_depthWrite = false;
    material.m_skipLevels = 0;
    material.m_disableFog = true;
    m_texture = MELoadMaterial(material);
}

// FUNCTION: GRACHTEN 0x0048afe0
float MEBackground::GetDrawDepth()
{
    return 10005.0f;
}

// FUNCTION: GRACHTEN 0x0048aff0
CString MEBackground::GetName()
{
    return "Background";
}

// FUNCTION: GRACHTEN 0x0048b0b0
void MEBackground::Draw()
{
    MEDrawRectangle(0.0f, 0.0f, 1.0f, 1.0f, &m_texture, &g_colorWhite);
}
