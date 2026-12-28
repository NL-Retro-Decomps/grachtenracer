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
// With any point in the water, m_damping damps the boat's velocity and
// m_spinDamping damps its spin with pairs of opposing forces. names guessed
// FUNCTION: GRACHTEN 0x00459420
void CWaterActuator::Apply(MEPhysicsNavigator* p_navigator)
{
    if (!g_objectList.m_scenery->m_water) {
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
        heights[i] = g_objectList.m_scenery->m_water->GetHeight(samples[i]);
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
        MEVector3 axisX(matrix.m_values[0], matrix.m_values[4], matrix.m_values[8]);
        MEVector3 axisY(matrix.m_values[1], matrix.m_values[5], matrix.m_values[9]);
        MEVector3 axisZ(matrix.m_values[2], matrix.m_values[6], matrix.m_values[10]);
#pragma inline_depth()

        // The speed along each axis.
        MEVector3 speed = control->m_velocity;
        SubtractDrag(force, Along(axisX, Dot(axisX, speed)) * p_navigator->m_friction.m_x);
        SubtractDrag(force, Along(axisY, Dot(axisY, speed)) * p_navigator->m_friction.m_y);
        SubtractDrag(force, Along(axisZ, Dot(axisZ, speed)) * p_navigator->m_friction.m_z);
        p_navigator->AddForce(force);

        // The spin about each axis, as two opposite forces at the ends of another.
#pragma inline_depth(0)
        MEVector3 spin(p_navigator->m_spin); // name guessed
#pragma inline_depth()
        force = Along(axisX, Dot(axisY, spin)) * p_navigator->m_friction2.m_x;
        p_navigator->AddForceAt(-force, position + Arm(axisZ, p_navigator->m_size.m_z));
        p_navigator->AddForceAt(force, position - axisZ * p_navigator->m_size.m_z);
        force = Along(axisZ, Dot(axisX, spin)) * p_navigator->m_friction2.m_y;
        p_navigator->AddForceAt(-force, position + axisY * p_navigator->m_size.m_y);
        p_navigator->AddForceAt(force, position - axisY * p_navigator->m_size.m_y);
        force = Along(axisY, Dot(axisZ, spin)) * p_navigator->m_friction2.m_z;
        AddOppositeForceAt(p_navigator, force, position + axisX * p_navigator->m_size.m_x);
#pragma inline_depth(0)
        p_navigator->AddForceAt(force, position.Difference(axisX * p_navigator->m_size.m_x));
#pragma inline_depth()
    }
}
