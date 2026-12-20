#include "engine/menavigator.h"
#include "engine/mecontrol.h"
#include "engine/methreedwords.h"

DECOMP_SIZE_ASSERT(MEPhysicsNavigator, 0x114)

// Starts as a box of half a unit on each side with a mass of 1.
// FUNCTION: GRACHTEN 0x004931f0
MEPhysicsNavigator::MEPhysicsNavigator(MEControl* p_control) :
    MENavigator(p_control), m_size(0.0f, 0.0f, 0.0f), m_unk0x20(0.0f, 0.0f, 0.0f), m_unk0x2c(0.0f, 0.0f, 0.0f),
    m_unk0x74(0.0f), m_force(0.0f, 0.0f, 0.0f), m_torque(0.0f, 0.0f, 0.0f), m_unk0x90(0.0f, 0.0f, 0.0f),
    m_spin(0.0f, 0.0f, 0.0f), m_unk0xd8(p_control->m_matrix), m_unk0x108(0), m_unk0x10c(0), m_unk0x110(false),
    m_unk0x111(false), m_unk0x112(false)
{
    SetBody(MEVector3(0.5f, 0.5f, 0.5f), 1.0f, 0.3f, MEVector3(0.0f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f));
    m_unk0x38 = 0;
    m_unk0x3c = 0;
}

// FUNCTION: GRACHTEN 0x00493dd0
METransform MEPhysicsNavigator::GetRotation() // name guessed
{
    return m_control->m_matrix.GetRotation();
}


// Effective match: the original pops the registers before the last fdivr.
// FUNCTION: GRACHTEN 0x00493e60
void MEPhysicsNavigator::SetBody(const MEVector3& p_size, float p_mass, float p_unk, const MEVector3& p_a, const MEVector3& p_b)
{
    m_size = p_size;
    m_mass = p_mass;
    m_unk0x1c = p_unk;
    m_unk0x20 = p_a;
    m_unk0x2c = p_b;
    m_unk0x40 = 1.0f / p_mass;
    m_inverseInertia = METransform();
    m_inverseInertia.m_unk0x00[0] = InverseInertia(p_size.m_y, p_size.m_z);
    m_inverseInertia.m_unk0x00[5] = InverseInertia(p_size.m_x, p_size.m_z);
    m_inverseInertia.m_unk0x00[10] = InverseInertia(p_size.m_x, p_size.m_y);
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
    m_force += p_force;
}

// The original loads m_control after the three additions; ours loads it first.
// FUNCTION: GRACHTEN 0x00494030
void MEPhysicsNavigator::AddForceAt(const MEVector3& p_force, const MEVector3& p_point)
{
    m_force += p_force;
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

// Bounce (0x00494250) calls it out of line.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x00494150
void MEPhysicsNavigator::ApplyImpulseAt(const MEVector3& p_impulse, const MEVector3& p_point)
{
    float scale = m_unk0x40;
    m_control->m_unk0x94 = MEVector3(scale * p_impulse.m_x, scale * p_impulse.m_y, scale * p_impulse.m_z) + m_control->m_unk0x94;
    MEVector3 arm = p_point - m_control->m_matrix.GetPosition();
    MEVector3 cross = arm.Cross(p_impulse);
    m_unk0x90 += cross;
    m_spin = m_unk0x9c.TransformPoint(m_unk0x90);
}
#pragma auto_inline(on)

// The cross product the exe calls out of line, in game/fixedcamera.cpp.
MEVector3 Cross(const MEVector3& p_a, const MEVector3& p_b); // 0x00440aa0, name guessed

// The two-body half builds each vector through CThreeDwords' out-of-line
// constructor 0x00413490, so its sums use it. names guessed
static inline CThreeDwords operator+(const CThreeDwords& p_a, const CThreeDwords& p_b)
{
    return CThreeDwords(p_a.m_unk0x00 + p_b.m_unk0x00, p_a.m_unk0x04 + p_b.m_unk0x04, p_a.m_unk0x08 + p_b.m_unk0x08);
}

static inline CThreeDwords operator-(const CThreeDwords& p_a, const CThreeDwords& p_b)
{
    return CThreeDwords(p_a.m_unk0x00 - p_b.m_unk0x00, p_a.m_unk0x04 - p_b.m_unk0x04, p_a.m_unk0x08 - p_b.m_unk0x08);
}

static inline CThreeDwords operator*(const CThreeDwords& p_a, float p_scale)
{
    return CThreeDwords(p_a.m_unk0x00 * p_scale, p_a.m_unk0x04 * p_scale, p_a.m_unk0x08 * p_scale);
}

static inline CThreeDwords Cross(const CThreeDwords& p_a, const CThreeDwords& p_b)
{
    return CThreeDwords(
        p_a.m_unk0x04 * p_b.m_unk0x08 - p_a.m_unk0x08 * p_b.m_unk0x04,
        p_a.m_unk0x08 * p_b.m_unk0x00 - p_a.m_unk0x00 * p_b.m_unk0x08,
        p_a.m_unk0x00 * p_b.m_unk0x04 - p_a.m_unk0x04 * p_b.m_unk0x00
    );
}

static inline const CThreeDwords& AsDwords(const MEVector3& p_vector)
{
    return (const CThreeDwords&) p_vector;
}

// From the body's position to p_point. name guessed
static inline CThreeDwords Arm(MEControl* p_control, const MEVector3& p_point)
{
    MEVector3 position = p_control->m_matrix.GetTranslation(); // name guessed
    return CThreeDwords(p_point.m_x - position.m_x, p_point.m_y - position.m_y, p_point.m_z - position.m_z);
}

static inline const MEVector3& AsVector(const CThreeDwords& p_vector)
{
    return (const MEVector3&) p_vector;
}

// Answers a hit: p_velocity gets the speed of the hit point against the other
// body, and if the bodies close in along the hit's normal, both lose their
// speed along it by m_unk0x38 and their turn by m_unk0x3c, and get the impulse
// of a bounce with restitution m_unk0x1c. A body without a physics navigator
// does not move. Returns whether it bounced. names guessed
// 40.9%. Still different: the exe calls MEVector3::Dot (0x00433310) out of
// line five times, and in the second half MEVector3's operators. Calling
// those out of line here (50.9%) moves their COMDATs into this object, and
// reccmp then loses three locale initializers (0x0041f050, 0x00440a50,
// 0x00492d50), so the second half uses the inline CThreeDwords sums.
// FUNCTION: GRACHTEN 0x00494250
bool MEPhysicsNavigator::Bounce(const MEHit& p_hit, MEVector3& p_velocity)
{
    const MEVector3& normal = p_hit.m_unk0x0c; // name guessed

    if (p_hit.m_control) {
        MEPhysicsNavigator* other = dynamic_cast<MEPhysicsNavigator*>(p_hit.m_control->m_navigator); // name guessed
        if (other) {
            CThreeDwords arm = Arm(m_control, p_hit.m_unk0x00);             // name guessed
            CThreeDwords otherArm = Arm(other->m_control, p_hit.m_unk0x00); // name guessed

            CThreeDwords speed = Cross(AsDwords(m_spin), arm) + AsDwords(m_control->m_unk0x94); // name guessed
            CThreeDwords otherSpeed = Cross(AsDwords(other->m_spin), otherArm) + AsDwords(other->m_control->m_unk0x94); // name guessed
            p_velocity = AsVector(speed - otherSpeed);

            if (!(normal.Dot(p_velocity) < 0.0f)) {
                return false;
            }

            float along = normal.Dot(m_control->m_unk0x94); // name guessed
            CThreeDwords slide = AsDwords(m_control->m_unk0x94) - AsDwords(normal) * along; // name guessed
            m_control->m_unk0x94 = AsVector(AsDwords(m_control->m_unk0x94) - slide * m_unk0x38);
            CThreeDwords turn = AsDwords(m_unk0x90) * m_unk0x3c; // name guessed
            m_unk0x90.m_x -= turn.m_unk0x00;
            m_unk0x90.m_y -= turn.m_unk0x04;
            m_unk0x90.m_z -= turn.m_unk0x08;

            along = normal.Dot(other->m_control->m_unk0x94);
            slide = AsDwords(other->m_control->m_unk0x94) - AsDwords(normal) * along;
            other->m_control->m_unk0x94 = AsVector(AsDwords(other->m_control->m_unk0x94) - slide * other->m_unk0x38);
            turn = AsDwords(other->m_unk0x90) * other->m_unk0x3c;
            other->m_unk0x90.m_x -= turn.m_unk0x00;
            other->m_unk0x90.m_y -= turn.m_unk0x04;
            other->m_unk0x90.m_z -= turn.m_unk0x08;

            float strength = -(m_unk0x1c + 1.0f) * p_velocity.Dot(normal); // name guessed
            CThreeDwords otherTerm = Cross(AsDwords(other->m_unk0x9c.TransformPoint(AsVector(Cross(otherArm, AsDwords(normal))))), otherArm); // name guessed
            CThreeDwords term = Cross(AsDwords(m_unk0x9c.TransformPoint(AsVector(Cross(arm, AsDwords(normal))))), arm); // name guessed
            strength /= other->m_unk0x40 + m_unk0x40 + AsVector(term + otherTerm).Dot(normal);
            CThreeDwords impulse = AsDwords(normal) * strength; // name guessed
            ApplyImpulseAt(AsVector(impulse), p_hit.m_unk0x00);
            other->ApplyImpulseAt(-AsVector(impulse), p_hit.m_unk0x00);
            return true;
        }
    }

    CThreeDwords arm = Arm(m_control, p_hit.m_unk0x00); // name guessed
    p_velocity = AsVector(AsDwords(m_control->m_unk0x94) + AsDwords(Cross(m_spin, AsVector(arm))));
    if (!(normal.Dot(p_velocity) < 0.0f)) {
        return false;
    }

    float along = normal.Dot(m_control->m_unk0x94); // name guessed
    CThreeDwords slide = AsDwords(m_control->m_unk0x94) - AsDwords(normal) * along; // name guessed
    m_control->m_unk0x94 = AsVector(AsDwords(m_control->m_unk0x94) - slide * m_unk0x38);
    m_unk0x90.Subtract(AsVector(AsDwords(m_unk0x90) * m_unk0x3c));
    float strength = -(m_unk0x1c + 1.0f) * p_velocity.Dot(normal); // name guessed
    CThreeDwords axis = AsDwords(Cross(AsVector(arm), normal)); // name guessed
    strength /= AsVector(AsDwords(Cross(m_unk0x9c.TransformPoint(AsVector(axis)), AsVector(arm)))).Dot(normal) + m_unk0x40;
    ApplyImpulseAt(AsVector(AsDwords(normal) * strength), p_hit.m_unk0x00);
    return true;
}

// The fourth column, built through CThreeDwords' out-of-line constructor, like
// the physics step's helper in engine/iffids/ids_00492d70.cpp. name guessed
static inline CThreeDwords PositionOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[3], p_matrix.m_unk0x00[7], p_matrix.m_unk0x00[11]);
}

// The length of one physics step in seconds; the physics step
// (engine/iffids/ids_00492d70.cpp) uses it too. name guessed
// GLOBAL: GRACHTEN 0x004eeaf0
extern const float g_physicsStep = 0.02f;

// The matrix scaled by p_scale, by value. name guessed
static inline METransform Scaled(METransform p_matrix, float p_scale)
{
    p_matrix.FUN_0046a4a0(p_scale);
    return p_matrix;
}

// The rotation turns by the spin for one step and is made orthonormal again.
// name guessed
static inline void Turn(MEPhysicsNavigator* p_navigator)
{
    METransform spin; // name guessed
    spin.SetCrossMatrix(p_navigator->m_spin);
    METransform rotation = p_navigator->m_control->m_matrix.GetRotation(); // name guessed
    rotation = rotation + Scaled(spin * rotation, g_physicsStep);
    rotation.Orthonormalize();
    p_navigator->m_control->m_matrix.SetRotation(rotation);
}

// The spin from the angular momentum, through the inertia turned with the
// body, as at the start of the physics step. name guessed
static inline void UpdateSpin(MEPhysicsNavigator* p_navigator)
{
    METransform inverse = p_navigator->GetRotation(); // name guessed
    inverse.Transpose();
    p_navigator->m_unk0x9c = p_navigator->GetRotation() * p_navigator->m_inverseInertia * inverse;
    p_navigator->m_spin = p_navigator->m_unk0x9c.TransformPoint(p_navigator->m_unk0x90);
}

// One step of the body: it moves and turns, the angular momentum follows the
// torque, and the spin is worked out again from it. names guessed
// FUNCTION: GRACHTEN 0x00494ad0
void MEPhysicsNavigator::FUN_00494ad0()
{
    // The position follows the velocity, and the velocity the force.
    {
        MEVector3& velocity = m_control->m_unk0x94; // name guessed
        CThreeDwords move(g_physicsStep * velocity.m_x, g_physicsStep * velocity.m_y, g_physicsStep * velocity.m_z); // name guessed
        CThreeDwords position = PositionOf(m_control->m_matrix); // name guessed
        m_control->m_matrix.SetPosition(AsVector(position) + AsVector(move));
    }
    {
        float scale = g_physicsStep * m_unk0x40; // name guessed
        CThreeDwords push(scale * m_force.m_x, scale * m_force.m_y, (scale * m_force.m_z)); // name guessed
        m_control->m_unk0x94 = AsVector(push) + m_control->m_unk0x94;
    }
    Turn(this);
    m_unk0x90 += MEVector3(g_physicsStep * m_torque.m_x, g_physicsStep * m_torque.m_y, g_physicsStep * m_torque.m_z);
    UpdateSpin(this);
}
