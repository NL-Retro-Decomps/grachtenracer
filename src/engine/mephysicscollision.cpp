/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/menavigator.h"
#include "engine/mecontrol.h"

// The subtraction folds with MEVector3's own (0x00440a70) without moving that
// one out of fixedcamera.obj, as in CAvoidBoatsVector. The sums use MEVector3's
// operator, whose copy (0x00415a20) has to come from this file. Name guessed.
struct MEContactVector : public MEVector3 {
    MEVector3 operator-(const MEVector3& p_other) const
    {
        const MEVector3& a = *this;
        const MEVector3& b = p_other;
        return MEVector3(a.m_x - b.m_x, a.m_y - b.m_y, a.m_z - b.m_z);
    }
};

// Bounce needs no inline_depth pragma: it uses up VC6's inline budget. The
// vector constructor and the dot product never fit in a call's share, and
// the operators are calls from the second branch on. The helpers' sizes
// count towards that budget, so a change to one can move a call elsewhere.
// CrossOf's code has to equal Cross (0x00440aa0), which the original calls
// here. Its unused locals are inline-budget ballast, as in CViewVector: they
// leave no code, but without them VC6 compiles Bounce differently.
// All helper names guessed.
static inline MEVector3 CrossOf(const MEVector3& p_a, const MEVector3& p_b)
{
    int unusedA = 0;
    int unusedB = 0;
    return MEVector3(
        p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y,
        p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x
    );
}

static inline float DotOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return p_a.Dot(p_b);
}

static inline MEVector3 PositionOf(const MEControl* p_control)
{
    return p_control->m_matrix.GetTranslation();
}

static inline MEControl* ControlOf(const MEPhysicsNavigator* p_navigator)
{
    return p_navigator->m_control;
}

static inline void SubtractTurn(MEVector3& p_spin, const MEVector3& p_turn)
{
    p_spin.m_x -= p_turn.m_x;
    p_spin.m_y -= p_turn.m_y;
    p_spin.m_z -= p_turn.m_z;
}

// The contact velocity is relative to the other body, or to the fixed world
// if the other control has no physics navigator. Only a closing contact loses
// tangential speed and angular momentum and receives a normal impulse.
// Names guessed.
// FUNCTION: GRACHTEN 0x00494250
bool MEPhysicsNavigator::Bounce(const MEHit& p_hit, MEVector3& p_velocity)
{
    bool bounced = false; // name guessed
    MEPhysicsNavigator* other = NULL; // name guessed
    if (p_hit.m_control) {
        MENavigator* navigator = p_hit.m_control->m_navigator; // name guessed
        other = dynamic_cast<MEPhysicsNavigator*>(navigator);
    }
    const MEContactVector& point = (const MEContactVector&) p_hit.m_point;
    if (other) {
        MEVector3 arm = point - PositionOf(m_control);
        MEVector3 otherArm = point - PositionOf(other->m_control);
        MEVector3 speed = m_control->m_velocity + CrossOf(m_spin, arm); // name guessed
        MEVector3 otherSpeed = other->m_control->m_velocity + CrossOf(other->m_spin, otherArm); // name guessed
        p_velocity = ((const MEContactVector&) speed) - otherSpeed;
        const MEVector3& normal = p_hit.m_normal;
        if (DotOf(normal, p_velocity) < 0.0f) {
            float along = DotOf(normal, m_control->m_velocity);
            m_control->m_velocity = ((const MEContactVector&) m_control->m_velocity) - (((const MEContactVector&) m_control->m_velocity) - normal * along) * m_slideDamping;
            SubtractTurn(m_angularMomentum, m_angularMomentum * m_spinDamping);
            along = DotOf(normal, other->m_control->m_velocity);
            other->m_control->m_velocity = ((const MEContactVector&) other->m_control->m_velocity) -
                (((const MEContactVector&) other->m_control->m_velocity) - normal * along) * other->m_slideDamping;
            SubtractTurn(other->m_angularMomentum, other->m_angularMomentum * other->m_spinDamping);
            float strength = DotOf(p_velocity, normal);
            strength *= -(m_elasticity + 1.0f);
            strength /= (other->m_inverseMass + m_inverseMass) + DotOf(
                CrossOf(m_worldInverseInertia.TransformPoint(CrossOf(arm, normal)), arm) +
                CrossOf(other->m_worldInverseInertia.TransformPoint(CrossOf(otherArm, normal)), otherArm), normal);
            MEVector3 impulse = normal * strength;
            ApplyImpulseAt(impulse, p_hit.m_point);
            other->ApplyImpulseAt(impulse.Negated(), p_hit.m_point);
            bounced = true;
        }
    }
    else {
        MEVector3 arm = point - PositionOf(m_control);
        p_velocity = ControlOf(this)->m_velocity + CrossOf(m_spin, arm);
        const MEVector3& normal = p_hit.m_normal;
        if (DotOf(normal, p_velocity) < 0.0f) {
            float along = DotOf(normal, ControlOf(this)->m_velocity);
            m_control->m_velocity = ((const MEContactVector&) ControlOf(this)->m_velocity) -
                (((const MEContactVector&) ControlOf(this)->m_velocity) - normal * along) * m_slideDamping;
            m_angularMomentum.Subtract(m_angularMomentum * m_spinDamping);
            float strength = DotOf(p_velocity, normal);
            strength *= -(m_elasticity + 1.0f);
            float denominator = DotOf(CrossOf(m_worldInverseInertia.TransformPoint(CrossOf(arm, normal)), arm), normal) + m_inverseMass;
            MEVector3 impulse = normal * (strength / denominator);
            ApplyImpulseAt(impulse, p_hit.m_point);
            bounced = true;
        }
    }
    return bounced;
}
