#include "level.h"
#include "sector.h"
#include "engine/memath.h"

DECOMP_SIZE_ASSERT(CLevel, 0xdc)

// FUNCTION: GRACHTEN 0x004499c0
CString CLevel::GetName()
{
    return "CLevel";
}

// A free function between CLevel's functions: the point (x, y) as (x, 0, y).
// It returns the vector by value: FUN_0044af70's copy of FindSector calls it
// and passes the returned pointer on. name guessed
// FUNCTION: GRACHTEN 0x0044a1e0
MEVector3 FUN_0044a1e0(const MEVector2& p_point) // name guessed
{
    return MEVector3(p_point.m_x, 0.0f, p_point.m_y);
}

// The CString at 0xb0 overlaps the child vector's third pointer in our
// layout, so it is reached through the vector's address. name guessed
// FUNCTION: GRACHTEN 0x0044a220
void CLevel::FUN_0044a220(CString p_str) // name guessed
{
    CString& name = *(CString*)((char*)&m_unk0xa4 + 0xc); // name guessed
    name = p_str;
}

// FUNCTION: GRACHTEN 0x0044a270
void CLevel::VTable0x08()
{
    for (std::set<int>::iterator it = m_unk0xb4.begin(); it != m_unk0xb4.end(); it++) { // name guessed
        m_unk0xa4[*it]->VTable0x08();
    }
}

// FUNCTION: GRACHTEN 0x0044a2d0
void CLevel::VTable0x0c()
{
    FUN_0044a750();
    for (std::set<int>::iterator it = m_unk0xb4.begin(); it != m_unk0xb4.end(); it++) { // name guessed
        m_unk0xa4[*it]->VTable0x0c();
    }
}

// FUNCTION: GRACHTEN 0x0044a330
bool CLevel::VTable0x28(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick)
{
    MEPick pick; // name guessed
    float best;  // name guessed
    bool found = false; // name guessed
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        if (m_unk0xa4[i]->VTable0x28(p_from, p_to, pick)) {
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
// m_unk0xc8 keeps the sectors already asked. name guessed
// FUNCTION: GRACHTEN 0x0044a4c0
bool CLevel::VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    int sector = FindSector(MEVector2(p_ray->m_sphere.m_center.m_x, p_ray->m_sphere.m_center.m_z)); // name guessed
    if (sector == -1) {
        return false;
    }
    m_unk0xc8.clear();
    if (FUN_0044a600(sector, p_ray, p_hit, p_skip)) {
        return true;
    }
    return false;
}

// Asks sector p_sector, unless it was asked before, and then the sectors
// behind its open walls that the ray's sphere comes within 10 of.
// The set's insert (0x0044b270) is a call in the exe. The walls go through a
// reference to the vector: indexing sector->m_walls each time, or a reference
// to the wall, gives other registers (67.4%, 69.9%). name guessed
// FUNCTION: GRACHTEN 0x0044a600
bool CLevel::FUN_0044a600(int p_sector, MERay* p_ray, MEHit* p_hit, MEControl* p_skip)
{
#pragma inline_depth(0)
    std::pair<std::set<int>::iterator, bool> result = m_unk0xc8.insert(p_sector); // name guessed
#pragma inline_depth()
    if (!result.second) {
        return false;
    }
    CSector* sector = (CSector*) (MEControl*) m_unk0xa4[p_sector]; // name guessed
    if (sector->VTable0x30(p_ray, p_hit, p_skip)) {
        return true;
    }
    std::vector<CSectorWall>& walls = sector->m_walls; // name guessed
    for (unsigned int i = 0; i < walls.size(); i++) {
        if (walls[i].m_unk0x10 && walls[i].m_unk0x14 != -1
            && MEPlaneDistance(walls[i].m_plane, p_ray->m_sphere.m_center) < p_ray->m_sphere.m_radius + 10.0f
            && FUN_0044a600(walls[i].m_unk0x14, p_ray, p_hit, p_skip)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0044a710
void CLevel::VTable0x34(MEControlCallback p_callback)
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        m_unk0xa4[i]->VTable0x34(p_callback);
    }
}

// FindSector for a flat point, inline: the camera's sector search uses it.
// name guessed
inline int CLevel::FindSectorAt(const MESize2& p_point)
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        if (((CSector*) (MEControl*) m_unk0xa4[i])->Contains(MEVector3(p_point.m_x, 0.0f, p_point.m_y))) {
            return i;
        }
    }
    return -1;
}

// Clears the set of sectors to draw, finds the sector the camera is in (the
// last one, a neighbour of it, or any), and walks what it sees from there.
// FUNCTION: GRACHTEN 0x0044a970
void CLevel::FUN_0044a970(const CLevelView& p_view)
{
    m_unk0xb4.clear();
    if (m_unk0xa0 < 0
        || !((CSector*) (MEControl*) m_unk0xa4[m_unk0xa0])->Contains(MEVector3(p_view.m_origin.m_x, 0.0f, p_view.m_origin.m_y))) {
        bool found = false; // name guessed
        if (m_unk0xa0 >= 0) {
            std::vector<CSectorWall>& walls = ((CSector*) (MEControl*) m_unk0xa4[m_unk0xa0])->m_walls; // name guessed
            for (std::vector<CSectorWall>::iterator it = walls.begin(); it != walls.end(); it++) {
                if (it->m_unk0x14 != -1
                    && ((CSector*) (MEControl*) m_unk0xa4[it->m_unk0x14])->Contains(MEVector3(p_view.m_origin.m_x, 0.0f, p_view.m_origin.m_y))) {
                    m_unk0xa0 = it->m_unk0x14;
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            m_unk0xa0 = FindSectorAt(p_view.m_origin);
        }
    }
    if (m_unk0xa0 >= 0) {
        FUN_0044aac0(m_unk0xa0, p_view, 10);
    }
}

// Marks p_sector to be drawn, then follows each open wall within range that
// the wedge sees, with the wedge narrowed to the wall, p_depth sectors deep.
// The two edges meet the wall where s (along the wall) and u (along the
// edge) say. names guessed
// FUNCTION: GRACHTEN 0x0044aac0
void CLevel::FUN_0044aac0(int p_sector, const CLevelView& p_view, int p_depth)
{
    if (p_depth-- <= 0) {
        return;
    }
#pragma inline_depth(0)
    m_unk0xb4.insert(p_sector);
#pragma inline_depth()
    CSector* sector = (CSector*) (MEControl*) m_unk0xa4[p_sector]; // name guessed
    int count = sector->m_points.size(); // name guessed
    for (int i = 0; i < count; i++) {
        if (!sector->m_walls[i].m_unk0x10 || sector->m_walls[i].m_unk0x14 == -1) {
            continue;
        }
        MESize2 to = sector->m_points[(i + 1) % count] - p_view.m_origin; // name guessed
        MESize2 from = sector->m_points[i] - p_view.m_origin;              // name guessed
        MESize2 edge = from - to;                                          // name guessed
        float along = to.Dot(edge);                                        // name guessed
        if (to.Dot(to) - along * along / edge.Dot(edge) > p_view.m_range) {
            continue;
        }

        float leftS;  // name guessed
        float leftU;  // name guessed
        float denom = edge.m_y * p_view.m_left.m_x - edge.m_x * p_view.m_left.m_y; // name guessed
        if (MEExponent(denom) > -15) {
            leftS = (to.m_x * p_view.m_left.m_y - to.m_y * p_view.m_left.m_x) / denom;
            if (MEExponent(p_view.m_left.m_x) > -15) {
                leftU = (edge.m_x * leftS + to.m_x) / p_view.m_left.m_x;
            } else {
                leftU = (edge.m_y * leftS + to.m_y) / p_view.m_left.m_y;
            }
            if (leftU < 0.0f) {
                leftS = 0.0f;
            } else if (leftS > 1.0f) {
                continue;
            }
        } else {
            leftU = 0.0f;
            leftS = 0.0f;
        }

        float rightS; // name guessed
        float rightU; // name guessed
        denom = edge.m_y * p_view.m_right.m_x - edge.m_x * p_view.m_right.m_y;
        if (MEExponent(denom) > -15) {
            rightS = (to.m_x * p_view.m_right.m_y - to.m_y * p_view.m_right.m_x) / denom;
            if (MEExponent(p_view.m_right.m_x) > -15) {
                rightU = (edge.m_x * rightS + to.m_x) / p_view.m_right.m_x;
            } else {
                rightU = (edge.m_y * rightS + to.m_y) / p_view.m_right.m_y;
            }
            if (rightU < 0.0f) {
                rightS = 1.0f;
            } else if (rightS < 0.0f) {
                continue;
            }
        } else {
            rightU = 0.0f;
            rightS = 1.0f;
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
        FUN_0044aac0(sector->m_walls[i].m_unk0x14, view, p_depth);
    }
}

// FUNCTION: GRACHTEN 0x0044ae60
int CLevel::FindSector(const MEVector2& p_point)
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        CSector* sector = (CSector*) (MEControl*) m_unk0xa4[i];
        if (sector->Contains(FUN_0044a1e0(p_point))) {
            return i;
        }
    }
    return -1;
}

// The same test over the slots in m_unk0xb4 instead of every child. name guessed
// FUNCTION: GRACHTEN 0x0044aed0
bool CLevel::FUN_0044aed0(const MEVector2& p_point) // name guessed
{
    for (std::set<int>::const_iterator it = m_unk0xb4.begin(); it != m_unk0xb4.end(); it++) { // name guessed
        CSector* sector = (CSector*) (MEControl*) m_unk0xa4[*it];
        if (sector->Contains(MEVector3(p_point.m_x, 0.0f, p_point.m_y))) {
            return true;
        }
    }
    return false;
}

// Adds p_control to the sector its position is in, or prints that there is
// none. 39.5%: the exe inlines FindSector here but calls its size() (0x0044b240)
// and FUN_0044a1e0 out of line; ours inlines those too, and inline_depth(1)
// does not stop that. name guessed
// FUNCTION: GRACHTEN 0x0044af70
void CLevel::FUN_0044af70(MEControl* p_control) // name guessed
{
    if (p_control == NULL) {
        return;
    }
    int index = FindSector(MEVector2(p_control->m_matrix.m_unk0x00[3], p_control->m_matrix.m_unk0x00[11])); // name guessed
    // Reading m_ptr keeps the register use of the plain-pointer version
    // (39.5%); through MERefPtr's conversion it scores 32.4%.
    MEContainerControl* sector = index >= 0 ? (MEContainerControl*) m_unk0xa4[index].m_ptr : NULL; // name guessed
    if (sector == NULL) {
        MEDebugPrint(
            "Failed to assign control at %.1f,%.1f,%.1f to a sector!\n",
            p_control->m_matrix.m_unk0x00[3],
            p_control->m_matrix.m_unk0x00[7],
            p_control->m_matrix.m_unk0x00[11]
        );
        return;
    }
    sector->AddChild(p_control);
}

// The children are containers: 0x0047d7a0 is MEContainerControl::RemoveChild,
// which takes one MEControl* out of its child list. name guessed
// FUNCTION: GRACHTEN 0x0044b070
void CLevel::FUN_0044b070(undefined4 p_unk) // name guessed
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        ((MEContainerControl*) (MEControl*) m_unk0xa4[i])->RemoveChild((MEControl*) p_unk);
    }
}

// FUNCTION: GRACHTEN 0x0044b0b0
void CLevel::VTable0x3c(undefined4 p_unk)
{
    for (unsigned int i = 0; i < m_unk0xa4.size(); i++) {
        m_unk0xa4[i]->VTable0x3c(p_unk);
    }
}

// The camera's view axis on the water plane. name guessed
static MEVector2 GroundDirection(const METransform& p_transform)
{
#pragma inline_depth(0)
    MEVector3 axis = p_transform.GetAxisZ(); // name guessed
#pragma inline_depth(255)
    return MEVector2(axis.m_x, axis.m_z);
}

// A point on the water plane: its x and z. name guessed
static inline MESize2 OnGround(const MEVector3& p_point)
{
    return MESize2(p_point.m_x, p_point.m_z);
}

#pragma auto_inline(off) // the original's body is too big to inline
// Builds the camera's view on the water plane: where it stands, the edges
// of its view half the field of view to either side, and how far it sees;
// then walks the sectors it sees. names guessed
// FUNCTION: GRACHTEN 0x0044a750
void CLevel::FUN_0044a750()
{
    MEVector2 direction = GroundDirection(g_unk0x522e6c->m_unk0x300); // name guessed
    float length = sqrt(direction.LengthSquared()); // name guessed
    float scale = 1.0f / length;                    // name guessed
    direction.m_x *= scale;
    direction.m_y *= scale;
    float range = g_unk0x522e6c->m_far; // name guessed
    float fov = g_unk0x522e6c->m_fovX;  // name guessed
    CLevelView view;                    // name guessed
    CThreeDwords position(g_unk0x522e6c->m_unk0x300.m_unk0x00[3], g_unk0x522e6c->m_unk0x300.m_unk0x00[7], g_unk0x522e6c->m_unk0x300.m_unk0x00[11]); // name guessed
    view.m_origin = MESize2(position.m_unk0x00, position.m_unk0x08);
    MEVector3 forward(direction.m_x, 0.0f, direction.m_y); // name guessed
    view.m_left = OnGround(METransform(MEVector3(fov * -0.5f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f)).TransformPoint(forward));
    view.m_right = OnGround(METransform(MEVector3(fov * 0.5f, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f)).TransformPoint(forward));
    view.m_range = range * range;
    FUN_0044a970(view);
}
#pragma auto_inline(on)

// The set loops in slots 0x08 and 0x0c call the tree's _Min out of line
// (0x0044b840); VC6 inlines it in our build whatever the header does, which
// is all that is left of their diff (docs/COMPILER.md).

// The exe keeps the insert into the loader's list and its erase out of line
// (0x0044b940, 0x0044bb40) with the helpers they call. This unused function
// calls both, so that the build emits them; remove it once the loader (0x00449ec0) is
// decompiled. name guessed
#pragma inline_depth(0)
void FUN_level_list_holder(std::vector<CLevelUnk0x0c>& p_list, const CLevelUnk0x0c& p_entry) // name guessed
{
    p_list.insert(p_list.end(), p_entry);
    p_list.erase(p_list.begin(), p_list.end());
}
#pragma inline_depth()

// The loader's operator[] on the list (0x0044b260); taking the member's
// address keeps the instantiation in the build until the loader is
// decompiled. name guessed
static CLevelUnk0x0c& (std::vector<CLevelUnk0x0c>::*const g_levelListIndex)(size_t) =
    &std::vector<CLevelUnk0x0c>::operator[];

// The level's set insert (0x0044b270, called by 0x0044a600 and 0x0044aac0)
// and the members it calls are out of line in the exe; this unused function
// keeps them in the build until those callers are decompiled. name guessed
#pragma inline_depth(0)
void FUN_level_set_holder(CLevel* p_level, int p_index) // name guessed
{
    p_level->m_unk0xb4.insert(p_index);
}
#pragma inline_depth()

// The loader (0x00449ec0) builds its entries through the out-of-line default
// constructor (0x0044a200); this unused call keeps the build emitting that
// copy until the loader is decompiled. name guessed
#pragma inline_depth(0)
void FUN_level_entry_holder(CLevelUnk0x0c* p_entry) // name guessed
{
    new (p_entry) CLevelUnk0x0c();
}
#pragma inline_depth()
