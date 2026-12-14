#include "waterarea.h"
#include "engine/memath.h"
#include "engine/menavigator.h"
#include "engine/methreedwords.h"
#include "objectlist.h"
#include "watercontrol.h"

DECOMP_SIZE_ASSERT(CWaterArea, 0x24)

// The exe keeps this copy among the item list source's code (objectlist.cpp),
// whose destructor deletes the areas, so the class body probably defined it
// inline. Nothing decompiled deletes an area yet, so it is out of line here.
// Destroy clears the members first, so their own destructors find NULL.
// FUNCTION: GRACHTEN 0x00411910
CWaterArea::~CWaterArea()
{
    Destroy();
}

// The three setters are only called from the level editor's big slot
// (CLevelEditor::VTable0x14), which keeps them out of line: their copies sit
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

// Whether the step from p_from to p_to crosses the area's line (through
// m_position, along m_size) between its two sides, with 6 to spare.
// name guessed
// 53.75%: the original keeps the first offset's x on the FPU stack and stores
// the two along values in the parameter slots before the sign test.
// FUNCTION: GRACHTEN 0x00458b40
bool CWaterArea::Crosses(const MEVector2& p_from, const MEVector2& p_to)
{
    MEVector2 from = p_from - m_position; // name guessed
    float alongFrom = from.Dot(m_size);   // name guessed
    MEVector2 to = p_to - m_position;     // name guessed
    float alongTo = to.Dot(m_size);       // name guessed
    if (!MESignDiff(alongTo, alongFrom)) {
        return false;
    }
    float acrossFrom = MEVector2(-m_size.m_y, m_size.m_x).Dot(from) / (m_unk0x10 * 0.5f + 6.0f); // name guessed
    float acrossTo = MEVector2(-m_size.m_y, m_size.m_x).Dot(to) / (m_unk0x10 * 0.5f + 6.0f);     // name guessed
    float across = (acrossTo - acrossFrom) * alongFrom / (alongTo - alongFrom) + acrossFrom; // name guessed
    return across >= -1.0f && across <= 1.0f;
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

// 75.52%: the second side calls the out-of-line MEVector2::operator-
// (0x004231f0, see engine/mevector2.cpp), which our header keeps inline for
// the callers that match; the first side loads m_unk0x1c earlier.
// FUNCTION: GRACHTEN 0x004591f0
void CWaterArea::FUN_004591f0()
{
    if (m_unk0x1c) {
        MEVector2 side = m_position + MEVector2(-m_size.m_y, m_size.m_x) * m_unk0x10 * 0.5f; // name guessed
        m_unk0x1c->m_matrix = METransform(MEVector3(side.m_x, 0.0f, side.m_y));
        m_unk0x14->m_a = MESpringEnd(NULL, MEVector3(side.m_x, -5.0f, side.m_y));
    }
    if (m_unk0x20) {
        MEVector2 side = m_position - MEVector2(-m_size.m_y, m_size.m_x) * m_unk0x10 * 0.5f; // name guessed
        m_unk0x20->m_matrix = METransform(MEVector3(side.m_x, 0.0f, side.m_y));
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

// The exe also keeps the areas' scalar deleting destructor (0x00428060): the
// item source's destructor deletes the areas with it. Nothing decompiled
// deletes an area yet, so this unused destructor call keeps the copy in the
// build; remove it once that destructor is decompiled. name guessed
#pragma inline_depth(0)
void FUN_water_area_holder(CWaterArea* p_area) // name guessed
{
    p_area->~CWaterArea();
}
#pragma inline_depth()

// The exe builds each vector of the water's physics through CThreeDwords'
// out-of-line constructor 0x00413490, so the sums here use it. names guessed
static inline CThreeDwords operator+(const CThreeDwords& p_a, const CThreeDwords& p_b)
{
    return CThreeDwords(p_a.m_unk0x00 + p_b.m_unk0x00, p_a.m_unk0x04 + p_b.m_unk0x04, p_a.m_unk0x08 + p_b.m_unk0x08);
}

static inline CThreeDwords operator-(const CThreeDwords& p_a, const CThreeDwords& p_b)
{
    return CThreeDwords(p_a.m_unk0x00 - p_b.m_unk0x00, p_a.m_unk0x04 - p_b.m_unk0x04, p_a.m_unk0x08 - p_b.m_unk0x08);
}

static inline CThreeDwords operator-(const CThreeDwords& p_a)
{
    return CThreeDwords(-p_a.m_unk0x00, -p_a.m_unk0x04, -p_a.m_unk0x08);
}

static inline CThreeDwords operator*(const CThreeDwords& p_a, float p_scale)
{
    return CThreeDwords(p_a.m_unk0x00 * p_scale, p_a.m_unk0x04 * p_scale, p_a.m_unk0x08 * p_scale);
}

// The part of a vector along an axis, scaled by p_scale. The exe copies the
// part once more through the constructor before it scales it. name guessed
static inline CThreeDwords Along(const CThreeDwords& p_axis, float p_dot, float p_scale)
{
    CThreeDwords along = p_axis * p_dot; // name guessed
    return CThreeDwords(along.m_unk0x00, along.m_unk0x04, along.m_unk0x08) * p_scale;
}

static inline float Dot(const CThreeDwords& p_a, const CThreeDwords& p_b)
{
    return ((const MEVector3&) p_a).Dot((const MEVector3&) p_b);
}

// The four ends of the boat's box ask the water for its height there. An end
// below the water's level (half way between the height there and the average)
// gets a lift, less the end's vertical speed. If any end is in the water, the
// boat's speed and spin along each of its axes are damped by m_unk0x20 and
// m_unk0x2c; the spin through two opposite forces at the ends of a second
// axis. names guessed
// 35.1%. Still different: the exe calls MEVector3::Dot (0x00433310) out of
// line and builds the lift before it asks for the corner's speed; the stack
// layout follows from that.
// FUNCTION: GRACHTEN 0x00459420
void CWaterActuator::Apply(MEPhysicsNavigator* p_navigator)
{
    if (!g_objectList.m_unk0x00->m_unk0x20) {
        return;
    }

    float volume = p_navigator->m_size.m_y * (p_navigator->m_size.m_z * p_navigator->m_size.m_x) * 2.0f; // name guessed
    MEControl* control = p_navigator->m_control; // name guessed

    CThreeDwords corners[4]; // name guessed
    corners[0].m_unk0x00 = p_navigator->m_size.m_x * 0.5f;
    corners[1].m_unk0x00 = p_navigator->m_size.m_x * -0.5f;
    corners[2].m_unk0x08 = p_navigator->m_size.m_z * 0.5f;
    corners[3].m_unk0x08 = p_navigator->m_size.m_z * -0.5f;
    int i;
    for (i = 0; i < 4; i++) {
        (MEVector3&) corners[i] = control->m_matrix.TransformPoint((const MEVector3&) corners[i]);
    }

    float heights[4];   // name guessed
    float total = 0.0f; // name guessed
    for (i = 0; i < 4; i++) {
        heights[i] = g_objectList.m_unk0x00->m_unk0x20->FUN_00457c60((const MEVector3&) corners[i]);
        total += heights[i];
    }
    float average = total * 0.25f; // name guessed

    bool inWater = false; // name guessed
    for (i = 0; i < 4; i++) {
        const MEVector3& corner = (const MEVector3&) corners[i]; // name guessed
        float bottom = corner.m_y - p_navigator->m_size.m_y;     // name guessed
        float level = (heights[i] - average) * 0.5f + average;   // name guessed
        if (bottom < level) {
            float depth = (level - bottom) / (p_navigator->m_size.m_y * 2.0f); // name guessed
            inWater = true;
            if (1.0f < depth) {
                depth = 1.0f;
            }
            MEVector3 lift(0.0f, depth * 1600.0f * volume, 0.0f); // name guessed
            MEVector3 velocity = p_navigator->GetVelocityAt(corner); // name guessed
            p_navigator->AddForceAt(MEVector3(lift.m_x, lift.m_y - velocity.m_y * 400.0f * volume, lift.m_z), corner);
        }
    }

    if (!inWater) {
        return;
    }

    MEVector3 force(0.0f, 0.0f, 0.0f); // name guessed
    CThreeDwords& drag = (CThreeDwords&) force; // name guessed
    MEVector3 translation = control->m_matrix.GetTranslation(); // name guessed
    const CThreeDwords& position = (const CThreeDwords&) translation; // name guessed
    METransform& matrix = control->m_matrix; // name guessed
    CThreeDwords axisX(matrix.m_unk0x00[0], matrix.m_unk0x00[4], matrix.m_unk0x00[8]);  // name guessed
    CThreeDwords axisY(matrix.m_unk0x00[1], matrix.m_unk0x00[5], matrix.m_unk0x00[9]);  // name guessed
    CThreeDwords axisZ(matrix.m_unk0x00[2], matrix.m_unk0x00[6], matrix.m_unk0x00[10]); // name guessed

    // The speed along each axis.
    MEVector3 speed = control->m_unk0x94; // name guessed
    const CThreeDwords& velocity = (const CThreeDwords&) speed; // name guessed
    CThreeDwords part = Along(axisX, Dot(axisX, velocity), p_navigator->m_unk0x20.m_x); // name guessed
    drag.m_unk0x00 -= part.m_unk0x00;
    drag.m_unk0x04 -= part.m_unk0x04;
    drag.m_unk0x08 -= part.m_unk0x08;
    part = Along(axisY, Dot(axisY, velocity), p_navigator->m_unk0x20.m_y);
    drag.m_unk0x00 -= part.m_unk0x00;
    drag.m_unk0x04 -= part.m_unk0x04;
    drag.m_unk0x08 -= part.m_unk0x08;
    part = Along(axisZ, Dot(axisZ, velocity), p_navigator->m_unk0x20.m_z);
    drag.m_unk0x00 -= part.m_unk0x00;
    drag.m_unk0x04 -= part.m_unk0x04;
    drag.m_unk0x08 -= part.m_unk0x08;
    p_navigator->AddForce((const MEVector3&) drag);

    // The spin about each axis, as two opposite forces at the ends of another.
    CThreeDwords spin((const CThreeDwords&) p_navigator->m_spin); // name guessed
    CThreeDwords turn = Along(axisX, Dot(axisY, spin), p_navigator->m_unk0x2c.m_x); // name guessed
    p_navigator->AddForceAt((const MEVector3&) -turn, (const MEVector3&) (position + axisZ * p_navigator->m_size.m_z));
    p_navigator->AddForceAt((const MEVector3&) turn, (const MEVector3&) (position - axisZ * p_navigator->m_size.m_z));
    turn = Along(axisZ, Dot(axisX, spin), p_navigator->m_unk0x2c.m_y);
    p_navigator->AddForceAt((const MEVector3&) -turn, (const MEVector3&) (position + axisY * p_navigator->m_size.m_y));
    p_navigator->AddForceAt((const MEVector3&) turn, (const MEVector3&) (position - axisY * p_navigator->m_size.m_y));
    turn = Along(axisY, Dot(axisZ, spin), p_navigator->m_unk0x2c.m_z);
    p_navigator->AddForceAt((const MEVector3&) -turn, (const MEVector3&) (position + axisX * p_navigator->m_size.m_x));
    p_navigator->AddForceAt((const MEVector3&) turn, (const MEVector3&) (position - axisX * p_navigator->m_size.m_x));
}
