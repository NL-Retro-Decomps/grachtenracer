#include "pickup.h"
#include "sound.h"

// FUNCTION: GRACHTEN 0x00464b90
void CTorpedoPickUp::VTable0x04()
{
    g_soundPlayer.Play(10002);
}
