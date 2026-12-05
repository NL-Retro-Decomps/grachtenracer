#include "engine/mecontrol.h"

DECOMP_SIZE_ASSERT(MEParticle, 0x54)

// FUNCTION: GRACHTEN 0x00488fe0
MEParticleSystem::MEParticleSystem(const METransform& p_matrix, const MEVector3& p_unk) :
    MEControl(p_matrix, p_unk), m_unk0xdc(1), m_unk0xe0(1), m_unk0xe4(false), m_unk0xe8(-1.0f), m_unk0xec(0),
    m_unk0x114(0.0f, 0.0f, 0.0f), m_gravity(0.0f, 0.0f, 0.0f)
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

// FUNCTION: GRACHTEN 0x00489260
void MEParticleSystem::FUN_00489260()
{
    m_unk0xf0 = 100.0f;
    m_unk0xf4 = 3.1415927f / 16.0f;
    m_unk0xf8 = 3.1415927f / 16.0f;
    m_unk0xfc = 0.1f;
    m_unk0x100 = 0.1f;
    m_unk0x104 = 0.5f;
    m_unk0x108 = 1.0f;
    m_unk0x10c = 3.5f;
    m_unk0x110 = 4.0f;
    m_unk0x114 = MEVector3(0.0f, 0.0f, 0.0f);
    m_gravity = MEVector3(0.0f, -9.81f, 0.0f);
    m_unk0x12c = true;
    m_unk0x130 = 0.1f;
    m_unk0x134 = false;
    m_unk0x140 = false;
    m_unk0x14c = 0;
    m_unk0x150 = 0;
    m_unk0x154 = 0.05f;
    m_unk0x158 = 0.1f;
    m_unk0x15c = 0.1f;
    m_unk0x160 = 0.2f;
    m_unk0x164 = true;
    m_unk0x168 = 0.3f;
    m_unk0x16c = 0.3f;
    m_unk0x170 = MEColor(0xff, 0xff, 0xff, 0xff);
    m_unk0x174 = MEColor(0xff, 0xff, 0xff, 0xff);
    m_unk0x178 = MEColor(0xff, 0x00, 0x00, 0xff);
    m_unk0x17c = MEColor(0x00, 0xff, 0x00, 0xff);
    m_unk0x180 = MEColor(0x00, 0x00, 0x00, 0xff);
    m_unk0x184 = MEColor(0x00, 0x00, 0x00, 0xff);
    m_unk0x188 = true;
    m_unk0x18c = 0.4f;
    m_unk0x190 = 0.6f;
}

// STUB: GRACHTEN 0x0048a500
MEParticleSystem* MECreateEffect(const METransform& p_matrix, CThreeDwords p_offset, const char* p_file)
{
    // TODO: needs this file's copy of the PTCL chunk ID (0x00523620)
    return NULL;
}


