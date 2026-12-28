/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "aicontroller.h"
#include "behaviour.h"
#include "boatcontrol.h"
#include "machobehaviour.h"
#include "objectlist.h"
#include "pathvectors.h"
#include "pedaltothemetalbehaviour.h"
#include "engine/mecontrol.h"
#include "engine/memath.h"
#include "engine/menavigator.h"
#include "engine/me3dapi.h"
#include "engine/meutil.h"
#include "game.h"
#include <math.h>

// MECollisionTree's and MEHit's layouts, with the sphere's centre and the hit's second
// vector built through the out-of-line CThreeDwords constructor (0x00404520),
// as the blast's inline budget leaves them; the casts rely on both vector
// types being three floats, as the cameras' CCameraHit (camerautil.h) does.
struct CBlastRay { // SIZE 0x20
    CThreeDwords m_center;             // 0x00
    float m_radius;                    // 0x0c
    std::vector<CBlastRay> m_children; // 0x10
};

struct CBlastHit { // SIZE 0x20
    CBlastHit() : m_point(0.0f, 0.0f, 0.0f), m_depth(0.0f), m_control(NULL) {}

    MEVector3 m_point;    // 0x00
    CThreeDwords m_normal; // 0x0c
    float m_depth;        // 0x18
    MEControl* m_control;   // 0x1c
};

DECOMP_SIZE_ASSERT(CBlastRay, 0x20)
DECOMP_SIZE_ASSERT(CBlastHit, 0x20)

// The mine's and the torpedo's explosion: every physics object the blast
// sphere of radius p_radius touches is pushed away from p_position, with
// p_centre at the centre up to p_edge at the edge, at a point a little off
// where it was hit. In which source file it is is not known.
// FUNCTION: GRACHTEN 0x00459d60
void ApplyBlast(const MEVector3& p_position, float p_radius, float p_edge, float p_centre)
{
    CBlastRay blast;
    (MEVector3&) blast.m_center = p_position;
    blast.m_radius = p_radius;
    CBlastHit blastHit;
    MEHit& hit = (MEHit&) blastHit;
    for (int i = 0; i < (int) g_world->m_navigators.size(); i++) {
        MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(g_world->m_navigators[i]);
        if (navigator && navigator->m_control->Collide((MECollisionTree*) &blast, &hit, NULL)) {
            MEVector3 direction = hit.m_point - p_position;
            float distance = direction.Length();
            direction.Scale(1.0f / distance);
            if (distance >= 0.0001 && distance <= p_radius) {
                float edge = p_edge;
                MEVector3 impulse = direction * ((edge - p_centre) * (distance / p_radius) + p_centre);
                MEVector3 point = hit.m_point + MEVector3(MERandomFloat(2.0f) - 1.0f, MERandomFloat(2.0f) - 1.0f, MERandomFloat(2.0f) - 1.0f);
                navigator->ApplyImpulseAt(impulse, point);
            }
        }
    }
}

// Builds the three sets of behaviours UpdateState picks from: the first only
// varies the throttle, the second races along the route, the third gets the
// boat back onto it.
// FUNCTION: GRACHTEN 0x0045f8f0
CRacerAIController::CRacerAIController()
    : m_behaviour(NULL), m_graph(NULL), m_lookAhead(416.66666f), m_state(0), m_waitBehaviour(NULL),
      m_raceBehaviour(NULL), m_returnBehaviour(NULL), m_offPathTime(0), m_legTime(0), m_legStart(NULL), m_maxLegTime(30000), m_slowSpeed(10)
{
    m_maxTurn = 100.0f;
    m_waitBehaviour = new CBehaviourSet(this);
    m_raceBehaviour = new CBehaviourSet(this);
    m_returnBehaviour = new CBehaviourSet(this);

    m_waitBehaviour->m_behaviours.push_back(new CMachoBehaviour(this));

    m_raceBehaviour->m_behaviours.push_back(new CAntiBackFlipBehaviour(this));
    m_raceBehaviour->m_behaviours.push_back(new CAvoidBoatsBehaviour(this));
    m_raceBehaviour->m_behaviours.push_back(new CSpeedLimitBehaviour(this, &m_path));
    m_raceBehaviour->m_behaviours.push_back(new CStayOnPathBehaviour(this, &m_path));
    m_raceBehaviour->m_behaviours.push_back(new CPathFollowingBehaviour(this, &m_path));
    m_raceBehaviour->m_behaviours.push_back(new CUsePowerupBehaviour(this, &m_path));

    m_returnBehaviour->m_behaviours.push_back(new CCollisionAvoidanceBehaviour(this, NULL));
    m_returnBehaviour->m_behaviours.push_back(new CStayOnPathBehaviour(this, &m_path));
    m_returnBehaviour->m_behaviours.push_back(new CPedalToTheMetalBehaviour(this));

    m_state = 0;
}

// FUNCTION: GRACHTEN 0x0045fe50
void CRacerAIController::SetGraph(CPathGraph* p_graph)
{
    m_graph = p_graph;
}

// FUNCTION: GRACHTEN 0x0045ff60
CRacerAIController::~CRacerAIController()
{
    delete m_waitBehaviour;
    m_waitBehaviour = NULL;
    delete m_raceBehaviour;
    m_raceBehaviour = NULL;
    delete m_returnBehaviour;
    m_returnBehaviour = NULL;
}

// Picks the behaviour for the current state, lets it fill in a result and
// turns that into the outputs. A boat that should reverse while it still
// moves forward slower than 3 gets a little throttle instead.
// FUNCTION: GRACHTEN 0x0045fff0
void CRacerAIController::GetInput(float* p_throttle, float* p_steering, bool* p_use, bool* p_drop)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control);
    if (boat) {
        m_slowSpeed = boat->GetTopSpeed() * 0.25;
        m_lookAhead = boat->GetTopSpeed() * 10.0f;
    }

    if (!m_graph) {
        return;
    }

    UpdatePath();
    UpdateState();

    switch (m_state) {
    case 0:
        m_behaviour = m_waitBehaviour;
        break;
    case 1:
        m_behaviour = m_raceBehaviour;
        break;
    case 2:
        m_behaviour = m_returnBehaviour;
        break;
    }

    {
        CBehaviourResult result;
        m_behaviour->Decide(result);
        result.GetInput(p_throttle, p_steering, p_use, p_drop);
    }

    MEVector3 axis = m_control->m_matrix.GetAxisZ();
    MEVector2 heading(axis.m_x, axis.m_z);
    {
        MEVector2 direction = heading * (1.0f / (float) sqrt(heading.Dot(heading)));
        MEVector2 forward(-direction.m_x, -direction.m_y);
        const MEVector3& velocity = m_control->m_velocity;
        MEVector2 speed(velocity.m_x, velocity.m_z);
        if (*p_throttle < 0.0f && speed.Dot(forward) < 3.0f) {
            *p_throttle = 0.2f;
        }
    }
}

// FUNCTION: GRACHTEN 0x00460180
bool CRacerAIController::WantsPickUp(int p_type)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control);
    if ((!boat || !boat->m_pickUp || boat->m_pickUp->m_type) && !p_type) {
        return true;
    }
    return false;
}

static inline MEVector2 BoatHeading(const MEVector3& p_axis)
{
#pragma inline_depth(0) // The reversed third axis uses the out-of-line constructor.
    MEVector3 forward(-p_axis.m_x, -p_axis.m_y, -p_axis.m_z);
#pragma inline_depth()
    return OnWater(forward);
}

#pragma auto_inline(off) // the original's body is too big to inline
// Picks the behaviour: 0 until the boat races, 1 to race along
// the route, 2 to get back onto it when the boat has been off it or facing
// away for 2.5 s or is more than 15 units out. A boat stuck on the first leg
// for longer than the leg should take is put back on the route.
// FUNCTION: GRACHTEN 0x004601d0
void CRacerAIController::UpdateState()
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control);
    CPathPosition pos(-1);
    const METransform& matrix = boat->m_matrix;
    {
        MEVector3 origin = matrix.GetTranslation();
        m_path.FindNearest(OnWater(origin), pos);
    }

    MEVector3 axis = matrix.GetAxisZ();
    MEVector2 heading = Unit(BoatHeading(axis));
    if (MEExponent(heading.Dot(heading)) <= -15) {
        heading = MEVector2(1.0f, 0.0f);
    }
    bool aligned;
    {
        MEVector2 along = Unit(pos.GetDirection());
        aligned = along.Dot(heading) > cos(90.0f * 0.017453292f);
    }
    float outside = pos.m_distance - pos.GetWidth();
    bool onRoute = outside <= 0.0f;

    if (m_state != 0 && (!onRoute || !aligned)) {
        m_offPathTime += g_game->m_frameTime;
    }
    else {
        m_offPathTime = 0;
    }
    if (m_state != 0 && m_path.m_start == m_legStart) {
        m_legTime += g_game->m_frameTime;
    }
    else {
        CPathNode* start = m_path.m_start;
        m_legStart = start;
        CPathNode* next = m_path.GetNode(1);
        MEVector2 first;
        first.m_x = next->m_position.m_x - start->m_position.m_x;
        first.m_y = next->m_position.m_y - start->m_position.m_y;
        float distance = (float) sqrt(first.LengthSquared());
        m_maxLegTime = (distance / (float) m_slowSpeed + 15.0f) * 1000.0f;
        m_legTime = 0;
    }

    if (m_state == 0 && boat->m_racing) {
        m_state = 1;
        return;
    }
    if (m_state != 0 && !boat->m_racing) {
        m_state = 0;
        m_path.Reset(NULL);
        return;
    }
    if (m_state == 1 && (m_offPathTime > 2500 || outside > 15.0f)) {
        m_state = 2;
        return;
    }
    if (m_state == 2 && onRoute && aligned) {
        m_state = 1;
        return;
    }
    if (m_legTime > m_maxLegTime) {
        PutBackOnPath();
        m_legTime = 0;
    }
}
#pragma auto_inline(on)

// Keeps the route in step with the boat. Without a route it starts one on
// the nearest leg of the graph. Only drop earlier legs when the boat is
// on a leg of the route.
// FUNCTION: GRACHTEN 0x004604b0
void CRacerAIController::UpdatePath()
{
    MENavigator* base = m_control->m_navigator;
    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(base);
    MEVector3 origin = m_control->m_matrix.GetPosition();
    CPath::Point position(origin.m_x, origin.m_z);

    if (m_path.m_start == NULL) {
        CPathHit hit;
        m_graph->FindNearest(position, hit);
        m_path.Reset(hit.m_from);
        for (unsigned int i = 0; i < hit.m_from->m_edges.size(); i++) {
            if (hit.m_from->m_edges[i].m_target == hit.m_to) {
                m_path.Append(i);
            }
        }
    }
    else {
        for (int leg = 0; leg < (int) m_path.m_choices.size(); leg++) {
            if (m_path.IsOnLeg(leg, position)) {
                for (; leg > 0; leg--) {
                    m_path.DropFirst();
                }
                break;
            }
        }
    }

    ExtendPath();
}

// Extends the route with random edges until it is long enough and has two
// legs, but stops at an edge that turns more sharply than m_maxTurn
// degrees from the first leg.
// FUNCTION: GRACHTEN 0x004605e0
void CRacerAIController::ExtendPath()
{
    while (m_path.GetLength() < m_lookAhead || (int) m_path.m_choices.size() < 2) {
        CPathNode* end = m_path.GetEnd();
        int choice = 0;
        if (end) {
            choice = MERandom(end->m_edges.size());
        }

        if ((int) m_path.m_choices.size() > 1) {
            CPathNode* start = m_path.m_start;
            CPathNode* second = m_path.GetNode(1);
            MEVector2 leg(second->m_position.m_x - start->m_position.m_x, second->m_position.m_y - start->m_position.m_y);
            MEVector2 first = leg * (1.0f / (float) sqrt(leg.Dot(leg)));

            CPathNode* next = m_path.GetEnd()->m_edges[choice].m_target;
            const MEVector2& from = m_path.GetEnd()->m_position;
            MEVector2 delta;
            delta.m_x = next->m_position.m_x - from.m_x;
            delta.m_y = next->m_position.m_y - from.m_y;
            float scale = 1.0f / (float) sqrt(delta.m_y * delta.m_y + delta.m_x * delta.m_x);
            if (first.Dot(scale * delta) < cos(m_maxTurn * 0.017453292f)) {
                return;
            }
        }

        m_path.Append(choice);
    }
}

// Put the boat two units above the route start. When it is already within
// five units, move the target two units in the reset direction.
// FUNCTION: GRACHTEN 0x00460730
void CRacerAIController::PutBackOnPath()
{
    MEVector3 origin = m_control->m_matrix.GetPosition();
    CPath::Point position(origin.m_x, origin.m_z);
    CPathNode* start = m_path.m_start;
    MEVector2 neg = -m_path.GetNode(1)->m_position;
    MEVector2 direction(neg.m_x - start->m_position.m_x, neg.m_y - start->m_position.m_y);
    MEVector2 target;
    target.m_x = m_path.m_start->m_position.m_x;
    target.m_y = m_path.m_start->m_position.m_y;
    if ((float) sqrt(MEVector2(position.m_x - target.m_x, position.m_y - target.m_y).LengthSquared()) < 5.0f) {
        float scale = 1.0f / (float) sqrt(direction.LengthSquared());
        MEVector2 unit = direction * scale;
        MEVector2 step = 2.0f * unit;
        const MEVector2& from = m_path.m_start->m_position;
        target = MEVector2(step.m_x + from.m_x, step.m_y + from.m_y);
    }
    MEVector3 place = RouteVector(target, 2.0f);
    METransform transform;
    transform.LookAlong(place, RouteVector(direction, 0.0f), MEVector3(0.0f, 1.0f, 0.0f));
    m_control->m_matrix = transform;

    MENavigator* base = m_control->m_navigator;
    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(base);
    if (navigator) {
        navigator->m_repeatForces = true;
    }
}
