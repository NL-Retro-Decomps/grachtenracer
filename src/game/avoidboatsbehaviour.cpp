#include "behaviour.h"

#include "aicontroller.h"
#include "boatcontrol.h"
#include "objectlist.h"
#include "engine/methreedwords.h"

// GLOBAL: GRACHTEN 0x004edb08
static const float g_unk0x4edb08 = 2.0f;

// The distance to the nearest other control, from the boats in the object
// list and the controls of the list source; -1 when none is within 2. It
// also builds twice the boat's vector at 0x94 and never uses it. name guessed
// FUNCTION: GRACHTEN 0x0045a560
float CAvoidBoatsBehaviour::FUN_0045a560(CBoatControl* p_boat)
{
    CThreeDwords unused(
        g_unk0x4edb08 * p_boat->m_unk0x94.m_x,
        g_unk0x4edb08 * p_boat->m_unk0x94.m_y,
        g_unk0x4edb08 * p_boat->m_unk0x94.m_z
    );
    float nearest = g_unk0x4edb08 + g_unk0x4edb08; // name guessed

    for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != g_objectList.m_block.m_last; entry++) {
        if ((CBoatControl*) entry->m_unk0x08 != p_boat) {
            float distance = FUN_0045a660(p_boat, (MEControl*) entry->m_unk0x08);
            if (distance < nearest) {
                nearest = distance;
            }
        }
    }

    for (std::vector<CItemListSourceUnk0x78>::iterator item = g_objectList.m_unk0x04->m_unk0x74.begin();
         item != g_objectList.m_unk0x04->m_unk0x74.end(); item++) {
        if ((CBoatControl*) (MEControl*) item->m_unk0x0c != p_boat) {
            float distance = FUN_0045a660(p_boat, item->m_unk0x0c);
            if (distance < nearest) {
                nearest = distance;
            }
        }
    }

    if (nearest <= g_unk0x4edb08) {
        return nearest;
    }
    return -1.0f;
}

// Declared in game/sweptcollision.cpp. name guessed
char IntersectSweptCircles(
    const MEVector3* p_p0, const MEVector3* p_p1, float p_r0,
    const MEVector3* p_c, const MEVector3* p_e, float p_r1,
    float* p_enter, float* p_leave);

// How far another control may be for the boat to look at it at all. name guessed
static const double g_lookRange = 55.55555555555556;

// When the boat would meet p_other within the next 2 seconds, both moving on
// at their speed, and p_other lies less than 60 degrees off the boat's
// heading: the time parameter of the meeting, or 4 when they don't meet.
// The out-of-line vector calls are the exe's; inline_depth(0) keeps them.
// names guessed
// 45.4%. The exe also calls operator- and LengthSquared out of line in the
// first distance test: inline_depth(0) there gives 60.1%, but then this file
// emits its own copy of operator-, which the sorted link order takes over the
// one in the file of 0x00440a70, and reccmp no longer pairs the initializers
// 0x00440a50 and 0x0045a540. The exe's frame is also 0x24 bytes smaller: it
// keeps the sums as temporaries, which the inline budget does not allow here.
// FUNCTION: GRACHTEN 0x0045a660
float CAvoidBoatsBehaviour::FUN_0045a660(CBoatControl* p_boat, MEControl* p_other)
{
    float nearest = g_unk0x4edb08 + g_unk0x4edb08; // name guessed
    MEVector3 position = p_boat->m_matrix.GetPosition(); // name guessed
#pragma inline_depth(0)
    MEVector3 otherPosition(p_other->m_matrix.m_unk0x00[3], p_other->m_matrix.m_unk0x00[7], p_other->m_matrix.m_unk0x00[11]); // name guessed
#pragma inline_depth()
    if (sqrt((otherPosition - position).LengthSquared()) < g_unk0x4edb08 * g_lookRange) {
        MEVector3 heading = -p_boat->m_matrix.GetAxisZ(); // name guessed
#pragma inline_depth(0)
        MEVector3 move = p_boat->m_unk0x94 * g_unk0x4edb08; // name guessed
#pragma inline_depth()
        MEVector3 ahead = position + move; // name guessed
#pragma inline_depth(0)
        MEVector3 toOther(otherPosition.m_x - position.m_x, otherPosition.m_y - position.m_y, otherPosition.m_z - position.m_z); // name guessed
        MEVector3 direction = toOther / sqrt(toOther.LengthSquared()); // name guessed
        MEVector3 forward = heading / sqrt(heading.LengthSquared()); // name guessed
        if (forward.Dot(direction) > cos(1.0471975511965976)) {
            MEVector3 otherMove(g_unk0x4edb08 * p_other->m_unk0x94.m_x, g_unk0x4edb08 * p_other->m_unk0x94.m_y, g_unk0x4edb08 * p_other->m_unk0x94.m_z); // name guessed
#pragma inline_depth()
            MEVector3 otherAhead = otherPosition + otherMove; // name guessed
            float enter; // name guessed
            float leave; // name guessed
            if (IntersectSweptCircles(&position, &ahead, p_boat->m_unk0x4c * 0.5f, &otherPosition, &otherAhead, p_other->m_unk0x4c * 0.5f, &enter, &leave)) {
                if (enter > 0.0f && enter < nearest) {
                    nearest = enter;
                }
                if (leave > 0.0f && leave < nearest) {
                    nearest = leave;
                }
            }
        }
    }
#pragma inline_depth()
    return nearest;
}

// Finds the boat through dynamic_cast; 0x45a560 says how far it is.
// name guessed
// FUNCTION: GRACHTEN 0x0045a910
void CAvoidBoatsBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(((CRacerAIController*) m_unk0x04)->m_control); // cast guessed

    if (boat != NULL) {
        float distance = FUN_0045a560(boat);
        if (distance >= 0.0f) {
            p_result.m_unk0x10.m_value = 1.0f;
            p_result.m_unk0x10.m_weight = 1.0f;
            p_result.m_unk0x18.m_value = 1.0f;
            p_result.m_unk0x18.m_weight = 1.0f;
            if (distance < 0.5f) {
                p_result.m_unk0x08.m_value = 1.0f - distance / g_unk0x4edb08;
                p_result.m_unk0x08.m_weight = 1.0f;
            }
        }
    }
}
