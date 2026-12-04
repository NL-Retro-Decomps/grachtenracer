#include "watercontrol.h"
#include "engine/mevector3.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00521cc0
static MEVector3 g_unk0x521cc0 = MEVector3(0.0f, 0.0f, 0.0f);

// GLOBAL: GRACHTEN 0x00521cb8
static MEColor g_unk0x521cb8 = MEColor(0x00, 0x00, 0x00);

// FUNCTION: GRACHTEN 0x004537a0
CWaterBuffer::~CWaterBuffer()
{
    if (m_data) {
        delete m_data;
    }
}

// FUNCTION: GRACHTEN 0x004554f0
CString CWaterControl::GetName()
{
    return "CWaterControl";
}

// FUNCTION: GRACHTEN 0x00455520
float CWaterControl::VTable0x1c()
{
    return 10000.0f;
}

// STUB: GRACHTEN 0x00455550
CWaterControl::~CWaterControl()
{
    // TODO
}

// STUB: GRACHTEN 0x004561d0
void CWaterControl::SetArea(const MEVector2& p_min, const MEVector2& p_max)
{
    // TODO
}

// STUB: GRACHTEN 0x00456360
void CWaterControl::SetCells(unsigned char* p_bits)
{
    // TODO
}

// STUB: GRACHTEN 0x00457aa0
void CWaterControl::FUN_00457aa0(const MEVector3& p_position, float p_unk)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00458080
MEColor MEColor::Scaled(float p_scale) const
{
    int blue = m_blue * p_scale;
    int green = m_green * p_scale;
    int red = m_red * p_scale;
    return MEColor(red, green, blue);
}
