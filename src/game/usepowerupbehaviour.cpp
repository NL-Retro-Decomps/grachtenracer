/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "behaviour.h"

#include "aicontroller.h"
#include "boat.h"
#include "boatcontrol.h"
#include "game.h"
#include "hudstyle.h"
#include "missilecontrol.h"
#include "objectlist.h"
#include "pathvectors.h"
#include "bridgebounds.h"
#include "canalbounds.h"
#include "engine/mecontrol.h"
#include "engine/me3dapi.h"
#include "engine/memath.h"
#include "engine/menavigator.h"
#include "torpedocontrol.h"

DECOMP_SIZE_ASSERT(CUsePowerupBehaviour, 0x14)

// The constants of power-up 4 (UseJump).
// GLOBAL: GRACHTEN 0x004edbc4
static const float g_jumpRoom = 2.5f; // the route width kept free ahead, doubled

// GLOBAL: GRACHTEN 0x004edbc0
static const float g_jumpRange = 25.0f; // how near a boat in front must be

// GLOBAL: GRACHTEN 0x004edbbc
static const float g_jumpPathAngle = 15.0f; // degrees off the route at most

// GLOBAL: GRACHTEN 0x004edbb8
static const float g_jumpBoatAngle = 60.0f; // degrees off the heading a boat in front may be

// GLOBAL: GRACHTEN 0x004edbb4
static const float g_jumpTime = 1.5f; // seconds ahead

// km/h to m/s. Being a named constant, VC6 multiplies at start-up instead of
// folding the products below.
// GLOBAL: GRACHTEN 0x004edbb0
static const float g_kmhToMs = 1.0f / 3.6f;

// GLOBAL: GRACHTEN 0x00522248
static float g_jumpMinSpeed = g_kmhToMs * 20.0f; // 20 km/h

// GLOBAL: GRACHTEN 0x00522244
static float g_jumpBoost = g_kmhToMs * 35.0f; // 35 km/h

// Degrees to radians: the angle constants of this file are 15.0 and 20.0
// times this float, folded in double.
#define DEGREES(p_degrees) ((p_degrees) * 0.017453292f)

// The route width, in units of this, past which power-up 3 is not fired:
// the code doubles it.
// GLOBAL: GRACHTEN 0x004edbac
static const float g_mineWidth = 3.0f;

// The torpedo's radius for the swept test.
// GLOBAL: GRACHTEN 0x004edba8
static const float g_torpedoRadius = 2.0f;

// Declared in game/sweptcollision.cpp.
char IntersectSweptCircles(
    const MEVector3* p_p0, const MEVector3* p_p1, float p_r0,
    const MEVector3* p_c, const MEVector3* p_e, float p_r1,
    float* p_enter, float* p_leave);

// How far ahead the boat looks, in seconds. Being a named constant, it is
// not folded with the speed.
// GLOBAL: GRACHTEN 0x004edba4
static const float g_lookAhead = 4.0f;

// FUNCTION: GRACHTEN 0x0045c470
CUsePowerupBehaviour::CUsePowerupBehaviour(CController* p_controller, CPath* p_path) :
    CBehaviour(p_controller), m_waitTime(0), m_timeSinceUse(0)
{
    m_path = p_path;
}

// Waits a while after each power-up, then asks the helper for the kind of
// power-up the boat holds whether to use it now.
// FUNCTION: GRACHTEN 0x0045c4b0
void CUsePowerupBehaviour::Decide(CBehaviourResult& p_result)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_controller->m_control);

    if (boat->m_pickUp == NULL) {
        return;
    }

    int frameTime = g_game->m_frameTime;
    if (m_waitTime > 0) {
        m_waitTime -= frameTime;
        if (m_waitTime <= 0) {
            m_waitTime = 0;
            m_timeSinceUse = 0;
        }
        return;
    }

    m_timeSinceUse += frameTime;
    // The original calls IsPlayerFarAhead here; /Ob2 would inline it.
#pragma inline_depth(0)
    if (IsPlayerFarAhead() && boat->m_pickUp->m_type > 0 && boat->m_pickUp->m_type <= 3) {
        p_result.m_dropPickUp.m_value = 1.0f;
        p_result.m_dropPickUp.m_weight = 1.0f;
        return;
    }
#pragma inline_depth()

    bool used;
    switch (boat->m_pickUp->m_type) {
    case 0:
        used = UseTurbo(boat, p_result);
        break;
    case 1:
        used = UseTorpedo(boat, p_result);
        break;
    case 2:
        used = UseMissile(boat, p_result);
        break;
    case 3:
        used = UseMine(boat, p_result);
        break;
    case 4:
        used = UseJump(boat, p_result);
        break;
    default:
        return;
    }

    if (used) {
        m_waitTime = MERandom(700);
        if (boat->m_pickUp->m_type == 3 && boat->m_pickUp->m_count > 1) {
            m_waitTime *= 2;
        }
    }
}

static inline MEVector2 NormalizedVector(const MEVector2& p_vector)
{
    float fLen = sqrt(p_vector.Dot(p_vector));
    float fScale = 1.0f / fLen;
    return MEVector2(p_vector.m_x * fScale, (p_vector.m_y) * fScale);
}

// Power-up 0, fired straight ahead: only when the boat is on the route,
// faces along it, does not spin, and the route 4 seconds ahead at 150 km/h
// lies within 20 degrees of its heading.
// FUNCTION: GRACHTEN 0x0045c5f0
bool CUsePowerupBehaviour::UseTurbo(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    float reach = g_lookAhead * g_kmhToMs * 150.0f;
    float alongRoute = cos(DEGREES(15.0));
    float toTarget = cos(DEGREES(20.0));

    if (m_path == NULL) {
        return false;
    }
    if (p_boat && p_boat->m_turboTime > 0.0f) {
        return false;
    }

    MEVector3 origin = p_boat->m_matrix.GetPosition();
    MEVector2 position(origin.m_x, origin.m_z);
    MEVector3 axis = p_boat->m_matrix.GetAxisZ();
    MEVector2 heading(axis.m_x, axis.m_z);
    {
        float scale = 1.0f / (float) sqrt(heading.LengthSquared());
        MEVector2 forward = heading * scale;
        heading.m_x = (-forward.m_x);
        heading.m_y = (-forward.m_y);
    }

    CPathPosition pos;
    m_path->FindNearest(position, pos);
    if (pos.GetWidth() < pos.m_distance) {
        return false;
    }
    if (heading.Dot(pos.GetDirection()) < alongRoute) {
        return false;
    }

    m_path->Advance(reach, pos);
    MENavigator* baseNavigator = p_boat->m_navigator;
    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(baseNavigator);
    const MEVector3& spin = navigator->m_spin;
    if (fabs(spin.m_y) > DEGREES(15.0)) {
        return false;
    }

    position = pos.m_point - position;
    if (heading.Dot(NormalizedVector(position)) < toTarget) {
        return false;
    }

    p_result.m_usePickUp.m_value = 1.0f;
    p_result.m_usePickUp.m_weight = 1.0f;
    return true;
}

// Project a torpedo three seconds ahead. Both vector constructors stay
// out of line (0x00413490).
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
// point.
// FUNCTION: GRACHTEN 0x0045c830
bool CUsePowerupBehaviour::UseTorpedo(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    MEVector3 start = p_boat->m_matrix.GetPosition();
    MEVector3 end = TorpedoEnd(start, CTorpedoControl::GetLaunchVelocity(p_boat));
    end.m_y = 0.0f;
    start.m_y = 0.0f;

    for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != g_objectList.m_block.m_last; entry++) {
        MEControl* other = (MEControl*) entry->m_boat;
        if (other == p_boat) {
            continue;
        }

        MEVector3 otherStart = other->m_matrix.GetPosition();
        MEVector3 otherEnd = other->m_velocity * 3.0f + otherStart;
        otherEnd.m_y = 0.0f;
        otherStart.m_y = 0.0f;

        float otherRadius = other->m_sphereTree.m_radius * 0.5f;
        float enter;
        float leave;
        if (!IntersectSweptCircles(
                &start, &end, g_torpedoRadius, &otherStart, &otherEnd, otherRadius, &enter, &leave
            )) {
            continue;
        }
        if (enter < 0.5f || enter > 1.0f) {
            continue;
        }

        MEVector3 hit = (end - start) * enter + start;
        if (!g_objectList.m_scenery->m_canalBounds->IntersectsLine(start, hit, 0, NULL)) {
            p_result.m_usePickUp.m_value = 1.0f;
            p_result.m_usePickUp.m_weight = 1.0f;
            return true;
        }
    }
    return false;
}

// Power-up 2, fires when a target boat exists, its velocity
// points within 45 degrees of this boat's, it is within 100 units and the
// line to it is not blocked.
// FUNCTION: GRACHTEN 0x0045ca60
bool CUsePowerupBehaviour::UseMissile(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    CBoat* target = CMissileControl::FindTarget(p_boat);
    if (target == NULL) {
        return false;
    }

    {
        // The original calls LengthSquared and operator* here; /Ob2 would inline them.
#pragma inline_depth(0)
        float ownScale = 1.0f / (float) sqrt(p_boat->m_velocity.LengthSquared());
        MEVector3 ownAxis = p_boat->m_velocity * ownScale;
        float targetScale = 1.0f / (float) sqrt(target->m_velocity.LengthSquared());
        MEVector3 targetAxis = target->m_velocity * targetScale;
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

    if (g_objectList.m_scenery->m_canalBounds->IntersectsLine(p_boat->m_matrix.GetPosition(), target->m_matrix.GetPosition(), 0, NULL)) {
        return false;
    }

    p_result.m_usePickUp.m_value = 1.0f;
    p_result.m_usePickUp.m_weight = 1.0f;
    return true;
}

// Power-up 3 is dropped behind the boat when its forward speed is at least
// 30 km/h and it follows a narrow part of the route.
// FUNCTION: GRACHTEN 0x0045cc00
bool CUsePowerupBehaviour::UseMine(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    if (m_path == NULL) {
        return false;
    }

    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(p_boat->m_navigator);
    MEVector3 origin = p_boat->m_matrix.GetPosition();
    MEVector2 position(origin.m_x, origin.m_z);
    MEVector3 axis = p_boat->m_matrix.GetAxisZ();
    MEVector2 heading(axis.m_x, axis.m_z);
    {
        float lengthSquared = heading.LengthSquared();
        float length = (float) sqrt(lengthSquared);
        float scale = 1.0f / length;
        MEVector2 forward = heading * scale;
        heading.m_x = -forward.m_x;
        heading.m_y = -forward.m_y;
    }
    {
        MEVector3 across(p_boat->m_matrix.Get(0, 0), p_boat->m_matrix.Get(1, 0), p_boat->m_matrix.Get(2, 0));
        MEVector2 side(across.m_x, across.m_z);
        float lengthSquared = side.LengthSquared();
        float length = (float) sqrt(lengthSquared);
        float scale = 1.0f / length;
        MEVector2 right = side * scale; // not used further
    }

    MEVector2 velocity(p_boat->m_velocity.m_x, p_boat->m_velocity.m_z);
    float speed = velocity.Dot(heading);
    if (speed < 30.0f / 3.6f) {
        return false;
    }

    CPathPosition pos;
    m_path->FindNearest(position, pos);
    float width = pos.GetWidth();
    if (pos.m_distance > width) {
        return false;
    }
    if (width > g_mineWidth * 2.0f) {
        return false;
    }
    if (heading.Dot(pos.GetDirection()) < 0.0f) {
        return false;
    }

    p_result.m_usePickUp.m_value = 1.0f;
    p_result.m_usePickUp.m_weight = 1.0f;
    return true;
}

// Passing the time as an argument keeps the float load for the out-of-line
// vector multiplication.
static inline MEVector2 Project(const MEVector2& p_velocity, float p_time)
{
    return p_velocity * p_time;
}

// Group the second component so VC6 adds the boost to the velocity in
// the same order on both axes.
static inline MEVector2 AddVelocity(const MEVector2& p_boost, const MEVector2& p_velocity)
{
    return MEVector2(p_boost.m_x + p_velocity.m_x, (p_boost.m_y) + p_velocity.m_y);
}

// Whether the other boat is in front of this one, within 60 degrees and 25
// units.
static inline bool IsTarget(CBoatControl* p_boat, MEControl* p_other)
{
    MEVector3 own = p_boat->m_matrix.GetTranslation();
    MEVector2 mine = GetGroundPosition(own);
    MEVector3 otherPosition = p_other->m_matrix.GetTranslation();
    MEVector2 theirs = GetGroundPosition(otherPosition);
    MESize2 front = -((const MESize2&) (const MEVector2&) GetGroundPosition(p_boat->m_matrix.GetAxisZ()).Normalized());
    const MESize2& direction = (const MESize2&) (const MEVector2&) theirs.Difference(mine).Normalized();
    if (front.Dot(direction) > cos(DEGREES(g_jumpBoatAngle))) {
        float distanceSquared = theirs.Difference(mine).LengthSquared();
        if (distanceSquared < g_jumpRange * g_jumpRange) {
            return true;
        }
    }
    return false;
}

// Asks to use the power-up now.
static inline void SetFull(CBehaviourResult& p_result)
{
    p_result.m_usePickUp.m_value = 1.0f;
    p_result.m_usePickUp.m_weight = 1.0f;
}

//
static inline CObjectEntry* FirstEntry() { return g_objectList.m_block.m_first; }
static inline CObjectEntry* EndEntry() { return g_objectList.m_block.m_last; }

// Power-up 4, used when the boat goes forward at more than
// 20 km/h along its route, the route 1.5 seconds ahead is wide enough and
// not blocked, and another boat is in front within 60 degrees and 25 units,
// or, with no boat there, when 30 seconds passed since the last power-up.
// FUNCTION: GRACHTEN 0x0045ce30
bool CUsePowerupBehaviour::UseJump(CBoatControl* p_boat, CBehaviourResult& p_result)
{
    if (m_path) {
        MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(p_boat->m_navigator); // unused in the original
        const METransform& matrix = p_boat->m_matrix;
        MEVector2 position = OnWater(Column(matrix, 3));
        MEVector2 heading = Reverse(AxisDirection(OnWater(Column(matrix, 2))));
        AxisDirection(OnWater(Column(matrix, 0))); // The original also normalizes the unused side axis.

        MEVector2 velocity(p_boat->m_velocity.m_x, p_boat->m_velocity.m_z);
        if (velocity.Dot(heading) < g_jumpMinSpeed) {
            return false;
        }

        CPathPosition pos(-1);
        m_path->FindNearest(position, pos);
        if (pos.GetWidth() < pos.m_distance) {
            return false;
        }
        float along = heading.Dot(pos.GetDirection());
        if (along < 0.0f) {
            return false;
        }
        if (along < cos(DEGREES(g_jumpPathAngle))) {
            return false;
        }

        MEVector2 next;
        {
            MEVector2 sum = AddVelocity(g_jumpBoost * heading, velocity);
            MEVector2 offset = Project(sum, g_jumpTime);
            next.m_x = position.m_x + offset.m_x;
            next.m_y = position.m_y + offset.m_y;
        }
        CPathPosition ahead(-1);
        m_path->FindNearest(next, ahead);
        float width = ahead.GetWidth();
        if (width - g_jumpRoom * 0.5f < ahead.m_distance) {
            return false;
        }

        MEVector3 from(position.m_x, 10.0f, position.m_y);
        MEVector3 to(next.m_x, 10.0f, next.m_y);
        if (g_objectList.m_scenery->m_bridgeBounds->IntersectsLine(from, to, NULL, NULL)) {
            return false;
        }

        for (std::vector<CStageBoat>::iterator item = g_objectList.m_stage->m_boats.begin();
             item != g_objectList.m_stage->m_boats.end(); item++) {
            MEControl* other = item->m_control;
            if (p_boat == other) {
                continue;
            }
            if (IsTarget(p_boat, other)) {
                SetFull(p_result);
                return true;
            }
        }

        for (CObjectEntry* entry = FirstEntry(); entry != EndEntry(); entry++) {
            MEControl* other = (MEControl*) entry->m_boat;
            if (other == p_boat) {
                continue;
            }
            if (IsTarget(p_boat, other)) {
                SetFull(p_result);
                return true;
            }
        }

        if (m_timeSinceUse < 30000) {
            return false;
        }
        p_result.m_usePickUp.m_value = 1.0f;
        p_result.m_usePickUp.m_weight = 1.0f;
        return true;
    }
    return false;
}

// Whether the player is more than 100 units ahead of this boat: true when
// the player's entry comes first in the object list and is that far away.
// FUNCTION: GRACHTEN 0x0045d3b0
bool CUsePowerupBehaviour::IsPlayerFarAhead()
{
    CObjectEntry* entry = g_objectList.m_block.m_first;
    CObjectEntry* last = g_objectList.m_block.m_last;
    for (; entry != last; entry++) {
        if (entry->m_kind == 1) {
            MEVector3 player = ((MEControl*) entry->m_boat)->m_matrix.GetPosition();
            MEVector3 mine = m_controller->m_control->m_matrix.GetPosition();
            if ((player - mine).Length() > 100.0f) {
                return true;
            }
            return false;
        }
        if (m_controller->m_control == (MEControl*) entry->m_boat) {
            return false;
        }
    }
    return false;
}
