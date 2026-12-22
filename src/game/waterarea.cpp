#include <afx.h>
#include <vector>

// Keep the vector arithmetic inline and call the three-float constructor.
#pragma inline_depth(1)
#include "engine/mevector3.h"
#pragma inline_depth()
#include "waterarea.h"
#include "engine/memath.h"
#include "engine/menavigator.h"
#include "objectlist.h"
#include "watercontrol.h"

DECOMP_SIZE_ASSERT(CWaterArea, 0x24)

// The editor draws the waypoint with this much extra room on either side.
// GLOBAL: GRACHTEN 0x004edac4
extern const float g_waypointMargin = 6.0f; // name guessed

// Destroy clears the members first, so their own destructors find NULL.
// FUNCTION: GRACHTEN 0x00411910
CWaterArea::~CWaterArea()
{
    Destroy();
}

// The four accessors are only called from the level editor's big slot
// (CLevelEditor::UpdateMusic), which keeps them out of line: their copies sit
// after it, at 0x00427ec0. They were probably inline in the class.

// FUNCTION: GRACHTEN 0x00427ec0
void CWaterArea::SetPosition(const MEVector2& p_position)
{
    m_position = p_position;
    FUN_004591f0();
}

// FUNCTION: GRACHTEN 0x00427ee0
void CWaterArea::SetSize(const MEVector2& p_size)
{
    m_size = p_size;
    FUN_004591f0();
}

// FUNCTION: GRACHTEN 0x00427f00
float CWaterArea::GetWidth() const // name guessed
{
    return m_unk0x10;
}

// FUNCTION: GRACHTEN 0x00427f10
void CWaterArea::SetUnk0x10(float p_unk0x10)
{
    m_unk0x10 = p_unk0x10;
    FUN_004591f0();
}

// The level editor's big slot news these with a position, a size and 0x10;
// the controls and the springs stay NULL until FUN_004591f0. names guessed
// FUNCTION: GRACHTEN 0x00458990
CWaterArea::CWaterArea(const MEVector2& p_position, const MEVector2& p_size, float p_unk0x10)
    : m_position(p_position), m_size(p_size), m_unk0x10(p_unk0x10),
      m_unk0x14(NULL), m_unk0x18(NULL), m_unk0x1c(NULL), m_unk0x20(NULL)
{
}

// The sign bit of the two floats' difference in sign; takes copies, which the
// exe stores before it compares them. name guessed
static inline unsigned int SignsDiffer(float p_a, float p_b)
{
    return (*(unsigned int*) &p_a ^ *(unsigned int*) &p_b) & 0x80000000;
}

// p_vector turned a quarter. name guessed
static inline MEVector2 Perpendicular(const MEVector2& p_vector)
{
    return MEVector2(-p_vector.m_y, p_vector.m_x);
}

// Whether the step from p_from to p_to crosses the area's line (through
// m_position, along m_size) between its two sides, with 6 to spare.
// name guessed
// 63.8%: the original keeps the first offset's x on the FPU stack and loads
// the second offset back from memory for its second product.
// FUNCTION: GRACHTEN 0x00458b40
bool CWaterArea::Crosses(const MEVector2& p_from, const MEVector2& p_to)
{
    MEVector2 from = p_from - m_position; // name guessed
    float alongFrom = from.Dot(m_size);   // name guessed
    MEVector2 to = p_to - m_position;     // name guessed
    float alongTo = to.Dot(m_size);       // name guessed
    if (SignsDiffer(alongTo, alongFrom)) {
        float acrossFrom = Perpendicular(m_size).Dot(from) / (m_unk0x10 * 0.5f + g_waypointMargin); // name guessed
        float acrossTo = Perpendicular(m_size).Dot(to) / (m_unk0x10 * 0.5f + g_waypointMargin);     // name guessed
        float across = (acrossTo - acrossFrom) * alongFrom / (alongTo - alongFrom) + acrossFrom;    // name guessed
        return across >= -1.0f && across <= 1.0f;
    }
    return false;
}

// Drops the springs and the controls; each control gets its slot 0x04 call
// first. The first three releases call the out-of-line copy (0x00404530) the
// way an inlined MERefPtr::Clear does when VC6 doesn't inline through it; the
// last one is inlined. name guessed
// FUNCTION: GRACHTEN 0x00459180
void CWaterArea::Destroy()
{
    if (m_unk0x14) {
        m_unk0x14->ReleaseCount();
        m_unk0x14.m_ptr = NULL;
    }
    if (m_unk0x18) {
        m_unk0x18->ReleaseCount();
        m_unk0x18.m_ptr = NULL;
    }
    if (m_unk0x1c) {
        m_unk0x1c->VTable0x04();
        if (m_unk0x1c) {
            m_unk0x1c->ReleaseCount();
            m_unk0x1c.m_ptr = NULL;
        }
    }
    if (m_unk0x20) {
        m_unk0x20->VTable0x04();
        MERelease(m_unk0x20.m_ptr);
    }
}

// The control is the last argument so VC6 loads it before building the matrix. name guessed
static inline void SetBuoyMatrix(const METransform& p_matrix, MEControl* p_buoy)
{
    p_buoy->m_matrix = p_matrix;
}

// FUNCTION: GRACHTEN 0x004591f0
void CWaterArea::FUN_004591f0()
{
    if (m_unk0x1c) {
        MEVector2 side = m_position + MEVector2(-m_size.m_y, m_size.m_x) * m_unk0x10 * 0.5f; // name guessed
        SetBuoyMatrix(METransform(MEVector3(side.m_x, 0.0f, side.m_y)), m_unk0x1c);
        m_unk0x14->m_a = MESpringEnd(NULL, MEVector3(side.m_x, -5.0f, side.m_y));
    }
    if (m_unk0x20) {
        MEVector2 side = m_position.Difference(MEVector2(-m_size.m_y, m_size.m_x) * m_unk0x10 * 0.5f); // name guessed
        SetBuoyMatrix(METransform(MEVector3(side.m_x, 0.0f, side.m_y)), m_unk0x20);
        m_unk0x18->m_a = MESpringEnd(NULL, MEVector3(side.m_x, -5.0f, side.m_y));
    }
}

// Tests the line from p_from to p_to against the two controls of the area,
// the one at 0x1c first. name guessed
// FUNCTION: GRACHTEN 0x00459380
bool CWaterArea::Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick)
{
    if (m_unk0x1c && m_unk0x1c->VTable0x28(p_from, p_to, p_pick)) {
        return true;
    }
    if (m_unk0x20 && m_unk0x20->VTable0x28(p_from, p_to, p_pick)) {
        return true;
    }
    return false;
}

// An end of a spring in world space: no control, only the point. name guessed
// FUNCTION: GRACHTEN 0x00459400
MESpringEnd::MESpringEnd(const MEVector3& p_point) : m_control(NULL), m_point(p_point)
{
}
