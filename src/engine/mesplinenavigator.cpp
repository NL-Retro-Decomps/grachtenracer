#include "engine/mesplinenavigator.h"

#include <math.h>

#include "engine/mecontrol.h"
#include "game/game.h"
#include "game/gameinfo.h"

DECOMP_SIZE_ASSERT(MESplineNavigator, 0x3c)

// The time of the first key, 0 when there are none. name guessed
static inline float GetStartTime(const MESpline& p_spline)
{
    if (p_spline.m_keys.m_unk0x04 == 0 || p_spline.m_keys.m_unk0x08 - p_spline.m_keys.m_unk0x04 == 0) {
        return 0.0f;
    }
    return p_spline.m_keys.m_unk0x04[0].m_unk0x04;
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

// The constructor and destructor above free each key's vector of
// MEAudioSource pointers through the allocator's deallocate, out of line at
// 0x00480770. This unused call keeps the build emitting it until they are
// decompiled. name guessed
static void (std::allocator<MEAudioSource*>::*g_deallocateSources)(void*, unsigned int) =
    &std::allocator<MEAudioSource*>::deallocate;

void FUN_spline_deallocate_holder(std::allocator<MEAudioSource*>* p_allocator, void* p_storage) // name guessed
{
    (p_allocator->*g_deallocateSources)(p_storage, 0);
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
    float start = m_spline.m_keys.GetCount() > 0 ? m_spline.m_keys.m_unk0x04[0].m_unk0x04 : 0.0f; // name guessed
    float end = m_spline.m_keys.GetCount() > 0 ? m_spline.m_keys.m_unk0x04[m_spline.m_keys.GetCount() - 1].m_unk0x04 : 0.0f; // name guessed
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
    m_spline.Evaluate(m_time);

    MEVector3 position = m_control->m_matrix.GetTranslation(); // name guessed
    MEVector3 target(0.0f, 0.0f, 0.0f); // name guessed
    target.m_x = (int) m_spline.m_values.size() > 0 ? m_spline.GetValue(0) : position.m_x;
    target.m_y = (int) m_spline.m_values.size() > 1 ? m_spline.GetValue(1) : position.m_y;
    target.m_z = (int) m_spline.m_values.size() > 2 ? m_spline.GetValue(2) : position.m_z;
    m_control->m_matrix.SetPosition(target);
    if (g_game->m_frameTime == 0) {
        m_control->m_unk0x94 = MEVector3(0.0f, 0.0f, 0.0f);
    }
    else {
        m_control->m_unk0x94 = (target - position) * (1.0f / (g_game->m_frameTime * 0.001f));
    }

    if ((int) m_spline.m_values.size() > 3) {
        MEVector3 angles; // name guessed
        m_control->m_matrix.GetAngles(&angles);
        MEVector3 rotation(0.0f, 0.0f, 0.0f); // name guessed
        rotation.m_x = (int) m_spline.m_values.size() > 3 ? m_spline.GetValue(3) : angles.m_x;
        rotation.m_y = (int) m_spline.m_values.size() > 4 ? m_spline.GetValue(4) : angles.m_y;
        rotation.m_z = (int) m_spline.m_values.size() > 5 ? m_spline.GetValue(5) : angles.m_z;
        m_control->m_matrix.FUN_0046a4d0(rotation);
    }
}
