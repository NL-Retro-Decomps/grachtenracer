#include "engine/mesplinenavigator.h"

#include <math.h>

#include "engine/mecontrol.h"
#include "game/game.h"
#include "game/gameinfo.h"

DECOMP_SIZE_ASSERT(MESplineNavigator, 0x3c)

// The constructor inlines the key count. The update calls GetCount
// (0x00480740) out of line. name guessed
static inline unsigned int KeyCount(const CEntryBuffer& p_keys)
{
    return p_keys.m_unk0x04 == NULL ? 0 : p_keys.m_unk0x08 - p_keys.m_unk0x04;
}

// The time of the first key, 0 when there are none. name guessed
static inline float GetStartTime(const MESpline& p_spline)
{
    if (KeyCount(p_spline.m_keys) > 0) {
        const CEntryBufferEntry* first = p_spline.m_keys.m_unk0x04; // name guessed
        return first->m_unk0x04;
    }
    return 0.0f;
}

// Starts at speed 1, looping and on; when p_name names a spline file it
// reads the spline from it and starts at the time of the first key.
// names guessed
// FUNCTION: GRACHTEN 0x00480020
MESplineNavigator::MESplineNavigator(MEControl* p_control, const char* p_name)
    : MENavigator(p_control), m_speed(1), m_time(0.0f), m_loop(true), m_active(true)
{
    if (p_name) {
        CGameInfoParams params(p_name); // name guessed
        if (params.m_unk0x00) {
            MESpline spline;          // name guessed
            CGameInfoFile file(params); // name guessed
            ReadSpline(params, file, &spline);
            m_spline = spline;
            m_time = GetStartTime(m_spline);
        }
    }
}

// name guessed
static inline float GetEndTime(const MESpline& p_spline)
{
    if (p_spline.m_keys.GetCount() > 0) {
        const CEntryBufferEntry* first = p_spline.m_keys.m_unk0x04; // name guessed
        return first[p_spline.m_keys.GetCount() - 1].m_unk0x04;
    }
    return 0.0f;
}

// GetValue keeps its size check out of line for the first four values.
// The last two calls in the rotation block inline it. name guessed
static inline float SplineValue(MESpline& p_spline, int p_index)
{
    return p_spline.GetValue(p_index);
}

// name guessed
static inline void SetComponent(float& p_component, float p_value)
{
    p_component = p_value;
}

// Moves the time on by the frame time times the speed, wraps it around the
// keys when the spline loops (or stops at either end when it does not), and
// puts the control where the spline is then: the position from values 0 to
// 2, the velocity from how far that moved, and the rotation from values 3 to
// 5. A value the spline does not have keeps what the control had. names guessed
// FUNCTION: GRACHTEN 0x00480370
void MESplineNavigator::VTable0x04()
{
    if (!m_active) {
        return;
    }
    float time = g_game->m_frameTime * m_speed * 0.001 + m_time; // name guessed
    MESpline& spline = m_spline; // name guessed
    float start = spline.m_keys.GetCount() > 0 ? spline.m_keys.m_unk0x04[0].m_unk0x04 : 0.0f; // name guessed
    float end = GetEndTime(m_spline); // name guessed
    if (time > end) {
        if (m_loop && end != start) {
            m_time = fmod(time - start, end - start) + start;
        }
        else {
            m_time = end;
        }
    }
    else if (time < start) {
        if (m_loop && end != start) {
            m_time = end - fmod(fabs(time - start), end - start);
        }
        else {
            m_time = start;
        }
    }
    else {
        m_time = time;
    }
    spline.Evaluate(m_time);

    MEVector3 position = m_control->m_matrix.GetTranslation(); // name guessed
    MEVector3 target(0.0f, 0.0f, 0.0f); // name guessed
    SetComponent(target.m_x, (int) m_spline.m_values.size() > 0 ? SplineValue(m_spline, 0) : position.m_x);
    SetComponent(target.m_y, (int) m_spline.m_values.size() > 1 ? SplineValue(m_spline, 1) : position.m_y);
    SetComponent(target.m_z, (int) m_spline.m_values.size() > 2 ? SplineValue(m_spline, 2) : position.m_z);
    m_control->m_matrix.SetPosition(target);
    if (g_game->m_frameTime == 0) {
        m_control->m_unk0x94 = MEVector3(0.0f, 0.0f, 0.0f);
    }
    else {
        long frameTime = g_game->m_frameTime; // name guessed
        MEVector3 delta = target - position; // name guessed
#pragma inline_depth(0)
        MEVector3 velocity = delta * (1.0f / (frameTime * 0.001f)); // name guessed
#pragma inline_depth()
        m_control->m_unk0x94 = velocity;
    }

    if ((int) m_spline.m_values.size() > 3) {
        MEVector3 angles; // name guessed
        m_control->m_matrix.GetAngles(&angles);
        MEVector3 rotation(0.0f, 0.0f, 0.0f); // name guessed
        SetComponent(rotation.m_x, (int) m_spline.m_values.size() > 3 ? SplineValue(m_spline, 3) : angles.m_x);
        SetComponent(rotation.m_y, (int) m_spline.m_values.size() > 4 ? m_spline.GetValue(4) : angles.m_y);
        SetComponent(rotation.m_z, (int) m_spline.m_values.size() > 5 ? m_spline.GetValue(5) : angles.m_z);
        m_control->m_matrix.FUN_0046a4d0(rotation);
    }
}
