#include "torpedocontrol.h"
#include "engine/audio/meaudio.h"
#include "engine/methreedwords.h"
#include "game.h"
#include "objectlist.h"
#include "watercontrol.h"

// GLOBAL: GRACHTEN 0x004ee314
static const float g_torpedoSpeed = 20.0f; // name guessed

#pragma inline_depth(1)
static inline MEVector3 LaunchVelocity(MEControl* p_owner) // name guessed
{
    MEVector3 axisZ(p_owner->m_matrix.m_unk0x00[2], p_owner->m_matrix.m_unk0x00[6], p_owner->m_matrix.m_unk0x00[10]); // name guessed
    float s = -p_owner->m_unk0x94.Dot(axisZ); // name guessed
    float speed = (0.0f > s) ? 0.0f : s; // name guessed
    MEVector3 forward(p_owner->m_matrix.m_unk0x00[2], p_owner->m_matrix.m_unk0x00[6], p_owner->m_matrix.m_unk0x00[10]); // name guessed
    MEVector3 velocity = forward.Negated() * (g_torpedoSpeed + speed); // name guessed
    velocity.m_y = 0.0f;
    return velocity;
}
#pragma inline_depth()

// The torpedo leaves its boat along the boat's heading, flat, faster than the
// boat moves backwards. It gets the two sounds and a trail like the missile's.
// name guessed
// FUNCTION: GRACHTEN 0x00464340
CTorpedoControl::CTorpedoControl(const METransform& p_matrix, MEControl* p_owner) :
    CFakeFloatingControl(p_matrix, "Media\\Powerups\\w_torpedo.meo"), m_owner(p_owner), m_unk0xbc(g_game->GetTime()),
    m_velocity(0.0f, 0.0f, 0.0f), m_unk0xd4(NULL)
{
    m_unk0xd0 = g_audioManager->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", (MEObject*) this);
    m_unk0xcc = g_audioManager->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", (MEObject*) this);
    m_unk0xcc->VTable0x1c(true);
    m_velocity = LaunchVelocity(p_owner);
    m_unk0xd4 = new CMissileTrail();
    m_unk0xd4->FUN_0044c040(m_matrix.GetPosition());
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
    MEVector3 velocity = -p_owner->m_matrix.GetAxisZ() * (speed + g_torpedoSpeed); // name guessed
    return MEVector3(velocity.m_x, 0.0f, velocity.m_z);
}

// FUNCTION: GRACHTEN 0x00464760
MEParticleSystem* CTorpedoControl::CreateExplosion(const METransform& p_matrix)
{
    return MECreateEffect(p_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\TorpedoExplosion.iff");
}

// MERay's layout with the centre as CThreeDwords, whose constructors the exe
// calls out of line; the blast in racerai.cpp has the same. names guessed
struct CTorpedoRay { // SIZE 0x20
    CTorpedoRay() : m_radius(0.0f) {}

    CThreeDwords m_center;               // 0x00
    float m_radius;                      // 0x0c
    std::vector<CTorpedoRay> m_children; // 0x10
};

DECOMP_SIZE_ASSERT(CTorpedoRay, 0x20)

// GLOBAL: GRACHTEN 0x004ee31c
static const float g_proximityRadius = 2.0f; // name guessed

static inline CThreeDwords PositionOf(const METransform& p_matrix) // name guessed
{
    return CThreeDwords(p_matrix.m_unk0x00[3], p_matrix.m_unk0x00[7], p_matrix.m_unk0x00[11]);
}

static inline void SetRadius(CTorpedoRay& p_ray, float p_radius, float p_scale) // name guessed
{
    p_ray.m_radius = p_radius * p_scale;
}

static inline MEControl* OwnerOf(const CTorpedoControl* p_torpedo) // name guessed
{
    return p_torpedo->m_owner;
}

// The torpedo keeps swimming: it leaves a trail, makes a splash while it is
// under the water, and explodes when it is 20 seconds old or when something
// that is not its owner comes near. Its proximity sphere grows to its full
// radius during the first two seconds. How much the small inline functions
// cost decides which parts of the ray's construction and destruction VC6
// leaves as calls. names guessed
// FUNCTION: GRACHTEN 0x00464790
void CTorpedoControl::VTable0x08()
{
    CFakeFloatingControl::VTable0x08();
    if (g_game->GetTime() - m_unk0xbc > 20000) {
        Explode();
    }
    else {
        int frameTime = g_game->m_frameTime; // name guessed
        METransform matrix = m_matrix;       // name guessed
        float time = frameTime * 0.001f;     // name guessed
        matrix.SetPosition(matrix.GetPosition() + m_velocity * time);
        m_matrix = matrix;
        m_unk0xd4->FUN_0044c040(matrix.GetPosition());
        if (matrix.GetPosition().m_y < 0.0f) {
            CThreeDwords position = PositionOf(matrix); // name guessed
            g_objectList.m_unk0x00->m_unk0x20->FUN_004576c0((const MEVector3&) position);
        }

        // The owner is skipped, no hit is filled in and the ray has no
        // children.
        CTorpedoRay ray; // name guessed
        ray.m_center = PositionOf(matrix);
        float reach = (g_game->GetTime() - m_unk0xbc) * 0.0005f; // name guessed
        if (reach >= 1.0f) {
            reach = 1.0f;
        }
        SetRadius(ray, g_proximityRadius, reach);
        if (g_world->VTable0x30((MERay*) &ray, NULL, OwnerOf(this))) {
            Explode();
            return;
        }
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
