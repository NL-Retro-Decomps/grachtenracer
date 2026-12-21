#include "engine/meactuator.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"

// World position of an end, which may be attached to a control. name guessed
static inline MEVector3 GetPoint(const MESpringEnd& p_end)
{
    if (p_end.m_control) {
        return p_end.m_control->m_matrix.TransformPoint(p_end.m_point);
    }
    return p_end.m_point;
}

// Apply keeps the copy constructor out of line for the second end.
#pragma inline_depth(0)
inline MEVector3 MESpringActuator::GetPointB() const
{
    if (m_b.m_control) {
        return m_b.m_control->m_matrix.TransformPoint(m_b.m_point);
    }
    return m_b.m_point;
}
#pragma inline_depth()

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

// name guessed
static inline MEVector3 Damping(float p_scale, const MEVector3& p_velocity)
{
    return MEVector3(p_scale * p_velocity.m_x, p_scale * p_velocity.m_y, p_scale * p_velocity.m_z);
}

// VC6 loads the y component before multiplying by the stiffness. name guessed
static inline MEVector3 Pull(float p_stiffness, const MEVector3& p_direction)
{
    return MEVector3(p_stiffness * p_direction.m_x, (p_direction.m_y) * p_stiffness, p_stiffness * p_direction.m_z);
}

// The power of two of a float; Apply copies the length first, so it takes it
// by value, like the copies in mestrafingcamera.cpp and canalbounds.cpp.
// name guessed
static inline int ExponentOf(float p_value)
{
    return ((*(const unsigned int*) &p_value >> 23) & 0xff) - 0x7f;
}

// The final subtraction calls the vector constructor at 0x00413490. name guessed
#pragma inline_depth(0)
static inline MEVector3 SpringForce(const MEVector3& p_pull, const MEVector3& p_drag)
{
    return MEVector3(p_pull.m_x - p_drag.m_x, p_pull.m_y - p_drag.m_y, p_pull.m_z - p_drag.m_z);
}

// For the second end the original calls that constructor for every product
// and for the reversed direction as well. names guessed
static inline MEVector3 Scaled(const MEVector3& p_vector, float p_scale)
{
    return MEVector3(p_vector.m_x * p_scale, p_vector.m_y * p_scale, p_vector.m_z * p_scale);
}

static inline MEVector3 Reversed(const MEVector3& p_vector)
{
    return MEVector3(-p_vector.m_x, -p_vector.m_y, -p_vector.m_z);
}
#pragma inline_depth()

// Pulls the body's end of the spring towards the other end: the force grows
// with the stretch past the rest length (0x28) times the stiffness (0x2c),
// less the end's velocity times the damping (0x30). names guessed
// FUNCTION: GRACHTEN 0x0049a1f0
void MESpringActuator::Apply(MEPhysicsNavigator* p_navigator)
{
    MEVector3 a = GetPoint(m_a); // name guessed
    MEVector3 b = GetPointB(); // name guessed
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
            MEVector3 force = SpringForce(Pull(m_unk0x2c, direction) * stretch,
                                          Damping(m_unk0x30, p_navigator->GetVelocityAt(a))); // name guessed
            p_navigator->AddForceAt(force, a);
        }
        else {
            p_navigator->AddForceAt(
                Scaled(Scaled(Reversed(direction), m_unk0x2c), stretch)
                    .Difference(Scaled(p_navigator->GetVelocityAt(b), m_unk0x30)),
                b
            );
        }
    }
}

// When one control goes away, move its end to the other end's world position.
// FUNCTION: GRACHTEN 0x0049a470
void MESpringActuator::VTable0x0c(MEControl* p_control)
{
    if (m_a.m_control == p_control) {
        m_a.m_control = NULL;
        m_a.m_point = GetPoint(m_b);
    }
    else if (m_b.m_control == p_control) {
        m_b.m_control = NULL;
        m_b.m_point = GetPoint(m_a);
    }
}
