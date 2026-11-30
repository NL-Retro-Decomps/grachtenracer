#include "engine/meactuator.h"
#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0047d1d0
void MEGravityActuator::Apply(MEPhysicsNavigator* p_navigator)
{
    float mass = p_navigator->m_mass;
    p_navigator->AddForce(MEVector3(mass * m_gravity.m_x, mass * m_gravity.m_y, mass * m_gravity.m_z));
}
