/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mecontrol.h"
#include "engine/memath.h"
#include "engine/metwodwords.h"
#include "engine/meround.h"
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "game/gameinfo.h" // the IFF reader the effect functions use
#include "game/game.h"

#include <math.h>

DECOMP_SIZE_ASSERT(MEParticle, 0x54)

// Moves the particle on by p_time seconds under p_gravity. The phases of
// its size and colour grow at their rates; the step that takes one past 1 instead sets a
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
    m_angle += p_time * m_spinSpeed;
    m_frame += p_time * m_frameSpeed;

    if (m_sizePhase < 1.0f && m_sizePhase + p_time * m_sizeSpeed >= 1.0f) {
        float time = (1.0 - m_sizePhase) / m_sizeSpeed;
        m_sizeSpeed = 1.0f / (time + m_life);
        m_sizePhase = 1.0f + m_sizeSpeed * time;
    }
    else {
        m_sizePhase += p_time * m_sizeSpeed;
    }

    if (m_colorPhase < 1.0f && m_colorPhase + p_time * m_colorSpeed >= 1.0f) {
        float time = (1.0 - m_colorPhase) / m_colorSpeed;
        m_colorSpeed = 1.0f / (time + m_life);
        m_colorPhase = 1.0f + m_colorSpeed * time;
    }
    else {
        m_colorPhase += p_time * m_colorSpeed;
    }
    return true;
}

// FUNCTION: GRACHTEN 0x00488fe0
MEParticleSystem::MEParticleSystem(const METransform& p_matrix, const MEVector3& p_velocity) :
    MEControl(p_matrix, p_velocity), m_columns(1), m_rows(1), m_dies(false), m_timeLeft(-1.0f), m_remainder(0),
    m_startVelocity(0.0f, 0.0f, 0.0f), m_gravity(0.0f, 0.0f, 0.0f)
{
    SetDefaults();
}

// A large negative distance, like the one METextControl::GetDrawDepth returns.
// The linker folds CMissileTrail's identical copy into this one.
// GLOBAL: GRACHTEN 0x004ed83c
static const float g_particleDrawDepth = -10996.0f; // name guessed

// FUNCTION: GRACHTEN 0x00489150
float MEParticleSystem::GetDrawDepth()
{
    return g_particleDrawDepth;
}
// FUNCTION: GRACHTEN 0x00489160
CString MEParticleSystem::GetName()
{
    return "Particle system";
}

static inline void SetColorPair(MEColor& p_first, MEColor& p_second, MEColor p_a, MEColor p_b) // name guessed
{
    p_first = p_a;
    p_second = p_b;
}

static inline void SetMidColors(bool& p_flag, MEColor& p_first, MEColor& p_second, MEColor p_a, MEColor p_b) // name guessed
{
    p_first = p_a;
    p_flag = true;
    p_second = p_b;
}

// FUNCTION: GRACHTEN 0x00489260
void MEParticleSystem::SetDefaults()
{
    m_minSpread = 3.1415927f / 16.0f;
    m_rate = 100.0f;
    m_maxSpread = 3.1415927f / 16.0f;
    m_planeWidth = 0.1f;
    m_planeDepth = 0.1f;
    m_minLife = 0.5f;
    m_maxLife = 1.0f;
    m_minSpeed = 3.5f;
    m_maxSpeed = 4.0f;
    m_gravity = MEVector3(0.0f, -9.81f, 0.0f);
    m_startVelocity = MEVector3(0.0f, 0.0f, 0.0f);
    m_streaks = true;
    m_streakTime = 0.1f;
    m_rotates = false;
    m_animated = false;
    m_minStartSize = 0;
    m_maxStartSize = 0;
    m_hasMidSize = true;
    m_minMidSizeTime = 0.3f;
    m_minMidSize = 0.05f;
    m_maxMidSize = 0.1f;
    m_minEndSize = 0.1f;
    m_maxEndSize = 0.2f;
    m_maxMidSizeTime = 0.3f;
    SetColorPair(m_startColor, m_startColor2, MEColor(0xff, 0xff, 0xff, 0xff), MEColor(0xff, 0xff, 0xff, 0xff));
    SetMidColors(m_hasMidColor, m_midColor, m_midColor2, MEColor(0xff, 0x00, 0x00, 0xff), MEColor(0x00, 0xff, 0x00, 0xff));
    m_minMidColorTime = 0.4f;
    m_maxMidColorTime = 0.6f;
    SetColorPair(m_endColor, m_endColor2, MEColor(0x00, 0x00, 0x00, 0xff), MEColor(0x00, 0x00, 0x00, 0xff));
}

// GLOBAL: GRACHTEN 0x004ee918
static const float g_maxParticleStep = 0.5f; // name guessed: the longest step, in seconds

// Moves the particles on and drops the dead ones, then lets m_rate new ones
// out a second, each with a random life, place, direction, speed, turn, size
// and colour between the system's limits. Once m_timeLeft runs out it stops
// letting particles out, and removes itself when the last one has died.
// The loop that moves them steps over the particle after each dead one, and
// the loop that lets them out takes two off its count each time; both are in
// the exe. names guessed
// FUNCTION: GRACHTEN 0x00489440
void MEParticleSystem::Update()
{
    float time = min(g_maxParticleStep, g_game->m_frameTime * 0.001f); // name guessed

    if (m_dies) {
        if (m_timeLeft > 0.0f) {
            m_timeLeft -= time;
        }
        else {
            m_rate = 0.0f;
            if ((int) m_particles.size() <= 0) {
                Kill();
            }
        }
    }

    for (std::list<MEParticle>::iterator it = m_particles.begin(); it != m_particles.end(); it++) {
        if (!it->Update(time, m_gravity)) {
            m_particles.erase(it++);
        }
    }

    float count = time * m_rate + m_remainder;
    m_remainder = count - floor(count);

    MEVector3 position = m_matrix.GetPosition(); // name guessed
    METransform rotation = m_matrix;             // name guessed
    rotation.SetPosition(MEVector3(0.0f, 0.0f, 0.0f));

    while (count >= 1.0f) {
#pragma inline_depth(1)
        MEParticle particle; // name guessed
#pragma inline_depth()
        particle.m_life = MERandomFloat(1.0f) * (m_maxLife - m_minLife) + m_minLife;

        MEVector3 spread(MERandomFloat(1.0f) * m_planeWidth, 0.0f, MERandomFloat(1.0f) * m_planeDepth); // name guessed
        MEVector3 offset = spread - MEVector3(m_planeWidth * 0.5f, 0.0f, m_planeDepth * 0.5f);         // name guessed
        particle.m_position = position + rotation.TransformPoint(offset);

        float angle = MERandomFloat(2.0f) * 3.1415927f;                          // name guessed
        float angle2 = MERandomFloat(1.0f) * (m_maxSpread - m_minSpread) + m_minSpread;
        float sine = sin(angle2);                                                // name guessed
        MEVector3 direction;                                                     // name guessed
        direction.m_x = cos(angle) * sine;
        direction.m_y = cos(angle2);
        direction.m_z = sin(angle) * sine;
        float speed = MERandomFloat(1.0f) * (m_maxSpeed - m_minSpeed) + m_minSpeed;
        particle.m_velocity = rotation.TransformPoint(direction) * speed;
        particle.m_velocity += m_velocity;
        particle.m_velocity += m_startVelocity;

        particle.m_angle = MERandomFloat(2.0f) * 3.1415927f;
        particle.m_spinSpeed = MERandomFloat(1.0f) * (m_maxSpin - m_minSpin) + m_minSpin;
        particle.m_frame = 0.0f;
        if (m_hasFrameSpeed) {
            particle.m_frameSpeed = MERandomFloat(1.0f) * (m_maxFrameSpeed - m_minFrameSpeed) + m_minFrameSpeed;
        }
        else {
            particle.m_frameSpeed = (m_rows * m_columns) / particle.m_life;
        }

        particle.m_sizes[0] = MERandomFloat(1.0f) * (m_maxStartSize - m_minStartSize) + m_minStartSize;
        particle.m_sizes[2] = MERandomFloat(1.0f) * (m_maxEndSize - m_minEndSize) + m_minEndSize;
        if (m_hasMidSize) {
            particle.m_sizes[1] = MERandomFloat(1.0f) * (m_maxMidSize - m_minMidSize) + m_minMidSize;
            particle.m_sizeSpeed = 1.0f / ((MERandomFloat(1.0f) * (m_maxMidSizeTime - m_minMidSizeTime) + m_minMidSizeTime) * particle.m_life);
        }
        else {
            particle.m_sizes[1] = (particle.m_sizes[2] - particle.m_sizes[0]) * 0.5f + particle.m_sizes[0];
            particle.m_sizeSpeed = 2.0f / particle.m_life;
        }
        particle.m_sizePhase = 0.0f;

        particle.m_colors[0] = m_startColor;
        particle.m_colors[0].Lerp(m_startColor2, MERandomFloat(1.0f));
        particle.m_colors[2] = m_endColor;
        particle.m_colors[2].Lerp(m_endColor2, MERandomFloat(1.0f));
        if (m_hasMidColor) {
            particle.m_colors[1] = m_midColor;
            particle.m_colors[1].Lerp(m_midColor2, MERandomFloat(1.0f));
            particle.m_colorSpeed = 1.0f / ((MERandomFloat(1.0f) * (m_maxMidColorTime - m_minMidColorTime) + m_minMidColorTime) * particle.m_life);
        }
        else {
            particle.m_colors[1] = particle.m_colors[0];
            particle.m_colors[1].Lerp(particle.m_colors[2], 0.5f);
            particle.m_colorSpeed = 2.0f / particle.m_life;
        }
        particle.m_colorPhase = 0.0f;

        m_particles.push_back(particle);
        count -= 1.0f;
        count -= 1.0f;
    }
}

// The particles' bounding sphere, like the missile trail's: the centre is copied
// by the out-of-line constructor (0x00419e20). names guessed
struct CParticleSphere { // SIZE 0x10
    CParticleSphere(const CThreeDwords& p_center, float p_radius) : m_center(p_center), m_radius(p_radius) {}

    CThreeDwords m_center; // 0x00
    float m_radius;        // 0x0c
};

// A texture coordinate that starts at (0, 0). name guessed
struct CParticleTexCoord : public MEVector2 { // SIZE 0x08
    CParticleTexCoord() : MEVector2(0.0f, 0.0f) {}
    void operator=(const MEVector2& p_other) { *(MEVector2*) this = p_other; }
};

// The point without its depth. name guessed
static inline MEVector2 ToScreen(const MEVector3& p_point)
{
    return MEVector2(p_point.m_x, p_point.m_y);
}

// names guessed
static inline MEVector2 Subtracted(const MEVector2& p_a, const MEVector2& p_b)
{
    return MEVector2(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y);
}

// p_vector turned a quarter. name guessed
static inline MEVector2 Perpendicular(const MEVector2& p_vector)
{
    return MEVector2(-p_vector.m_y, p_vector.m_x);
}

// names guessed
static inline MEVector2 Scaled(const MEVector2& p_vector, float p_scale)
{
    return MEVector2(p_vector.m_x * p_scale, p_vector.m_y * p_scale);
}

static inline void Scale(MEVector2& p_vector, float p_scale)
{
    p_vector.m_x *= p_scale;
    p_vector.m_y *= p_scale;
}

// MEVertex with its texture coordinate copied out of line (0x0043ad50): the
// first two corners call the zeroing normal constructor (0x00404520) while the
// last two inline it. names guessed
struct MEParticleVertex { // SIZE 0x24, name guessed
    MEParticleVertex(const MEVector3& p_position, const MEColor& p_color, const MEVector2& p_texCoord)
        : m_position(p_position), m_color(p_color), m_texCoord((const CTwoDwords&) p_texCoord)
    {
    }

    MEVector3 m_position;          // 0x00
    CThreeDwords m_normal;         // 0x0c
    MEColor m_color;               // 0x18
    CTwoDwords m_texCoord;         // 0x1c
};

struct MEParticleVertexInlineNormal { // SIZE 0x24, name guessed
    MEParticleVertexInlineNormal(const MEVector3& p_position, const MEColor& p_color, const MEVector2& p_texCoord)
        : m_position(p_position), m_normal(0.0f, 0.0f, 0.0f), m_color(p_color),
          m_texCoord((const CTwoDwords&) p_texCoord)
    {
    }

    MEVector3 m_position;          // 0x00
    MEVector3 m_normal;            // 0x0c
    MEColor m_color;               // 0x18
    CTwoDwords m_texCoord;         // 0x1c
};

// Draws all live particles as camera-facing quads (axis-aligned, rotated by
// m_angle, or stretched into streaks along velocity). The original converts
// the animation frame index with MERound. names guessed
// FUNCTION: GRACHTEN 0x00489af0
void MEParticleSystem::Draw()
{
    if (!m_loaded || m_particles.size() == 0) {
        return;
    }

    MEVector3 center(0.0f, 0.0f, 0.0f); // name guessed
    std::list<MEParticle>::iterator it; // name guessed
    for (it = m_particles.begin(); it != m_particles.end(); it++) {
        center += it->m_position;
    }

    float maxDistSq = 0.0f; // name guessed
    for (it = m_particles.begin(); it != m_particles.end(); it++) {
        CThreeDwords diff(
            center.m_x - it->m_position.m_x,
            center.m_y - it->m_position.m_y,
            center.m_z - it->m_position.m_z
        ); // name guessed
        float distSq = diff.m_x * diff.m_x + (diff.m_y * diff.m_y + diff.m_z * diff.m_z); // name guessed
        if (distSq > maxDistSq) {
            maxDistSq = distSq;
        }
    }

    CParticleSphere sphere((const CThreeDwords&) center, sqrt(maxDistSq)); // name guessed
    if (!((MESphere&) sphere).IsInside(g_3dAPI->m_worldClipPlanes)) {
        return;
    }

    METransform cameraMatrix = g_3dAPI->m_cameraTransform; // name guessed
    g_3dAPI->PushModelTransform();
    g_3dAPI->SetModelTransform(cameraMatrix);

    MEFace* face = &m_face; // name guessed
    g_3dAPI->AllocateFace(face, m_particles.size() * 4, m_particles.size() * 6, false);

    int totalFrames = m_columns * m_rows;
    float frameWidth = 1.0f / (float) m_columns;
    float frameHeight = 1.0f / (float) m_rows;
    int vertexIndex = 0; // name guessed
    int indexOffset = 0; // name guessed

    for (it = m_particles.begin(); it != m_particles.end(); it++) {
        CParticleTexCoord uv[2]; // name guessed

        if (m_animated) {
            int frame = MERound(it->m_frame) % totalFrames; // name guessed
            MEVector2 corner((float) (frame % m_columns) * frameWidth, (float) (frame / m_columns) * frameHeight); // name guessed
            uv[0] = corner;
            uv[1] = MEVector2(corner.m_x + frameWidth, corner.m_y + frameHeight);
        }
        else {
            uv[0] = MEVector2(0.0f, 0.0f);
            uv[1] = MEVector2(1.0f, 1.0f);
        }

        float size; // name guessed
        if (it->m_sizePhase >= 1.0f) {
            size = (it->m_sizes[2] - it->m_sizes[1]) * (it->m_sizePhase - 1.0f) + it->m_sizes[1];
        }
        else {
            size = (it->m_sizes[1] - it->m_sizes[0]) * it->m_sizePhase + it->m_sizes[0];
        }
        float halfSize = size * 0.5f; // name guessed

        MEColor color; // name guessed
        float fade = it->m_colorPhase;
        if (fade >= 1.0f) {
            color = it->m_colors[1];
            color.Lerp(it->m_colors[2], it->m_colorPhase - 1.0f);
        }
        else {
            color = it->m_colors[0];
            color.Lerp(it->m_colors[1], fade);
        }

        MEVector3 p1; // name guessed
        MEVector3 p2; // name guessed
        MEVector2 side(0.0f, 0.0f); // name guessed

        if (!m_streaks) {
            if (!m_rotates) {
                p2 = p1 = g_3dAPI->m_viewTransform.TransformPoint(it->m_position);
                p1.m_y += halfSize;
                p2.m_y -= halfSize;
                side = MEVector2(halfSize, 0.0f);
            }
            else {
                float c = cos(it->m_angle); // name guessed
                float s = sin(it->m_angle); // name guessed
                p2 = p1 = g_3dAPI->m_viewTransform.TransformPoint(it->m_position);
                p1.m_x += c * halfSize;
                p1.m_y += s * halfSize;
                p2.m_x -= c * halfSize;
                p2.m_y -= s * halfSize;
                side = Scaled(Perpendicular(Subtracted(ToScreen(p2), ToScreen(p1))), 0.5f);
            }
        }
        else {
            p1 = g_3dAPI->m_viewTransform.TransformPoint(it->m_position);
            CThreeDwords halfGravity(m_gravity.m_x * 0.5f, m_gravity.m_y * 0.5f, m_gravity.m_z * 0.5f); // name guessed
            MEVector3 prevPos = (it->m_position - it->m_velocity * m_streakTime) +
                                ((const MEVector3&) halfGravity) * m_streakTime * m_streakTime;
            p2 = g_3dAPI->m_viewTransform.TransformPoint(prevPos);
            side = Perpendicular(Subtracted(ToScreen(p2), ToScreen(p1)));
            float lenSq = side.m_y * side.m_y + side.m_x * side.m_x; // name guessed
            if (MEExponent(lenSq) <= -15) {
                side = MEVector2(0.1f, 0.1f);
            }
            else {
                float invLen = 1.0f / (float) sqrt(side.LengthSquared()); // name guessed
                Scale(side, invLen);
                Scale(side, halfSize);
            }
        }

        m_face.m_vertices->m_vertices[m_face.m_vertexStart + vertexIndex] = (const MEVertex&) (const MEParticleVertex&) MEParticleVertex(
            MEVector3(p1.m_x + side.m_x, p1.m_y + side.m_y, p1.m_z),
            color,
            MEVector2(uv[0].m_x, uv[0].m_y)
        );
        m_face.m_vertices->m_vertices[m_face.m_vertexStart + vertexIndex + 1] = (const MEVertex&) (const MEParticleVertex&) MEParticleVertex(
            MEVector3(p2.m_x + side.m_x, p2.m_y + side.m_y, p2.m_z),
            color,
            MEVector2(uv[1].m_x, uv[0].m_y)
        );
        m_face.m_vertices->m_vertices[m_face.m_vertexStart + vertexIndex + 2] = (const MEVertex&) (const MEParticleVertexInlineNormal&) MEParticleVertexInlineNormal(
            MEVector3(p2.m_x - side.m_x, p2.m_y - side.m_y, p2.m_z),
            color,
            MEVector2(uv[1].m_x, uv[1].m_y)
        );
        m_face.m_vertices->m_vertices[m_face.m_vertexStart + vertexIndex + 3] = (const MEVertex&) (const MEParticleVertexInlineNormal&) MEParticleVertexInlineNormal(
            MEVector3(p1.m_x - side.m_x, p1.m_y - side.m_y, p1.m_z),
            color,
            MEVector2(uv[0].m_x, uv[1].m_y)
        );

        m_face.m_indices->m_indices[m_face.m_start + indexOffset + 0] = (WORD) (vertexIndex + 0);
        m_face.m_indices->m_indices[m_face.m_start + indexOffset + 1] = (WORD) (vertexIndex + 1);
        m_face.m_indices->m_indices[m_face.m_start + indexOffset + 2] = (WORD) (vertexIndex + 3);
        m_face.m_indices->m_indices[m_face.m_start + indexOffset + 3] = (WORD) (vertexIndex + 1);
        m_face.m_indices->m_indices[m_face.m_start + indexOffset + 4] = (WORD) (vertexIndex + 2);
        m_face.m_indices->m_indices[m_face.m_start + indexOffset + 5] = (WORD) (vertexIndex + 3);

        vertexIndex += 4;
        indexOffset += 6;
    }

    g_3dAPI->DrawFaceOnce(face);
    g_3dAPI->PopModelTransform();
}

// When the chunk the file is on is the one p_id names, reads two more colours
// into p_color and p_color2, byte by byte: red, green, blue, alpha. The effect
// reader (ReadParticleSystem, 0x0048a5d0) calls it for the ECOL chunk with the
// particle system's m_endColor and m_endColor2. names guessed
// FUNCTION: GRACHTEN 0x0048aa10
void ReadEcolChunk(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, const MEIffID* p_id, // name guessed
    MEColor* p_color, MEColor* p_color2) // name guessed
{
    if (p_chunk.m_id.m_id == p_id->m_id) {
        ReadIffByte(p_reader, &p_color->m_red);
        ReadIffByte(p_reader, &p_color->m_green);
        ReadIffByte(p_reader, &p_color->m_blue);
        ReadIffByte(p_reader, &p_color->m_alpha);
        ReadIffByte(p_reader, &p_color2->m_red);
        ReadIffByte(p_reader, &p_color2->m_green);
        ReadIffByte(p_reader, &p_color2->m_blue);
        ReadIffByte(p_reader, &p_color2->m_alpha);
    }
}

// When the chunk the file is on is the one p_id names (MCOL), reads a flag,
// two colours and two values into the pointers the effect reader
// (ReadParticleSystem, 0x0048a5d0) passes: m_hasMidColor, m_midColor, m_midColor2,
// m_minMidColorTime and m_maxMidColorTime. names guessed
// FUNCTION: GRACHTEN 0x0048aa80
void ReadMcolChunk(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, const MEIffID* p_id, // name guessed
    bool* p_flag, MEColor* p_color, MEColor* p_color2, float* p_value, float* p_value2) // name guessed
{
    if (p_chunk.m_id.m_id == p_id->m_id) {
        ReadIffBool(p_reader, p_flag);
        ReadIffByte(p_reader, &p_color->m_red);
        ReadIffByte(p_reader, &p_color->m_green);
        ReadIffByte(p_reader, &p_color->m_blue);
        ReadIffByte(p_reader, &p_color->m_alpha);
        ReadIffByte(p_reader, &p_color2->m_red);
        ReadIffByte(p_reader, &p_color2->m_green);
        ReadIffByte(p_reader, &p_color2->m_blue);
        ReadIffByte(p_reader, &p_color2->m_alpha);
        ReadIffFloat(p_reader, p_value);
        ReadIffFloat(p_reader, p_value2);
    }
}
