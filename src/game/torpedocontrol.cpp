#include "torpedocontrol.h"
#include "engine/audio/meaudio.h"
#include "game.h"
#include "objectlist.h"
#include "watercontrol.h"

// The torpedo leaves its boat along the boat's heading, flat, faster than the
// boat moves backwards. It gets the two sounds and a trail like the missile's.
// The exe builds the heading through CThreeDwords' out-of-line constructor
// and calls Dot, the vector operators and the copy constructor (VC6's inline
// budget); the velocity loses its height before it is stored. Still
// different: the trail assignment inlines Release where the exe calls
// ReleaseCount, and stack slots. name guessed
// FUNCTION: GRACHTEN 0x00464340
CTorpedoControl::CTorpedoControl(const METransform& p_matrix, MEControl* p_owner) :
    CFakeFloatingControl(p_matrix, "Media\\Powerups\\w_torpedo.meo"), m_owner(p_owner), m_unk0xbc(g_game->m_time), m_velocity(0.0f, 0.0f, 0.0f), m_unk0xd4(NULL)
{
    m_unk0xd0 = g_audioManager->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", (MEObject*) this);
    m_unk0xcc = g_audioManager->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", (MEObject*) this);
    m_unk0xcc->VTable0x1c(true);
    CThreeDwords axis(p_owner->m_matrix.m_unk0x00[2], p_owner->m_matrix.m_unk0x00[6], p_owner->m_matrix.m_unk0x00[10]); // name guessed
    float speed; // name guessed
#pragma inline_depth(0)
    float along = -p_owner->m_unk0x94.Dot((const MEVector3&) axis); // name guessed
#pragma inline_depth()
    if (0.0f > along) {
        speed = 0.0f;
    } else {
        speed = along;
    }
    CThreeDwords heading(p_owner->m_matrix.m_unk0x00[2], p_owner->m_matrix.m_unk0x00[6], p_owner->m_matrix.m_unk0x00[10]); // name guessed
#pragma inline_depth(0)
    MEVector3 velocity = -(const MEVector3&) heading * (speed + 20.0f); // name guessed
    velocity.m_y = 0.0f;
    m_velocity = MEVector3(velocity);
#pragma inline_depth()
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
    // The label reproduces the original VC6 scheduling of the return stores.
    goto done;
done:
    return MEVector3(velocity.m_x, 0.0f, velocity.m_z);
}

// FUNCTION: GRACHTEN 0x00464760
MEParticleSystem* CTorpedoControl::CreateExplosion(const METransform& p_matrix)
{
    return MECreateEffect(p_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\TorpedoExplosion.iff");
}

// The torpedo keeps swimming: it leaves a trail, makes a splash while it is
// under the water, and explodes when it is 20 seconds old or when something
// that is not its owner comes near. Its proximity sphere grows to twice its
// size during the first two seconds. names guessed
// FUNCTION: GRACHTEN 0x00464790
void CTorpedoControl::VTable0x08()
{
    CFakeFloatingControl::VTable0x08();
    unsigned int age = g_game->m_time - m_unk0xbc; // name guessed
    if (age > 20000) {
        Explode();
        return;
    }
    METransform matrix = m_matrix; // name guessed
    float time = g_game->m_frameTime * 0.001f; // name guessed
    matrix.SetPosition(matrix.GetPosition() + m_velocity * time);
    m_matrix = matrix;
    m_unk0xd4->FUN_0044c040(matrix.GetPosition());
    if (matrix.m_unk0x00[7] < 0.0f) {
        CThreeDwords position(matrix.m_unk0x00[3], matrix.m_unk0x00[7], matrix.m_unk0x00[11]); // name guessed
        g_objectList.m_unk0x00->m_unk0x20->FUN_004576c0((const MEVector3&) position);
    }

    // The proximity test: the owner is skipped and no hit is filled in. The
    // children list of the ray stays empty. names guessed
    MERay ray; // name guessed
    ray.m_sphere.m_center = matrix.GetPosition(); // name guessed
    float reach = (float) age * 0.0005f; // name guessed
    if (reach >= 1.0f) {
        reach = 1.0f;
    }
    ray.m_sphere.m_radius = reach * 2.0f; // name guessed
    if (g_world->VTable0x30(&ray, NULL, m_owner)) {
        Explode();
    }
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
