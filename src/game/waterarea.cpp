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

// The exe keeps this copy among the item list source's code (objectlist.cpp),
// whose destructor deletes the areas, so the class body probably defined it
// inline. Nothing decompiled deletes an area yet, so it is out of line here.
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
    float acrossFrom = MEVector2(-m_size.m_y, m_size.m_x).Dot(from) / (m_unk0x10 * 0.5f + g_waypointMargin); // name guessed
    float acrossTo = MEVector2(-m_size.m_y, m_size.m_x).Dot(to) / (m_unk0x10 * 0.5f + g_waypointMargin);     // name guessed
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

// The four sampling points start at the origin. Name guessed.
struct CWaterSample : MEVector3 { // SIZE 0x0c
    CWaterSample();
};

#pragma auto_inline(off)
CWaterSample::CWaterSample() : MEVector3(0.0f, 0.0f, 0.0f)
{
}
#pragma auto_inline(on)

DECOMP_SIZE_ASSERT(CWaterSample, 0x0c)

// Apply inlines the arithmetic but calls the vector constructor at
// 0x00413490 and Dot at 0x00433310. Names guessed.
#pragma inline_depth(0)
static __forceinline MEVector3 CopyXYZ(const MEVector3& p_a)
{
    return MEVector3(p_a.m_x, p_a.m_y, p_a.m_z);
}

static __forceinline MEVector3 Scaled(const MEVector3& p_axis, float p_scale)
{
    return MEVector3(p_axis.m_x * p_scale, p_axis.m_y * p_scale, p_axis.m_z * p_scale);
}

// For the first arm, VC6 uses the scale still on the x87 stack for x.
static inline MEVector3 Arm(const MEVector3& p_axis, float p_size)
{
    return MEVector3((p_size) * p_axis.m_x, p_axis.m_y * p_size, p_axis.m_z * p_size);
}

static inline float Dot(const MEVector3& p_a, const MEVector3& p_b)
{
    return p_a.Dot(p_b);
}

static inline void AddOppositeForceAt(MEPhysicsNavigator* p_navigator, const MEVector3& p_force, const MEVector3& p_point)
{
    p_navigator->AddForceAt(-p_force, p_point);
}
#pragma inline_depth()

// The part of a vector along an axis. The exe copies the
// part once more through the constructor before it scales it. name guessed
static inline MEVector3 Along(const MEVector3& p_axis, float p_dot)
{
    return CopyXYZ(Scaled(p_axis, p_dot));
}

static inline void SubtractDrag(MEVector3& p_force, const MEVector3& p_drag) // name guessed
{
    p_force.m_x -= p_drag.m_x;
    p_force.m_y -= p_drag.m_y;
    p_force.m_z -= p_drag.m_z;
}

// GLOBAL: GRACHTEN 0x004edac8
static const float g_buoyancy = 1600.0f; // name guessed

// GLOBAL: GRACHTEN 0x004edacc
static const float g_waterDamping = 400.0f; // name guessed

// Sample the water at four points on the boat's X and Z axes. Each submerged
// point gets lift based on depth and damping based on its vertical speed.
// With any point in the water, m_unk0x20 damps the boat's velocity and
// m_unk0x2c damps its spin with pairs of opposing forces. names guessed
// FUNCTION: GRACHTEN 0x00459420
void CWaterActuator::Apply(MEPhysicsNavigator* p_navigator)
{
    if (!g_objectList.m_unk0x00->m_unk0x20) {
        return;
    }

    float volume = p_navigator->m_size.m_y * (p_navigator->m_size.m_x * (p_navigator->m_size.m_z)) * 2.0f; // name guessed
    MEControl* control = p_navigator->m_control; // name guessed

    float heights[4]; // name guessed
    CWaterSample samples[4]; // name guessed
    samples[0].m_x = p_navigator->m_size.m_x * 0.5f;
    samples[1].m_x = p_navigator->m_size.m_x * -0.5f;
    samples[2].m_z = p_navigator->m_size.m_z * 0.5f;
    samples[3].m_z = p_navigator->m_size.m_z * -0.5f;
    int i;
    for (i = 0; i < 4; i++) {
        MEVector3& point = samples[i]; // name guessed
        point = control->m_matrix.TransformPoint(point);
    }

    float average = 0.0f; // name guessed
    for (i = 0; i < 4; i++) {
        heights[i] = g_objectList.m_unk0x00->m_unk0x20->FUN_00457c60(samples[i]);
        average += heights[i];
    }
    average *= 0.25f;

    bool inWater = false; // name guessed
    const CWaterSample* point = samples; // name guessed
    const float* height = heights; // name guessed
    for (i = 0; i < 4; i++, height++, point++) {
        const MEVector3& sample = *point; // name guessed
        float bottom = sample.m_y - p_navigator->m_size.m_y;     // name guessed
        float level = (*height - average) * 0.5f + average; // name guessed
        if (bottom < level) {
            float depth = (level - bottom) / (p_navigator->m_size.m_y * 2.0f); // name guessed
            inWater = true;
            if (1.0f < depth) {
                depth = 1.0f;
            }
            MEVector3 lift(0.0f, (g_buoyancy * depth) * volume, 0.0f); // name guessed
            SubtractDrag(lift, MEVector3(0.0f, (g_waterDamping * p_navigator->GetVelocityAt(sample).m_y) * volume, 0.0f));
            p_navigator->AddForceAt(lift, sample);
        }
    }

    if (inWater) {
        MEVector3 force(0.0f, 0.0f, 0.0f); // name guessed
        MEVector3 position = control->m_matrix.GetTranslation(); // name guessed
        METransform& matrix = control->m_matrix; // name guessed
#pragma inline_depth(0)
        MEVector3 axisX(matrix.m_unk0x00[0], matrix.m_unk0x00[4], matrix.m_unk0x00[8]);  // name guessed
        MEVector3 axisY(matrix.m_unk0x00[1], matrix.m_unk0x00[5], matrix.m_unk0x00[9]);  // name guessed
        MEVector3 axisZ(matrix.m_unk0x00[2], matrix.m_unk0x00[6], matrix.m_unk0x00[10]); // name guessed
#pragma inline_depth()

        // The speed along each axis.
        MEVector3 speed = control->m_unk0x94; // name guessed
        SubtractDrag(force, Along(axisX, Dot(axisX, speed)) * p_navigator->m_unk0x20.m_x);
        SubtractDrag(force, Along(axisY, Dot(axisY, speed)) * p_navigator->m_unk0x20.m_y);
        SubtractDrag(force, Along(axisZ, Dot(axisZ, speed)) * p_navigator->m_unk0x20.m_z);
        p_navigator->AddForce(force);

        // The spin about each axis, as two opposite forces at the ends of another.
#pragma inline_depth(0)
        MEVector3 spin(p_navigator->m_spin); // name guessed
#pragma inline_depth()
        force = Along(axisX, Dot(axisY, spin)) * p_navigator->m_unk0x2c.m_x;
        p_navigator->AddForceAt(-force, position + Arm(axisZ, p_navigator->m_size.m_z));
        p_navigator->AddForceAt(force, position - axisZ * p_navigator->m_size.m_z);
        force = Along(axisZ, Dot(axisX, spin)) * p_navigator->m_unk0x2c.m_y;
        p_navigator->AddForceAt(-force, position + axisY * p_navigator->m_size.m_y);
        p_navigator->AddForceAt(force, position - axisY * p_navigator->m_size.m_y);
        force = Along(axisY, Dot(axisZ, spin)) * p_navigator->m_unk0x2c.m_z;
        AddOppositeForceAt(p_navigator, force, position + axisX * p_navigator->m_size.m_x);
#pragma inline_depth(0)
        p_navigator->AddForceAt(force, position.Difference(axisX * p_navigator->m_size.m_x));
#pragma inline_depth()
    }
}
