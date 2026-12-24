#include "boatcamera.h"
#include "engine/meinput.h"
#include "engine/memath.h"
#include "engine/methreedwords.h"
#include "game.h"

DECOMP_SIZE_ASSERT(CBoatCamera, 0xc0)

// FUNCTION: GRACHTEN 0x00424550
CString CBoatCamera::GetName()
{
    return "Boat Camera";
}

// FUNCTION: GRACHTEN 0x0042fc30
void CBoatCamera::VTable0x44(MEControl* p_target)
{
    MECameraControl::VTable0x44(p_target);
    if (m_unk0xa0) {
        m_unk0xb8 = FUN_0042fcb0();
        m_unk0xbc = m_unk0xa0->m_matrix.GetPosition().m_y + m_unk0xb0;
    }
}

// name guessed
static inline int ExponentOf(float p_value)
{
    return MEExponent(p_value);
}

// Like GetAxisY, but inlined here. Names guessed.
static inline MEVector3 AxisY(const METransform& p_matrix)
{
    return MEVector3(p_matrix.m_unk0x00[1], p_matrix.m_unk0x00[5], p_matrix.m_unk0x00[9]);
}

// The target's heading, or zero when there is no target. name guessed
// FUNCTION: GRACHTEN 0x0042fcb0
float CBoatCamera::FUN_0042fcb0()
{
    float angle = 0.0f; // name guessed
    if (m_unk0xa0) {
        const METransform& matrix = m_unk0xa0->m_matrix; // name guessed
        MEVector3 heading(-matrix.GetAxisZ().m_x, 0.0f, -matrix.GetAxisZ().m_z); // name guessed
        if (ExponentOf(heading.LengthSquared()) <= -15) {
            heading = MEVector3(-AxisY(matrix).m_x, 0.0f, -AxisY(matrix).m_z);
        }
        heading.Normalize();
        if (ExponentOf(heading.m_x) <= -15) {
            angle = heading.m_z < 0.0f ? 4.712389f : 1.5707964f;
        }
        else {
            angle = atan(heading.m_z / heading.m_x);
        }
        if (heading.m_x < 0.0f) {
            angle += 3.1415927f;
        }
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
    }
    return angle;
}

// name guessed
static inline void ClampInPlace(float& p_value, float p_min, float p_max)
{
    if (p_value < p_min) {
        p_value = p_min;
    }
    else if (p_value > p_max) {
        p_value = p_max;
    }
}

// GLOBAL: GRACHTEN 0x004ed124
static const float g_turnRate = 3.5f; // name guessed

// GLOBAL: GRACHTEN 0x004ed128
static const float g_climbRate = 5.0f; // name guessed

// The float's bits without the sign, by value. name guessed
static inline float AbsOf(float p_value)
{
    unsigned int bits = *(unsigned int*) &p_value & 0x7fffffff;
    return *(float*) &bits;
}

// name guessed
static inline CThreeDwords PositionOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[3], p_matrix.m_unk0x00[7], p_matrix.m_unk0x00[11]);
}

// How far p_position is from p_previous. name guessed
static inline CThreeDwords MovedFrom(const MEVector3& p_position, const CThreeDwords& p_previous)
{
    return CThreeDwords(
        p_position.m_x - p_previous.m_unk0x00,
        p_position.m_y - p_previous.m_unk0x04,
        p_position.m_z - p_previous.m_unk0x08
    );
}

// The axis is fetched out of line and the free operator* inlines here.
// name guessed
static inline void MoveAlongZ(METransform& p_matrix, float p_distance)
{
    p_matrix.Translate(p_distance * p_matrix.GetForward());
}

// The mouse moves the camera while button 0 or 1 is down; the heading follows
// FUN_0042fcb0 the shorter way round.
// FUNCTION: GRACHTEN 0x0042fdf0
void CBoatCamera::VTable0x08()
{
    if (!m_unk0xa0) {
        return;
    }

    if (g_activeInput && m_unk0xa4) {
        if (g_activeInput->m_buttons[0]) {
            m_unk0xac += g_activeInput->m_x;
            ClampInPlace(m_unk0xac, -2.0f, 50.0f);
            m_unk0xb0 += g_activeInput->m_y;
            ClampInPlace(m_unk0xb0, 0.0f, 50.0f);
        }
        else if (g_activeInput->m_buttons[1]) {
            m_unk0xb4 += g_activeInput->m_y * 0.2f;
            ClampInPlace(m_unk0xb4, -1.5707964f, 1.5707964f);
        }
    }

    // Turn the shorter way round. names guessed
    float time = g_game->m_frameTime * 0.001f;
    float turn = FUN_0042fcb0() - m_unk0xb8;
    float other = (turn > 0.0f ? -6.2831855f : 6.2831855f) + turn;
    if (AbsOf(turn) < AbsOf(other)) {
        m_unk0xb8 += min(1.0f, g_turnRate * time) * turn;
    }
    else {
        m_unk0xb8 += min(1.0f, g_turnRate * time) * other;
    }
    while (m_unk0xb8 < 0.0f) {
        m_unk0xb8 += 6.2831855f;
    }
    while (m_unk0xb8 > 6.2831855f) {
        m_unk0xb8 -= 6.2831855f;
    }

    // names guessed
    MEVector3 forward(cos(m_unk0xb8), 0.0f, sin(m_unk0xb8));
    CThreeDwords side(forward.m_z, 0.0f, -forward.m_x);
    MEVector3 position = m_unk0xa0->m_matrix.GetTranslation();
    position.m_y = (position.m_y + m_unk0xb0 - m_unk0xbc) * min(1.0f, g_climbRate * time) + m_unk0xbc;
    m_unk0xbc = position.m_y;

    METransform view; // name guessed
    view.m_unk0x00[0] = side.m_unk0x00;
    view.m_unk0x00[4] = side.m_unk0x04;
    view.m_unk0x00[8] = side.m_unk0x08;
    view.m_unk0x00[1] = 0.0f;
    view.m_unk0x00[5] = 1.0f;
    view.m_unk0x00[9] = 0.0f;
    view.m_unk0x00[2] = forward.m_x;
    view.m_unk0x00[6] = forward.m_y;
    view.m_unk0x00[10] = forward.m_z;
    view.SetPosition(position);
    MoveAlongZ(view, -m_unk0xac);
    view = view * METransform(MEVector3(0.0f, m_unk0xb4, 0.0f), MEVector3(0.0f, 0.0f, 0.0f));

    // The speed, from the move.
    m_unk0x94 = (1.0f / time) * (const MEVector3&) (const CThreeDwords&) MovedFrom(MEVector3(view.m_unk0x00[3], view.m_unk0x00[7], view.m_unk0x00[11]), PositionOf(m_matrix));
    m_matrix = view;
}
