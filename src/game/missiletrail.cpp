#include "missiletrail.h"

// STUB: GRACHTEN 0x0044bd50
CMissileTrail::CMissileTrail()
{
    // TODO
}

// The compiler writes this one; it frees the buffer at 0xa4 and destroys
// the face. name guessed
// FUNCTION: GRACHTEN 0x0044bf10
CMissileTrail::~CMissileTrail()
{
}

// The same number as MEParticleSystem::VTable0x1c; the linker folds the two
// into one copy. Name guessed.
static const float g_missileTrailUnk0x1c = -10996.0f; // name guessed

float CMissileTrail::VTable0x1c()
{
    return g_missileTrailUnk0x1c;
}
