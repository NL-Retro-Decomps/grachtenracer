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
// name guessed
// FUNCTION: GRACHTEN 0x004036c0
bool CUserController::VTable0x08(int p_unk) // name guessed
{
    return false;
}

// The player's input: the joystick when the profile allows it, else the
// arrow keys. A boat whose bow has been out of the water for more than five
// seconds and 125 frames is put back on the route. names guessed
// FUNCTION: GRACHTEN 0x0045a050
void CUserController::VTable0x04(float* p_throttle, float* p_steering, bool* p_unk3, bool* p_unk4)
{
    if (theApp.FUN_00408280()) {
        g_axisScale = 1.0f;
        g_joystick->VTable0x08();
        *p_throttle = -g_joystick->m_y;
        *p_steering = g_joystick->m_x;
        // Steering without throttle still moves the boat at half speed.
        if (fabs(*p_steering) > 0.1f && *p_throttle > -0.1f && *p_throttle < 0.5f) {
            *p_throttle = 0.5f;
        }
        *p_unk3 = false;
        for (int i = 0; i < 32; i++) {
            // The check of MEInputDevice::GetButtonState, written out here.
            if (i >= 0 && i < 32 && g_joystick->m_buttons[i]) {
                *p_unk3 = true;
                break;
            }
        }
        if (!*p_unk3) {
            *p_unk3 = g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_SPACE);
        }
        *p_unk4 = g_keyboard->IsKeyDown('Z') || g_keyboard->IsKeyDown(VK_RETURN);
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
        *p_unk3 = g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_SPACE);
        *p_unk4 = g_keyboard->IsKeyDown('Z') || g_keyboard->IsKeyDown(VK_RETURN);
    }
    else {
        MEDebugPrint("No input device\n");
        *p_throttle = 0.0f;
        *p_steering = 0.0f;
        *p_unk3 = false;
        *p_unk4 = false;
    }

    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control); // name guessed
    if (boat && !boat->m_inWater) {
        m_unk0x08 += g_game->m_frameTime;
        m_unk0x0c++;
    }
    else {
        m_unk0x08 = 0;
        m_unk0x0c = 0;
    }
    if (m_unk0x08 > 5000 && m_unk0x0c > 125) {
        FUN_0045a2c0();
        m_unk0x08 = 0;
        m_unk0x0c = 0;
    }
}

// Puts the boat back on the route graph: at the nearest point of it, two
// units up, facing along the leg, and tells the physics navigator so.
// names guessed
// FUNCTION: GRACHTEN 0x0045a2c0
void CUserController::FUN_0045a2c0() // name guessed
{
    if (m_control) {
        MEVector3 origin = m_control->m_matrix.GetPosition(); // name guessed
        MEVector2 position(origin.m_x, origin.m_z);           // name guessed

        if (g_objectList.m_unk0x04 && g_objectList.m_unk0x04->m_unk0x28) {
            CPathHit hit; // name guessed
            g_objectList.m_unk0x04->m_unk0x28->FindNearest(position, hit);
            MEVector2 nearest = hit.m_point;                 // name guessed
            MEVector2 direction = hit.GetDirection();        // name guessed
            MEVector3 place = RouteVector(nearest, 2.0f);    // name guessed
            METransform transform;                           // name guessed
            MEVector3 up(0.0f, 1.0f, 0.0f);                  // name guessed
            MEVector3 axis = RouteVector(-direction, 0.0f);  // name guessed
            transform.FUN_0046ac10(place, axis, up);
            m_control->m_matrix = transform;

            MENavigator* base = m_control->m_navigator; // name guessed
            MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(base); // name guessed
            if (navigator) {
                navigator->m_unk0x110 = true; // name guessed
            }
        }
    }
}
