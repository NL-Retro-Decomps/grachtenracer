#include "engine/mecontrol.h"

DECOMP_SIZE_ASSERT(MEParticle, 0x54)

// FUNCTION: GRACHTEN 0x00488fe0
MEParticleSystem::MEParticleSystem(const METransform& p_matrix, const MEVector3& p_unk) :
    MEControl(p_matrix, p_unk), m_unk0xdc(1), m_unk0xe0(1), m_unk0xe4(false), m_unk0xe8(-1.0f), m_unk0xec(0),
    m_unk0x114(0.0f, 0.0f, 0.0f), m_unk0x120(0.0f, 0.0f, 0.0f)
{
    FUN_00489260();
}

// A large negative distance, like the one METextControl::VTable0x1c returns.
// The linker folds CMissileTrail's identical copy into this one.
// GLOBAL: GRACHTEN 0x004ed83c
static const float g_unk0x4ed83c = -10996.0f; // name guessed

// FUNCTION: GRACHTEN 0x00489150
float MEParticleSystem::VTable0x1c()
{
    return g_unk0x4ed83c;
}
// FUNCTION: GRACHTEN 0x00489160
CString MEParticleSystem::GetName()
{
    return "Particle system";
}

// STUB: GRACHTEN 0x0048a500
MEParticleSystem* MECreateEffect(const METransform& p_matrix, CThreeDwords p_offset, const char* p_file)
{
    // TODO: needs this file's copy of the PTCL chunk ID (0x00523620)
    return NULL;
}


