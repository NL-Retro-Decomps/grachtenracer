// The three light classes share this file: one static initializer
// (0x00483a60) comes before all of them. The file name is a guess.
#include "engine/melight.h"
#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x00483a80
MEDirectionalLight::MEDirectionalLight(undefined4 p_a, float p_intensity, MEControl* p_control) : MELight(p_a, p_intensity, p_control)
{
}

// STUB: GRACHTEN 0x00483ae0
void MEDirectionalLight::VTable0x08(undefined4 p_a, undefined4 p_b)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00484000
MEPointLight::MEPointLight(undefined4 p_a, float p_intensity, MEControl* p_control) : MELight(p_a, p_intensity, p_control), m_unk0x14(50.0f)
{
}

// STUB: GRACHTEN 0x00484030
void MEPointLight::VTable0x08(undefined4 p_a, undefined4 p_b)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004846a0
MEAmbientLight::MEAmbientLight(undefined4 p_a, float p_intensity, MEControl* p_control) : MELight(p_a, p_intensity, p_control)
{
}

// STUB: GRACHTEN 0x004846d0
void MEAmbientLight::VTable0x08(undefined4 p_a, undefined4 p_b)
{
    // TODO
}
