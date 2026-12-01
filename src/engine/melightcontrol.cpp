#include "engine/mecontrol.h"
#include "engine/meutil.h"

// FUNCTION: GRACHTEN 0x00415a50
MEVector3 MELightControl::VTable0x44()
{
    return MEVector3(m_matrix.m_unk0x00[3], m_matrix.m_unk0x00[7], m_matrix.m_unk0x00[11]);
}

// STUB: GRACHTEN 0x004831a0
MELightControl::MELightControl(undefined4 p_a, float p_intensity, undefined4 p_c)
{
    // TODO
}

// The file's other classes inline it: MEDirectionalLightControl's destructor,
// the compiler's, is this body. Code in other files calls it.
// FUNCTION: GRACHTEN 0x004832f0
inline MELightControl::~MELightControl()
{
    if (m_unk0xa4) {
        m_unk0xa4->Release();
        m_unk0xa4 = NULL;
    }
}

// FUNCTION: GRACHTEN 0x00483370
void MELightControl::VTable0x0c()
{
    if (m_unk0xa4) {
        float intensity = 1.0f;
        if (m_light) {
            intensity = m_light->m_intensity;
        }
        MEColor color;
        color.m_red = g_colorWhite.m_red * intensity;
        color.m_green = g_colorWhite.m_green * intensity;
        color.m_blue = g_colorWhite.m_blue * intensity;
        color.m_alpha = 0xff;
        FUN_00498640(VTable0x44(), 50.0f, 50.0f, &m_unk0xa4, &color);
    }
}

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
