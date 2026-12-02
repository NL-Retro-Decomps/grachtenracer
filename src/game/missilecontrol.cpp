#include "missilecontrol.h"

#include "boat.h"
#include "objectlist.h"

#include <math.h>

// STUB: GRACHTEN 0x00462ea0
CMissileControl::CMissileControl(const METransform& p_matrix, const MEVector3& p_position, CBoat* p_owner, CBoat* p_target, bool p_right)
    : MEModelControl(METransform(), NULL)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00463070
CMissileControl::~CMissileControl()
{
    delete m_unk0xd4;
    m_unk0xd4 = NULL;
    delete m_unk0xd0;
    m_unk0xd0 = NULL;
    if (m_unk0xd8) {
        m_unk0xd8->VTable0x04();
        m_unk0xd8.Clear();
    }
}

// FUNCTION: GRACHTEN 0x004631e0
void CMissileControl::CreateExplosion(const METransform& p_matrix)
{
    MECreateEffect(p_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\MissileExplosion.iff");
}

// Effective match: the original clears m_unk0x60 before it loads m_unk0xbc.
// FUNCTION: GRACHTEN 0x00463210
void CMissileControl::VTable0x04()
{
    m_unk0x60 = false;
    m_unk0xbc.Clear();
    m_unk0xd8.Clear();
}

// The boat the missiles go for: of the boats no more than about 45 degrees
// off the shooter's heading, the one where the distance times 3 to the power
// of how far it is off is smallest. NULL when there is none. An effective
// match: the original puts the exponent of pow on the FPU before the 3.0,
// our build the other way round (pow(3.0f, ...), a double cast and swapping
// the product did not change that).
// FUNCTION: GRACHTEN 0x00463270
CBoat* CMissileControl::FindTarget(CBoat* p_boat) // name guessed
{
    CBoat* target = NULL; // name guessed
    float best = 1e10f;  // name guessed
    CObjectEntry* last = g_objectList.m_block.m_last;
    for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != last; entry++) {
        CBoat* boat = (CBoat*) entry->m_unk0x08;
        if (boat != p_boat) {
            MEVector3 direction = boat->m_matrix.GetPosition() - p_boat->m_matrix.GetPosition(); // name guessed
            float distance = direction.Length(); // name guessed
            direction = direction * (1.0f / distance);
            MEVector3 heading = -p_boat->m_matrix.GetAxisZ(); // name guessed
            float dot = heading.Dot(direction);
            if (dot >= 0.7) {
                float score = pow(3.0, 1.1f - dot) * distance; // name guessed
                if (score < best) {
                    best = score;
                    target = boat;
                }
            }
        }
    }
    return target;
}
