#include "missilecontrol.h"

#include "boat.h"
#include "objectlist.h"
#include "game.h"
#include "missiletrail.h"
#include "engine/audio/meaudio.h"

#include <math.h>

// 85.59%: when the trail is stored, the original calls the out-of-line
// release (0x00404530, see CFloatingControl's destructor) where ours inlines
// it; two loads also take other registers.
// FUNCTION: GRACHTEN 0x00462ea0
CMissileControl::CMissileControl(const METransform& p_matrix, const MEVector3& p_position, CBoat* p_owner, CBoat* p_target, bool p_right) :
    MEModelControl(p_matrix, "Media\\Powerups\\w_missile.meo"), m_unk0xb8(g_game->m_time), m_unk0xbc(p_target),
    m_unk0xc0(p_position), m_unk0xcc(0), m_unk0xd0(NULL), m_unk0xd4(NULL)
{
    if (p_right) {
        m_unk0xd4 = g_audioManager->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", (MEObject*) this);
        m_unk0xd0 = g_audioManager->Get3DSource("Media\\Powerups\\HomingMisLoop.wav", (MEObject*) this);
    }
    else {
        m_unk0xd4 = g_audioManager->Get3DSource("Media\\Powerups\\HitHMissileBoat.wav", (MEObject*) this);
        m_unk0xd0 = g_audioManager->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", (MEObject*) this);
    }
    m_unk0xd0->VTable0x1c(true);
    m_unk0xd8 = new CMissileTrail();
    MEVector3 position(m_matrix.m_unk0x00[3], m_matrix.m_unk0x00[7], m_matrix.m_unk0x00[11]); // name guessed
    ((CMissileTrail*) (MEControl*) m_unk0xd8)->FUN_0044c040(position);
    g_world->AddChild(m_unk0xd8);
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
// off the shooter's heading, the one where the distance times the cube of
// how far it is off is smallest. NULL when there is none.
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
                float score = pow(1.1f - dot, 3.0) * distance; // name guessed
                if (score < best) {
                    best = score;
                    target = boat;
                }
            }
        }
    }
    return target;
}
