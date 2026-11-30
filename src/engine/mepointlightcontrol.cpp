#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0047f3d0
MEPointLightControl::MEPointLightControl(undefined4 p_a, undefined4 p_b, MEVector3 p_position, undefined4 p_c)
    : MELightControl(p_a, p_b, p_c)
{
    m_light = new MEPointLight(p_a, p_b, (undefined4) this);
    FUN_0047e000(m_light);
    m_matrix.SetPosition(p_position);
}

// FUNCTION: GRACHTEN 0x0047f4e0
CString MEPointLightControl::GetName()
{
    return "Point Light";
}
