/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "aicontroller.h"
#include "boatcontrol.h"
#include "objectlist.h"
#include "pathvectors.h"
#include "engine/mecontrol.h"
#include "engine/menavigator.h"
#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "game.h"
#include "grachtenapp.h"
#include <math.h>

// Nothing to update for the player, who steers the boat himself. The exe
// folds this with the same always-false slot of the ME3DAPI classes.
// FUNCTION: GRACHTEN 0x004036c0
bool CUserController::WantsPickUp(int p_type)
{
    return false;
}

// The player's input: the joystick when the profile allows it, else the
// arrow keys. A boat whose bow has been out of the water for more than five
// seconds and 125 frames is put back on the route.
// FUNCTION: GRACHTEN 0x0045a050
void CUserController::GetInput(float* p_throttle, float* p_steering, bool* p_use, bool* p_drop)
{
    if (theApp.UsesJoystick()) {
        g_axisScale = 1.0f;
        g_joystick->Read();
        *p_throttle = -g_joystick->m_y;
        *p_steering = g_joystick->m_x;
        // Steering without throttle still moves the boat at half speed.
        if (fabs(*p_steering) > 0.1f && *p_throttle > -0.1f && *p_throttle < 0.5f) {
            *p_throttle = 0.5f;
        }
        *p_use = false;
        for (int i = 0; i < 32; i++) {
            // The check of MEInputDevice::GetButtonState, written out here.
            if (i >= 0 && i < 32 && g_joystick->m_buttons[i]) {
                *p_use = true;
                break;
            }
        }
        if (!*p_use) {
            *p_use = g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_SPACE);
        }
        *p_drop = g_keyboard->IsKeyDown('Z') || g_keyboard->IsKeyDown(VK_RETURN);
    }
    else if (g_keyboard) {
        *p_throttle = 0.0f;
        *p_steering = 0.0f;
        if (g_keyboard->IsKeyDown(VK_LEFT)) {
            *p_steering = -1.0f;
            *p_throttle = 0.5f;
        }
        if (g_keyboard->IsKeyDown(VK_RIGHT)) {
            *p_steering = 1.0f;
            *p_throttle = 0.5f;
        }
        if (g_keyboard->IsKeyDown(VK_UP)) {
            *p_throttle = 1.0f;
        }
        if (g_keyboard->IsKeyDown(VK_DOWN)) {
            *p_throttle = -1.0f;
        }
        *p_use = g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_SPACE);
        *p_drop = g_keyboard->IsKeyDown('Z') || g_keyboard->IsKeyDown(VK_RETURN);
    }
    else {
        MEDebugPrint("No input device\n");
        *p_throttle = 0.0f;
        *p_steering = 0.0f;
        *p_use = false;
        *p_drop = false;
    }

    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control);
    if (boat && !boat->m_inWater) {
        m_airTime += g_game->m_frameTime;
        m_airFrames++;
    }
    else {
        m_airTime = 0;
        m_airFrames = 0;
    }
    if (m_airTime > 5000 && m_airFrames > 125) {
        PutBackOnPath();
        m_airTime = 0;
        m_airFrames = 0;
    }
}

// Puts the boat back on the route graph: at the nearest point of it, two
// units up, facing along the leg, and tells the physics navigator so.
// FUNCTION: GRACHTEN 0x0045a2c0
void CUserController::PutBackOnPath()
{
    if (m_control) {
        MEVector3 origin = m_control->m_matrix.GetPosition();
        MEVector2 position(origin.m_x, origin.m_z);

        if (g_objectList.m_stage && g_objectList.m_stage->m_graph) {
            CPathHit hit;
            g_objectList.m_stage->m_graph->FindNearest(position, hit);
            MEVector2 nearest = hit.m_point;
            MEVector2 direction = hit.GetDirection();
            MEVector3 place = RouteVector(nearest, 2.0f);
            METransform transform;
            MEVector3 up(0.0f, 1.0f, 0.0f);
            MEVector3 axis = RouteVector(-direction, 0.0f);
            transform.LookAlong(place, axis, up);
            m_control->m_matrix = transform;

            MENavigator* base = m_control->m_navigator;
            MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(base);
            if (navigator) {
                navigator->m_repeatForces = true;
            }
        }
    }
}
