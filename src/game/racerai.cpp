#include "aicontroller.h"
#include "behaviour.h"
#include "boatcontrol.h"
#include "objectlist.h"
#include "engine/mecontrol.h"
#include "engine/memath.h"
#include "engine/menavigator.h"
#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/meutil.h"
#include "game.h"
#include "grachtenapp.h"
#include <math.h>

// Nothing to update for the player, who steers the boat himself. The exe
// folds this with the same always-false slot of the ME3DAPI classes.
// name guessed
// FUNCTION: GRACHTEN 0x004036c0
bool CUserController::VTable0x08(int p_unk) // name guessed
{
    return false;
}

// MERay's and MEHit's layouts, with the sphere's centre and the hit's second
// vector built through the out-of-line CThreeDwords constructor (0x00404520),
// as the blast's inline budget leaves them; the casts rely on both vector
// types being three floats, as the cameras' CCameraHit (camerautil.h) does.
// names guessed
struct CBlastRay { // SIZE 0x20
    CThreeDwords m_center;             // 0x00
    float m_radius;                    // 0x0c
    std::vector<CBlastRay> m_children; // 0x10
};

struct CBlastHit { // SIZE 0x20
    CBlastHit() : m_unk0x00(0.0f, 0.0f, 0.0f), m_unk0x18(0.0f), m_control(NULL) {}

    MEVector3 m_unk0x00;    // 0x00
    CThreeDwords m_unk0x0c; // 0x0c
    float m_unk0x18;        // 0x18
    MEControl* m_control;   // 0x1c
};

DECOMP_SIZE_ASSERT(CBlastRay, 0x20)
DECOMP_SIZE_ASSERT(CBlastHit, 0x20)

// The mine's and the torpedo's explosion: every physics object the blast
// sphere of radius p_unk1 touches is pushed away from p_position, with
// p_unk3 at the centre up to p_unk2 at the edge, at a point a little off
// where it was hit. In which source file it is is not known. names guessed
// FUNCTION: GRACHTEN 0x00459d60
void FUN_00459d60(const MEVector3& p_position, float p_unk1, float p_unk2, float p_unk3)
{
    CBlastRay blast; // name guessed
    (MEVector3&) blast.m_center = p_position;
    blast.m_radius = p_unk1;
    CBlastHit blastHit;             // name guessed
    MEHit& hit = (MEHit&) blastHit; // name guessed
    for (int i = 0; i < (int) g_world->m_navigators.size(); i++) {
        MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(g_world->m_navigators[i]); // name guessed
        if (navigator && navigator->m_control->VTable0x30((MERay*) &blast, &hit, NULL)) {
            MEVector3 direction = hit.m_unk0x00 - p_position; // name guessed
            float distance = direction.Length();              // name guessed
            direction.Scale(1.0f / distance);
            if (distance >= 0.0001 && distance <= p_unk1) {
                float edge = p_unk2; // name guessed
                MEVector3 impulse = direction * ((edge - p_unk3) * (distance / p_unk1) + p_unk3); // name guessed
                MEVector3 point = hit.m_unk0x00 + MEVector3(MERandomFloat(2.0f) - 1.0f, MERandomFloat(2.0f) - 1.0f, MERandomFloat(2.0f) - 1.0f); // name guessed
                navigator->ApplyImpulseAt(impulse, point);
            }
        }
    }
}

// The controller starts without the boat it steers. The racer's constructor
// below calls it, so it is kept out of line.
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0045a020
CController::CController() : m_control(NULL) {}
#pragma auto_inline(on)

// The player's input: the joystick when the profile allows it, else the
// arrow keys. A boat whose bow has been out of the water for more than five
// seconds and 125 frames is put back on the route. names guessed
// FUNCTION: GRACHTEN 0x0045a050
void CUserController::VTable0x04(float* p_throttle, float* p_steering, bool* p_unk3, bool* p_unk4)
{
    if (theApp.FUN_00408280()) {
        g_axisScale = 1.0f;
        g_joystick->VTable0x08();
        *p_throttle = -g_joystick->m_y;
        *p_steering = g_joystick->m_x;
        // Steering without throttle still moves the boat at half speed.
        if (fabs(*p_steering) > 0.1f && *p_throttle > -0.1f && *p_throttle < 0.5f) {
            *p_throttle = 0.5f;
        }
        *p_unk3 = false;
        for (int i = 0; i < 32; i++) {
            // The check of MEInputDevice::GetButtonState, written out here.
            if (i >= 0 && i < 32 && g_joystick->m_buttons[i]) {
                *p_unk3 = true;
                break;
            }
        }
        if (!*p_unk3) {
            *p_unk3 = g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_SPACE);
        }
        *p_unk4 = g_keyboard->IsKeyDown('Z') || g_keyboard->IsKeyDown(VK_RETURN);
    }
    else if (g_keyboard) {
        *p_throttle = 0.0f;
        *p_steering = 0.0f;
        if (g_keyboard->IsKeyDown(VK_LEFT)) {
            *p_steering = -1.0f;
            *p_throttle = 0.5f;
        }
        if (g_keyboard->IsKeyDown(VK_RIGHT)) {
            *p_steering = 1.0f;
            *p_throttle = 0.5f;
        }
        if (g_keyboard->IsKeyDown(VK_UP)) {
            *p_throttle = 1.0f;
        }
        if (g_keyboard->IsKeyDown(VK_DOWN)) {
            *p_throttle = -1.0f;
        }
        *p_unk3 = g_keyboard->IsKeyDown(VK_CONTROL) || g_keyboard->IsKeyDown(VK_SPACE);
        *p_unk4 = g_keyboard->IsKeyDown('Z') || g_keyboard->IsKeyDown(VK_RETURN);
    }
    else {
        MEDebugPrint("No input device\n");
        *p_throttle = 0.0f;
        *p_steering = 0.0f;
        *p_unk3 = false;
        *p_unk4 = false;
    }

    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control); // name guessed
    if (boat && !boat->m_inWater) {
        m_unk0x08 += g_game->m_frameTime;
        m_unk0x0c++;
    }
    else {
        m_unk0x08 = 0;
        m_unk0x0c = 0;
    }
    if (m_unk0x08 > 5000 && m_unk0x0c > 125) {
        FUN_0045a2c0();
        m_unk0x08 = 0;
        m_unk0x0c = 0;
    }
}

// A point or direction on the route in the XZ plane. Names guessed.
static inline MEVector3 RouteVector(const MEVector2& p_vector, float p_height)
{
    return MEVector3(p_vector.m_x, p_height, p_vector.m_y);
}

// Puts the boat back on the route graph: at the nearest point of it, two
// units up, facing along the leg, and tells the physics navigator so.
// names guessed
// FUNCTION: GRACHTEN 0x0045a2c0
void CUserController::FUN_0045a2c0() // name guessed
{
    if (m_control) {
        MEVector3 origin = m_control->m_matrix.GetPosition(); // name guessed
        MEVector2 position(origin.m_x, origin.m_z);           // name guessed

        if (g_objectList.m_unk0x04 && g_objectList.m_unk0x04->m_unk0x28) {
            CPathHit hit; // name guessed
            g_objectList.m_unk0x04->m_unk0x28->FindNearest(position, hit);
            MEVector2 nearest = hit.m_point;                 // name guessed
            MEVector2 direction = hit.GetDirection();        // name guessed
            MEVector3 place = RouteVector(nearest, 2.0f);    // name guessed
            METransform transform;                           // name guessed
            MEVector3 up(0.0f, 1.0f, 0.0f);                  // name guessed
            MEVector3 axis = RouteVector(-direction, 0.0f);  // name guessed
            transform.FUN_0046ac10(place, axis, up);
            m_control->m_matrix = transform;

            MENavigator* base = m_control->m_navigator; // name guessed
            MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(base); // name guessed
            if (navigator) {
                navigator->m_unk0x110 = true; // name guessed
            }
        }
    }
}

// The racer's constructor calls this one out of line (auto_inline off, or
// VC6 inlines it even after the caller). In the exe it sits
// before CAntiBackFlipBehaviour::VTable0x04 (antibackflipbehaviour.cpp), but
// defined there it emits the behaviours' vtables in that .obj, and the vtable
// padding then covers the double that VTable0x04 reads (0x004edb00).
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x0045a440
CAntiBackFlipBehaviour::CAntiBackFlipBehaviour(undefined4 p_unk) : CBehaviour(p_unk)
{
}
#pragma auto_inline(on)

// Builds the three sets of behaviours VTable0x04 picks from: the first only
// varies the throttle, the second races along the route, the third gets the
// boat back onto it. names guessed
// FUNCTION: GRACHTEN 0x0045f8f0
CRacerAIController::CRacerAIController()
    : m_unk0x08(NULL), m_unk0x0c(NULL), m_unk0x2c(416.66666f), m_unk0x34(0), m_unk0x38(NULL),
      m_unk0x3c(NULL), m_unk0x40(NULL), m_unk0x44(0), m_unk0x48(0), m_unk0x4c(NULL), m_unk0x50(30000), m_unk0x54(10)
{
    m_unk0x30 = 100.0f;
    m_unk0x38 = new CBehaviourSet((undefined4) this);
    m_unk0x3c = new CBehaviourSet((undefined4) this);
    m_unk0x40 = new CBehaviourSet((undefined4) this);

    m_unk0x38->m_behaviours.push_back(new CMachoBehaviour((undefined4) this));

    m_unk0x3c->m_behaviours.push_back(new CAntiBackFlipBehaviour((undefined4) this));
    m_unk0x3c->m_behaviours.push_back(new CAvoidBoatsBehaviour((undefined4) this));
    m_unk0x3c->m_behaviours.push_back(new CSpeedLimitBehaviour((undefined4) this, (undefined4) &m_unk0x10));
    m_unk0x3c->m_behaviours.push_back(new CStayOnPathBehaviour((undefined4) this, (undefined4) &m_unk0x10));
    m_unk0x3c->m_behaviours.push_back(new CPathFollowingBehaviour((undefined4) this, (undefined4) &m_unk0x10));
    m_unk0x3c->m_behaviours.push_back(new CUsePowerupBehaviour((undefined4) this, &m_unk0x10));

    m_unk0x40->m_behaviours.push_back(new CCollisionAvoidanceBehaviour((undefined4) this, 0));
    m_unk0x40->m_behaviours.push_back(new CStayOnPathBehaviour((undefined4) this, (undefined4) &m_unk0x10));
    m_unk0x40->m_behaviours.push_back(new CPedalToTheMetalBehaviour((undefined4) this));

    m_unk0x34 = 0;
}

// FUNCTION: GRACHTEN 0x0045fe50
void CRacerAIController::VTable0x0c(CPathGraph* p_graph)
{
    m_unk0x0c = p_graph;
}

// FUNCTION: GRACHTEN 0x0045ff60
CRacerAIController::~CRacerAIController()
{
    delete m_unk0x38;
    m_unk0x38 = NULL;
    delete m_unk0x3c;
    m_unk0x3c = NULL;
    delete m_unk0x40;
    m_unk0x40 = NULL;
}

// Picks the behaviour for the current state, lets it fill in a result and
// turns that into the outputs. A boat that should reverse while it still
// moves forward slower than 3 gets a little throttle instead. names guessed
// FUNCTION: GRACHTEN 0x0045fff0
void CRacerAIController::VTable0x04(float* p_throttle, float* p_steering, bool* p_unk3, bool* p_unk4)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control);
    if (boat) {
        m_unk0x54 = boat->GetUnk0x124() * 0.25;
        m_unk0x2c = boat->GetUnk0x124() * 10.0f;
    }

    if (!m_unk0x0c) {
        return;
    }

    FUN_004604b0();
    FUN_004601d0();

    switch (m_unk0x34) {
    case 0:
        m_unk0x08 = m_unk0x38;
        break;
    case 1:
        m_unk0x08 = m_unk0x3c;
        break;
    case 2:
        m_unk0x08 = m_unk0x40;
        break;
    }

    {
        CBehaviourResult result; // name guessed
        m_unk0x08->VTable0x04(result);
        result.FUN_0045aa50(p_throttle, p_steering, p_unk3, p_unk4);
    }

    MEVector3 axis = m_control->m_matrix.GetAxisZ(); // name guessed
    MEVector2 heading(axis.m_x, axis.m_z);            // name guessed
    {
        MEVector2 direction = heading * (1.0f / (float) sqrt(heading.Dot(heading))); // name guessed
        MEVector2 forward(-direction.m_x, -direction.m_y); // name guessed
        const MEVector3& velocity = m_control->m_unk0x94; // name guessed
        MEVector2 speed(velocity.m_x, velocity.m_z);      // name guessed
        if (*p_throttle < 0.0f && speed.Dot(forward) < 3.0f) {
            *p_throttle = 0.2f;
        }
    }
}

// FUNCTION: GRACHTEN 0x00460180
bool CRacerAIController::VTable0x08(int p_unk)
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control);
    if ((!boat || !boat->m_unk0xd0 || boat->m_unk0xd0->m_unk0x08) && !p_unk) {
        return true;
    }
    return false;
}

// A point or direction in the XZ plane, and a direction at length 1.
// names guessed
static inline MEVector2 OnWater(const MEVector3& p_vector)
{
    return MEVector2(p_vector.m_x, p_vector.m_z);
}

static inline MEVector2 Unit(const MEVector2& p_vector)
{
    float scale = 1.0f / (float) sqrt(p_vector.LengthSquared()); // name guessed
    return p_vector * scale;
}

static inline MEVector2 BoatHeading(const MEVector3& p_axis) // name guessed
{
#pragma inline_depth(0) // The reversed third axis uses the out-of-line constructor.
    MEVector3 forward(-p_axis.m_x, -p_axis.m_y, -p_axis.m_z); // name guessed
#pragma inline_depth()
    return OnWater(forward);
}

#pragma auto_inline(off) // the original's body is too big to inline
// Picks the behaviour: 0 until the boat races (m_unk0x154), 1 to race along
// the route, 2 to get back onto it when the boat has been off it or facing
// away for 2.5 s or is more than 15 units out. A boat stuck on the first leg
// for longer than the leg should take is put back on the route. names guessed
// FUNCTION: GRACHTEN 0x004601d0
void CRacerAIController::FUN_004601d0()
{
    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_control); // name guessed
    CPathPosition pos(-1); // name guessed
    const METransform& matrix = boat->m_matrix; // name guessed
    {
        MEVector3 origin = matrix.GetTranslation(); // name guessed
        m_unk0x10.FindNearest(OnWater(origin), pos);
    }

    MEVector3 axis = matrix.GetAxisZ(); // name guessed
    MEVector2 heading = Unit(BoatHeading(axis)); // name guessed
    if (MEExponent(heading.Dot(heading)) <= -15) {
        heading = MEVector2(1.0f, 0.0f);
    }
    bool aligned; // name guessed
    {
        MEVector2 along = Unit(pos.GetDirection()); // name guessed
        aligned = along.Dot(heading) > cos(90.0f * 0.017453292f);
    }
    float outside = pos.m_distance - pos.GetWidth(); // name guessed
    bool onRoute = outside <= 0.0f;                  // name guessed

    if (m_unk0x34 != 0 && (!onRoute || !aligned)) {
        m_unk0x44 += g_game->m_frameTime;
    }
    else {
        m_unk0x44 = 0;
    }
    if (m_unk0x34 != 0 && m_unk0x10.m_start == m_unk0x4c) {
        m_unk0x48 += g_game->m_frameTime;
    }
    else {
        CPathNode* start = m_unk0x10.m_start; // name guessed
        m_unk0x4c = start;
        CPathNode* next = m_unk0x10.GetNode(1); // name guessed
        MEVector2 first; // name guessed
        first.m_x = next->m_position.m_x - start->m_position.m_x;
        first.m_y = next->m_position.m_y - start->m_position.m_y;
        float distance = (float) sqrt(first.LengthSquared()); // name guessed
        m_unk0x50 = (distance / (float) m_unk0x54 + 15.0f) * 1000.0f;
        m_unk0x48 = 0;
    }

    if (m_unk0x34 == 0 && boat->m_unk0x154) {
        m_unk0x34 = 1;
        return;
    }
    if (m_unk0x34 != 0 && !boat->m_unk0x154) {
        m_unk0x34 = 0;
        m_unk0x10.Reset(NULL);
        return;
    }
    if (m_unk0x34 == 1 && (m_unk0x44 > 2500 || outside > 15.0f)) {
        m_unk0x34 = 2;
        return;
    }
    if (m_unk0x34 == 2 && onRoute && aligned) {
        m_unk0x34 = 1;
        return;
    }
    if (m_unk0x48 > m_unk0x50) {
        FUN_00460730();
        m_unk0x48 = 0;
    }
}
#pragma auto_inline(on)

// Keeps the route in step with the boat. Without a route it starts one on
// the nearest leg of the graph. Only drop earlier legs when the boat is
// on a leg of the route. names guessed
// FUNCTION: GRACHTEN 0x004604b0
void CRacerAIController::FUN_004604b0()
{
    MENavigator* base = m_control->m_navigator; // name guessed
    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(base); // name guessed
    MEVector3 origin = m_control->m_matrix.GetPosition(); // name guessed
    CPath::Point position(origin.m_x, origin.m_z); // name guessed

    if (m_unk0x10.m_start == NULL) {
        CPathHit hit; // name guessed
        m_unk0x0c->FindNearest(position, hit);
        m_unk0x10.Reset(hit.m_from);
        for (unsigned int i = 0; i < hit.m_from->m_edges.size(); i++) {
            if (hit.m_from->m_edges[i].m_target == hit.m_to) {
                m_unk0x10.Append(i);
            }
        }
    }
    else {
        for (int leg = 0; leg < (int) m_unk0x10.m_choices.size(); leg++) { // name guessed
            if (m_unk0x10.IsOnLeg(leg, position)) {
                for (; leg > 0; leg--) {
                    m_unk0x10.DropFirst();
                }
                break;
            }
        }
    }

    FUN_004605e0();
}

// Extends the route with random edges until it is long enough and has two
// legs, but stops at an edge that turns more sharply than m_unk0x30
// degrees from the first leg. names guessed
// FUNCTION: GRACHTEN 0x004605e0
void CRacerAIController::FUN_004605e0()
{
    while (m_unk0x10.GetLength() < m_unk0x2c || (int) m_unk0x10.m_choices.size() < 2) {
        CPathNode* end = m_unk0x10.GetEnd(); // name guessed
        int choice = 0;                      // name guessed
        if (end) {
            choice = MERandom(end->m_edges.size());
        }

        if ((int) m_unk0x10.m_choices.size() > 1) {
            CPathNode* start = m_unk0x10.m_start;   // name guessed
            CPathNode* second = m_unk0x10.GetNode(1); // name guessed
            MEVector2 leg(second->m_position.m_x - start->m_position.m_x, second->m_position.m_y - start->m_position.m_y); // name guessed
            MEVector2 first = leg * (1.0f / (float) sqrt(leg.Dot(leg))); // name guessed

            CPathNode* next = m_unk0x10.GetEnd()->m_edges[choice].m_target; // name guessed
            const MEVector2& from = m_unk0x10.GetEnd()->m_position; // name guessed
            MEVector2 delta; // name guessed
            delta.m_x = next->m_position.m_x - from.m_x;
            delta.m_y = next->m_position.m_y - from.m_y;
            float scale = 1.0f / (float) sqrt(delta.m_y * delta.m_y + delta.m_x * delta.m_x); // name guessed
            if (first.Dot(scale * delta) < cos(m_unk0x30 * 0.017453292f)) {
                return;
            }
        }

        m_unk0x10.Append(choice);
    }
}

// Put the boat two units above the route start. When it is already within
// five units, move the target two units in the reset direction. names guessed
// FUNCTION: GRACHTEN 0x00460730
void CRacerAIController::FUN_00460730()
{
    MEVector3 origin = m_control->m_matrix.GetPosition(); // name guessed
    CPath::Point position(origin.m_x, origin.m_z); // name guessed
    CPathNode* start = m_unk0x10.m_start;                 // name guessed
    MEVector2 neg = -m_unk0x10.GetNode(1)->m_position; // name guessed
    MEVector2 direction(neg.m_x - start->m_position.m_x, neg.m_y - start->m_position.m_y); // name guessed
    MEVector2 target = m_unk0x10.m_start->m_position; // name guessed
    if ((float) sqrt(MEVector2(position.m_x - target.m_x, position.m_y - target.m_y).LengthSquared()) < 5.0f) {
        float scale = 1.0f / (float) sqrt(direction.LengthSquared()); // name guessed
        MEVector2 unit = direction * scale; // name guessed
        MEVector2 step = 2.0f * unit; // name guessed
        const MEVector2& from = m_unk0x10.m_start->m_position; // name guessed
        target = MEVector2(step.m_x + from.m_x, step.m_y + from.m_y);
    }
    MEVector3 place = RouteVector(target, 2.0f); // name guessed
    METransform transform;                       // name guessed
    transform.FUN_0046ac10(place, RouteVector(direction, 0.0f), MEVector3(0.0f, 1.0f, 0.0f));
    m_control->m_matrix = transform;

    MENavigator* base = m_control->m_navigator; // name guessed
    MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(base); // name guessed
    if (navigator) {
        navigator->m_unk0x110 = true;
    }
}
