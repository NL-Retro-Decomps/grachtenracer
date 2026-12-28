/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
// (CLevelEditor::Update), which keeps them out of line: their copies sit
// after it, at 0x00427ec0. They were probably inline in the class.

// FUNCTION: GRACHTEN 0x00427ec0
void CWaterArea::SetPosition(const MEVector2& p_position)
{
    m_position = p_position;
    PlaceBuoys();
}

// FUNCTION: GRACHTEN 0x00427ee0
void CWaterArea::SetSize(const MEVector2& p_size)
{
    m_size = p_size;
    PlaceBuoys();
}

// FUNCTION: GRACHTEN 0x00427f00
float CWaterArea::GetWidth() const // name guessed
{
    return m_width;
}

// FUNCTION: GRACHTEN 0x00427f10
void CWaterArea::SetWidth(float p_width)
{
    m_width = p_width;
    PlaceBuoys();
}

// The level editor's big slot news these with a position, a size and 0x10;
// the controls and the springs stay NULL until PlaceBuoys. names guessed
// FUNCTION: GRACHTEN 0x00458990
CWaterArea::CWaterArea(const MEVector2& p_position, const MEVector2& p_size, float p_width)
    : m_position(p_position), m_size(p_size), m_width(p_width),
      m_firstSpring(NULL), m_secondSpring(NULL), m_firstBuoy(NULL), m_secondBuoy(NULL)
{
}

// The sign bit of the two floats' difference in sign; takes copies, which the
// exe stores before it compares them. name guessed
static inline unsigned int SignsDiffer(float p_a, float p_b)
{
    return (*(unsigned int*) &p_b ^ *(unsigned int*) &p_a) & 0x80000000;
}

// p_vector turned a quarter. name guessed
static inline MEVector2 Perpendicular(const MEVector2& p_vector)
{
    return MEVector2(-p_vector.m_y, p_vector.m_x);
}

// Whether the step from p_from to p_to crosses the area's line (through
// m_position, along m_size) between its two sides, with 6 to spare.
// name guessed
// FUNCTION: GRACHTEN 0x00458b40
bool CWaterArea::Crosses(const MEVector2& p_from, const MEVector2& p_to)
{
    float alongFrom = (p_from - m_position).Dot(m_size); // name guessed
    float alongTo = (p_to - m_position).Dot(m_size);     // name guessed
    if (SignsDiffer(alongTo, alongFrom)) {
        float acrossFrom = Perpendicular(m_size).Dot(p_from - m_position) / (m_width * 0.5f + g_waypointMargin); // name guessed
        float acrossTo = Perpendicular(m_size).Dot(p_to - m_position) / (m_width * 0.5f + g_waypointMargin);     // name guessed
        float across = (acrossTo - acrossFrom) * alongFrom / (alongTo - alongFrom) + acrossFrom; // name guessed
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
    if (m_firstSpring) {
        m_firstSpring->ReleaseCount();
        m_firstSpring.m_ptr = NULL;
    }
    if (m_secondSpring) {
        m_secondSpring->ReleaseCount();
        m_secondSpring.m_ptr = NULL;
    }
    if (m_firstBuoy) {
        m_firstBuoy->Kill();
        if (m_firstBuoy) {
            m_firstBuoy->ReleaseCount();
            m_firstBuoy.m_ptr = NULL;
        }
    }
    if (m_secondBuoy) {
        m_secondBuoy->Kill();
        MERelease(m_secondBuoy.m_ptr);
    }
}

// The control is the last argument so VC6 loads it before building the matrix. name guessed
static inline void SetBuoyMatrix(const METransform& p_matrix, MEControl* p_buoy)
{
    p_buoy->m_matrix = p_matrix;
}

// FUNCTION: GRACHTEN 0x004591f0
void CWaterArea::PlaceBuoys()
{
    if (m_firstBuoy) {
        MEVector2 side = m_position + MEVector2(-m_size.m_y, m_size.m_x) * m_width * 0.5f; // name guessed
        SetBuoyMatrix(METransform(MEVector3(side.m_x, 0.0f, side.m_y)), m_firstBuoy);
        m_firstSpring->m_a = MESpringEnd(NULL, MEVector3(side.m_x, -5.0f, side.m_y));
    }
    if (m_secondBuoy) {
        MEVector2 side = m_position.Difference(MEVector2(-m_size.m_y, m_size.m_x) * m_width * 0.5f); // name guessed
        SetBuoyMatrix(METransform(MEVector3(side.m_x, 0.0f, side.m_y)), m_secondBuoy);
        m_secondSpring->m_a = MESpringEnd(NULL, MEVector3(side.m_x, -5.0f, side.m_y));
    }
}

// Tests the line from p_from to p_to against the two controls of the area,
// the one at 0x1c first. name guessed
// FUNCTION: GRACHTEN 0x00459380
bool CWaterArea::Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick)
{
    if (m_firstBuoy && m_firstBuoy->Pick(p_from, p_to, p_pick)) {
        return true;
    }
    if (m_secondBuoy && m_secondBuoy->Pick(p_from, p_to, p_pick)) {
        return true;
    }
    return false;
}

// An end of a spring in world space: no control, only the point. name guessed
// FUNCTION: GRACHTEN 0x00459400
MESpringEnd::MESpringEnd(const MEVector3& p_point) : m_control(NULL), m_point(p_point)
{
}
