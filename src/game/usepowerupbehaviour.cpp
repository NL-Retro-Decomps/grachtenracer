#include "behaviour.h"

#include "aicontroller.h"
#include "boat.h"
#include "boatcontrol.h"
#include "game.h"
#include "hudstyle.h"
#include "missilecontrol.h"
#include "objectlist.h"
#include "bridgebounds.h"
#include "canalbounds.h"
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "engine/memath.h"
#include "engine/menavigator.h"
#include "torpedocontrol.h"

DECOMP_SIZE_ASSERT(CUsePowerupBehaviour, 0x14)

// The constants of power-up 4 (FUN_0045ce30). names guessed
// GLOBAL: GRACHTEN 0x004edbc4
static const float g_unk0x4edbc4 = 2.5f; // the route width kept free ahead, doubled

// GLOBAL: GRACHTEN 0x004edbc0
static const float g_unk0x4edbc0 = 25.0f; // how near a boat in front must be

// GLOBAL: GRACHTEN 0x004edbbc
static const float g_unk0x4edbbc = 15.0f; // degrees off the route at most

// GLOBAL: GRACHTEN 0x004edbb8
static const float g_unk0x4edbb8 = 60.0f; // degrees off the heading a boat in front may be

// GLOBAL: GRACHTEN 0x004edbb4
static const float g_unk0x4edbb4 = 1.5f; // seconds ahead

// km/h to m/s. Being a named constant, VC6 multiplies at start-up instead of
// folding the products below.
// GLOBAL: GRACHTEN 0x004edbb0
static const float g_kmhToMs = 1.0f / 3.6f; // name guessed

// GLOBAL: GRACHTEN 0x00522248
static float g_unk0x522248 = g_kmhToMs * 20.0f; // name guessed: 20 km/h

// GLOBAL: GRACHTEN 0x00522244
static float g_unk0x522244 = g_kmhToMs * 35.0f; // name guessed: 35 km/h

// Degrees to radians: the angle constants of this file are 15.0 and 20.0
// times this float, folded in double. name guessed
#define DEGREES(p_degrees) ((p_degrees) * 0.017453292f)

// The route width, in units of this, past which power-up 3 is not fired:
// the code doubles it. name guessed
// GLOBAL: GRACHTEN 0x004edbac
static const float g_unk0x4edbac = 3.0f;

// The torpedo's radius for the swept test. name guessed
// GLOBAL: GRACHTEN 0x004edba8
static const float g_unk0x4edba8 = 2.0f;

// Declared in game/sweptcollision.cpp. name guessed
char IntersectSweptCircles(
    const MEVector3* p_p0, const MEVector3* p_p1, float p_r0,
    const MEVector3* p_c, const MEVector3* p_e, float p_r1,
    float* p_enter, float* p_leave);

// How far ahead the boat looks, in seconds. Being a named constant, it is
// not folded with the speed. name guessed
// GLOBAL: GRACHTEN 0x004edba4
static const float g_lookAhead = 4.0f;

// FUNCTION: GRACHTEN 0x0045c470
CUsePowerupBehaviour::CUsePowerupBehaviour(undefined4 p_unk, CPath* p_path) :
    CBehaviour(p_unk), m_unk0x08(0), m_unk0x0c(0)
{
    m_unk0x10 = p_path;
}

// Waits a while after each power-up, then asks the helper for the kind of
// power-up the boat holds whether to use it now. name guessed
// FUNCTION: GRACHTEN 0x0045c4b0
void CUsePowerupBehaviour::VTable0x04(CBehaviourResult& p_result)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(((CRacerAIController*) m_unk0x04)->m_control); // cast guessed

    if (boat->m_unk0xd0 == NULL) {
        return;
    }

    int frameTime = g_game->m_frameTime;
    if (m_unk0x08 > 0) {
        m_unk0x08 -= frameTime;
        if (m_unk0x08 <= 0) {
            m_unk0x08 = 0;
            m_unk0x0c = 0;
        }
        return;
    }

    m_unk0x0c += frameTime;
    // The original calls FUN_0045d3b0 here; /Ob2 would inline it.
#pragma inline_depth(0)
    if (FUN_0045d3b0() && boat->m_unk0xd0->m_unk0x08 > 0 && boat->m_unk0xd0->m_unk0x08 <= 3) {
        p_result.m_unk0x28.m_value = 1.0f;
        p_result.m_unk0x28.m_weight = 1.0f;
        return;
    }
#pragma inline_depth()

    bool used;
    switch (boat->m_unk0xd0->m_unk0x08) {
    case 0:
        used = FUN_0045c5f0(boat, p_result);
        break;
    case 1:
        used = FUN_0045c830(boat, p_result);
        break;
    case 2:
        used = FUN_0045ca60(boat, p_result);
        break;
    case 3:
        used = FUN_0045cc00(boat, p_result);
        break;
    case 4:
        used = FUN_0045ce30(boat, p_result);
        break;
    default:
        return;
    }

    if (used) {
        m_unk0x08 = MERandom(700);
        if (boat->m_unk0xd0->m_unk0x08 == 3 && boat->m_unk0xd0->m_count > 1) {
            m_unk0x08 *= 2;
        }
    }
}

static inline MEVector2 NormalizedVector(const MEVector2& p_vector) // name guessed
{
    float fLen = sqrt(p_vector.Dot(p_vector));
    float fScale = 1.0f / fLen;
    return MEVector2(p_vector.m_x * fScale, (p_vector.m_y) * fScale);
}

// Power-up 0, fired straight ahead: only when the boat is on the route,
// faces along it, does not spin, and the route 4 seconds ahead at 150 km/h
// lies within 20 degrees of its heading. name guessed
// FUNCTION: GRACHTEN 0x0045c5f0
bool CUsePowerupBehaviour::FUN_0045c5f0(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    float reach = g_lookAhead * g_kmhToMs * 150.0f; // name guessed
    float alongRoute = cos(DEGREES(15.0));   // name guessed
    float toTarget = cos(DEGREES(20.0));     // name guessed

    if (m_unk0x10 == NULL) {
        return false;
    }
    if (p_boat && p_boat->m_turboTime > 0.0f) {
        return false;
    }

    MEVector3 origin = p_boat->m_matrix.GetPosition(); // name guessed
    MEVector2 position(origin.m_x, origin.m_z);        // name guessed
    MEVector3 axis = p_boat->m_matrix.GetAxisZ();       // name guessed
    MEVector2 heading(axis.m_x, axis.m_z);              // name guessed
    {
        float scale = 1.0f / (float) sqrt(heading.LengthSquared()); // name guessed
        MEVector2 forward = heading * scale; // name guessed
        heading.m_x = (-forward.m_x);
        heading.m_y = (-forward.m_y);
    }

    CPathPosition pos; // name guessed
    m_unk0x10->FindNearest(position, pos);
    if (pos.GetWidth() < pos.m_distance) {
        return false;
    }
    if (heading.Dot(pos.GetDirection()) < alongRoute) {
        return false;
    }

    m_unk0x10->Advance(reach, pos);
    MENavigator* baseNavigator = p_boat->m_navigator; // name guessed
    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(baseNavigator);
    const MEVector3& spin = navigator->m_spin;
    if (fabs(spin.m_y) > DEGREES(15.0)) {
        return false;
    }

    position = pos.m_point - position;
    if (heading.Dot(NormalizedVector(position)) < toTarget) {
        return false;
    }

    p_result.m_unk0x20.m_value = 1.0f;
    p_result.m_unk0x20.m_weight = 1.0f;
    return true;
}

// Project a torpedo three seconds ahead. Both vector constructors stay
// out of line (0x00413490). Names guessed.
#pragma inline_depth(0)
static inline MEVector3 TorpedoEnd(const MEVector3& p_start, const MEVector3& p_velocity)
{
    MEVector3 offset(p_velocity.m_x * 3.0f, p_velocity.m_y * 3.0f, p_velocity.m_z * 3.0f);
    float z = offset.m_z; // VC6 then loads the offset first for all three sums.
    return MEVector3(offset.m_x + p_start.m_x, offset.m_y + p_start.m_y, z + p_start.m_z);
}
#pragma inline_depth()

// Power-up 1, the torpedo: fired when a torpedo launched now would meet one
// of the other boats between half and all of the next 3 seconds, both
// sweeping flat on the water, and the level does not block the line to that
// point. name guessed
// FUNCTION: GRACHTEN 0x0045c830
bool CUsePowerupBehaviour::FUN_0045c830(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    MEVector3 start = p_boat->m_matrix.GetPosition(); // name guessed
    MEVector3 end = TorpedoEnd(start, CTorpedoControl::GetLaunchVelocity(p_boat)); // name guessed
    end.m_y = 0.0f;
    start.m_y = 0.0f;

    for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != g_objectList.m_block.m_last; entry++) {
        MEControl* other = (MEControl*) entry->m_unk0x08; // name guessed
        if (other == p_boat) {
            continue;
        }

        MEVector3 otherStart = other->m_matrix.GetPosition(); // name guessed
        MEVector3 otherEnd = other->m_unk0x94 * 3.0f + otherStart; // name guessed
        otherEnd.m_y = 0.0f;
        otherStart.m_y = 0.0f;

        float otherRadius = other->m_unk0x40.m_radius * 0.5f; // name guessed
        float enter; // name guessed
        float leave; // name guessed
        if (!IntersectSweptCircles(
                &start, &end, g_unk0x4edba8, &otherStart, &otherEnd, otherRadius, &enter, &leave
            )) {
            continue;
        }
        if (enter < 0.5f || enter > 1.0f) {
            continue;
        }

        MEVector3 hit = (end - start) * enter + start; // name guessed
        if (!g_objectList.m_unk0x00->m_unk0x10->VTable0x2c(start, hit, 0, NULL)) {
            p_result.m_unk0x20.m_value = 1.0f;
            p_result.m_unk0x20.m_weight = 1.0f;
            return true;
        }
    }
    return false;
}

// Power-up 2, name guessed: fires when a target boat exists, its m_unk0x94
// points within 45 degrees of this boat's, it is within 100 units and the
// line to it is not blocked. name guessed
// FUNCTION: GRACHTEN 0x0045ca60
bool CUsePowerupBehaviour::FUN_0045ca60(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    CBoat* target = CMissileControl::FindTarget(p_boat); // name guessed
    if (target == NULL) {
        return false;
    }

    {
        // The original calls LengthSquared and operator* here; /Ob2 would inline them.
#pragma inline_depth(0)
        float ownScale = 1.0f / (float) sqrt(p_boat->m_unk0x94.LengthSquared()); // name guessed
        MEVector3 ownAxis = p_boat->m_unk0x94 * ownScale; // name guessed
        float targetScale = 1.0f / (float) sqrt(target->m_unk0x94.LengthSquared()); // name guessed
        MEVector3 targetAxis = target->m_unk0x94 * targetScale; // name guessed
#pragma inline_depth()
        // The inline Dot loads the y and z products in the other order.
        if (targetAxis.m_x * ownAxis.m_x + targetAxis.m_y * ownAxis.m_y + targetAxis.m_z * ownAxis.m_z
            < cos(DEGREES(45.0))) {
            return false;
        }
    }

    if ((target->m_matrix.GetPosition() - p_boat->m_matrix.GetPosition()).Length() > 100.0f) {
        return false;
    }

    if (g_objectList.m_unk0x00->m_unk0x10->VTable0x2c(p_boat->m_matrix.GetPosition(), target->m_matrix.GetPosition(), 0, NULL)) {
        return false;
    }

    p_result.m_unk0x20.m_value = 1.0f;
    p_result.m_unk0x20.m_weight = 1.0f;
    return true;
}

// Power-up 3 is dropped behind the boat when its forward speed is at least
// 30 km/h and it follows a narrow part of the route. Names guessed.
// FUNCTION: GRACHTEN 0x0045cc00
bool CUsePowerupBehaviour::FUN_0045cc00(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    if (m_unk0x10 == NULL) {
        return false;
    }

    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(p_boat->m_navigator); // name guessed
    MEVector3 origin = p_boat->m_matrix.GetPosition(); // name guessed
    MEVector2 position(origin.m_x, origin.m_z);        // name guessed
    MEVector3 axis = p_boat->m_matrix.GetAxisZ();       // name guessed
    MEVector2 heading(axis.m_x, axis.m_z);              // name guessed
    {
        float lengthSquared = heading.LengthSquared(); // name guessed
        float length = (float) sqrt(lengthSquared); // name guessed
        float scale = 1.0f / length; // name guessed
        MEVector2 forward = heading * scale; // name guessed
        heading.m_x = -forward.m_x;
        heading.m_y = -forward.m_y;
    }
    {
        MEVector3 across(p_boat->m_matrix.Get(0, 0), p_boat->m_matrix.Get(1, 0), p_boat->m_matrix.Get(2, 0)); // name guessed
        MEVector2 side(across.m_x, across.m_z); // name guessed
        float lengthSquared = side.LengthSquared(); // name guessed
        float length = (float) sqrt(lengthSquared); // name guessed
        float scale = 1.0f / length; // name guessed
        MEVector2 right = side * scale; // name guessed: not used further
    }

    MEVector2 velocity(p_boat->m_unk0x94.m_x, p_boat->m_unk0x94.m_z); // name guessed
    float speed = velocity.Dot(heading); // name guessed
    if (speed < 30.0f / 3.6f) {
        return false;
    }

    CPathPosition pos; // name guessed
    m_unk0x10->FindNearest(position, pos);
    float width = pos.GetWidth(); // name guessed
    if (pos.m_distance > width) {
        return false;
    }
    if (width > g_unk0x4edbac * 2.0f) {
        return false;
    }
    if (heading.Dot(pos.GetDirection()) < 0.0f) {
        return false;
    }

    p_result.m_unk0x20.m_value = 1.0f;
    p_result.m_unk0x20.m_weight = 1.0f;
    return true;
}

// Defined below, after the power-up checks. name guessed
MEVector2 GetGroundPosition(const MEVector3& p_position);

// Power-up 4, name guessed: used when the boat goes forward at more than
// 20 km/h along its route, the route 1.5 seconds ahead is wide enough and
// not blocked, and another boat is in front within 60 degrees and 25 units;
// or, with no boat there, when 30 seconds passed since the last power-up.
// 48%: the calls are the exe's, but it shares stack slots between the
// temporaries (a frame of 0xcc bytes against ours of 0x10c).
// name guessed
// FUNCTION: GRACHTEN 0x0045ce30
bool CUsePowerupBehaviour::FUN_0045ce30(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    if (m_unk0x10 == NULL) {
        return false;
    }

    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(p_boat->m_navigator); // name guessed: not used
    const METransform& matrix = p_boat->m_matrix; // name guessed
    // The original calls MEVector3's constructor for the position and the
    // two axes (GetPosition and GetAxisZ inlined, their constructor not);
    // /Ob2 would inline it.
    MEVector2 position; // name guessed
    {
#pragma inline_depth(0)
        MEVector3 origin(matrix.m_unk0x00[3], matrix.m_unk0x00[7], matrix.m_unk0x00[11]); // name guessed
#pragma inline_depth()
        position.m_x = origin.m_x;
        position.m_y = origin.m_z;
    }
    MEVector2 heading; // name guessed
    {
#pragma inline_depth(0)
        MEVector3 axis(matrix.m_unk0x00[2], matrix.m_unk0x00[6], matrix.m_unk0x00[10]); // name guessed
#pragma inline_depth()
        heading.m_x = axis.m_x;
        heading.m_y = axis.m_z;
        float length = (float) sqrt(heading.LengthSquared()); // name guessed
        MEVector2 forward = heading / length;                 // name guessed
        heading.m_x = -forward.m_x;
        heading.m_y = -forward.m_y;
    }
    {
#pragma inline_depth(0)
        MEVector3 across(matrix.m_unk0x00[0], matrix.m_unk0x00[4], matrix.m_unk0x00[8]); // name guessed
#pragma inline_depth()
        MEVector2 side(across.m_x, across.m_z);                         // name guessed
        float sideLength = (float) sqrt(side.LengthSquared()); // name guessed
        MEVector2 right = side / sideLength;                   // name guessed: not used further
    }

    MEVector2 velocity(p_boat->m_unk0x94.m_x, p_boat->m_unk0x94.m_z); // name guessed
    if (velocity.Dot(heading) < g_unk0x522248) {
        return false;
    }

#pragma inline_depth(0)
    CPathPosition pos; // name guessed
#pragma inline_depth()
    m_unk0x10->FindNearest(position, pos);
    if (pos.GetWidth() < pos.m_distance) {
        return false;
    }
    float along = heading.Dot(pos.GetDirection()); // name guessed
    if (along < 0.0f) {
        return false;
    }
    if (along < cos(DEGREES(g_unk0x4edbbc))) {
        return false;
    }

    MEVector2 sum(heading.m_x * g_unk0x522244 + velocity.m_x, heading.m_y * g_unk0x522244 + velocity.m_y); // name guessed
    MEVector2 offset = sum * g_unk0x4edbb4; // name guessed
    MEVector2 next(offset.m_x + position.m_x, offset.m_y + position.m_y); // name guessed
#pragma inline_depth(0)
    CPathPosition ahead; // name guessed
#pragma inline_depth()
    m_unk0x10->FindNearest(next, ahead);
    if (ahead.GetWidth() - g_unk0x4edbc4 * 0.5f < ahead.m_distance) {
        return false;
    }

    MEVector3 from(position.m_x, 10.0f, position.m_y); // name guessed
    MEVector3 to(next.m_x, 10.0f, next.m_y);           // name guessed
    if (g_objectList.m_unk0x00->m_unk0x18->VTable0x2c(from, to, NULL, NULL)) {
        return false;
    }

    for (std::vector<CItemListSourceUnk0x78>::iterator item = g_objectList.m_unk0x04->m_unk0x74.begin();
         item != g_objectList.m_unk0x04->m_unk0x74.end(); item++) {
        MEControl* other = item->m_unk0x0c; // name guessed
        if (other == p_boat) {
            continue;
        }
        MEVector3 own = p_boat->m_matrix.GetTranslation();                   // name guessed
        MEVector2 mine(own.m_x, own.m_z);                                 // name guessed
        // The original calls GetAxisZ, the negation, Difference and Dot here.
#pragma inline_depth(0)
        MEVector2 theirs = GetGroundPosition(other->m_matrix.GetTranslation()); // name guessed
        MESize2 front = -((const MESize2&) GetGroundPosition(p_boat->m_matrix.GetAxisZ()).Normalized()); // name guessed
        if (front.Dot((const MESize2&) theirs.Difference(mine).Normalized()) > cos(DEGREES(g_unk0x4edbb8))) {
            if (theirs.Difference(mine).LengthSquared() < g_unk0x4edbc0 * g_unk0x4edbc0) {
                p_result.m_unk0x20.m_value = 1.0f;
                p_result.m_unk0x20.m_weight = 1.0f;
                return true;
            }
        }
#pragma inline_depth()
    }

    for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != g_objectList.m_block.m_last; entry++) {
        MEControl* other = (MEControl*) entry->m_unk0x08; // name guessed
        if (other == p_boat) {
            continue;
        }
        MEVector3 own = p_boat->m_matrix.GetTranslation();      // name guessed
        MEVector2 mine(own.m_x, own.m_z);                    // name guessed
        MEVector3 otherPosition = other->m_matrix.GetTranslation(); // name guessed
        MEVector2 theirs(otherPosition.m_x, otherPosition.m_z);  // name guessed
        // Here GetAxisZ is inlined but its constructor called.
#pragma inline_depth(0)
        MEVector3 axisZ(matrix.m_unk0x00[2], matrix.m_unk0x00[6], matrix.m_unk0x00[10]); // name guessed
        MESize2 front = -((const MESize2&) GetGroundPosition(axisZ).Normalized()); // name guessed
        if (front.Dot((const MESize2&) theirs.Difference(mine).Normalized()) > cos(DEGREES(g_unk0x4edbb8))) {
            if (theirs.Difference(mine).LengthSquared() < g_unk0x4edbc0 * g_unk0x4edbc0) {
                p_result.m_unk0x20.m_value = 1.0f;
                p_result.m_unk0x20.m_weight = 1.0f;
                return true;
            }
        }
#pragma inline_depth()
    }

    if (m_unk0x0c < 30000) {
        return false;
    }
    p_result.m_unk0x20.m_value = 1.0f;
    p_result.m_unk0x20.m_weight = 1.0f;
    return true;
}

// The x and z of a position: where it lies on the water, seen from above.
// The control at 0x00463927 calls it as well. name guessed
// Power-up 4 calls it rather than inlining it.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0045d390
MEVector2 GetGroundPosition(const MEVector3& p_position)
{
    return MEVector2(p_position.m_x, p_position.m_z);
}
#pragma auto_inline(on)

// Whether the player is more than 100 units ahead of this boat: true when
// the player's entry comes first in the object list and is that far away.
// name guessed
// FUNCTION: GRACHTEN 0x0045d3b0
bool CUsePowerupBehaviour::FUN_0045d3b0()
{
    CObjectEntry* entry = g_objectList.m_block.m_first;
    CObjectEntry* last = g_objectList.m_block.m_last;
    for (; entry != last; entry++) {
        if (entry->m_unk0x00 == 1) {
            MEVector3 player = ((MEControl*) entry->m_unk0x08)->m_matrix.GetPosition();
            MEVector3 mine = ((CController*) m_unk0x04)->m_control->m_matrix.GetPosition(); // cast guessed
            if ((player - mine).Length() > 100.0f) {
                return true;
            }
            return false;
        }
        if (((CController*) m_unk0x04)->m_control == (MEControl*) entry->m_unk0x08) {
            return false;
        }
    }
    return false;
}
