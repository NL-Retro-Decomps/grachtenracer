#include "behaviour.h"

#include "aicontroller.h"
#include "objectlist.h"
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"

// The source file of 0x0045ce30, a helper that CUsePowerupBehaviour calls and that
// looks at a control's MEPhysicsNavigator. Its class is not known yet; so far only
// the file's two speed constants are here. Names guessed.

// km/h to m/s. Being a named constant, VC6 multiplies at start-up instead of
// folding the products below.
// GLOBAL: GRACHTEN 0x004edbb0
static const float g_kmhToMs = 1.0f / 3.6f; // name guessed

// GLOBAL: GRACHTEN 0x00522248
static float g_unk0x522248 = g_kmhToMs * 20.0f; // name guessed: 20 km/h

// GLOBAL: GRACHTEN 0x00522244
static float g_unk0x522244 = g_kmhToMs * 35.0f; // name guessed: 35 km/h

// STUB: GRACHTEN 0x0045ce30
bool CUsePowerupBehaviour::FUN_0045ce30(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    // TODO
    return false;
}

// The x and z of a position: where it lies on the water, seen from above.
// The control at 0x00463927 calls it as well. name guessed
// FUNCTION: GRACHTEN 0x0045d390
MEVector2 GetGroundPosition(const MEVector3& p_position)
{
    return MEVector2(p_position.m_x, p_position.m_z);
}

// Whether the player is more than 100 units ahead of this boat: true when
// the player's entry comes first in the object list and is that far away.
// name guessed
// FUNCTION: GRACHTEN 0x0045d3b0
bool CUsePowerupBehaviour::FUN_0045d3b0()
{
    CObjectEntry* entry = g_objectList.m_block.m_first;
    CObjectEntry* last = g_objectList.m_block.m_last;
    for (; entry != last; entry++) {
        if (entry->m_unk0x00 == 1) {
            MEVector3 player = ((MEControl*) entry->m_unk0x08)->m_matrix.GetPosition();
            MEVector3 mine = ((CController*) m_unk0x04)->m_control->m_matrix.GetPosition(); // cast guessed
            if ((player - mine).Length() > 100.0f) {
                return true;
            }
            return false;
        }
        if (((CController*) m_unk0x04)->m_control == (MEControl*) entry->m_unk0x08) {
            return false;
        }
    }
    return false;
}
