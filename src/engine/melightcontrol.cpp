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

// FUNCTION: GRACHTEN 0x004832f0
MELightControl::~MELightControl()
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
