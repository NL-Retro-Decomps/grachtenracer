#include "engine/meactuator.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"
#include "engine/methreedwords.h"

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

// The second half of Apply builds its vectors through CThreeDwords'
// out-of-line constructor 0x00413490, as the inline budget cut them in the
// original. names guessed
static inline CThreeDwords operator*(const CThreeDwords& p_a, float p_scale)
{
    return CThreeDwords(p_a.m_unk0x00 * p_scale, p_a.m_unk0x04 * p_scale, p_a.m_unk0x08 * p_scale);
}

static inline CThreeDwords operator-(const CThreeDwords& p_a)
{
    return CThreeDwords(-p_a.m_unk0x00, -p_a.m_unk0x04, -p_a.m_unk0x08);
}

static inline MEVector3 Scaled(float p_scale, const MEVector3& p_vector)
{
    return MEVector3(p_scale * p_vector.m_x, p_scale * p_vector.m_y, p_scale * p_vector.m_z);
}

// The power of two of a float; Apply copies the length first, so it takes it
// by value, like the copies in mestrafingcamera.cpp and canalbounds.cpp.
// name guessed
static inline int ExponentOf(float p_value)
{
    return ((*(const unsigned int*) &p_value >> 23) & 0xff) - 0x7f;
}

// These inline into Apply but keep their own calls: the original's inline
// budget ran out there. names guessed
#pragma inline_depth(0)
static inline MEVector3 WorldPoint(const MESpringEnd& p_end)
{
    if (p_end.m_control) {
        return p_end.m_control->m_matrix.TransformPoint(p_end.m_point);
    }
    return p_end.m_point;
}
#pragma inline_depth()

// Pulls the body's end of the spring towards the other end: the force grows
// with the stretch past the rest length (0x28) times the stiffness (0x2c),
// less the end's velocity times the damping (0x30). names guessed
// 92%: the exe copies the other end's point with CThreeDwords' copy
// constructor (0x00419e20), where ours calls MEVector3's; one product of the
// stiffness takes its operands the other way round; and at the end the exe
// calls MEVector3::operator- (0x00440a70) out of line, where ours inlines it:
// calling it from here would put its COMDAT copy in this file and unpair
// fixedcamera.cpp's guard initializer 0x00440a50 (95% otherwise).
// FUNCTION: GRACHTEN 0x0049a1f0
void MESpringActuator::Apply(MEPhysicsNavigator* p_navigator)
{
    MEVector3 a = GetPointA(); // name guessed
    MEVector3 b = WorldPoint(m_b); // name guessed
    MEVector3 direction(b.m_x - a.m_x, b.m_y - a.m_y, b.m_z - a.m_z); // name guessed
#pragma inline_depth(0)
    float length = sqrt(direction.LengthSquared()); // name guessed
#pragma inline_depth()
    if (ExponentOf(length) > -15) {
        float scale = 1.0f / length; // name guessed
        direction.m_x *= scale;
        direction.m_y *= scale;
        direction.m_z *= scale;
        float stretch = length - m_unk0x28; // name guessed
        if (p_navigator->m_control == m_a.m_control) {
            MEVector3 drag = Scaled(m_unk0x30, p_navigator->GetVelocityAt(a)); // name guessed
            MEVector3 pull = Scaled(m_unk0x2c, direction); // name guessed
            pull = MEVector3(pull.m_x * stretch, pull.m_y * stretch, pull.m_z * stretch);
            CThreeDwords force(pull.m_x - drag.m_x, pull.m_y - drag.m_y, pull.m_z - drag.m_z); // name guessed
            p_navigator->AddForceAt((const MEVector3&) force, a);
        }
        else {
            p_navigator->AddForceAt(
                (const MEVector3&) (-(const CThreeDwords&) direction * m_unk0x2c * stretch)
                    - (const MEVector3&) ((const CThreeDwords&) p_navigator->GetVelocityAt(b) * m_unk0x30),
                b
            );
        }
    }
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
