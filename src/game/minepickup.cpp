#include "pickup.h"
#include "sound.h"
#include "boat.h"
#include "minecontrol.h"
#include "engine/audio/meaudio.h"

// FUNCTION: GRACHTEN 0x00462d80
CMinePickUp::CMinePickUp() : CPickUp(3)
{
    m_count = 2;
}

// FUNCTION: GRACHTEN 0x00462dc0
void CMinePickUp::VTable0x04()
{
    g_stringTable.GetString(10000);
}

// FUNCTION: GRACHTEN 0x00462dd0
void CMinePickUp::Use(CBoat* p_boat)
{
    if (!IsUsedUp()) {
        ME3DAudioSource* source = g_audioManager->Get3DSource("Media\\Powerups\\GoMineBoat.wav", (MEObject*) p_boat);
        source->VTable0x1c(false);
        source->Release(true);
        g_world->AddChild(new CMineControl(p_boat->m_matrix, p_boat));
    }
    m_count--;
}
