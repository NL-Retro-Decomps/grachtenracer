#include "engine/mecontrol.h"

DECOMP_SIZE_ASSERT(MELensFlareControl, 0xd4)

// FUNCTION: GRACHTEN 0x00484ef0
MELensFlareControl::MELensFlareControl(const MEVector3& p_direction) :
    m_direction(p_direction), m_unk0xcc(1.0f), m_unk0xd0(false)
{
    float scale = 1.0f / m_direction.Length();
    m_direction.m_x *= scale;
    m_direction.m_y *= scale;
    m_direction.m_z *= scale;
    FUN_00485580();
}

// FUNCTION: GRACHTEN 0x00485000
float MELensFlareControl::VTable0x1c()
{
    return -10997.0f;
}

DECOMP_SIZE_ASSERT(MELensFlarePart, 0x10)

// FUNCTION: GRACHTEN 0x00485a30
MELensFlarePart::MELensFlarePart(float p_position, float p_size, const MEColor& p_color, undefined4 p_unk0x0c)
    : m_position(p_position), m_size(p_size), m_color(p_color), m_unk0x0c(p_unk0x0c)
{
}
