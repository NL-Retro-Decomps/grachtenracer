// The three light classes share this file: one static initializer
// (0x00483a60) comes before all of them. The file name is a guess.
#include "engine/melight.h"
#include "engine/mecontrol.h"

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

// STUB: GRACHTEN 0x004846d0
void MEAmbientLight::VTable0x08(MEFace* p_face, undefined4 p_b)
{
    // TODO
}
