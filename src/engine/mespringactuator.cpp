#include "engine/meactuator.h"
#include "engine/mecontrol.h"

inline MEVector3 MESpringActuator::GetPointA() const
{
    if (m_a.m_control) {
        return m_a.m_control->m_matrix.TransformPoint(m_a.m_point);
    }
    return m_a.m_point;
}

inline MEVector3 MESpringActuator::GetPointB() const
{
    if (m_b.m_control) {
        return m_b.m_control->m_matrix.TransformPoint(m_b.m_point);
    }
    return m_b.m_point;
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
    : m_a(p_a), m_b(p_b),
      m_unk0x28(p_unk0x28), m_unk0x2c(p_unk0x2c), m_unk0x30(p_unk0x30)
{
}

// STUB: GRACHTEN 0x0049a1f0
void MESpringActuator::Apply(MEPhysicsNavigator* p_navigator)
{
    // TODO
}

// 89%: the original keeps the argument in eax and reads m_b.m_control only after
// clearing m_a.m_control.
// FUNCTION: GRACHTEN 0x0049a470
void MESpringActuator::VTable0x0c(MEControl* p_control)
{
    if (m_a.m_control == p_control) {
        m_a.m_control = NULL;
        m_a.m_point = GetPointB();
    }
    else if (m_b.m_control == p_control) {
        m_b.m_control = NULL;
        m_b.m_point = GetPointA();
    }
}
