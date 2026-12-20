#include "sector.h"
#include "camerautil.h"
#include "gameinfo.h"
#include "level.h"
#include "engine/memodelreader.h"

#include <float.h>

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
void CLevel::FUN_0044a750()
{
    MEVector2 direction = FlatDirection(g_unk0x522e6c->m_unk0x300); // name guessed
    float scale = 1.0f / (float) sqrt(direction.LengthSquared()); // name guessed
    direction.m_x *= CopyValue(scale);
    direction.m_y *= scale;

    // The original keeps two copies of the far distance across both rotations.
    float farClip = g_unk0x522e6c->m_far; // name guessed
    float range = g_unk0x522e6c->m_far; // name guessed
    float fov = g_unk0x522e6c->m_fovX; // name guessed
    CLevelView view; // name guessed
    const METransform& camera = g_unk0x522e6c->m_unk0x300; // name guessed
    {
        CCameraVector eye(camera.m_unk0x00[3], camera.m_unk0x00[7], camera.m_unk0x00[11]); // name guessed
        view.m_origin = Flat(eye);
    }
    view.m_left = Flat(METransform(MEVector3(fov * -0.5f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f))
                           .TransformPoint(MEVector3(direction.m_x, 0.0f, direction.m_y)));
    view.m_right = Flat(METransform(MEVector3(fov * 0.5f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f))
                            .TransformPoint(MEVector3(direction.m_x, 0.0f, direction.m_y)));
    view.m_range = (range * farClip);
    FUN_0044a970(view);
}

// Reads a NAME chunk of the level file into one entry of the level loader's
// list (0x00449ec0, not decompiled yet): the name and a point. Other chunks
// are left alone. names guessed
// FUNCTION: GRACHTEN 0x0044e120
void ReadLevelName(CGameInfoParams& p_params, CGameInfoFile& p_chunk, CLevelUnk0x0c& p_entry) // name guessed
{
    float* value = &p_entry.m_unk0x04.m_x; // name guessed
    if (p_chunk.m_unk0x04.m_id == g_idNAME.m_id) {
        ReadParamToken(p_params, p_entry.m_unk0x00);
        ReadParamValue(p_params, value++);
        ReadParamValue(p_params, value);
    }
}

// FUNCTION: GRACHTEN 0x0044e160
CSector::CSector()
{
    // No height limit: the sector reaches from -FLT_MAX to FLT_MAX in y.
    m_unk0xb4.m_minY = -FLT_MAX;
    m_unk0xb4.m_maxY = FLT_MAX;
}

// FUNCTION: GRACHTEN 0x0044e230
CString CSector::GetName()
{
    return m_name;
}


// FUNCTION: GRACHTEN 0x0044e340
bool CSector::Contains(const MEVector3& p_point)
{
    if (!m_unk0xb4.Contains(p_point)) {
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

inline const MEIffID& GetChunkId(CGameInfoFile& p_file)
{
    return p_file.m_unk0x04;
}

inline bool IsChunk(CGameInfoFile& p_file, const MEIffID& p_id)
{
    return IsSameId(GetChunkId(p_file), p_id);
}

// Reads a SECT chunk into the sector; the level reader (0x0044b0f0) calls it
// for each one. A SECD chunk holds the box and the outline: per point the
// wall that starts there. An MDL chunk after it is the sector's model, added
// as a child. name guessed
// FUNCTION: GRACHTEN 0x0044e3c0
void ReadSector(CGameInfoParams& p_params, CGameInfoFile& p_file, CSector* p_sector)
{
    if (p_file.m_unk0x10 && IsChunk(p_file, g_sectorIdSECT)) {
        CGameInfoFile data(p_params); // name guessed
        if (IsChunk(data, g_sectorIdSECD)) {
            ReadParamValue(p_params, p_sector->m_unk0xb4);
            long count; // name guessed
            ReadParamLong(p_params, &count);
            for (int i = 0; i < count; i++) {
                MESize2 point; // name guessed
                ReadParamValue(p_params, &point.m_x);
                ReadParamValue(p_params, &point.m_y);
                p_sector->m_points.push_back(point);

                CSectorWall wall; // name guessed
                ReadParamValue(p_params, &wall.m_plane.m_normal.m_x);
                ReadParamValue(p_params, &wall.m_plane.m_normal.m_y);
                ReadParamValue(p_params, &wall.m_plane.m_normal.m_z);
                ReadParamValue(p_params, &wall.m_plane.m_distance);
                ReadParamBool(p_params, &wall.m_unk0x10);
                ReadParamLong(p_params, (long*) &wall.m_unk0x14);
                p_sector->m_walls.push_back(wall);
            }
        }
        data.Close();

        CGameInfoFile model(p_params); // name guessed
        if (IsChunk(model, g_sectorIdMDL)) {
            MERefPtr<MEModel> sectorModel = new MEModel(); // name guessed
            ReadModel(p_params, model, sectorModel);
            p_sector->AddChild(new MEModelControl(METransform(), sectorModel));
        }
        model.Close();
    }
    p_file.Close();
}
