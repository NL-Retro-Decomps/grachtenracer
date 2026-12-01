#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0047f3d0
MEPointLightControl::MEPointLightControl(undefined4 p_a, float p_intensity, MEVector3 p_position, undefined4 p_c)
    : MELightControl(p_a, p_intensity, p_c)
{
    m_light = new MEPointLight(p_a, p_intensity, this);
    FUN_0047e000(m_light);
    m_matrix.SetPosition(p_position);
}

// FUNCTION: GRACHTEN 0x0047f470
float MEPointLightControl::VTable0x1c()
{
    MEVector3 position = m_matrix.GetPosition();
    return (position - g_unk0x522e6c->m_unk0x300.GetPosition()).Length();
}

// FUNCTION: GRACHTEN 0x0047f4e0
CString MEPointLightControl::GetName()
{
    return "Point Light";
}
