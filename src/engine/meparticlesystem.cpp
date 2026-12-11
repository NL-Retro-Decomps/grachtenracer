#include "engine/mecontrol.h"
#include "engine/memath.h"
#include "game/gameinfo.h" // the IFF reader the effect functions use
#include "game/game.h"

#include <math.h>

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

// GLOBAL: GRACHTEN 0x004ee918
static const float g_unk0x4ee918 = 0.5f; // name guessed: the longest step, in seconds

// Moves the particles on and drops the dead ones, then lets m_unk0xf0 new ones
// out a second, each with a random life, place, direction, speed, turn, size
// and colour between the system's limits. Once m_unk0xe8 runs out it stops
// letting particles out, and removes itself when the last one has died.
// The loop that moves them steps over the particle after each dead one, and
// the loop that lets them out takes two off its count each time; both are in
// the exe. names guessed
// FUNCTION: GRACHTEN 0x00489440
void MEParticleSystem::VTable0x08()
{
    float time = min(g_unk0x4ee918, g_game->m_frameTime * 0.001f); // name guessed

    if (m_unk0xe4) {
        if (m_unk0xe8 > 0.0f) {
            m_unk0xe8 -= time;
        }
        else {
            m_unk0xf0 = 0.0f;
            if ((int) m_particles.size() <= 0) {
                VTable0x04();
            }
        }
    }

    for (std::list<MEParticle>::iterator it = m_particles.begin(); it != m_particles.end(); it++) {
        if (!it->Update(time, m_gravity)) {
            m_particles.erase(it++);
        }
    }

    float count = time * m_unk0xf0 + m_unk0xec; // name guessed
    m_unk0xec = count - floor(count);

    MEVector3 position = m_matrix.GetPosition(); // name guessed
    METransform rotation = m_matrix;             // name guessed
    rotation.SetPosition(MEVector3(0.0f, 0.0f, 0.0f));

    while (count >= 1.0f) {
#pragma inline_depth(1)
        MEParticle particle; // name guessed
#pragma inline_depth()
        particle.m_life = MERandomFloat(1.0f) * (m_unk0x108 - m_unk0x104) + m_unk0x104;

        MEVector3 spread(MERandomFloat(1.0f) * m_unk0xfc, 0.0f, MERandomFloat(1.0f) * m_unk0x100); // name guessed
        MEVector3 offset = spread - MEVector3(m_unk0xfc * 0.5f, 0.0f, m_unk0x100 * 0.5f);         // name guessed
        particle.m_position = position + rotation.TransformPoint(offset);

        float angle = MERandomFloat(2.0f) * 3.1415927f;                          // name guessed
        float angle2 = MERandomFloat(1.0f) * (m_unk0xf8 - m_unk0xf4) + m_unk0xf4; // name guessed
        float sine = sin(angle2);                                                // name guessed
        MEVector3 direction;                                                     // name guessed
        direction.m_x = cos(angle) * sine;
        direction.m_y = cos(angle2);
        direction.m_z = sin(angle) * sine;
        float speed = MERandomFloat(1.0f) * (m_unk0x110 - m_unk0x10c) + m_unk0x10c; // name guessed
        particle.m_velocity = rotation.TransformPoint(direction) * speed;
        particle.m_velocity += m_unk0x94;
        particle.m_velocity += m_unk0x114;

        particle.m_unk0x1c = MERandomFloat(2.0f) * 3.1415927f;
        particle.m_unk0x20 = MERandomFloat(1.0f) * (m_unk0x13c - m_unk0x138) + m_unk0x138;
        particle.m_unk0x24 = 0.0f;
        if (m_unk0x141) {
            particle.m_unk0x28 = MERandomFloat(1.0f) * (m_unk0x148 - m_unk0x144) + m_unk0x144;
        }
        else {
            particle.m_unk0x28 = (m_unk0xe0 * m_unk0xdc) / particle.m_life;
        }

        particle.m_sizes[0] = MERandomFloat(1.0f) * (m_unk0x150 - m_unk0x14c) + m_unk0x14c;
        particle.m_sizes[2] = MERandomFloat(1.0f) * (m_unk0x160 - m_unk0x15c) + m_unk0x15c;
        if (m_unk0x164) {
            particle.m_sizes[1] = MERandomFloat(1.0f) * (m_unk0x158 - m_unk0x154) + m_unk0x154;
            particle.m_unk0x30 = 1.0f / ((MERandomFloat(1.0f) * (m_unk0x16c - m_unk0x168) + m_unk0x168) * particle.m_life);
        }
        else {
            particle.m_sizes[1] = (particle.m_sizes[2] - particle.m_sizes[0]) * 0.5f + particle.m_sizes[0];
            particle.m_unk0x30 = 2.0f / particle.m_life;
        }
        particle.m_unk0x2c = 0.0f;

        particle.m_colors[0] = m_unk0x170;
        particle.m_colors[0].Lerp(m_unk0x174, MERandomFloat(1.0f));
        particle.m_colors[2] = m_unk0x180;
        particle.m_colors[2].Lerp(m_unk0x184, MERandomFloat(1.0f));
        if (m_unk0x188) {
            particle.m_colors[1] = m_unk0x178;
            particle.m_colors[1].Lerp(m_unk0x17c, MERandomFloat(1.0f));
            particle.m_unk0x44 = 1.0f / ((MERandomFloat(1.0f) * (m_unk0x190 - m_unk0x18c) + m_unk0x18c) * particle.m_life);
        }
        else {
            particle.m_colors[1] = particle.m_colors[0];
            particle.m_colors[1].Lerp(particle.m_colors[2], 0.5f);
            particle.m_unk0x44 = 2.0f / particle.m_life;
        }
        particle.m_unk0x40 = 0.0f;

        m_particles.push_back(particle);
        count -= 1.0f;
        count -= 1.0f;
    }
}

// STUB: GRACHTEN 0x0048a500
MEParticleSystem* MECreateEffect(const METransform& p_matrix, CThreeDwords p_offset, const char* p_file)
{
    // TODO: needs this file's copy of the PTCL chunk ID (0x00523620)
    return NULL;
}

// When the chunk the file is on is the one p_id names, reads two more colours
// into p_color and p_color2, byte by byte: red, green, blue, alpha. The effect
// reader (ReadParticleSystem, 0x0048a5d0) calls it for the ECOL chunk with the
// particle system's m_unk0x180 and m_unk0x184. names guessed
// FUNCTION: GRACHTEN 0x0048aa10
void FUN_0048aa10(CGameInfoParams& p_params, CGameInfoFile& p_file, const MEIffID* p_id, // name guessed
    MEColor* p_color, MEColor* p_color2) // name guessed
{
    if (p_file.m_unk0x04.m_id == p_id->m_id) {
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
// two colours and two values into the pointers the effect reader
// (ReadParticleSystem, 0x0048a5d0) passes: m_unk0x188, m_unk0x178, m_unk0x17c, m_unk0x18c
// and m_unk0x190. names guessed
// FUNCTION: GRACHTEN 0x0048aa80
void FUN_0048aa80(CGameInfoParams& p_params, CGameInfoFile& p_file, const MEIffID* p_id, // name guessed
    bool* p_flag, MEColor* p_color, MEColor* p_color2, float* p_value, float* p_value2) // name guessed
{
    if (p_file.m_unk0x04.m_id == p_id->m_id) {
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
