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

DECOMP_SIZE_ASSERT(MESpringActuator, 0x34)

// An end of a spring in world space: no control, only the point. name guessed
// FUNCTION: GRACHTEN 0x00459400
MESpringEnd::MESpringEnd(const MEVector3& p_point) : m_control(NULL), m_point(p_point)
{
}

// FUNCTION: GRACHTEN 0x0049a180
MESpringActuator::MESpringActuator(
    const MESpringEnd& p_a,
    const MESpringEnd& p_b,
    float p_unk0x28,
    float p_unk0x2c,
    float p_unk0x30
)
    : m_controlA(p_a.m_control), m_pointA(p_a.m_point), m_controlB(p_b.m_control), m_pointB(p_b.m_point),
      m_unk0x28(p_unk0x28), m_unk0x2c(p_unk0x2c), m_unk0x30(p_unk0x30)
{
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
