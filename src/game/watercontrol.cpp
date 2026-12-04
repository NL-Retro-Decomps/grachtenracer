#include "watercontrol.h"
#include "decomp.h"
#include "engine/mevector3.h"

DECOMP_SIZE_ASSERT(CWaterBuffer, 0x1c)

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

// The water control builds a tree of these blocks (the builder at 0x4569c6
// allocates 0x1c bytes and zeroes the two child pointers). FindBuffer walks
// the tree with two grid coordinates: a coordinate above 7 belongs to a child
// block, so the function lowers it by 8 and descends. The callers in
// 0x00457c60 sample the water height around a position with this.
// FUNCTION: GRACHTEN 0x004537b0
CWaterBuffer* CWaterBuffer::FindBuffer(int* p_x, int* p_y)
{
    CWaterBuffer* p_result = this;
    if (*p_x >= 8) {
        *p_x -= 8;
        p_result = p_result->m_unk0x08;
        if (p_result == NULL) {
            return NULL;
        }
    }
    if (*p_y >= 8) {
        *p_y -= 8;
        p_result = p_result->m_unk0x10;
    }
    return p_result;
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
