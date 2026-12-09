#include "engine/mecontrol.h"
#include "game/gameinfo.h" // the IFF reader the effect functions use

DECOMP_SIZE_ASSERT(MEParticle, 0x54)

// Moves the particle on by p_time seconds under p_gravity. The values at 0x2c
// and 0x40 grow at their rates; the step that takes one past 1 instead sets a
// new rate that reaches 1 when the particle dies. names guessed
// FUNCTION: GRACHTEN 0x00488df0
bool MEParticle::Update(float p_time, const MEVector3& p_gravity)
{
    m_life -= p_time;
    if (m_life <= 0.0f) {
        return false;
    }

    m_position += m_velocity * p_time + p_gravity * 0.5f * p_time * p_time;
    m_velocity += p_gravity * p_time;
    m_unk0x1c += p_time * m_unk0x20;
    m_unk0x24 += p_time * m_unk0x28;

    if (m_unk0x2c < 1.0f && m_unk0x2c + p_time * m_unk0x30 >= 1.0f) {
        float time = (1.0 - m_unk0x2c) / m_unk0x30; // name guessed
        m_unk0x30 = 1.0f / (time + m_life);
        m_unk0x2c = 1.0f + m_unk0x30 * time;
    }
    else {
        m_unk0x2c += p_time * m_unk0x30;
    }

    if (m_unk0x40 < 1.0f && m_unk0x40 + p_time * m_unk0x44 >= 1.0f) {
        float time = (1.0 - m_unk0x40) / m_unk0x44; // name guessed
        m_unk0x44 = 1.0f / (time + m_life);
        m_unk0x40 = 1.0f + m_unk0x44 * time;
    }
    else {
        m_unk0x40 += p_time * m_unk0x44;
    }
    return true;
}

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

// When the chunk the file is on is the one p_id names, reads two more colours
// into p_color and p_color2, byte by byte: red, green, blue, alpha. The effect
// reader (0x0048a5d0, not decompiled yet) calls it for the ECOL chunk with the
// particle system's m_unk0x180 and m_unk0x184. names guessed
// FUNCTION: GRACHTEN 0x0048aa10
void FUN_0048aa10(CGameInfoParams& p_params, CGameInfoFile* p_file, const MEIffID* p_id, // name guessed
    MEColor* p_color, MEColor* p_color2) // name guessed
{
    if (p_file->m_unk0x04.m_id == p_id->m_id) {
        ReadParamByte(p_params, &p_color->m_red);
        ReadParamByte(p_params, &p_color->m_green);
        ReadParamByte(p_params, &p_color->m_blue);
        ReadParamByte(p_params, &p_color->m_alpha);
        ReadParamByte(p_params, &p_color2->m_red);
        ReadParamByte(p_params, &p_color2->m_green);
        ReadParamByte(p_params, &p_color2->m_blue);
        ReadParamByte(p_params, &p_color2->m_alpha);
    }
}

// When the chunk the file is on is the one p_id names (MCOL), reads a flag,
// two colours and two values into the pointers the effect reader (0x0048a5d0,
// not decompiled yet) passes: m_unk0x188, m_unk0x178, m_unk0x17c, m_unk0x18c
// and m_unk0x190. names guessed
// FUNCTION: GRACHTEN 0x0048aa80
void FUN_0048aa80(CGameInfoParams& p_params, CGameInfoFile* p_file, const MEIffID* p_id, // name guessed
    bool* p_flag, MEColor* p_color, MEColor* p_color2, float* p_value, float* p_value2) // name guessed
{
    if (p_file->m_unk0x04.m_id == p_id->m_id) {
        ReadParamBool(p_params, p_flag);
        ReadParamByte(p_params, &p_color->m_red);
        ReadParamByte(p_params, &p_color->m_green);
        ReadParamByte(p_params, &p_color->m_blue);
        ReadParamByte(p_params, &p_color->m_alpha);
        ReadParamByte(p_params, &p_color2->m_red);
        ReadParamByte(p_params, &p_color2->m_green);
        ReadParamByte(p_params, &p_color2->m_blue);
        ReadParamByte(p_params, &p_color2->m_alpha);
        ReadParamValue(p_params, p_value);
        ReadParamValue(p_params, p_value2);
    }
}



// The emitter (0x00489440, not decompiled yet) adds particles with an inlined
// push_back that calls _Construct out of line; this unused function keeps it
// in the build. name guessed
#pragma inline_depth(0)
void FUN_particle_list_holder(MEParticleSystem* p_system, const MEParticle& p_particle) // name guessed
{
    p_system->m_particles.push_back(p_particle);
}
#pragma inline_depth()
