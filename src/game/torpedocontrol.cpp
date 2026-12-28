/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
    MEVector3 axisZ(p_owner->m_matrix.m_values[2], p_owner->m_matrix.m_values[6], p_owner->m_matrix.m_values[10]);
    float s = -p_owner->m_velocity.Dot(axisZ); // name guessed
    float speed = (0.0f > s) ? 0.0f : s; // name guessed
    MEVector3 forward(p_owner->m_matrix.m_values[2], p_owner->m_matrix.m_values[6], p_owner->m_matrix.m_values[10]);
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
    CFakeFloatingControl(p_matrix, "Media\\Powerups\\w_torpedo.meo"), m_owner(p_owner), m_launchTime(g_game->GetTime()),
    m_velocity(0.0f, 0.0f, 0.0f), m_trail(NULL)
{
    m_hitSound = g_audioManager->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", (MEObject*) this);
    m_runSound = g_audioManager->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", (MEObject*) this);
    m_runSound->Play(true);
    m_velocity = LaunchVelocity(p_owner);
    m_trail = new CMissileTrail();
    m_trail->AddPoint(m_matrix.GetPosition());
    g_world->AddChild(m_trail);
}

// FUNCTION: GRACHTEN 0x00464580
CTorpedoControl::~CTorpedoControl()
{
    delete m_hitSound;
    m_hitSound = NULL;
    delete m_runSound;
    m_runSound = NULL;
}

// FUNCTION: GRACHTEN 0x004646a0
void CTorpedoControl::Kill()
{
    m_alive = false;
    m_trail.Clear();
}

// FUNCTION: GRACHTEN 0x004646d0
MEVector3 CTorpedoControl::GetLaunchVelocity(MEControl* p_owner)
{
    float speed = -p_owner->m_matrix.GetAxisZ().Dot(p_owner->m_velocity); // name guessed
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

// MECollisionTree's layout with the centre as CThreeDwords, whose constructors the exe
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
    return CThreeDwords(p_matrix.m_values[3], p_matrix.m_values[7], p_matrix.m_values[11]);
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
void CTorpedoControl::Update()
{
    CFakeFloatingControl::Update();
    if (g_game->GetTime() - m_launchTime > 20000) {
        Explode();
    }
    else {
        int frameTime = g_game->m_frameTime; // name guessed
        METransform matrix = m_matrix;       // name guessed
        float time = frameTime * 0.001f;     // name guessed
        matrix.SetPosition(matrix.GetPosition() + m_velocity * time);
        m_matrix = matrix;
        m_trail->AddPoint(matrix.GetPosition());
        if (matrix.GetPosition().m_y < 0.0f) {
            CThreeDwords position = PositionOf(matrix); // name guessed
            g_objectList.m_scenery->m_water->Splash((const MEVector3&) position);
        }

        // The owner is skipped, no hit is filled in and the ray has no
        // children.
        CTorpedoRay ray; // name guessed
        ray.m_center = PositionOf(matrix);
        float reach = (g_game->GetTime() - m_launchTime) * 0.0005f; // name guessed
        if (reach >= 1.0f) {
            reach = 1.0f;
        }
        SetRadius(ray, g_proximityRadius, reach);
        if (g_world->Collide((MECollisionTree*) &ray, NULL, OwnerOf(this))) {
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
    ApplyBlast(m_matrix.GetPosition() + MEVector3(0.0f, g_torpedoBlast * -0.5f, 0.0f), g_torpedoBlast, 3000.0f, 500.0f);
    MEVector3 position = m_matrix.GetPosition(); // name guessed
    g_objectList.m_scenery->m_water->MakeWave(MEVector3(position.m_x, position.m_y - 1000.0f, position.m_z), 10.0f);
    g_world->AddChild(MECreateEffect(m_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\TorpedoExplosion.iff"));
    m_runSound->Stop();
    m_hitSound->Play(false);
    m_hitSound->Release(false);
    m_hitSound = NULL;
    m_trail->End();
    Kill();
}
