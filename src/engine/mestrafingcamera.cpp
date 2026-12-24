#include "engine/mecontrol.h"
#include "engine/meinput.h"
#include "game/game.h"

// FUNCTION: GRACHTEN 0x0042c950
CString MEStrafingCamera::GetName()
{
    return "Strafe Camera";
}

// The strafing camera below runs out of VC6's inline budget: it inlines
// METransform::GetPosition and GetAxisZ but calls the vector constructor
// inside them (0x00413490, see engine/methreedwords.h). These two stand in
// for them there. names guessed
static inline CThreeDwords PositionOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[3], p_matrix.m_unk0x00[7], p_matrix.m_unk0x00[11]);
}

static inline CThreeDwords AxisZOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[2], p_matrix.m_unk0x00[6], p_matrix.m_unk0x00[10]);
}

// Builds the scaled velocity through CThreeDwords' out-of-line constructor
// (0x413490) as the inline budget cut it in the original. name guessed
static inline CThreeDwords ScaledBy(float p_scale, const MEVector3& p_vector)
{
    return CThreeDwords(p_scale * p_vector.m_x, p_scale * p_vector.m_y, p_scale * p_vector.m_z);
}

// The power of two of a float; this caller copies the float first, so it
// takes it by value, like canalbounds.cpp's. name guessed
static inline int ExponentOf(float p_value)
{
    return ((*(const unsigned int*) &p_value >> 23) & 0xff) - 0x7f;
}

// FUNCTION: GRACHTEN 0x0048b260
void MEStrafingCamera::VTable0x08()
{
    if (g_activeInput && m_unk0xa4) {
        float time = min(g_game->m_frameTime * 0.001f, 0.5f); // name guessed: seconds, at most half of one
        METransform matrix; // name guessed
        m_yaw += g_activeInput->m_x * 0.18849556f;
        float turn = g_activeInput->m_y * 0.12566371f; // name guessed
        turn = turn > -1.5707964f - m_pitch ? turn : -1.5707964f - m_pitch;
        turn = turn < 1.5707964f - m_pitch ? turn : 1.5707964f - m_pitch;
        m_pitch += turn;
        m_unk0xb4 = 0.0f;
        matrix.FUN_0046a4d0(MEVector3(m_yaw, 0.0f, 0.0f));
        float speed = 6.9444447f; // name guessed: 25 km/h with Shift, 200 without
        if (!g_keyboard->m_keysHeld[VK_SHIFT]) {
            speed = 55.555557f;
        }
        METransform& current = m_matrix; // name guessed
        matrix.SetPosition((const MEVector3&) (const CThreeDwords&) PositionOf(current));
        if (g_keyboard->m_keysHeld[VK_RIGHT]) {
            matrix.Translate(speed * time * matrix.GetAxisX());
        }
        if (g_keyboard->m_keysHeld[VK_LEFT]) {
            matrix.Translate(-(speed * time) * matrix.GetAxisX());
        }
        if (g_keyboard->m_keysHeld[VK_CONTROL]) {
            if (g_keyboard->m_keysHeld[VK_UP]) {
                matrix.Translate(speed * time * matrix.GetAxisY());
            }
            if (g_keyboard->m_keysHeld[VK_DOWN]) {
                matrix.Translate(-(speed * time) * matrix.GetAxisY());
            }
        }
        else {
            if (g_keyboard->m_keysHeld[VK_UP]) {
                matrix.Translate(speed * time * (const MEVector3&) (const CThreeDwords&) AxisZOf(matrix));
            }
            if (g_keyboard->m_keysHeld[VK_DOWN]) {
                matrix.Translate(-(speed * time) * (const MEVector3&) (const CThreeDwords&) AxisZOf(matrix));
            }
        }
        matrix = matrix * METransform(MEVector3(0.0f, m_pitch, 0.0f), MEVector3(0.0f, 0.0f, 0.0f));
        MEVector3 moved = matrix.GetPosition() - current.GetPosition(); // name guessed
        if (ExponentOf(time) <= -15) {
            m_unk0x94 = MEVector3(0.0f, 0.0f, 0.0f);
        }
        else {
            CThreeDwords velocity = ScaledBy(1.0f / time, moved); // name guessed
            m_unk0x94 = (const MEVector3&) velocity;
        }
        current = matrix;
    }
}
