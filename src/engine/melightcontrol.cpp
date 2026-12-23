#include "engine/mecontrol.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"

// FUNCTION: GRACHTEN 0x00415a50
MEVector3 MELightControl::VTable0x44()
{
    return MEVector3(m_matrix.m_unk0x00[3], m_matrix.m_unk0x00[7], m_matrix.m_unk0x00[11]);
}

// FUNCTION: GRACHTEN 0x004831a0
MELightControl::MELightControl(MEColor p_color, float p_intensity, const char* p_texture) : m_light(NULL)
{
    if (p_texture) {
        MEMaterial material;
        material.m_textureEffect = 2;
        material.SetColor(p_color);
        material.m_textureFilename = p_texture;
        material.m_depthTest = false;
        material.m_depthWrite = false;
        m_texture = MELoadMaterial(material);
    }
}

// The file's other classes inline it: MEDirectionalLightControl's destructor,
// the compiler's, is this body. Code in other files calls it.
// FUNCTION: GRACHTEN 0x004832f0
inline MELightControl::~MELightControl()
{
}

// FUNCTION: GRACHTEN 0x00483370
void MELightControl::VTable0x0c()
{
    if (m_texture) {
        float intensity = 1.0f;
        if (m_light) {
            intensity = m_light->m_intensity;
        }
        MEColor color;
        color.m_red = g_colorWhite.m_red * intensity;
        color.m_green = g_colorWhite.m_green * intensity;
        color.m_blue = g_colorWhite.m_blue * intensity;
        color.m_alpha = 0xff;
        FUN_00498640(VTable0x44(), 50.0f, 50.0f, &m_texture, &color);
    }
}

// FUNCTION: GRACHTEN 0x00483430
MEDirectionalLightControl::MEDirectionalLightControl(MEColor p_color, float p_intensity, MEVector3 p_direction, const char* p_texture)
    : MELightControl(p_color, p_intensity, p_texture)
{
    m_light = new MEDirectionalLight(p_color, p_intensity, this);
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
    return g_3dAPI->m_cameraTransform.GetPosition() + m_matrix.GetAxisZ() * 100.0f;
}

// FUNCTION: GRACHTEN 0x00483650
void MEDirectionalLightControl::SetDirection(MEVector3 p_direction)
{
    float scale = 1.0f / p_direction.Length();
    p_direction.m_x *= scale;
    p_direction.m_y *= scale;
    p_direction.m_z *= scale;
    METransform matrix;
    matrix.m_unk0x00[2] = p_direction.m_x;
    matrix.m_unk0x00[6] = p_direction.m_y;
    matrix.m_unk0x00[10] = p_direction.m_z;
    m_matrix = matrix;
}

// FUNCTION: GRACHTEN 0x004836e0
MEVector3 MEDirectionalLightControl::GetDirection()
{
    if (m_light) {
        return m_light->m_control->m_matrix.GetAxisZ();
    }
    return MEVector3(0.0f, 0.0f, 0.0f);
}
