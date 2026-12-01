#include "engine/menavigator.h"
#include "engine/mecontrol.h"

// STUB: GRACHTEN 0x004931f0
MEPhysicsNavigator::MEPhysicsNavigator(MEControl* p_control) : MENavigator(p_control)
{
    // TODO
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
    m_force.m_x += p_force.m_x;
    m_force.m_y += p_force.m_y;
    m_force.m_z += p_force.m_z;
}

// The original loads m_control after the three additions; ours loads it first.
// FUNCTION: GRACHTEN 0x00494030
void MEPhysicsNavigator::AddForceAt(const MEVector3& p_force, const MEVector3& p_point)
{
    m_force.m_x += p_force.m_x;
    m_force.m_y += p_force.m_y;
    m_force.m_z += p_force.m_z;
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
