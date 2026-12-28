/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/menavigator.h"
#include "engine/mecontrol.h"
#include "engine/methreedwords.h"

DECOMP_SIZE_ASSERT(MEPhysicsNavigator, 0x114)

// Starts as a box of half a unit on each side with a mass of 1.
// FUNCTION: GRACHTEN 0x004931f0
MEPhysicsNavigator::MEPhysicsNavigator(MEControl* p_control) :
    MENavigator(p_control), m_size(0.0f, 0.0f, 0.0f), m_friction(0.0f, 0.0f, 0.0f), m_friction2(0.0f, 0.0f, 0.0f),
    m_stepTime(0.0f), m_force(0.0f, 0.0f, 0.0f), m_torque(0.0f, 0.0f, 0.0f), m_angularMomentum(0.0f, 0.0f, 0.0f),
    m_spin(0.0f, 0.0f, 0.0f), m_freeMatrix(p_control->m_matrix), m_freeTime(0), m_stuckSteps(0), m_repeatForces(false),
    m_onlyInView(false), m_canSleep(false)
{
    SetBody(MEVector3(0.5f, 0.5f, 0.5f), 1.0f, 0.3f, MEVector3(0.0f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f));
    m_slideDamping = 0;
    m_spinDamping = 0;
}

// FUNCTION: GRACHTEN 0x00493dd0
METransform MEPhysicsNavigator::GetRotation() // name guessed
{
    return m_control->m_matrix.GetRotation();
}


// FUNCTION: GRACHTEN 0x00493e60
void MEPhysicsNavigator::SetBody(const MEVector3& p_size, float p_mass, float p_elasticity, const MEVector3& p_friction, const MEVector3& p_friction2)
{
    m_size = p_size;
    m_mass = p_mass;
    m_elasticity = p_elasticity;
    m_friction = p_friction;
    m_friction2 = p_friction2;
    m_inverseMass = 1.0f / p_mass;
    m_inverseInertia = METransform();
    m_inverseInertia.m_values[0] = InverseInertia(p_size.m_y, p_size.m_z);
    m_inverseInertia.m_values[5] = InverseInertia(p_size.m_x, p_size.m_z);
    m_inverseInertia.m_values[10] = InverseInertia(p_size.m_x, p_size.m_y);
}

// FUNCTION: GRACHTEN 0x00493f50
MEVector3 MEPhysicsNavigator::GetVelocityAt(const MEVector3& p_point)
{
    MEVector3 arm = p_point - m_control->m_matrix.GetPosition();
    MEVector3 spin = m_spin;
    return spin.Cross(arm) + m_control->m_velocity;
}

// FUNCTION: GRACHTEN 0x00494000
void MEPhysicsNavigator::AddForce(const MEVector3& p_force)
{
    m_force += p_force;
}

// The original loads m_control after the three additions; ours loads it first.
// FUNCTION: GRACHTEN 0x00494030
void MEPhysicsNavigator::AddForceAt(const MEVector3& p_force, const MEVector3& p_point)
{
    m_force += p_force;
    MEVector3 arm = p_point - m_control->m_matrix.GetPosition();
    MEVector3 torque = arm.Cross(p_force);
    m_torque.m_x += torque.m_x;
    m_torque.m_y += torque.m_y;
    m_torque.m_z += torque.m_z;
}

// FUNCTION: GRACHTEN 0x004940e0
void MEPhysicsNavigator::ApplyImpulse(const MEVector3& p_impulse)
{
    float scale = m_inverseMass;
    m_control->m_velocity = MEVector3(scale * p_impulse.m_x, scale * p_impulse.m_y, scale * p_impulse.m_z) + m_control->m_velocity;
}

// Bounce (0x00494250) calls it out of line.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x00494150
void MEPhysicsNavigator::ApplyImpulseAt(const MEVector3& p_impulse, const MEVector3& p_point)
{
    float scale = m_inverseMass;
    m_control->m_velocity = MEVector3(scale * p_impulse.m_x, scale * p_impulse.m_y, scale * p_impulse.m_z) + m_control->m_velocity;
    MEVector3 arm = p_point - m_control->m_matrix.GetPosition();
    MEVector3 cross = arm.Cross(p_impulse);
    m_angularMomentum += cross;
    m_spin = m_worldInverseInertia.TransformPoint(m_angularMomentum);
}
#pragma auto_inline(on)

static inline const MEVector3& AsVector(const CThreeDwords& p_vector)
{
    return (const MEVector3&) p_vector;
}

// The fourth column, built through CThreeDwords' out-of-line constructor, like
// the physics step's helper in engine/iffids/ids_00492d70.cpp. name guessed
static inline CThreeDwords PositionOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_values[3], p_matrix.m_values[7], p_matrix.m_values[11]);
}

// The length of one physics step in seconds; the physics step
// (engine/iffids/ids_00492d70.cpp) uses it too. name guessed
// GLOBAL: GRACHTEN 0x004eeaf0
extern const float g_physicsStep = 0.02f;

// The matrix scaled by p_scale, by value. name guessed
static inline METransform Scaled(METransform p_matrix, float p_scale)
{
    p_matrix.Scale(p_scale);
    return p_matrix;
}

// The rotation turns by the spin for one step and is made orthonormal again.
// name guessed
static inline void Turn(MEPhysicsNavigator* p_navigator)
{
    METransform spin; // name guessed
    spin.SetCrossMatrix(p_navigator->m_spin);
    METransform rotation = p_navigator->m_control->m_matrix.GetRotation(); // name guessed
    rotation = rotation + Scaled(spin * rotation, g_physicsStep);
    rotation.Orthonormalize();
    p_navigator->m_control->m_matrix.SetRotation(rotation);
}

// The spin from the angular momentum, through the inertia turned with the
// body, as at the start of the physics step. name guessed
static inline void UpdateSpin(MEPhysicsNavigator* p_navigator)
{
    METransform inverse = p_navigator->GetRotation(); // name guessed
    inverse.Transpose();
    p_navigator->m_worldInverseInertia = p_navigator->GetRotation() * p_navigator->m_inverseInertia * inverse;
    p_navigator->m_spin = p_navigator->m_worldInverseInertia.TransformPoint(p_navigator->m_angularMomentum);
}

// One step of the body: it moves and turns, the angular momentum follows the
// torque, and the spin is worked out again from it. names guessed
// FUNCTION: GRACHTEN 0x00494ad0
void MEPhysicsNavigator::Step()
{
    // The position follows the velocity, and the velocity the force.
    {
        MEVector3& velocity = m_control->m_velocity;
        CThreeDwords move(g_physicsStep * velocity.m_x, g_physicsStep * velocity.m_y, g_physicsStep * velocity.m_z); // name guessed
        CThreeDwords position = PositionOf(m_control->m_matrix); // name guessed
        m_control->m_matrix.SetPosition(AsVector(position) + AsVector(move));
    }
    {
        float scale = g_physicsStep * m_inverseMass;
        CThreeDwords push(scale * m_force.m_x, scale * m_force.m_y, (scale * m_force.m_z)); // name guessed
        m_control->m_velocity = AsVector(push) + m_control->m_velocity;
    }
    Turn(this);
    m_angularMomentum += MEVector3(g_physicsStep * m_torque.m_x, g_physicsStep * m_torque.m_y, g_physicsStep * m_torque.m_z);
    UpdateSpin(this);
}
