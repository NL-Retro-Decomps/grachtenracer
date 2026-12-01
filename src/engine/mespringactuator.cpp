#include "engine/meactuator.h"
#include "engine/mecontrol.h"

inline MEVector3 MESpringActuator::GetPointA() const
{
    if (m_controlA) {
        return m_controlA->m_matrix.TransformPoint(m_pointA);
    }
    return m_pointA;
}

inline MEVector3 MESpringActuator::GetPointB() const
{
    if (m_controlB) {
        return m_controlB->m_matrix.TransformPoint(m_pointB);
    }
    return m_pointB;
}

// STUB: GRACHTEN 0x0049a1f0
void MESpringActuator::Apply(MEPhysicsNavigator* p_navigator)
{
    // TODO
}

// 89%: the original keeps the argument in eax and reads m_controlB only after
// clearing m_controlA.
// FUNCTION: GRACHTEN 0x0049a470
void MESpringActuator::VTable0x0c(MEControl* p_control)
{
    if (m_controlA == p_control) {
        m_controlA = NULL;
        m_pointA = GetPointB();
    }
    else if (m_controlB == p_control) {
        m_controlB = NULL;
        m_pointB = GetPointA();
    }
}
