// The three light classes share this file: one static initializer
// (0x00483a60) comes before all of them. The file name is a guess.
#include "engine/melight.h"
#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x00483a80
MEDirectionalLight::MEDirectionalLight(MEColor p_color, float p_intensity, MEControl* p_control) : MELight(p_color, p_intensity, p_control)
{
}

// STUB: GRACHTEN 0x00483ae0
void MEDirectionalLight::VTable0x08(MEFace* p_face, undefined4 p_b)
{
    // The original calls the out-of-line copy of this MEColor constructor
    // (0x0042c840) seven times in this body. Until it is filled in, keep that
    // copy in the build: inline_depth(0) stops it being inlined away here.
#pragma inline_depth(0)
    MEColor color(0, 0, 0);
    color.m_alpha = 0; // keep it "used"
#pragma inline_depth()
    // TODO
}

// FUNCTION: GRACHTEN 0x00484000
MEPointLight::MEPointLight(MEColor p_color, float p_intensity, MEControl* p_control) : MELight(p_color, p_intensity, p_control), m_unk0x14(50.0f)
{
}

// STUB: GRACHTEN 0x00484030
void MEPointLight::VTable0x08(MEFace* p_face, undefined4 p_b)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004846a0
MEAmbientLight::MEAmbientLight(MEColor p_color, float p_intensity, MEControl* p_control) : MELight(p_color, p_intensity, p_control)
{
}

// FUNCTION: GRACHTEN 0x004846d0
void MEAmbientLight::VTable0x08(MEFace* p_face, undefined4 p_b)
{
    if (m_control->m_unk0x19) {
        float intensity = m_intensity; // name guessed
        MEColor light;                 // name guessed
        light.m_red = m_color.m_red * intensity;
        light.m_green = m_color.m_green * intensity;
        light.m_blue = m_color.m_blue * intensity;
        // The material's colour; MEModelPartUnk0x10 has MEMaterial's layout.
        const MEColor& material = *(const MEColor*) p_face->m_unk0x04->m_unk0x08; // name guessed
        int blue = material.m_blue * light.m_blue / 255;    // name guessed
        int green = material.m_green * light.m_green / 255; // name guessed
        int red = material.m_red * light.m_red / 255;       // name guessed
        MEColor color(red, green, blue);                    // name guessed
        for (int i = p_face->m_vertexStart; i <= LastVertex(*p_face); i++) {
            p_face->m_vertices->m_vertices[i].m_color.Add(color);
        }
    }
}
