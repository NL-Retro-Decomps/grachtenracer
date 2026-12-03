#include "engine/menavigator.h"
#include "engine/mecontrol.h"

DECOMP_SIZE_ASSERT(MEPhysicsNavigator, 0x114)

// Starts as a box of half a unit on each side with a mass of 1.
// FUNCTION: GRACHTEN 0x004931f0
MEPhysicsNavigator::MEPhysicsNavigator(MEControl* p_control) :
    MENavigator(p_control), m_size(0.0f, 0.0f, 0.0f), m_unk0x20(0.0f, 0.0f, 0.0f), m_unk0x2c(0.0f, 0.0f, 0.0f),
    m_unk0x74(0.0f), m_force(0.0f, 0.0f, 0.0f), m_torque(0.0f, 0.0f, 0.0f), m_unk0x90(0.0f, 0.0f, 0.0f),
    m_spin(0.0f, 0.0f, 0.0f), m_unk0xd8(p_control->m_matrix), m_unk0x108(0), m_unk0x10c(0), m_unk0x110(false),
    m_unk0x111(false), m_unk0x112(false)
{
    SetBody(MEVector3(0.5f, 0.5f, 0.5f), 1.0f, 0.3f, MEVector3(0.0f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f));
    m_unk0x38 = 0;
    m_unk0x3c = 0;
}

// STUB: GRACHTEN 0x004936b0
void MEPhysicsNavigator::VTable0x04()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00493dd0
METransform MEPhysicsNavigator::GetRotation() // name guessed
{
    return m_control->m_matrix.GetRotation();
}

// FUNCTION: GRACHTEN 0x00493df0
void MEPhysicsNavigator::FUN_00493df0()
{
    m_unk0x90 = MEVector3(0.0f, 0.0f, 0.0f);
    m_spin = MEVector3(0.0f, 0.0f, 0.0f);
}

// Effective match: the original pops the registers before the last fdivr.
// FUNCTION: GRACHTEN 0x00493e60
void MEPhysicsNavigator::SetBody(const MEVector3& p_size, float p_mass, float p_unk, const MEVector3& p_a, const MEVector3& p_b)
{
    m_size = p_size;
    m_mass = p_mass;
    m_unk0x1c = p_unk;
    m_unk0x20 = p_a;
    m_unk0x2c = p_b;
    m_unk0x40 = 1.0f / p_mass;
    m_inverseInertia = METransform();
    m_inverseInertia.m_unk0x00[0] = InverseInertia(p_size.m_y, p_size.m_z);
    m_inverseInertia.m_unk0x00[5] = InverseInertia(p_size.m_x, p_size.m_z);
    m_inverseInertia.m_unk0x00[10] = InverseInertia(p_size.m_x, p_size.m_y);
}

// FUNCTION: GRACHTEN 0x00493f50
MEVector3 MEPhysicsNavigator::GetVelocityAt(const MEVector3& p_point)
{
    MEVector3 arm = p_point - m_control->m_matrix.GetPosition();
    MEVector3 spin = m_spin;
    return spin.Cross(arm) + m_control->m_unk0x94;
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
void MEPhysicsNavigator::FUN_004940e0(const MEVector3& p_unk)
{
    float scale = m_unk0x40;
    m_control->m_unk0x94 = MEVector3(scale * p_unk.m_x, scale * p_unk.m_y, scale * p_unk.m_z) + m_control->m_unk0x94;
}

// FUNCTION: GRACHTEN 0x00494150
void MEPhysicsNavigator::ApplyImpulseAt(const MEVector3& p_impulse, const MEVector3& p_point)
{
    float scale = m_unk0x40;
    m_control->m_unk0x94 = MEVector3(scale * p_impulse.m_x, scale * p_impulse.m_y, scale * p_impulse.m_z) + m_control->m_unk0x94;
    MEVector3 arm = p_point - m_control->m_matrix.GetPosition();
    MEVector3 cross = arm.Cross(p_impulse);
    m_unk0x90 += cross;
    m_spin = m_unk0x9c.TransformPoint(m_unk0x90);
}
