#include "engine/mecontrol.h"

DECOMP_SIZE_ASSERT(MEParticle, 0x54)

// STUB: GRACHTEN 0x00488fe0
MEParticleSystem::MEParticleSystem(const METransform& p_matrix, const MEVector3& p_unk) : MEControl(p_matrix, p_unk)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00489160
CString MEParticleSystem::GetName()
{
    return "Particle system";
}
