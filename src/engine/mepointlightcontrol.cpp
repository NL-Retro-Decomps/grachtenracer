/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0047f3d0
MEPointLightControl::MEPointLightControl(MEColor p_color, float p_intensity, MEVector3 p_position, const char* p_texture)
    : MELightControl(p_color, p_intensity, p_texture)
{
    m_light = new MEPointLight(p_color, p_intensity, this);
    AddOwnLight(m_light);
    m_matrix.SetPosition(p_position);
}

// FUNCTION: GRACHTEN 0x0047f470
float MEPointLightControl::GetDrawDepth()
{
    MEVector3 position = m_matrix.GetPosition();
    return (position - g_3dAPI->m_cameraTransform.GetPosition()).Length();
}

// FUNCTION: GRACHTEN 0x0047f4e0
CString MEPointLightControl::GetName()
{
    return "Point Light";
}
