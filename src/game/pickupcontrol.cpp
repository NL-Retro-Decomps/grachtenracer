/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "pickupcontrol.h"

#include <math.h>
#include <stdlib.h>

#include "aicontroller.h"
#include "boatcontrol.h"
#include "game.h"
#include "objectlist.h"
#include "pickup.h"

// Collect inlines these three constructors. The editor calls them out of line.
// FUNCTION: GRACHTEN 0x00427f20
CTurboPickUp::CTurboPickUp() : CPickUp(0)
{
}

// FUNCTION: GRACHTEN 0x00427f70
CJumpPickUp::CJumpPickUp() : CPickUp(4)
{
}

// FUNCTION: GRACHTEN 0x00427f90
CMissilePickUp::CMissilePickUp() : CPickUp(2)
{
}

// FUNCTION: GRACHTEN 0x00463d50
CPickUpControl::CPickUpControl(const METransform& p_matrix, int p_type) :
    MEModelControl(METransform(), NULL), m_type(p_type), m_growTime(0)
{
    m_matrix = p_matrix;
    switch (p_type) {
    case 0:
        SetModel("Media\\Powerups\\turbo.meo");
        break;
    case 1:
        SetModel("Media\\Powerups\\torpedo.meo");
        break;
    case 2:
        SetModel("Media\\Powerups\\missile.meo");
        break;
    case 3:
        SetModel("Media\\Powerups\\mines.meo");
        break;
    case 4:
        SetModel("Media\\Powerups\\spring.meo");
        break;
    case 5:
        SetModel("Media\\Powerups\\random.meo");
        break;
    }
    m_sound = g_audioManager->GetStereoSource("Media\\Powerups\\PickUpUp.wav", (MEObject*) this, false);
}

// FUNCTION: GRACHTEN 0x00463e70
CPickUpControl::~CPickUpControl()
{
    delete m_sound;
    m_sound = NULL;
}

// GLOBAL: GRACHTEN 0x004ee2bc
static const float g_growTime = 0.5f; // seconds it takes to grow back

// While it is there, the first boat within 5 units takes it: a boat without a
// power-up, or one whose controller wants this kind. Five seconds after it was
// taken it comes back and grows to full size in half a second. It turns about
// the vertical axis and bobs with the game time.
// FUNCTION: GRACHTEN 0x00463f50
void CPickUpControl::Update()
{
    if (m_visible) {
        for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != g_objectList.m_block.m_last; entry++) {
            MEVector3 position = m_matrix.GetPosition();
            if (position.Difference(entry->m_boat.m_ptr->m_matrix.GetPosition()).LengthSquared() < 25.0f) {
                CBoatControl* boat = (CBoatControl*) entry->m_boat.m_ptr;
                CController* controller = boat->m_controller;
                if (boat->m_pickUp == NULL || (controller != NULL && controller->WantsPickUp(m_type))) {
                    Collect((CBoatControl*) entry->m_boat.m_ptr);
                    break;
                }
            }
        }
    }
    else if (g_game->GetTime() - m_takenTime > 5000) {
        m_visible = true;
        m_growTime = g_growTime;
    }

    float angle = fmod(g_game->m_time * 0.001f, 36000.0);
    MEVector3 pos = m_matrix.GetPosition();
    int frameTime = g_game->m_frameTime;
    float scale = 1.0f - m_growTime / g_growTime;
    m_matrix = METransform(MEVector3(angle * 2.3561945f, 0.0f, 0.0f), MEVector3(pos.m_x, sin(angle), pos.m_z))
             * METransform(scale);
    if (m_growTime > 0.0f) {
        m_growTime -= frameTime * 0.001f;
    }
    else {
        m_growTime = 0.0f;
    }
}

// Gives p_boat a new power-up of this kind (a random one of the five for the
// random pick-up), takes the pick-up away for five seconds and plays the
// pick-up sound when the boat is the player's.
// FUNCTION: GRACHTEN 0x00464170
void CPickUpControl::Collect(CBoatControl* p_boat)
{
    CPickUp* pickUp = NULL;
    int type = m_type;
    if (type == 5) {
        type = rand() % 5;
    }
    switch (type) {
    case 0:
        pickUp = new CTurboPickUp();
        break;
    case 1:
        pickUp = new CTorpedoPickUp();
        break;
    case 2:
        pickUp = new CMissilePickUp();
        break;
    case 3:
        pickUp = new CMinePickUp();
        break;
    case 4:
        pickUp = new CJumpPickUp();
        break;
    }
    p_boat->SetPickUp(pickUp);
    m_takenTime = g_game->m_time;
    m_visible = false;
    CObjectEntry* player = g_objectList.FindPlayer();
    if (player != NULL && player->m_boat.m_ptr == p_boat) {
        m_sound->Play(false);
    }
}
