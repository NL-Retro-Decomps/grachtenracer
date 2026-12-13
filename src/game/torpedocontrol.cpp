#include "torpedocontrol.h"
#include "engine/audio/meaudio.h"
#include "game.h"
#include "objectlist.h"
#include "watercontrol.h"

// The torpedo leaves its boat along the boat's heading, flat, faster than the
// boat moves backwards. It gets the two sounds and a trail like the missile's.
// name guessed
// FUNCTION: GRACHTEN 0x00464340
CTorpedoControl::CTorpedoControl(const METransform& p_matrix, MEControl* p_owner) :
    CFakeFloatingControl(p_matrix, "Media\\Powerups\\w_torpedo.meo"), m_owner(p_owner), m_unk0xbc(g_game->m_time), m_unk0xd4(NULL)
{
    m_unk0xd0 = g_audioManager->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", (MEObject*) this);
    m_unk0xcc = g_audioManager->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", (MEObject*) this);
    m_unk0xcc->VTable0x1c(true);
    float speed = -p_owner->m_matrix.GetAxisZ().Dot(p_owner->m_unk0x94); // name guessed
    if (0.0f > speed) {
        speed = 0.0f;
    }
    m_velocity = -p_owner->m_matrix.GetAxisZ() * (speed + 20.0f); // name guessed
    m_unk0xd4 = new CMissileTrail();
    MEVector3 position(m_matrix.m_unk0x00[3], m_matrix.m_unk0x00[7], m_matrix.m_unk0x00[11]); // name guessed
    m_unk0xd4->FUN_0044c040(position);
    g_world->AddChild(m_unk0xd4);
}

// FUNCTION: GRACHTEN 0x00464580
CTorpedoControl::~CTorpedoControl()
{
    delete m_unk0xd0;
    m_unk0xd0 = NULL;
    delete m_unk0xcc;
    m_unk0xcc = NULL;
}

// FUNCTION: GRACHTEN 0x004646a0
void CTorpedoControl::VTable0x04()
{
    m_unk0x60 = false;
    m_unk0xd4.Clear();
}

// FUNCTION: GRACHTEN 0x004646d0
MEVector3 CTorpedoControl::GetLaunchVelocity(MEControl* p_owner)
{
    float speed = -p_owner->m_matrix.GetAxisZ().Dot(p_owner->m_unk0x94); // name guessed
    if (0.0f > speed) {
        speed = 0.0f;
    }
    MEVector3 velocity = -p_owner->m_matrix.GetAxisZ() * (speed + 20.0f); // name guessed
    return MEVector3(velocity.m_x, 0.0f, velocity.m_z);
}

// FUNCTION: GRACHTEN 0x00464760
MEParticleSystem* CTorpedoControl::CreateExplosion(const METransform& p_matrix)
{
    return MECreateEffect(p_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\TorpedoExplosion.iff");
}

// GLOBAL: GRACHTEN 0x004ee318
static const float g_torpedoBlast = 15.0f; // name guessed

// The mine's explosion, plus the running sound and the trail.
// FUNCTION: GRACHTEN 0x00464a00
void CTorpedoControl::Explode() // name guessed
{
    FUN_00459d60(m_matrix.GetPosition() + MEVector3(0.0f, g_torpedoBlast * -0.5f, 0.0f), g_torpedoBlast, 3000.0f, 500.0f);
    MEVector3 position = m_matrix.GetPosition(); // name guessed
    g_objectList.m_unk0x00->m_unk0x20->FUN_00457aa0(MEVector3(position.m_x, position.m_y - 1000.0f, position.m_z), 10.0f);
    g_world->AddChild(MECreateEffect(m_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\TorpedoExplosion.iff"));
    m_unk0xcc->VTable0x24();
    m_unk0xd0->VTable0x1c(false);
    m_unk0xd0->Release(false);
    m_unk0xd0 = NULL;
    m_unk0xd4->Start();
    VTable0x04();
}
