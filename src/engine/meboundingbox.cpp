/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <float.h>
#include "engine/mecontrol.h"
#include "engine/memath.h"
#include "engine/memodelreader.h"

void ReadIffFloat(MEIFFReader& p_reader, float* p_out); // 0x00466120, name guessed

DECOMP_SIZE_ASSERT(MEBoundingBox, 0x28)

inline void MEBoundingBox::UpdateSphere()
{
    if (IsValid()) {
        m_center = MEVector3((m_maxX + m_minX) * 0.5f, (m_minY + m_maxY) * 0.5f, (m_maxZ + m_minZ) * 0.5f);
        m_radius = (MEVector3(m_minX, m_minY, m_minZ) - m_center).Length();
    }
    else {
        m_center = MEVector3(0.0f, 0.0f, 0.0f);
        m_radius = 0.0f;
    }
}

// FUNCTION: GRACHTEN 0x004807a0
MEBoundingBox::MEBoundingBox() :
    m_minX(FLT_MAX), m_maxX(-FLT_MAX), m_minY(FLT_MAX), m_maxY(-FLT_MAX), m_minZ(FLT_MAX), m_maxZ(-FLT_MAX),
    m_center(0.0f, 0.0f, 0.0f)
{
    UpdateSphere();
}

// FUNCTION: GRACHTEN 0x004808c0
MEBoundingBox::MEBoundingBox(float p_minX, float p_maxX, float p_minY, float p_maxY, float p_minZ, float p_maxZ) :
    m_minX(p_minX), m_maxX(p_maxX), m_minY(p_minY), m_maxY(p_maxY), m_minZ(p_minZ), m_maxZ(p_maxZ),
    m_center(0.0f, 0.0f, 0.0f)
{
    UpdateSphere();
}

// FUNCTION: GRACHTEN 0x004809f0
MEBoundingBox::MEBoundingBox(const MEVector3& p_point) : m_center(0.0f, 0.0f, 0.0f)
{
    m_minX = m_maxX = p_point.m_x;
    m_minY = m_maxY = p_point.m_y;
    m_minZ = m_maxZ = p_point.m_z;
    UpdateSphere();
}

// FUNCTION: GRACHTEN 0x00480b20
void MEBoundingBox::Update()
{
    UpdateSphere();
}

// FUNCTION: GRACHTEN 0x00480c20
MEBoundingBox MEBoundingBox::Moved(const MEVector3& p_offset) const
{
    MEBoundingBox box = *this;
    box.m_minX += p_offset.m_x;
    box.m_maxX += p_offset.m_x;
    box.m_minY += p_offset.m_y;
    box.m_maxY += p_offset.m_y;
    box.m_minZ += p_offset.m_z;
    box.m_maxZ += p_offset.m_z;
    box.m_center += p_offset;
    return box;
}

// FUNCTION: GRACHTEN 0x00480d10
void MEBoundingBox::AddPoint(const MEVector3& p_point)
{
    if (p_point.m_x < m_minX) {
        m_minX = p_point.m_x;
    }
    if (p_point.m_x > m_maxX) {
        m_maxX = p_point.m_x;
    }
    if (p_point.m_y < m_minY) {
        m_minY = p_point.m_y;
    }
    if (p_point.m_y > m_maxY) {
        m_maxY = p_point.m_y;
    }
    if (p_point.m_z < m_minZ) {
        m_minZ = p_point.m_z;
    }
    if (p_point.m_z > m_maxZ) {
        m_maxZ = p_point.m_z;
    }
    UpdateSphere();
}

// FUNCTION: GRACHTEN 0x00480e80
void MEBoundingBox::Add(const MEBoundingBox& p_other)
{
    if (IsValid()) {
        if (p_other.IsValid()) {
            AddPoint(MEVector3(p_other.m_minX, p_other.m_minY, p_other.m_minZ));
            AddPoint(MEVector3(p_other.m_maxX, p_other.m_maxY, p_other.m_maxZ));
        }
    }
    else {
        *this = p_other;
    }
}

// FUNCTION: GRACHTEN 0x00480f40
bool MEBoundingBox::Contains(const MEVector3& p_point) const
{
    if (p_point.m_x < m_minX) {
        return false;
    }
    if (p_point.m_x > m_maxX) {
        return false;
    }
    if (p_point.m_y < m_minY) {
        return false;
    }
    if (p_point.m_y > m_maxY) {
        return false;
    }
    if (p_point.m_z < m_minZ) {
        return false;
    }
    if (p_point.m_z > m_maxZ) {
        return false;
    }
    return true;
}

// Test each face using a point on its axis and its outward normal.
// FUNCTION: GRACHTEN 0x00480fc0
bool MEBoundingBox::Intersects(const MESegment& p_segment, MEVector3* p_point) const
{
    if (p_segment.m_from.m_x < m_minX && p_segment.m_to.m_x < m_minX) {
        return false;
    }
    if (p_segment.m_from.m_x > m_maxX && p_segment.m_to.m_x > m_maxX) {
        return false;
    }
    if (p_segment.m_from.m_y < m_minY && p_segment.m_to.m_y < m_minY) {
        return false;
    }
    if (p_segment.m_from.m_y > m_maxY && p_segment.m_to.m_y > m_maxY) {
        return false;
    }
    if (p_segment.m_from.m_z < m_minZ && p_segment.m_to.m_z < m_minZ) {
        return false;
    }
    if (p_segment.m_from.m_z > m_maxZ && p_segment.m_to.m_z > m_maxZ) {
        return false;
    }

    MEPlane plane; // name guessed
    plane = MEPlane(MEVector3(m_minX, 0.0f, 0.0f), MEVector3(-1.0f, 0.0f, 0.0f));
    if (MEIntersectPlane(plane, p_segment, p_point) &&
        p_point->m_y > m_minY && p_point->m_y < m_maxY &&
        p_point->m_z > m_minZ && p_point->m_z < m_maxZ) {
        return true;
    }
    plane = MEPlane(MEVector3(m_maxX, 0.0f, 0.0f), MEVector3(1.0f, 0.0f, 0.0f));
    if (MEIntersectPlane(plane, p_segment, p_point) &&
        p_point->m_y > m_minY && p_point->m_y < m_maxY &&
        p_point->m_z > m_minZ && p_point->m_z < m_maxZ) {
        return true;
    }
    plane = MEPlane(MEVector3(0.0f, m_minY, 0.0f), MEVector3(0.0f, -1.0f, 0.0f));
    if (MEIntersectPlane(plane, p_segment, p_point) &&
        p_point->m_x > m_minX && p_point->m_x < m_maxX &&
        p_point->m_z > m_minZ && p_point->m_z < m_maxZ) {
        return true;
    }
    plane = MEPlane(MEVector3(0.0f, m_maxY, 0.0f), MEVector3(0.0f, 1.0f, 0.0f));
    if (MEIntersectPlane(plane, p_segment, p_point) &&
        p_point->m_x > m_minX && p_point->m_x < m_maxX &&
        p_point->m_z > m_minZ && p_point->m_z < m_maxZ) {
        return true;
    }
    plane = MEPlane(MEVector3(0.0f, 0.0f, m_minZ), MEVector3(0.0f, 0.0f, -1.0f));
    if (MEIntersectPlane(plane, p_segment, p_point) &&
        p_point->m_x > m_minX && p_point->m_x < m_maxX &&
        p_point->m_y > m_minY && p_point->m_y < m_maxY) {
        return true;
    }
    plane = MEPlane(MEVector3(0.0f, 0.0f, m_maxZ), MEVector3(0.0f, 0.0f, 1.0f));
    if (MEIntersectPlane(plane, p_segment, p_point) &&
        p_point->m_x > m_minX && p_point->m_x < m_maxX &&
        p_point->m_y > m_minY && p_point->m_y < m_maxY) {
        return true;
    }
    return false;
}

// Reads a box from the parameter parser: the minimum and maximum of each axis.
// name guessed
// FUNCTION: GRACHTEN 0x00481400
void ReadIffFloat(MEIFFReader& p_reader, MEBoundingBox& p_box)
{
    ReadIffFloat(p_reader, &p_box.m_minX);
    ReadIffFloat(p_reader, &p_box.m_maxX);
    ReadIffFloat(p_reader, &p_box.m_minY);
    ReadIffFloat(p_reader, &p_box.m_maxY);
    ReadIffFloat(p_reader, &p_box.m_minZ);
    ReadIffFloat(p_reader, &p_box.m_maxZ);
    p_box.UpdateSphere();
}
