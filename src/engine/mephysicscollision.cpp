#include "engine/menavigator.h"
#include "engine/mecontrol.h"

// Keep the vector calls here. The other physics file also supplies a locale initializer.
// The cross product the exe calls out of line, in game/fixedcamera.cpp.
MEVector3 Cross(const MEVector3& p_a, const MEVector3& p_b); // 0x00440aa0, name guessed

#pragma inline_depth(0)
// The dot products are calls even where the surrounding operators inline. Name guessed.
static inline float DotOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return p_a.Dot(p_b);
}
#pragma inline_depth()

#pragma inline_depth(0)
// From the body to the contact point. Name guessed.
static inline MEVector3 Arm(MEControl* p_control, const MEVector3& p_point)
{
    MEVector3 position = p_control->m_matrix.GetTranslation();
    return MEVector3(p_point.m_x - position.m_x, p_point.m_y - position.m_y, p_point.m_z - position.m_z);
}

#pragma inline_depth()
// Name guessed.
static inline void SubtractTurn(MEVector3& p_spin, const MEVector3& p_turn)
{
    p_spin.m_x -= p_turn.m_x;
    p_spin.m_y -= p_turn.m_y;
    p_spin.m_z -= p_turn.m_z;
}

// The contact velocity is relative to the other body, or to the fixed world
// if the other control has no physics navigator. Only a closing contact loses
// tangential speed and angular momentum and receives a normal impulse.
// Names guessed. The two paths still differ in registers and temporary slots.
// FUNCTION: GRACHTEN 0x00494250
bool MEPhysicsNavigator::Bounce(const MEHit& p_hit, MEVector3& p_velocity)
{
    MEPhysicsNavigator* other = NULL; // name guessed
    if (p_hit.m_control) {
        MENavigator* navigator = p_hit.m_control->m_navigator; // name guessed
        other = dynamic_cast<MEPhysicsNavigator*>(navigator);
    }
    if (other) {
#pragma inline_depth(1)
        MEVector3 arm = Arm(m_control, p_hit.m_unk0x00); // name guessed
        MEVector3 otherArm = Arm(other->m_control, p_hit.m_unk0x00); // name guessed
        MEVector3 speeds[2] = {
            m_spin.Cross(arm) + m_control->m_unk0x94,
            other->m_spin.Cross(otherArm) + other->m_control->m_unk0x94
        };
        p_velocity = speeds[0] - speeds[1];
        const MEVector3& normal = p_hit.m_unk0x0c; // name guessed
        if (DotOf(normal, p_velocity) < 0.0f) {
            float along = DotOf(normal, m_control->m_unk0x94);
            m_control->m_unk0x94 = m_control->m_unk0x94 - (m_control->m_unk0x94 - normal * along) * m_unk0x38;
            SubtractTurn(m_unk0x90, m_unk0x90 * m_unk0x3c);
            along = DotOf(normal, other->m_control->m_unk0x94);
            other->m_control->m_unk0x94 = other->m_control->m_unk0x94 -
                (other->m_control->m_unk0x94 - normal * along) * other->m_unk0x38;
            SubtractTurn(other->m_unk0x90, other->m_unk0x90 * other->m_unk0x3c);
            float strength = -(m_unk0x1c + 1.0f) * DotOf(p_velocity, normal);
            strength /= other->m_unk0x40 + m_unk0x40 + DotOf(
                m_unk0x9c.TransformPoint(arm.Cross(normal)).Cross(arm) +
                other->m_unk0x9c.TransformPoint(otherArm.Cross(normal)).Cross(otherArm), normal);
            MEVector3 impulse = normal * strength; // name guessed
#pragma inline_depth(0)
            ApplyImpulseAt(impulse, p_hit.m_unk0x00);
            other->ApplyImpulseAt(impulse.Negated(), p_hit.m_unk0x00);
            return true;
        }
    }
    else {
        MEVector3 position = m_control->m_matrix.GetTranslation();
        MEVector3 arm = p_hit.m_unk0x00.Difference(position); // name guessed
        MEControl* control = m_control;
        p_velocity = control->m_unk0x94 + Cross(m_spin, arm);
        const MEVector3& normal = p_hit.m_unk0x0c; // name guessed
        if (normal.Dot(p_velocity) < 0.0f) {
            float along = normal.Dot(m_control->m_unk0x94);
            // Both velocity reads use the control from before the products.
            // Keep them separate so VC6 forms the two addresses at the calls.
            control = m_control;
            MEControl* inner = m_control;
            m_control->m_unk0x94 = control->m_unk0x94.Difference(
                inner->m_unk0x94.Difference(normal * along) * m_unk0x38);
            m_unk0x90.Subtract(m_unk0x90 * m_unk0x3c);
#pragma inline_depth(1)
            float strength = -(m_unk0x1c + 1.0f) * DotOf(p_velocity, normal);
            float denominator = DotOf(Cross(m_unk0x9c.TransformPoint(Cross(arm, normal)), arm), normal) + m_unk0x40;
#pragma inline_depth(0)
            MEVector3 impulse = normal * (strength / denominator); // name guessed
            ApplyImpulseAt(impulse, p_hit.m_unk0x00);
            return true;
        }
    }
    return false;
#pragma inline_depth()
}
