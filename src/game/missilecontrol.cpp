/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "missilecontrol.h"

#include "boat.h"
#include "objectlist.h"
#include "game.h"
#include "missiletrail.h"
#include "torpedocontrol.h" // ApplyBlast
#include "watercontrol.h"
#include "bridgebounds.h"
#include "canalbounds.h"
#include "engine/metransform.h"
#include "engine/methreedwords.h"
#include "engine/audio/meaudio.h"

#include <math.h>

// FUNCTION: GRACHTEN 0x00462ea0
CMissileControl::CMissileControl(const METransform& p_matrix, const MEVector3& p_position, CBoat* p_owner, CBoat* p_target, bool p_right) :
    MEModelControl(p_matrix, "Media\\Powerups\\w_missile.meo"), m_launchTime(g_game->GetTime()), m_target(p_target),
    m_velocity(p_position), m_speed(0), m_flySound(NULL), m_hitSound(NULL)
{
    if (p_right) {
        m_hitSound = g_audioManager->Get3DSource("Media\\Powerups\\HitTorpedoBoat.wav", (MEObject*) this);
        m_flySound = g_audioManager->Get3DSource("Media\\Powerups\\HomingMisLoop.wav", (MEObject*) this);
    }
    else {
        m_hitSound = g_audioManager->Get3DSource("Media\\Powerups\\HitHMissileBoat.wav", (MEObject*) this);
        m_flySound = g_audioManager->Get3DSource("Media\\Powerups\\TorpedoLoop.wav", (MEObject*) this);
    }
    m_flySound->Play(true);
    // The trail assignment keeps the release at 0x00404530 out of line.
    MEControl* trail = new CMissileTrail(); // name guessed
    if (m_trail.m_ptr != trail) {
        if (m_trail.m_ptr) {
            m_trail.m_ptr->ReleaseCount();
            m_trail.m_ptr = NULL;
        }
        m_trail.m_ptr = trail;
        if (trail) {
            trail->AddRef();
        }
    }
    MEVector3 position(m_matrix.m_values[3], m_matrix.m_values[7], m_matrix.m_values[11]);
    ((CMissileTrail*) (MEControl*) m_trail)->AddPoint(position);
    g_world->AddChild(m_trail);
}

// FUNCTION: GRACHTEN 0x00463070
CMissileControl::~CMissileControl()
{
    delete m_hitSound;
    m_hitSound = NULL;
    delete m_flySound;
    m_flySound = NULL;
    if (m_trail) {
        m_trail->Kill();
        m_trail.Clear();
    }
}

// FUNCTION: GRACHTEN 0x004631e0
MEParticleSystem* CMissileControl::CreateExplosion(const METransform& p_matrix)
{
    return MECreateEffect(p_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\MissileExplosion.iff");
}

// The original clears m_alive before it loads m_target.
// FUNCTION: GRACHTEN 0x00463210
void CMissileControl::Kill()
{
    m_alive = false;
    m_target.Clear();
    m_trail.Clear();
}

// The boat the missiles go for: of the boats no more than about 45 degrees
// off the shooter's heading, the one where the distance times the cube of
// how far it is off is smallest. NULL when there is none.
// FUNCTION: GRACHTEN 0x00463270
CBoat* CMissileControl::FindTarget(MEModelControl* p_boat) // name guessed
{
    CBoat* target = NULL; // name guessed
    float best = 1e10f;  // name guessed
    CObjectEntry* last = g_objectList.m_block.m_last;
    for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != last; entry++) {
        CBoat* boat = (CBoat*) entry->m_boat.m_ptr;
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

// The x and z of a position, in game/usepowerupbehaviour.cpp. name guessed
MEVector2 GetGroundPosition(const MEVector3& p_position);


// The flight below runs out of VC6's inline budget: it inlines these but
// calls the vector constructor (0x00413490, engine/methreedwords.h) inside
// them, and MEVector3::LengthSquared, Scale and the member operator* in the
// ones under inline_depth(0). names guessed
static inline CThreeDwords PositionOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_values[3], p_matrix.m_values[7], p_matrix.m_values[11]);
}

static inline CThreeDwords AxisXOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_values[0], p_matrix.m_values[4], p_matrix.m_values[8]);
}

static inline CThreeDwords AxisZOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_values[2], p_matrix.m_values[6], p_matrix.m_values[10]);
}

static inline CThreeDwords Difference(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

static inline CThreeDwords Sum(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y, p_a.m_z + p_b.m_z);
}

static inline CThreeDwords Negated(const MEVector3& p_vector)
{
    return CThreeDwords(-p_vector.m_x, -p_vector.m_y, -p_vector.m_z);
}

static inline CThreeDwords ScaledBy(const MEVector3& p_vector, float p_scale)
{
    return CThreeDwords(p_vector.m_x * p_scale, p_vector.m_y * p_scale, p_vector.m_z * p_scale);
}

static inline CThreeDwords ScaledFirst(float p_scale, const MEVector3& p_vector)
{
    return CThreeDwords(p_scale * p_vector.m_x, p_scale * p_vector.m_y, p_scale * p_vector.m_z);
}

static inline CThreeDwords CrossOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(
        p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y,
        p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x
    );
}

#pragma inline_depth(0)
static inline float LengthOf(const MEVector3& p_vector)
{
    return (float) sqrt(p_vector.LengthSquared());
}

static inline void ScaleBy(MEVector3& p_vector, float p_scale)
{
    p_vector.Scale(p_scale);
}

static inline MEVector3 Times(const MEVector3& p_vector, float p_scale)
{
    return p_vector * p_scale;
}
#pragma inline_depth()

// Flies for the time of the frame, in steps of at most 0.05 seconds: speeds
// up, heads for the target (or straight on without one) and turns to face
// where it goes, leaving the trail behind. It explodes after 20 seconds,
// below the water, close to the target, outside the canal or in a bridge.
// names guessed
static inline void SetMatrixAxisX(METransform& p_matrix, const MEVector3& p_axis) // name guessed
{
    p_matrix.m_values[0] = p_axis.m_x;
    p_matrix.m_values[4] = p_axis.m_y;
    p_matrix.m_values[8] = p_axis.m_z;
}

static inline void SetMatrixAxisY(METransform& p_matrix, const MEVector3& p_axis) // name guessed
{
    p_matrix.m_values[1] = p_axis.m_x;
    p_matrix.m_values[5] = p_axis.m_y;
    p_matrix.m_values[9] = p_axis.m_z;
}

static inline void SetMatrixAxisZ(METransform& p_matrix, const MEVector3& p_axis) // name guessed
{
    p_matrix.m_values[2] = p_axis.m_x;
    p_matrix.m_values[6] = p_axis.m_y;
    p_matrix.m_values[10] = p_axis.m_z;
}

// FUNCTION: GRACHTEN 0x004633c0
void CMissileControl::Update()
{
    MEModelControl::Update();
    if (g_game->m_time - m_launchTime > 20000) {
        Explode();
        return;
    }
    METransform matrix = m_matrix; // name guessed
    float time = g_game->m_frameTime * 0.001f; // name guessed
    while (time > 0.0f) {
        float step = time > 0.05f ? 0.05f : time; // name guessed
        time -= step;
        m_speed = min(step * 75.0f + m_speed, 150.0f);

        MEVector3 direction = m_target.m_ptr
            ? (const MEVector3&) (const CThreeDwords&) Difference(
                  (const MEVector3&) (const CThreeDwords&) PositionOf(((MEControl*) m_target.m_ptr)->m_matrix),
                  (const MEVector3&) (const CThreeDwords&) PositionOf(matrix)
              )
            : (const MEVector3&) (const CThreeDwords&) ScaledBy((const MEVector3&) (const CThreeDwords&) Negated((const MEVector3&) (const CThreeDwords&) AxisZOf(m_matrix)), 100.0f); // name guessed
        float distance = LengthOf(direction); // name guessed
        ScaleBy(direction, 1.0f / distance);
        const MEVector3& acceleration = Times(direction, m_speed); // name guessed

        const CThreeDwords& move = ScaledBy(acceleration, step * step * 0.5f); // name guessed
        const CThreeDwords& drift = ScaledFirst(step, m_velocity); // name guessed
        matrix.SetPosition((const MEVector3&) (const CThreeDwords&) Sum(
            (const MEVector3&) move,
            (const MEVector3&) (const CThreeDwords&) Sum((const MEVector3&) drift, (const MEVector3&) (const CThreeDwords&) PositionOf(matrix))
        ));
        m_velocity += (const MEVector3&) (const CThreeDwords&) ScaledBy(acceleration, step);
        float speed = LengthOf(m_velocity); // name guessed
        if (speed > 75.0f) {
            m_velocity.Scale(75.0f / speed);
        }

        // Face along the flight: z backwards, x at right angles, y from both.
        SetMatrixAxisZ(matrix, (const MEVector3&) (const CThreeDwords&) Negated(direction));
        SetMatrixAxisX(matrix, direction.Perpendicular());
        SetMatrixAxisY(matrix, (const MEVector3&) (const CThreeDwords&) CrossOf((const MEVector3&) (const CThreeDwords&) AxisZOf(matrix), (const MEVector3&) (const CThreeDwords&) AxisXOf(matrix)));

        CMissileTrail* trail = (CMissileTrail*) m_trail.m_ptr;
        trail->AddPoint(matrix.GetTranslation());
        if (matrix.GetTranslation().m_y < -2.0f || distance < 5.0f
            || !((CCanalBounds*) g_objectList.m_scenery->m_canalBounds)->FindNode(GetGroundPosition(matrix.GetTranslation()))
            || ((CBridgeBounds*) g_objectList.m_scenery->m_bridgeBounds)->Contains(matrix.GetTranslation())) {
            Explode();
            return;
        }
    }
    m_matrix = matrix;
}

// GLOBAL: GRACHTEN 0x004ee25c
static const float g_missileBlast = 15.0f; // name guessed

// The explosion, as the mine's (CMineControl::Explode): it pushes the boats
// near it away, makes waves when it is close enough to the water, and shows
// the effect. The trail ends, the sounds stop and the missile goes away.
// names guessed
// FUNCTION: GRACHTEN 0x004639a0
void CMissileControl::Explode()
{
    ApplyBlast(m_matrix.GetPosition() + MEVector3(0.0f, g_missileBlast * -0.5f, 0.0f), g_missileBlast, 3000.0f, 500.0f);
    if (m_matrix.GetPosition().m_y < g_missileBlast * 0.5f) {
        MEVector3 position = m_matrix.GetPosition(); // name guessed
        g_objectList.m_scenery->m_water->MakeWave(MEVector3(position.m_x, position.m_y - 1000.0f, position.m_z), 10.0f);
    }
    g_world->AddChild(MECreateEffect(m_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\MissileExplosion.iff"));
    ((CMissileTrail*) m_trail.m_ptr)->End();
    m_flySound->Stop();
    m_hitSound->Play(false);
    m_hitSound->Release(false);
    m_hitSound = NULL;
    Kill();
}
