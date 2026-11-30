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

// FUNCTION: GRACHTEN 0x00494000
void MEPhysicsNavigator::AddForce(const MEVector3& p_force)
{
    m_force.m_x += p_force.m_x;
    m_force.m_y += p_force.m_y;
    m_force.m_z += p_force.m_z;
}
