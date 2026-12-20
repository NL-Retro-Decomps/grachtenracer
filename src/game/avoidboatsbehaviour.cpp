#include "behaviour.h"

#include "aicontroller.h"
#include "boatcontrol.h"
#include "objectlist.h"
#include "engine/methreedwords.h"

// GLOBAL: GRACHTEN 0x004edb10
static const double g_unk0x4edb10 = 1.0471975511965976; // pi / 3, name guessed

// GLOBAL: GRACHTEN 0x004edb18
static const double g_unk0x4edb18 = 55.55555555555556; // 200 km/h in m/s, name guessed

// GLOBAL: GRACHTEN 0x004edb08
static const float g_unk0x4edb08 = 2.0f;

// The out-of-line vector constructor at 0x00413490, as in the camera files.
// name guessed
static inline CThreeDwords PositionOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[3], p_matrix.m_unk0x00[7], p_matrix.m_unk0x00[11]);
}

// name guessed
static inline CThreeDwords Difference(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

// A local copy of the subtraction member. The original's call is a folded
// copy of MEVector3::operator-; keeping this one out of line avoids emitting
// another COMDAT definition that would take over 0x00440a70's module. name guessed
struct CAvoidBoatsVector : public MEVector3 { // name guessed
    MEVector3 operator-(const MEVector3& p_other) const
    {
        return MEVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
};

// Declared in game/sweptcollision.cpp. name guessed
char IntersectSweptCircles(
    const MEVector3* p_p0, const MEVector3* p_p1, float p_r0,
    const MEVector3* p_c, const MEVector3* p_e, float p_r1,
    float* p_enter, float* p_leave);

#pragma inline_depth(0)
static inline float LengthOf(const MEVector3& p_vector)
{
    return (float) sqrt(p_vector.LengthSquared());
}
#pragma inline_depth()

// The distance to the nearest other control, from the boats in the object
// list and the controls of the list source; -1 when none is within 2. It
// also builds twice the boat's vector at 0x94 and never uses it. name guessed
// FUNCTION: GRACHTEN 0x0045a560
float CAvoidBoatsBehaviour::FUN_0045a560(CBoatControl* p_boat)
{
    CThreeDwords unused(
        g_unk0x4edb08 * p_boat->m_unk0x94.m_x,
        g_unk0x4edb08 * p_boat->m_unk0x94.m_y,
        g_unk0x4edb08 * p_boat->m_unk0x94.m_z
    );
    float nearest = g_unk0x4edb08 + g_unk0x4edb08; // name guessed

    for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != g_objectList.m_block.m_last; entry++) {
        if ((CBoatControl*) entry->m_unk0x08 != p_boat) {
            float distance = FUN_0045a660(p_boat, (MEControl*) entry->m_unk0x08);
            if (distance < nearest) {
                nearest = distance;
            }
        }
    }

    for (std::vector<CItemListSourceUnk0x78>::iterator item = g_objectList.m_unk0x04->m_unk0x74.begin();
         item != g_objectList.m_unk0x04->m_unk0x74.end(); item++) {
        if ((CBoatControl*) (MEControl*) item->m_unk0x0c != p_boat) {
            float distance = FUN_0045a660(p_boat, item->m_unk0x0c);
            if (distance < nearest) {
                nearest = distance;
            }
        }
    }

    if (nearest <= g_unk0x4edb08) {
        return nearest;
    }
    return -1.0f;
}

// name guessed: how far along the boats' paths they come within half their
// bounding spheres in the next g_unk0x4edb08 seconds, or 4.0 when they do not.
// FUNCTION: GRACHTEN 0x0045a660
float CAvoidBoatsBehaviour::FUN_0045a660(CBoatControl* p_boat, MEControl* p_other)
{
    float nearest = g_unk0x4edb08 + g_unk0x4edb08;
    MEVector3 boatPosition = p_boat->m_matrix.GetPosition();
    CThreeDwords otherPosition = PositionOf(p_other->m_matrix);

#pragma inline_depth(0)
    if ((float) sqrt(((const CAvoidBoatsVector&) otherPosition - boatPosition).LengthSquared())
        >= g_unk0x4edb08 * g_unk0x4edb18) {
        return nearest;
    }
#pragma inline_depth()

    {
        MEVector3 heading = -p_boat->m_matrix.GetAxisZ();
        MEVector3 boatNext = boatPosition + g_unk0x4edb08 * p_boat->m_unk0x94;
        CThreeDwords offset = Difference((const MEVector3&) otherPosition, boatPosition);
        {
            MEVector3 direction = (const MEVector3&) offset / LengthOf((const MEVector3&) offset);
            MEVector3 normalizedHeading = heading / LengthOf(heading);
#pragma inline_depth(0)
            if (normalizedHeading.Dot(direction) <= cos(g_unk0x4edb10)) {
                return nearest;
            }
#pragma inline_depth()
        }

        {
            CThreeDwords otherVelocity(
                g_unk0x4edb08 * p_other->m_unk0x94.m_x,
                g_unk0x4edb08 * p_other->m_unk0x94.m_y,
                g_unk0x4edb08 * p_other->m_unk0x94.m_z
            );
            MEVector3 otherNext;
            otherNext.m_x = (((const MEVector3&) otherPosition).m_x + ((const MEVector3&) otherVelocity).m_x);
            otherNext.m_y = (((const MEVector3&) otherVelocity).m_y + ((const MEVector3&) otherPosition).m_y);
            otherNext.m_z = (((const MEVector3&) otherVelocity).m_z + ((const MEVector3&) otherPosition).m_z);

            float boatRadius = p_boat->m_unk0x40.m_radius * 0.5f;   // name guessed
            float otherRadius = p_other->m_unk0x40.m_radius * 0.5f; // name guessed
            float enter; // name guessed
            float leave; // name guessed
            if (!IntersectSweptCircles(
                    &boatPosition, &boatNext, boatRadius,
                    (const MEVector3*) &otherPosition, &otherNext, otherRadius,
                    &enter, &leave)) {
                return nearest;
            }
            if (!(enter <= 0.0f && leave <= 0.0f)) {
                if (enter > 0.0f && enter < nearest) {
                    nearest = enter;
                }
                if (leave > 0.0f && leave < nearest) {
                    return enter;
                }
            }
            return nearest;
        }
    }
}

// Finds the boat through dynamic_cast; 0x45a560 says how far it is.
// name guessed
// FUNCTION: GRACHTEN 0x0045a910
void CAvoidBoatsBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(((CRacerAIController*) m_unk0x04)->m_control); // cast guessed

    if (boat != NULL) {
        float distance = FUN_0045a560(boat);
        if (distance >= 0.0f) {
            p_result.m_unk0x10.m_value = 1.0f;
            p_result.m_unk0x10.m_weight = 1.0f;
            p_result.m_unk0x18.m_value = 1.0f;
            p_result.m_unk0x18.m_weight = 1.0f;
            if (distance < 0.5f) {
                p_result.m_unk0x08.m_value = 1.0f - distance / g_unk0x4edb08;
                p_result.m_unk0x08.m_weight = 1.0f;
            }
        }
    }
}
