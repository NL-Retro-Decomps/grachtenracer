#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x00483430
MEDirectionalLightControl::MEDirectionalLightControl(undefined4 p_a, undefined4 p_b, MEVector3 p_direction, undefined4 p_c)
    : MELightControl(p_a, p_b, p_c)
{
    m_light = new MEDirectionalLight(p_a, p_b, (undefined4) this);
    FUN_0047e000(m_light);
    SetDirection(p_direction);
}

// FUNCTION: GRACHTEN 0x004834f0
float MEDirectionalLightControl::VTable0x1c()
{
    return 10001.0f;
}

// FUNCTION: GRACHTEN 0x00483500
CString MEDirectionalLightControl::GetName()
{
    return "Directional Light";
}

// STUB: GRACHTEN 0x004835d0
MEDirectionalLightControl::~MEDirectionalLightControl()
{
    // TODO
}

// STUB: GRACHTEN 0x00483650
void MEDirectionalLightControl::SetDirection(MEVector3 p_direction)
{
    // TODO
}
