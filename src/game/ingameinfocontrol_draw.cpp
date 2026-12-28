/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "ingameinfocontrol.h"
#include "boatcontrol.h"
#include "objectlist.h"
#include "waterarea.h"
#include "engine/memath.h"
#include "engine/methreedwords.h"
#include "engine/meutil.h"

#include <math.h>

extern MESize2 g_mapTextureSize;
void __fastcall KeepProjection(ME3DAPI* p_api); // name guessed

// The columns are right, up and forward. names guessed
static __forceinline void SetAxis(METransform& p_matrix, int p_column, const MEVector3& p_axis)
{
    p_matrix.m_values[p_column] = p_axis.m_x;
    p_matrix.m_values[p_column + 4] = p_axis.m_y;
    p_matrix.m_values[p_column + 8] = p_axis.m_z;
}

static inline void SetDirection(METransform& p_transform, const MEVector2& p_direction)
{
    SetAxis(p_transform, 0, MEVector3(p_direction.m_y, 0.0f, -p_direction.m_x));
    SetAxis(p_transform, 1, MEVector3(0.0f, 1.0f, 0.0f));
    SetAxis(p_transform, 2, MEVector3(p_direction.m_x, 0.0f, p_direction.m_y));
}

// names guessed
static inline void ScaleDirection(MEVector2& p_direction, float p_scale)
{
    p_direction.m_x *= p_scale;
    p_direction.m_y *= p_scale;
}

// Project a position onto the X/Z plane. name guessed
static inline MEVector2 OnWater(const METransform& p_matrix)
{
    CThreeDwords p(p_matrix.m_values[3], p_matrix.m_values[7], p_matrix.m_values[11]);
    return MEVector2(p.m_x, p.m_z);
}

// name guessed
static inline void CenterOn(CInGameInfoControl& p_info, const METransform& p_matrix, bool p_turn)
{
    p_info.m_viewCenter = p_info.ToMap(p_matrix.GetTranslation());
    p_info.m_viewTurn1 = p_turn ? -p_info.MapHeading(p_matrix) : MESize2(0.0f, 1.0f);
    // Both Perpendicular and the sign change are calls here.
#pragma inline_depth(0)
    p_info.m_viewTurn0 = -p_info.m_viewTurn1.Perpendicular();
#pragma inline_depth()
}

// name guessed
static inline void OffsetPoint(MESize2& p_point, const MESize2& p_offset)
{
    p_point.m_x += p_offset.m_x;
    p_point.m_y += p_offset.m_y;
}

// names guessed
static inline float VectorX(const MEVector2& p_vector)
{
    float value = p_vector.m_x;
    return value;
}

static inline float VectorY(const MEVector2& p_vector)
{
    float value = p_vector.m_y;
    return value;
}

// name guessed
static inline float CopyValue(float p_value)
{
    float value = p_value;
    return value;
}

// name guessed
static inline MEVector2 GetHeading(const METransform& p_matrix)
{
    MEVector2 heading; // name guessed
    heading = MEVector2(p_matrix.m_values[2], p_matrix.m_values[10]);
    if (MEExponent(heading.LengthSquared()) <= -15) {
        heading = MEVector2(p_matrix.m_values[1], p_matrix.m_values[9]);
    }
    float length = sqrt(heading.LengthSquared()); // name guessed
    float scale = 1.0f / length; // name guessed
    // VC6 duplicates the reciprocal on the x87 stack for the first product.
    heading.m_x *= CopyValue(scale);
    heading.m_y *= scale;
    return heading;
}

// Draw the map and instruments, then the arrow to the next waypoint. names guessed
// FUNCTION: GRACHTEN 0x00444770
void CInGameInfoControl::Draw()
{
    CObjectEntry* entry = m_boat ? g_objectList.FindEntry((unsigned long) m_boat) : NULL;
    if (m_target) {
        bool turn = m_fullMap ? false : m_rotatesMap;
        CenterOn(*this, m_target->m_matrix, turn);
    }
    else {
        CenterOn(*this, METransform(), false);
    }

    m_mapSize = g_mapTextureSize * 0.35f;
    m_frameSize = MESize2(0.02f, 0.02f);
    if (m_fullMap) {
        m_mapPosition = m_mapSize * -2.0f;
        m_viewSize.m_x = ScreenAspect() - m_frameSize.m_x - 0.02f;
        m_viewSize.m_y = ScreenAspect() - m_frameSize.m_y - 0.02f;
        m_viewPosition = MESize2((1.0f - m_viewSize.m_x) * 0.5f, (ScreenAspect() - m_viewSize.m_y) * 0.5f);
        m_viewRange = 1.0f;
        m_viewCenter = MESize2(0.5f, 0.5f);
    }
    else {
        m_mapPosition = MESize2(0.0f, m_mapSize.m_y - 0.01f) * (1.0 - sin(m_slide * 1.5707964f));
        OffsetPoint(m_mapPosition, MESize2(-0.01f, ScreenAspect() - m_mapSize.m_y + 0.01f));
        m_viewSize = MESize2(0.17f, 0.17f);
        m_viewPosition = MESize2(0.0f, -m_viewSize.m_y - m_frameSize.m_y - 0.02f) * (1.0 - sin(m_slide * 1.5707964f));
        OffsetPoint(m_viewPosition, MESize2(1.0f - m_viewSize.m_x - m_frameSize.m_x * 0.5f - 0.01f, m_frameSize.m_y * 0.5f + 0.01f));
        m_viewRange = 0.35f;
    }

    g_3dAPI->SetScreenSpace(true, false);
    UpdateMapQuad();
    g_3dAPI->DrawFaceNow(&m_mapFace);
    UpdateMapMarkers();
    g_3dAPI->DrawFaceNow(&m_markersFace);
    UpdateGauges();
    g_3dAPI->DrawFaceNow(&m_gaugesFace);
    UpdateCountdown();
    g_3dAPI->DrawFaceNow(&m_countdownFace);
    g_3dAPI->SetScreenSpace(false, true);

    if (!m_fullMap) {
        PlaceTexts();
        ((MEControl*) m_timeText.m_ptr)->Draw();
        ((MEControl*) m_lapText.m_ptr)->Draw();
        if (m_sectorText.m_ptr && m_shown) {
            ((MEControl*) m_sectorText.m_ptr)->Draw();
        }
    }

    if (!m_fullMap && entry && g_objectList.m_stage->m_waypoints.size() >= 2) {
        g_3dAPI->PushModelTransform();
        // Aim at the closest point on the line between the two buoys.
        const METransform& matrix = entry->m_boat->m_matrix;
        MEVector2 point = OnWater(matrix);
        CWaterArea* water = g_objectList.m_stage->m_waypoints[entry->m_race.m_waypoint];
        float x = point.m_x - water->m_position.m_x;
        float y = point.m_y - water->m_position.m_y;
        float offset = MEVector2(-water->m_size.m_y, water->m_size.m_x).Dot(MEVector2(x, y));
        float right = water->m_width * 0.5f;
        float left = water->m_width * -0.5f;
        if (offset < left) {
            offset = left;
        }
        else if (offset > right) {
            offset = right;
        }
        MEVector2 step = offset * MEVector2(-VectorY(water->m_size), water->m_size.m_x);
        MEVector2 closest(water->m_position.m_x + step.m_x, water->m_position.m_y + step.m_y);
        MEVector2 delta;
        delta.m_x = closest.m_x - point.m_x;
        delta.m_y = closest.m_y - point.m_y;

        MEVector2 heading = -GetHeading(entry->m_boat->m_matrix);
        float distance = sqrt((delta.m_x * delta.m_x) + VectorY(delta) * VectorY(delta));
        float scale = min(1.0f, distance * 0.05f);
        ScaleDirection(delta, 1.0f / distance);

        METransform boat;
        SetDirection(boat, heading);
        boat.Transpose();
        METransform toward;
        SetDirection(toward, delta);
        const METransform& camera = g_3dAPI->m_cameraTransform;
        g_3dAPI->SetModelTransform(
            camera * METransform(MEVector3(0.0f, 2.0f, 4.0f))
                * boat * toward * METransform(scale * m_pointerScale)
        );

        // Green within 45 degrees of the heading, red directly behind.
        float limit = cos(0.7853982f);
        float alignment = VectorX(delta) * heading.m_x + VectorY(delta) * heading.m_y;
        float amount = (min(limit, alignment) - limit) / (-1.0f - limit);
        MEColor color(0, 0xff, 0);
        color.Lerp(MEColor(0xff, 0, 0), amount);
        SetModelColor(color);
        KeepProjection(g_3dAPI);
        g_3dAPI->SetPerspective(1.0f, 100.0f, 1.5707964f);
        ((MEModel*) m_pointerModel.m_ptr)->Draw();
        g_3dAPI->RestoreProjection();
        g_3dAPI->PopModelTransform();
    }
}
