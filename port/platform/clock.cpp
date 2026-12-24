#include "clock.h"

#include <SDL3/SDL.h>

static unsigned long (*g_clock)();
static Uint32 g_random = 1;

unsigned long PortGetTickCount()
{
    return g_clock ? g_clock() : (unsigned long) SDL_GetTicks();
}

void PortSetClock(unsigned long (*p_clock)())
{
    g_clock = p_clock;
}

int PortRandom()
{
    g_random = g_random * 214013 + 2531011;
    return g_random >> 16 & 0x7fff;
}

void PortSetRandomSeed(unsigned int p_seed)
{
    g_random = p_seed;
}
