#include "pickup.h"
#include "sound.h"

// FUNCTION: GRACHTEN 0x004628d0
void CJumpPickUp::VTable0x04()
{
    g_soundPlayer.Play(10001);
}
