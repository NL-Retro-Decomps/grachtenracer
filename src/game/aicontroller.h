/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include <set>
#include <vector>

#include "decomp.h"

class CBehaviour;
class CBehaviourSet;
class MEControl;

#include "engine/me3dapi.h" // MEVector2

struct CPathNode;
struct CPathHit;

// A way out of a waypoint.
// The loader (0x0045e520) starts each one as 10000 and no target, then
// reads the float.
struct CPathEdge { // SIZE 0x08
    CPathEdge() : m_unk0x00(10000.0f), m_target(NULL) {}

    float m_unk0x00;     // 0x00
    CPathNode* m_target; // 0x04
};

// A waypoint of the AI's route graph.
// The link reader (0x00413370) builds one with `new`.
struct CPathNode { // SIZE 0x20
    static std::set<CPathNode*> s_visitedNodes;

    CPathNode() : m_position(0.0f, 0.0f), m_width(1.0f), m_maxSpeed(1.0f) {}
    ~CPathNode(); // 0x0045dfb0

    // Deletes the node and every node it leads to.
    void DeleteGraph(); // 0x0045dec0

    // Draws every leg of the graph that can be reached from the node, for
    // debugging; DrawLegs is the walk, DrawEdge one leg.
    void DrawGraph();         // 0x0045e630
    void DrawLegs();          // 0x0045e740
    void DrawEdge(int p_edge); // 0x0045e7a0
    // Walks the graph and gives each node it reaches a turn value from the
    // sharpest turn at the node's targets; the value lands in m_maxSpeed.
    void UpdateTurnsRecursive(); // 0x0045e120
    // Starts that walk from this node with no node seen yet.
    void UpdateTurns(); // 0x0045e060
    // The angle between the way into the edge's target and the way out of it
    // along that target's edge p_next.
    float GetTurnAngle(int p_edge, int p_next); // 0x0045e290
    // Starts the nearest-leg search at the root read by ReadPathNodeLink.
    void FindNearest(const MEVector2& p_point, CPathHit& p_hit); // 0x0045e340
    // Walks the graph from this node and keeps in p_hit the point of a leg
    // nearest to p_point, if it is nearer than p_hit already is.
    void FindNearestRecursive(const MEVector2& p_point, CPathHit& p_hit); // 0x0045e410

    MEVector2 m_position;           // 0x00
    float m_width;                  // 0x08, CPathPosition blends it along a leg
    float m_maxSpeed;               // 0x0c, in m/s: 200 km/h, less where the route bends; nothing reads it
    std::vector<CPathEdge> m_edges; // 0x10
};

// VC6 registers the guarded cleanup of CPathNode::s_visitedNodes with atexit.
// TEMPLATE: GRACHTEN 0x0045dde0
// $E448

// GLOBAL: GRACHTEN 0x00522258
// $S449

// The destructor of s_visitedNodes follows the guarded exit code at 0x0045dde0.
// TEMPLATE: GRACHTEN 0x0045de00
// ??1?$set@PAUCPathNode@@U?$less@PAUCPathNode@@@std@@V?$allocator@PAUCPathNode@@@3@@std@@QAE@XZ

// The out-of-line members of s_visitedNodes used in path.cpp. The linker
// shares several with other sets of pointers.

// _Tree::insert
// TEMPLATE: GRACHTEN 0x0045efb0
// ?insert@?$_Tree@PAUCPathNode@@PAU1@U_Kfn@?$set@PAUCPathNode@@U?$less@PAUCPathNode@@@std@@V?$allocator@PAUCPathNode@@@3@@std@@U?$less@PAUCPathNode@@@4@V?$allocator@PAUCPathNode@@@4@@std@@QAE?AU?$pair@Viterator@?$_Tree@PAUCPathNode@@PAU1@U_Kfn@?$setdff36f82

// _Erase
// TEMPLATE: GRACHTEN 0x0045f800
// ?_Erase@?$_Tree@PAUCPathNode@@PAU1@U_Kfn@?$set@PAUCPathNode@@U?$less@PAUCPathNode@@@std@@V?$allocator@PAUCPathNode@@@3@@std@@U?$less@PAUCPathNode@@@4@V?$allocator@PAUCPathNode@@@4@@std@@IAEXPAU_Node@12@@Z

// _Buynode
// TEMPLATE: GRACHTEN 0x0045f840
// ?_Buynode@?$_Tree@PAUCPathNode@@PAU1@U_Kfn@?$set@PAUCPathNode@@U?$less@PAUCPathNode@@@std@@V?$allocator@PAUCPathNode@@@3@@std@@U?$less@PAUCPathNode@@@4@V?$allocator@PAUCPathNode@@@4@@std@@IAEPAU_Node@12@PAU312@D@Z

// A point on a leg of the graph: the leg from m_from to m_to and how far
// along it. CPathNode::FindNearest fills it in.
struct CPathHit { // SIZE 0x18
    // FUNCTION: GRACHTEN 0x0045b890
    // ??0CPathHit@@QAE@XZ
    CPathHit() : m_from(NULL), m_to(NULL), m_t(0.0f), m_point(0.0f, 0.0f), m_distance(0.0f) {}
    CPathHit(const CPathHit& p_other); // 0x0045b8b0, out of line in unknowns.cpp
    float GetWidth() const;        // 0x0045dd40
    MEVector2 GetDirection() const; // 0x0045dd60

    CPathNode* m_from;  // 0x00
    CPathNode* m_to;    // 0x04
    float m_t;          // 0x08, 0 at m_from, 1 at m_to
    MEVector2 m_point;  // 0x0c
    float m_distance;   // 0x14, from the point FindNearest was given
};

// A point on a route: also which leg of the route it is.
struct CPathPosition : public CPathHit { // SIZE 0x1c
    CPathPosition() : m_leg(-1) {}
    explicit CPathPosition(int p_leg);

    int m_leg; // 0x18
};

// The racer calls the base constructor and sets the leg inline.
#pragma inline_depth(0)
inline CPathPosition::CPathPosition(int p_leg) : m_leg(p_leg) {}
#pragma inline_depth()

// The AI controller receives a graph as its root node. ReadPathNodeLink
// allocates the root as a plain CPathNode.
typedef CPathNode CPathGraph;

// A route through the waypoint graph: the start and, for each leg, which
// edge to take. Held by CRacerAIController at 0x10.
struct CPath { // SIZE 0x1c
    CPath();
    ~CPath();

    CPathNode* GetNode(int p_leg);                                     // 0x0045e9d0
    // GetEdge inlines the same walk that GetNode is out of line.
    CPathNode* NodeAt(int p_leg)
    {
        if (p_leg < 0 || p_leg > m_choices.size()) {
            return NULL;
        }
        CPathNode* node = m_start;
        for (int i = 0; i < p_leg; i++) {
            if (node) {
                node = node->m_edges[m_choices[i]].m_target;
            }
        }
        return node;
    }
    int GetChoice(int p_leg);                                          // 0x0045eaa0
    CPathEdge* GetEdge(int p_leg);                                     // 0x0045ea20
    void FindNearest(const MEVector2& p_point, CPathPosition& p_pos);  // 0x0045ead0
    void Advance(float p_distance, CPathPosition& p_pos);              // 0x0045ebc0
    void Reset(CPathNode* p_start);                                    // 0x0045ed10
    void Append(int p_choice);                                         // 0x0045ed50
    void DropFirst();                                                  // 0x0045edb0
    float GetLength();                                                 // 0x0045ee20
    CPathNode* GetEnd();                                               // 0x0045ee30

    // The caller copies both coordinates into IsOnLeg's argument slot.
    struct Point : public MEVector2 { // SIZE 0x08
        Point(float p_x, float p_y) : MEVector2(p_x, p_y) {}
        Point(const Point& p_point) : MEVector2(p_point) {}
    };

    bool IsOnLeg(int p_leg, Point p_point);                            // 0x0045ee40

    CPathNode* m_start;         // 0x00
    std::vector<int> m_choices; // 0x04
    CPathNode* m_end;           // 0x14, the node the choices lead to
    float m_length;             // 0x18, the length of the legs from m_start to m_end
};

// GLOBAL: GRACHTEN 0x00509f18
// ??_R0?AVCController@@@8

// The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004ec554
class CController {
public:
    // FUNCTION: GRACHTEN 0x004036e0
    // CController::`scalar deleting destructor'
    virtual ~CController() {}                    // vtable+0x00
    // Fills in the throttle, the steering and two switches for the boat.
    // The base class has neither: the exe has _purecall in both slots.
    virtual void GetInput(float* p_throttle, float* p_steering, bool* p_use, bool* p_drop) = 0; // vtable+0x04
    virtual bool WantsPickUp(int p_type) = 0; // vtable+0x08

    CController(); // 0x0045a020

    MEControl* m_control; // 0x04, the boat it steers, set by the boat
};

// VTABLE: GRACHTEN 0x004edc48
class CAIController : public CController {
    // Shared with CUserController, like the destructor below.
    // FUNCTION: GRACHTEN 0x0045ff40
    // CAIController::`scalar deleting destructor'
};

// The compiler's destructor of both controllers; it only restores the
// CController vtable pointer, so the exe keeps one copy for both.
// SYNTHETIC: GRACHTEN 0x004036d0
// CAIController::~CAIController

// GLOBAL: GRACHTEN 0x00509ef8
// ??_R0?AVCUserController@@@8

// The player's controller. The boat checks for it with dynamic_cast.
// VTABLE: GRACHTEN 0x004ec544
class CUserController : public CController {
public:
    // Only the member at 0x08 is cleared; the one at 0x0c is left as it came.
    // The exe inlines this whole constructor at the `new' in 0x00403520, after
    // a call to the base class constructor at 0x0045a020.
    CUserController() : m_airTime(0) {}

    // The player's controller has nothing to update; the exe folds this with
    // the same "always false" of the ME3DAPI classes.
    void GetInput(float* p_throttle, float* p_steering, bool* p_use, bool* p_drop); // vtable+0x04
    bool WantsPickUp(int p_type); // vtable+0x08

    // GetInput puts the boat back on the route graph after a long jump.
    void PutBackOnPath();

    // How long, in milliseconds and in frames, the boat's bow has been out of
    // the water; GetInput puts the boat back on the route after a while.
    int m_airTime;   // 0x08
    int m_airFrames; // 0x0c
};

// GLOBAL: GRACHTEN 0x00509f38
// ??_R0?AVCRacerAIController@@@8

// VTABLE: GRACHTEN 0x004edc34
class CRacerAIController : public CAIController {
public:
    CRacerAIController();
    // FUNCTION: GRACHTEN 0x0045ff20
    // CRacerAIController::`scalar deleting destructor'
    virtual ~CRacerAIController();
    void GetInput(float* p_throttle, float* p_steering, bool* p_use, bool* p_drop); // vtable+0x04
    bool WantsPickUp(int p_type);               // vtable+0x08
    virtual void SetGraph(CPathGraph* p_graph); // vtable+0x0c, the pass at 0x00403520 calls it through the vtable
    void UpdateState();
    void UpdatePath();
    void ExtendPath();
    void PutBackOnPath(); // puts the boat back at the start of its route

    CBehaviour* m_behaviour;          // 0x08, the behaviour in use, one of the three below
    CPathGraph* m_graph;              // 0x0c, the level's waypoint graph
    CPath m_path;                     // 0x10, its route
    float m_lookAhead;                // 0x2c, ten times the boat's top speed: how far ahead the route reaches
    float m_maxTurn;                  // 0x30, in degrees: the sharpest turn the route may take
    int m_state;                      // 0x34, which behaviour is in use: 0 wait, 1 race, 2 return to the route
    CBehaviourSet* m_waitBehaviour;   // 0x38, deleted by the destructor
    CBehaviourSet* m_raceBehaviour;   // 0x3c, deleted by the destructor
    CBehaviourSet* m_returnBehaviour; // 0x40, deleted by the destructor
    int m_offPathTime;                // 0x44, milliseconds off the route or facing away
    int m_legTime;                    // 0x48, how long the boat has been on the first leg
    CPathNode* m_legStart;            // 0x4c, the route's start when m_legTime started
    int m_maxLegTime;                 // 0x50, milliseconds, 30000 at first
    int m_slowSpeed;                  // 0x54, a quarter of the boat's top speed, for the time a leg may take
    // The object is 0x58: `new CRacerAIController' at 0x004035c6 pushes 0x58
};

// The insert that push_back expands to, in ReadPathNodeContents.
// TEMPLATE: GRACHTEN 0x0045f1e0
// std::vector<CPathEdge,std::allocator<CPathEdge> >::insert

#endif // AICONTROLLER_H
