#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x00483430
MEDirectionalLightControl::MEDirectionalLightControl(undefined4 p_a, float p_intensity, MEVector3 p_direction, undefined4 p_c)
    : MELightControl(p_a, p_intensity, p_c)
{
    m_light = new MEDirectionalLight(p_a, p_intensity, this);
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

// FUNCTION: GRACHTEN 0x00483530
MEVector3 MEDirectionalLightControl::VTable0x44()
{
    return g_unk0x522e6c->m_unk0x300.GetPosition() + m_matrix.GetAxisZ() * 100.0f;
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

// FUNCTION: GRACHTEN 0x004836e0
MEVector3 MEDirectionalLightControl::GetDirection()
{
    if (m_light) {
        return m_light->m_control->m_matrix.GetAxisZ();
    }
    return MEVector3(0.0f, 0.0f, 0.0f);
}
