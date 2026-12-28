/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "boatcontrol.h"
#include "camerautil.h"

#include "engine/audio/meaudio.h"
#include "game.h"
#include "objectlist.h"
#include "watercontrol.h"

DECOMP_SIZE_ASSERT(CFloatingControl, 0xc8)

// Folded with the three-float CThreeDwords constructor (0x00413490).
CCameraVector::CCameraVector(float p_x, float p_y, float p_z) : MEVector3(p_x, p_y, p_z)
{
}

// The out-of-line copy follows the guard at 0x00441450, before the
// floating control's chunk IDs. name guessed
// FUNCTION: GRACHTEN 0x00441470
void CCameraVector::Scale(float p_scale)
{
    MEVector3::Scale(p_scale);
}

// FUNCTION: GRACHTEN 0x00441d00
CFloatingControl::CFloatingControl() : MEModelControl(METransform(), NULL), m_splashDelay(0)
{
    m_splash = g_audioManager->Get3DSource("Media\\Boats\\Splash.wav", (MEObject*) this);
    m_bigSplash = g_audioManager->Get3DSource("Media\\Boats\\SplashBig.wav", (MEObject*) this);
}

// The inlined ~MEModelControl releases the vector's elements through an
// out-of-line MEReferencable::Release. The original linker folded that copy
// into the identical 0x00404530; ours (/DEBUG, no /OPT:ICF) keeps it apart, so
// that one call differs.
// FUNCTION: GRACHTEN 0x00441dc0
CFloatingControl::~CFloatingControl()
{
    delete m_bigSplash;
    m_bigSplash = NULL;
    delete m_splash;
    m_splash = NULL;
}

// FUNCTION: GRACHTEN 0x00441eb0
MEParticleSystem* CFloatingControl::CreateSplash(const METransform& p_matrix, const CThreeDwords& p_offset)
{
    return MECreateEffect(p_matrix, p_offset, "Media\\Boats\\Splash.iff");
}

// The speeds are in metres a second, about 3, 0.5 and 3.5 km/h. The original
// loads them from their own addresses and negates them with fchs: named
// constants. names guessed
// GLOBAL: GRACHTEN 0x004ed55c
static const float g_diveSpeed = 0.8333334f;
// GLOBAL: GRACHTEN 0x004ed560
static const float g_diveDepth = 3.0f;
// GLOBAL: GRACHTEN 0x004ed564
static const float g_splashSpeed = 0.1388889f;
// GLOBAL: GRACHTEN 0x004ed568
static const float g_bigSplashSpeed = 0.97222227f;
// GLOBAL: GRACHTEN 0x004ed56c
static const float g_splashDelay = 0.5f;

// name guessed: reading the pointer chain through an inline function loads the
// object into ecx before the argument, as the original does; written out in
// place the two registers swap
static inline CWaterControl* GetWater()
{
    return g_objectList.m_scenery->m_water;
}

// FUNCTION: GRACHTEN 0x00441ee0
void CFloatingControl::Update()
{
    MEModelControl::Update();
    float time = g_game->m_frameTime * 0.001f; // name guessed

    if (m_physics) {
        CThreeDwords position(m_matrix.m_values[3], m_matrix.m_values[7], m_matrix.m_values[11]);
        float water = GetWater()->GetHeight((const MEVector3&) position); // the water's height

        if (m_splashDelay <= 0.0f && water >= position.m_y && water - position.m_y < 1.0f) {
            float speed = m_velocity.m_y;
            if (-g_diveSpeed > speed) {
                position.m_y = water - g_diveDepth;
                GetWater()->Splash((const MEVector3&) position);
            }

            if (-g_bigSplashSpeed > speed) {
                m_bigSplash->Play(false);
            }
            else if (-g_splashSpeed > speed) {
                m_splash->Play(false);
            }

            if (-g_splashSpeed > speed) {
                g_world->AddChild(CreateSplash(
                    METransform(m_matrix.GetPosition()),
                    (const CThreeDwords&) (const MEVector3&) MEVector3(m_velocity.m_x, 0.0f, m_velocity.m_z)
                ));
            }
            m_splashDelay = g_splashDelay;
        }

        if (m_splashDelay > 0.0f) {
            m_splashDelay -= time;
        }
    }
}
