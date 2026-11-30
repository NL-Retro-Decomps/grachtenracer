#include "pickup.h"
#include "sound.h"

// FUNCTION: GRACHTEN 0x00462dc0
void CMinePickUp::VTable0x04()
{
    g_soundPlayer.Play(10000);
}
