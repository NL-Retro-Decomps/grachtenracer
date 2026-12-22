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
    MEModelControl(METransform(), NULL), m_type(p_type), m_unk0xc4(0)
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
    m_unk0xc0 = g_audioManager->GetStereoSource("Media\\Powerups\\PickUpUp.wav", (MEObject*) this, false);
}

// FUNCTION: GRACHTEN 0x00463e70
CPickUpControl::~CPickUpControl()
{
    delete m_unk0xc0;
    m_unk0xc0 = NULL;
}

// GLOBAL: GRACHTEN 0x004ee2bc
static const float g_growTime = 0.5f; // name guessed: seconds it takes to grow back

// While it is there, the first boat within 5 units takes it: a boat without a
// power-up, or one whose controller wants this kind. Five seconds after it was
// taken it comes back and grows to full size in half a second. It turns about
// the vertical axis and bobs with the game time. names guessed
// FUNCTION: GRACHTEN 0x00463f50
void CPickUpControl::VTable0x08()
{
    if (m_unk0x19) {
        for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != g_objectList.m_block.m_last; entry++) {
            MEVector3 position = m_matrix.GetPosition(); // name guessed
            if (position.Difference(entry->m_unk0x08.m_ptr->m_matrix.GetPosition()).LengthSquared() < 25.0f) {
                CBoatControl* boat = (CBoatControl*) entry->m_unk0x08.m_ptr; // name guessed
                CController* controller = boat->m_controller;          // name guessed
                if (boat->m_unk0xd0 == NULL || (controller != NULL && controller->VTable0x08(m_type))) {
                    Collect((CBoatControl*) entry->m_unk0x08.m_ptr);
                    break;
                }
            }
        }
    }
    else if (g_game->GetTime() - m_takenTime > 5000) {
        m_unk0x19 = true;
        m_unk0xc4 = g_growTime;
    }

    float angle = fmod(g_game->m_time * 0.001f, 36000.0); // name guessed
    MEVector3 pos = m_matrix.GetPosition();                // name guessed
    int frameTime = g_game->m_frameTime;                   // name guessed
    float scale = 1.0f - m_unk0xc4 / g_growTime;          // name guessed
    m_matrix = METransform(MEVector3(angle * 2.3561945f, 0.0f, 0.0f), MEVector3(pos.m_x, sin(angle), pos.m_z))
             * METransform(scale);
    if (m_unk0xc4 > 0.0f) {
        m_unk0xc4 -= frameTime * 0.001f;
    }
    else {
        m_unk0xc4 = 0.0f;
    }
}

// Gives p_boat a new power-up of this kind (a random one of the five for the
// random pick-up), takes the pick-up away for five seconds and plays the
// pick-up sound when the boat is the player's. names guessed
// FUNCTION: GRACHTEN 0x00464170
void CPickUpControl::Collect(CBoatControl* p_boat)
{
    CPickUp* pickUp = NULL; // name guessed
    int type = m_type;      // name guessed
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
    p_boat->SetUnk0xd0(pickUp);
    m_takenTime = g_game->m_time;
    m_unk0x19 = false;
    CObjectEntry* player = g_objectList.FindActive(); // name guessed
    if (player != NULL && player->m_unk0x08.m_ptr == p_boat) {
        m_unk0xc0->VTable0x1c(false);
    }
}
