/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "sector.h"
#include "camerautil.h"
#include "gameinfo.h"
#include "level.h"
#include "engine/memodelreader.h"

#include <float.h>

extern MEIffID g_idNAME; // "NAME", in engine/assets/meiffid.cpp

DECOMP_SIZE_ASSERT(CSector, 0x10c)

// The XZ components of a point in the sector plane. Name guessed.
static inline MESize2 Flat(const MEVector3& p_point)
{
    return MESize2(p_point.m_x, p_point.m_z);
}

// Take the forward direction in the same XZ plane. Name guessed.
static inline MEVector2 FlatDirection(const METransform& p_camera)
{
    MEVector3 forward = p_camera.GetForward(); // name guessed
    return MEVector2(forward.m_x, forward.m_z);
}

// Project the camera onto the sector plane and rotate its forward direction
// by half the horizontal field of view to each side. Names guessed.
// In level.cpp the pooled -0.5f would move ahead of minecontrol.obj and
// change the vtable padding that reccmp sees in CMissileControl::FindTarget.
// FUNCTION: GRACHTEN 0x0044a750
void CLevel::UpdateView()
{
    MEVector2 direction = FlatDirection(g_3dAPI->m_cameraTransform); // name guessed
    float scale = 1.0f / (float) sqrt(direction.LengthSquared()); // name guessed
    direction.m_x *= CopyValue(scale);
    direction.m_y *= scale;

    // The original keeps two copies of the far distance across both rotations.
    float farClip = g_3dAPI->m_far; // name guessed
    float range = g_3dAPI->m_far; // name guessed
    float fov = g_3dAPI->m_fovX; // name guessed
    CLevelView view; // name guessed
    const METransform& camera = g_3dAPI->m_cameraTransform; // name guessed
    {
        CCameraVector eye(camera.m_values[3], camera.m_values[7], camera.m_values[11]);
        view.m_origin = Flat(eye);
    }
    view.m_left = Flat(METransform(MEVector3(fov * -0.5f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f))
                           .TransformPoint(MEVector3(direction.m_x, 0.0f, direction.m_y)));
    view.m_right = Flat(METransform(MEVector3(fov * 0.5f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f))
                            .TransformPoint(MEVector3(direction.m_x, 0.0f, direction.m_y)));
    view.m_range = (range * farClip);
    FindVisibleSectors(view);
}

// Reads the name and point from a NAME chunk of NAMES.IFF. Other chunks
// are left alone. names guessed
// FUNCTION: GRACHTEN 0x0044e120
void ReadLevelName(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CSectorName& p_entry) // name guessed
{
    float* value = &p_entry.m_point.m_x; // name guessed
    if (p_chunk.m_id.m_id == g_idNAME.m_id) {
        ReadIffString(p_reader, p_entry.m_name);
        ReadIffFloat(p_reader, value++);
        ReadIffFloat(p_reader, value);
    }
}

// FUNCTION: GRACHTEN 0x0044e160
CSector::CSector()
{
    // No height limit: the sector reaches from -FLT_MAX to FLT_MAX in y.
    m_box.m_minY = -FLT_MAX;
    m_box.m_maxY = FLT_MAX;
}

// FUNCTION: GRACHTEN 0x0044e230
CString CSector::GetName()
{
    return m_name;
}


// FUNCTION: GRACHTEN 0x0044e340
bool CSector::Contains(const MEVector3& p_point)
{
    if (!m_box.Contains(p_point)) {
        return false;
    }
    for (unsigned int i = 0; i < m_walls.size(); i++) {
        if (!p_point.IsInFrontOf(m_walls[i].m_plane)) {
            return false;
        }
    }
    return true;
}

// The chunk IDs, in game/iffids/ids_0044d8b0.cpp. names guessed
extern MEIffID g_sectorIdSECT;
extern MEIffID g_sectorIdSECD;
extern MEIffID g_sectorIdMDL;

// The chunk ID helpers of game/gameinfo.cpp: the sector reader uses them too,
// and their inline budget is what keeps MEPlane's second MEVector3 a call.
// names guessed
inline bool IsSameId(const MEIffID& p_a, const MEIffID& p_b)
{
    return p_a.m_id == p_b.m_id;
}

inline const MEIffID& GetChunkId(MEIFFReadChunk& p_chunk)
{
    return p_chunk.m_id;
}

inline bool IsChunk(MEIFFReadChunk& p_chunk, const MEIffID& p_id)
{
    return IsSameId(GetChunkId(p_chunk), p_id);
}

// Reads a SECT chunk into the sector; the level reader (0x0044b0f0) calls it
// for each one. A SECD chunk holds the box and the outline: per point the
// wall that starts there. An MDL chunk after it is the sector's model, added
// as a child. name guessed
// FUNCTION: GRACHTEN 0x0044e3c0
void ReadSector(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CSector* p_sector)
{
    if (p_chunk.m_isGroup && IsChunk(p_chunk, g_sectorIdSECT)) {
        MEIFFReadChunk data(p_reader);
        if (IsChunk(data, g_sectorIdSECD)) {
            ReadIffFloat(p_reader, p_sector->m_box);
            long count; // name guessed
            ReadIffInt(p_reader, &count);
            for (int i = 0; i < count; i++) {
                MESize2 point; // name guessed
                ReadIffFloat(p_reader, &point.m_x);
                ReadIffFloat(p_reader, &point.m_y);
                p_sector->m_points.push_back(point);

                CSectorWall wall; // name guessed
                ReadIffFloat(p_reader, &wall.m_plane.m_normal.m_x);
                ReadIffFloat(p_reader, &wall.m_plane.m_normal.m_y);
                ReadIffFloat(p_reader, &wall.m_plane.m_normal.m_z);
                ReadIffFloat(p_reader, &wall.m_plane.m_distance);
                ReadIffBool(p_reader, &wall.m_open);
                ReadIffInt(p_reader, (long*) &wall.m_neighbour);
                p_sector->m_walls.push_back(wall);
            }
        }
        data.Close();

        MEIFFReadChunk model(p_reader);
        if (IsChunk(model, g_sectorIdMDL)) {
            MERefPtr<MEModel> sectorModel = new MEModel(); // name guessed
            ReadModel(p_reader, model, sectorModel);
            p_sector->AddChild(new MEModelControl(METransform(), sectorModel));
        }
        model.Close();
    }
    p_chunk.Close();
}
