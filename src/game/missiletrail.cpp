/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "missiletrail.h"

#include "game.h"
#include "engine/memath.h"
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "engine/mematerial.h"
#include "engine/methreedwords.h"

DECOMP_SIZE_ASSERT(CMissileTrail, 0x118)

// The texture of the trail. The reference MELoadMaterial returns goes away at
// once, so only the texture cache keeps it. name guessed
//
// It comes before the constructor, which inlines it (/Ob2): only then does the
// constructor both read the texture through the pointer MELoadMaterial returns
// (mov edi, [eax]) and clear the copy it releases. A temporary in the
// constructor gives the first, a named local the second.
// FUNCTION: GRACHTEN 0x0044bf90
MEReferencable* LoadMissileTrailTexture() // name guessed
{
    MEMaterial material; // name guessed
    material.m_textureFilename = "missile_trail.bmp";
    material.m_textureEffect = 2;
    material.m_depthWrite = false;
    material.m_winding = 0;
    material.m_disableFog = true;
    return MELoadMaterial(material);
}

// FUNCTION: GRACHTEN 0x0044bd50
CMissileTrail::CMissileTrail() :
    m_growTime(100), m_fadeTime(1000), m_startWidth(0), m_midWidth(0.2f), m_endWidth(2.0f), m_startShade(0), m_midShade(0x7f),
    m_endShade(0), m_ending(false), m_endDuration(300), m_lineTolerance(0.05f), m_maxSpan(10.0f), m_minSpan(1.0f)
{
    m_face.m_material = (MEFaceMaterial*) LoadMissileTrailTexture();
}

// The compiler writes this one; it frees the buffer at 0xa4 and destroys
// the face. name guessed
// FUNCTION: GRACHTEN 0x0044bf10
CMissileTrail::~CMissileTrail()
{
}

// Adds the missile's position as the newest point, then thins the trail out:
// the middle one of three points goes when the outer two are closer than
// m_minSpan, or when they are within m_maxSpan and the middle one lies
// within m_lineTolerance of the line between them. names guessed
// FUNCTION: GRACHTEN 0x0044c040
void CMissileTrail::AddPoint(const MEVector3& p_position)
{
    CMissileTrailPoint point; // name guessed
    point.m_position = p_position;
    point.m_time = g_game->m_time;
    point.m_driftTime = g_game->m_time;
    m_points.push_back(point);

    for (int i = 0; i < (int) m_points.size() - 2; i += 2) {
        MEVector3 span; // name guessed
        span = m_points[i + 2].m_position - m_points[i].m_position;
        float lengthSquared = span.LengthSquared(); // name guessed
        if (lengthSquared <= m_maxSpan * m_maxSpan) {
            if (lengthSquared < m_minSpan * m_minSpan) {
                m_points.erase(m_points.begin() + i + 1);
                i--;
            }
            else {
                float t = MEProjectOnSegment(m_points[i].m_position, m_points[i + 2].m_position, m_points[i + 1].m_position); // name guessed
#pragma inline_depth(0) // the exe calls the vector's constructor here
                MEVector3 offset(span.m_x * t, span.m_y * t, span.m_z * t); // name guessed
#pragma inline_depth()
                MEVector3 closest = m_points[i].m_position + offset; // name guessed
                if ((m_points[i + 1].m_position - closest).Length() < m_lineTolerance) {
                    m_points.erase(m_points.begin() + i + 1);
                    i--;
                }
            }
        }
    }
}

// Sets the ending flag and notes the time it started; the missile control
// calls it when it explodes. name guessed
// FUNCTION: GRACHTEN 0x0044c2c0
void CMissileTrail::End()
{
    m_ending = true;
    m_endStart = g_game->m_time;
}

// The trail's bounding sphere. The exe copies the centre with CThreeDwords'
// out-of-line copy constructor (0x00419e20). names guessed
struct CTrailSphere {
    CTrailSphere(const CThreeDwords& p_center, float p_radius) : m_center(p_center), m_radius(p_radius) {}

    CThreeDwords m_center; // 0x00
    float m_radius;        // 0x0c
};

// Draws the trail as a ribbon: two vertices per point, pushed apart at right
// angles to the trail and to the line to the camera. Points older than
// m_growTime + m_fadeTime milliseconds go first, the rest drift with
// m_velocity, and the ribbon narrows and fades with age; once End has run,
// it also shrinks over m_endDuration milliseconds and the trail removes itself
// at the end. names guessed
// The line to the camera reads the point through the start of the
// array, the other reads index the vector again. The width is a double: with a
// float VC6 adds the vertex indices below in the other order.
// FUNCTION: GRACHTEN 0x0044c2e0
void CMissileTrail::Draw()
{
    int now = g_game->m_time; // name guessed
    if (m_ending && now - m_endStart > m_endDuration) {
        Kill();
        return;
    }

    int i; // name guessed
    for (i = m_points.size() - 1; i >= 0; i--) {
        if (now - m_points[i].m_time > m_growTime + m_fadeTime) {
            m_points.erase(m_points.begin(), m_points.begin() + i);
            break;
        }
    }
    if (m_points.size() < 2) {
        if (m_ending) {
            Kill();
        }
        return;
    }

#pragma inline_depth(0)
    float drift = m_velocity.LengthSquared(); // name guessed
#pragma inline_depth()
    if (MEExponent(drift) > -15) {
        for (unsigned int j = 0; j < m_points.size(); j++) { // name guessed
            float seconds = (now - m_points[j].m_driftTime) * 0.001f; // name guessed
            m_points[j].m_position += m_velocity * seconds;
            m_points[j].m_driftTime = now;
        }
    }

    {
        MEVector3 center(0.0f, 0.0f, 0.0f); // name guessed
        unsigned int k; // name guessed
        for (k = 0; k < m_points.size(); k++) {
            center += m_points[k].m_position;
        }
        float radius = 0.0f; // name guessed
        for (k = 0; k < m_points.size(); k++) {
            float distance = (center - m_points[k].m_position).LengthSquared(); // name guessed
            if (distance > radius) {
                radius = distance;
            }
        }
        CTrailSphere sphere((const CThreeDwords&) center, sqrt(radius)); // name guessed
        if (!((MESphere&) sphere).IsInside(g_3dAPI->m_worldClipPlanes)) {
            return;
        }
    }

    g_3dAPI->PushModelTransform();
    g_3dAPI->SetModelTransform(METransform());
    g_3dAPI->AllocateFace(&m_face, m_points.size() * 2, (m_points.size() - 1) * 6, false);
    for (unsigned int n = 0; n < m_points.size(); n++) { // name guessed
        int age = now - m_points[n].m_time; // name guessed
        std::vector<CMissileTrailPoint>::iterator points = m_points.begin(); // name guessed
        if (age > m_growTime + m_fadeTime) {
            age = m_growTime + m_fadeTime;
        }
        MEVector3 side; // name guessed
        BYTE shade;     // name guessed
        if (n != m_points.size() - 1) {
            MEVector3 eye = g_3dAPI->m_cameraTransform.GetTranslation(); // name guessed
            MEVector3 toEye = eye - points[n].m_position; // name guessed
            MEVector3 along = m_points[n + 1].m_position - m_points[n].m_position; // name guessed
            side = toEye.Cross(along);
            double length = sqrt(side.LengthSquared()); // name guessed
            if (MEExponent(length) > -15) {
                double width; // name guessed
                if (age < m_growTime) {
                    width = (m_midWidth - m_startWidth) * age / m_growTime + m_startWidth;
                }
                else {
                    width = (m_endWidth - m_midWidth) * (age - m_growTime) / m_fadeTime + m_midWidth;
                }
                if (m_ending) {
                    width *= 1.0f - (float) (now - m_endStart) / m_endDuration;
                }
                double scale = width / length; // name guessed
                side.m_x *= scale;
                side.m_y *= scale;
                side.m_z *= scale;
            }
            if (age < m_growTime) {
                shade = (m_midShade - m_startShade) * age / m_growTime + m_startShade;
            }
            else {
                shade = (m_endShade - m_midShade) * (age - m_growTime) / m_fadeTime + m_midShade;
            }
        }
        else {
            side = MEVector3(0.0f, 0.0f, 0.0f);
            shade = 0;
        }
        int first = n * 2; // name guessed
        m_face.m_vertices->m_vertices[m_face.m_vertexStart + first].m_position = m_points[n].m_position + side;
        m_face.m_vertices->m_vertices[m_face.m_vertexStart + first].m_color = MEColor(shade, shade, shade);
        *(MEVector2*) m_face.m_vertices->m_vertices[m_face.m_vertexStart + first].m_texCoord = MEVector2(0.0f, 0.0f);
        m_face.m_vertices->m_vertices[m_face.m_vertexStart + first + 1].m_position = m_points[n].m_position - side;
        m_face.m_vertices->m_vertices[m_face.m_vertexStart + first + 1].m_color = MEColor(shade, shade, shade);
        *(MEVector2*) m_face.m_vertices->m_vertices[m_face.m_vertexStart + first + 1].m_texCoord = MEVector2(0.0f, 1.0f);
    }
    for (unsigned int m = 0; m < m_points.size() - 1; m++) { // name guessed
        m_face.m_indices->m_indices[m * 6 + m_face.m_start] = m * 2;
        m_face.m_indices->m_indices[m * 6 + m_face.m_start + 1] = m * 2 + 1;
        m_face.m_indices->m_indices[m * 6 + m_face.m_start + 2] = m * 2 + 3;
        m_face.m_indices->m_indices[m * 6 + m_face.m_start + 3] = m * 2;
        m_face.m_indices->m_indices[m * 6 + m_face.m_start + 4] = m * 2 + 3;
        m_face.m_indices->m_indices[m * 6 + m_face.m_start + 5] = m * 2 + 2;
    }
    g_3dAPI->DrawFaceOnce(&m_face);
    g_3dAPI->PopModelTransform();
}

// The same number as MEParticleSystem::GetDrawDepth; the linker folds the two
// into one copy. Name guessed.
static const float g_trailDrawDepth = -10996.0f; // name guessed

float CMissileTrail::GetDrawDepth()
{
    return g_trailDrawDepth;
}
