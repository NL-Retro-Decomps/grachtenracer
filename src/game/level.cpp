/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "level.h"
#include "camerautil.h"
#include "gameinfo.h"
#include "sector.h"
#include "engine/memath.h"
#include "engine/meutil.h"

DECOMP_SIZE_ASSERT(CLevel, 0xdc)
DECOMP_SIZE_ASSERT(CSectorName, 0x0c)
DECOMP_SIZE_ASSERT(CLevelDirection, 0x08)
DECOMP_SIZE_ASSERT(CLevelView, 0x1c)

// FUNCTION: GRACHTEN 0x004499c0
CString CLevel::GetName()
{
    return "CLevel";
}

// VC6 inlines this lookup and FindSector, keeping
// size() and the conversion to 3D as calls. Name guessed.
static inline CSector* SectorForPoint(CLevel* p_level, const MEVector2& p_point)
{
#pragma inline_depth(2)
    int index = p_level->FindSector(p_point); // name guessed
#pragma inline_depth()
    return index < 0 ? NULL : (CSector*) (MEControl*) p_level->m_sectors[index];
}

// The level file's own chunk IDs from iffids/ids_00449150.cpp. Names guessed.
extern MEIffID g_levelIdLIST;
extern MEIffID g_levelIdNAME;
void ReadLevelName(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CSectorName& p_entry); // 0x0044e120, name guessed

static inline void ReadLevelNames(const char* p_path, std::vector<CSectorName>& p_names) // name guessed
{
    p_names.clear();
    MEIFFReader reader(p_path);
    if (!reader.m_ok) {
        return;
    }
    reader.SetProgress(NULL, 0.1f);
    MEIFFReadChunk root(reader);
    if (root.m_id.m_id != g_levelIdLIST.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected a list.\n", p_path,
                     root.m_id.GetText());
        return;
    }
    while (root.NextChunk()) {
        MEIFFReadChunk chunk(reader);
#pragma inline_depth(0)
        CSectorName entry; // name guessed
#pragma inline_depth()
        ReadLevelName(reader, chunk, entry);
        if (chunk.m_id.m_id != g_levelIdNAME.m_id) {
            MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                         chunk.m_id.GetText(), g_levelIdNAME.GetText());
            return;
        }
        p_names.push_back(entry);
        chunk.Close();
    }
}

// Read the names before assigning each to the sector that contains its point.
// An unexpected chunk ends the list, but earlier names still apply. Names guessed.
// FUNCTION: GRACHTEN 0x00449ec0
void CLevel::ReadNames(const char* p_path)
{
    std::vector<CSectorName> names; // name guessed
    ReadLevelNames(p_path, names);
    for (unsigned int i = 0; i < names.size(); i++) {
        CSector* sector = SectorForPoint(this, names[i].m_point); // name guessed
        if (sector) {
#pragma inline_depth(0)
            sector->SetName(names[i].m_name);
#pragma inline_depth()
        }
    }
}

// A free function between CLevel's functions: the point (x, y) as (x, 0, y).
// It returns the vector by value: AddControl's copy of FindSector calls it
// and passes the returned pointer on. name guessed
// FUNCTION: GRACHTEN 0x0044a1e0
MEVector3 PointOnGround(const MEVector2& p_point)
{
    return MEVector3(p_point.m_x, 0.0f, p_point.m_y);
}

// FUNCTION: GRACHTEN 0x0044a220
void CSector::SetName(CString p_name) // name guessed
{
    m_name = p_name;
}

// FUNCTION: GRACHTEN 0x0044a270
void CLevel::Update()
{
    for (std::set<int>::iterator it = m_visibleSectors.begin(); it != m_visibleSectors.end(); it++) { // name guessed
        m_sectors[*it]->Update();
    }
}

// FUNCTION: GRACHTEN 0x0044a2d0
void CLevel::Draw()
{
    UpdateView();
    for (std::set<int>::iterator it = m_visibleSectors.begin(); it != m_visibleSectors.end(); it++) { // name guessed
        m_sectors[*it]->Draw();
    }
}

// FUNCTION: GRACHTEN 0x0044a330
bool CLevel::Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick)
{
    MEPick pick; // name guessed
    float best;  // name guessed
    bool found = false; // name guessed
    for (unsigned int i = 0; i < m_sectors.size(); i++) {
        if (m_sectors[i]->Pick(p_from, p_to, pick)) {
            MEVector3 offset = pick.m_position - p_from; // name guessed
            float distance = offset.m_x * offset.m_x + offset.m_y * offset.m_y + offset.m_z * offset.m_z; // name guessed
            if (!found || distance < best) {
                best = distance;
                p_pick = pick;
                found = true;
            }
        }
    }
    return found;
}

// Asks the sector the ray starts in, and through it the sectors next to it.
// m_askedSectors keeps the sectors already asked. name guessed
// FUNCTION: GRACHTEN 0x0044a4c0
bool CLevel::Collide(MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    int sector = FindSector(MEVector2(p_ray->m_sphere.m_center.m_x, p_ray->m_sphere.m_center.m_z)); // name guessed
    if (sector == -1) {
        return false;
    }
    m_askedSectors.clear();
    if (CollideSector(sector, p_ray, p_hit, p_skip)) {
        return true;
    }
    return false;
}

// Asks sector p_sector, unless it was asked before, and then the sectors
// behind its open walls that the ray's sphere comes within 10 of.
// The tree's insert (0x0044b270) is a call in the exe. The walls go through a
// reference to the vector: indexing sector->m_walls each time, or a reference
// to the wall, gives other registers (67.4%, 69.9%). name guessed
// FUNCTION: GRACHTEN 0x0044a600
bool CLevel::CollideSector(int p_sector, MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    std::pair<std::set<int>::iterator, bool> result = m_askedSectors.insert(p_sector); // name guessed
    if (!result.second) {
        return false;
    }
    CSector* sector = (CSector*) (MEControl*) m_sectors[p_sector];
    if (sector->Collide(p_ray, p_hit, p_skip)) {
        return true;
    }
    std::vector<CSectorWall>& walls = sector->m_walls; // name guessed
    for (unsigned int i = 0; i < walls.size(); i++) {
        if (walls[i].m_open && walls[i].m_neighbour != -1
            && MEPlaneDistance(walls[i].m_plane, p_ray->m_sphere.m_center) < p_ray->m_sphere.m_radius + 10.0f
            && CollideSector(walls[i].m_neighbour, p_ray, p_hit, p_skip)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0044a710
void CLevel::ForEachMaterial(MEControlCallback p_callback)
{
    for (unsigned int i = 0; i < m_sectors.size(); i++) {
        m_sectors[i]->ForEachMaterial(p_callback);
    }
}

// Test the flat camera position in the plane of the sectors. Name guessed.
static inline bool ContainsPoint(CSector* p_sector, const MESize2& p_point)
{
    return p_sector->Contains(MEVector3(p_point.m_x, 0.0f, p_point.m_y));
}

// FindSector for a flat point, inline: the camera's sector search uses it.
// name guessed
inline int CLevel::FindSectorAt(const MESize2& p_point)
{
    for (unsigned int i = 0; i < m_sectors.size(); i++) {
        if (ContainsPoint((CSector*) (MEControl*) m_sectors[i], p_point)) {
            return i;
        }
    }
    return -1;
}

// Clears the set of sectors to draw, finds the sector the camera is in (the
// last one, a neighbour of it, or any), and walks what it sees from there.
// FUNCTION: GRACHTEN 0x0044a970
void CLevel::FindVisibleSectors(const CLevelView& p_view)
{
    m_visibleSectors.clear();
    if (m_cameraSector < 0
        || !ContainsPoint((CSector*) (MEControl*) m_sectors[m_cameraSector], p_view.m_origin)) {
        bool found = false; // name guessed
        if (m_cameraSector >= 0) {
            std::vector<CSectorWall>& walls = ((CSector*) (MEControl*) m_sectors[m_cameraSector])->m_walls;
            for (std::vector<CSectorWall>::iterator it = walls.begin(); it != walls.end(); it++) {
                if (it->m_neighbour != -1
                    && ContainsPoint((CSector*) (MEControl*) m_sectors[it->m_neighbour], p_view.m_origin)) {
                    m_cameraSector = it->m_neighbour;
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            m_cameraSector = FindSectorAt(p_view.m_origin);
        }
    }
    if (m_cameraSector >= 0) {
        MarkVisible(m_cameraSector, p_view, 10);
    }
}

// The wall test takes a copy before reading the exponent bits. Name guessed.
static inline int ExponentOf(float p_value)
{
    return MEExponent(p_value);
}

// Only the distance from the camera uses the out-of-line dot product. Name guessed.
static inline float LengthSquared(const MESize2& p_vector)
{
#pragma inline_depth(0)
    return p_vector.Dot(p_vector);
#pragma inline_depth()
}

// Where a view direction meets the line through the wall. For a parallel
// line keep the caller's end of the wall. Names guessed.
static inline bool IntersectWall(const MESize2& p_to, const MESize2& p_edge,
                                 const MESize2& p_direction, float& p_s, float& p_u, float p_default)
{
    float denom = p_edge.m_y * p_direction.m_x - p_edge.m_x * p_direction.m_y; // name guessed
    if (ExponentOf(denom) > -15) {
        p_s = (p_to.m_x * p_direction.m_y - p_to.m_y * p_direction.m_x) / denom;
        if (ExponentOf(p_direction.m_x) <= -15) {
            p_u = (CopyValue(p_edge.m_y) * p_s + p_to.m_y) / p_direction.m_y;
        } else {
            p_u = (CopyValue(p_edge.m_x) * p_s + p_to.m_x) / p_direction.m_x;
        }
        return true;
    }
    p_u = 0.0f;
    p_s = p_default;
    return false;
}

// Marks p_sector to be drawn, then follows each open wall within range that
// the wedge sees, with the wedge narrowed to the wall, p_depth sectors deep.
// The two edges meet the wall where s (along the wall) and u (along the
// edge) say. names guessed
// FUNCTION: GRACHTEN 0x0044aac0
void CLevel::MarkVisible(int p_sector, const CLevelView& p_view, int p_depth)
{
    if (p_depth-- <= 0) {
        return;
    }
    m_visibleSectors.insert(p_sector);
    CSector* sector = (CSector*) (MEControl*) m_sectors[p_sector];
    int count = sector->m_points.size(); // name guessed
    for (int i = 0; i < count; i++) {
        if (!sector->m_walls[i].m_open || sector->m_walls[i].m_neighbour == -1) {
            continue;
        }
        const MESize2& next = sector->m_points[(i + 1) % count]; // name guessed
        MESize2 to(next.m_x - p_view.m_origin.m_x, next.m_y - p_view.m_origin.m_y); // name guessed
        MESize2 from = sector->m_points[i] - p_view.m_origin; // name guessed
        MESize2 edge = from - to; // name guessed
        float along = CopyValue(edge.m_y) * to.m_y + CopyValue(edge.m_x) * to.m_x; // name guessed
        if (LengthSquared(to) - along * along / ((edge.m_y * edge.m_y) + edge.m_x * edge.m_x) > p_view.m_range) {
            continue;
        }

        float leftS;  // name guessed
        float leftU;  // name guessed
        if (IntersectWall(to, edge, p_view.m_left, leftS, leftU, 0.0f)) {
            if (leftU < 0.0f) {
                leftS = 0.0f;
            } else if (leftS > 1.0f) {
                continue;
            }
        }

        float rightS; // name guessed
        float rightU; // name guessed
        if (IntersectWall(to, edge, p_view.m_right, rightS, rightU, 1.0f)) {
            if (rightU < 0.0f) {
                rightS = 1.0f;
            } else if (rightS < 0.0f) {
                continue;
            }
        }

        if (rightS - leftS < 0.0f) {
            continue;
        }
        if (leftU < 0.0f && rightU < 0.0f) {
            continue;
        }
        CLevelView view = p_view; // name guessed
        if (leftS <= 0.0f) {
            view.m_left = to;
        }
        if (rightS >= 1.0f) {
            view.m_right = from;
        }
        MarkVisible(sector->m_walls[i].m_neighbour, view, p_depth);
    }
}

#pragma auto_inline(off)
CLevelDirection::CLevelDirection(const CLevelDirection& p_other) : MESize2(p_other)
{
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x0044ae60
int CLevel::FindSector(const MEVector2& p_point)
{
    for (unsigned int i = 0; i < m_sectors.size(); i++) {
        CSector* sector = (CSector*) (MEControl*) m_sectors[i];
        if (sector->Contains(PointOnGround(p_point))) {
            return i;
        }
    }
    return -1;
}

// The same test over the slots in m_visibleSectors instead of every child. name guessed
// FUNCTION: GRACHTEN 0x0044aed0
bool CLevel::IsVisible(const MEVector2& p_point)
{
    for (std::set<int>::const_iterator it = m_visibleSectors.begin(); it != m_visibleSectors.end(); it++) { // name guessed
        CSector* sector = (CSector*) (MEControl*) m_sectors[*it];
        if (sector->Contains(MEVector3(p_point.m_x, 0.0f, p_point.m_y))) {
            return true;
        }
    }
    return false;
}

// Adds p_control to the sector its position is in, or prints that there is
// none. Name guessed.
// FUNCTION: GRACHTEN 0x0044af70
void CLevel::AddControl(MEControl* p_control)
{
    if (p_control != NULL) {
        MEVector3 point = p_control->m_matrix.GetPosition(); // name guessed
        CSector* sector = SectorForPoint(this, MEVector2(point.m_x, point.m_z)); // name guessed
        if (sector == NULL) {
            MEDebugPrint(
                "Failed to assign control at %.1f,%.1f,%.1f to a sector!\n",
                p_control->m_matrix.GetPosition().m_x,
                p_control->m_matrix.GetPosition().m_y,
                p_control->m_matrix.GetPosition().m_z
            );
        } else {
            sector->AddChild(p_control);
        }
    }
}

// The children are containers: 0x0047d7a0 is MEContainerControl::RemoveChild,
// which takes one MEControl* out of its child list. name guessed
// FUNCTION: GRACHTEN 0x0044b070
void CLevel::RemoveControl(undefined4 p_control)
{
    for (unsigned int i = 0; i < m_sectors.size(); i++) {
        ((MEContainerControl*) (MEControl*) m_sectors[i])->RemoveChild((MEControl*) p_control);
    }
}

// FUNCTION: GRACHTEN 0x0044b0b0
void CLevel::Relight(undefined4 p_unused)
{
    for (unsigned int i = 0; i < m_sectors.size(); i++) {
        m_sectors[i]->Relight(p_unused);
    }
}
