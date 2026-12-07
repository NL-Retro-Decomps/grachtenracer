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

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0045a660
float CAvoidBoatsBehaviour::FUN_0045a660(CBoatControl* p_boat, MEControl* p_other)
{
    // TODO
    return 0.0f;
}
#pragma auto_inline(on)

// Finds the boat through dynamic_cast; 0x45a560 says how far it is.
// name guessed
// FUNCTION: GRACHTEN 0x0045a910
void CAvoidBoatsBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    CRacerAIController* controller = (CRacerAIController*)m_unk0x04; // cast guessed
    CBoatControl* boat = dynamic_cast<CBoatControl*>(controller->m_control);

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
