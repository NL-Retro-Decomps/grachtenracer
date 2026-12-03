#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include <vector>

#include "decomp.h"

class CBehaviour;
class MEControl;

#include "engine/me3dapi.h" // MEVector2

struct CPathNode;

// A way out of a waypoint. Names guessed.
struct CPathEdge { // SIZE 0x08
    undefined4 m_unk0x00; // 0x00
    CPathNode* m_target;  // 0x04, name guessed
};

// A waypoint of the AI's route graph. Names guessed.
struct CPathNode {
    MEVector2 m_position;           // 0x00, name guessed
    float m_width;                  // 0x08, name guessed: CPathPosition blends it along a leg
    undefined m_unk0x0c[0x04];      // 0x0c
    std::vector<CPathEdge> m_edges; // 0x10, name guessed
};

// A point on a route: the leg from m_from to m_to, how far along it, and
// which leg of the route it is. Names guessed.
struct CPathPosition { // SIZE 0x1c
    CPathPosition() : m_from(NULL), m_to(NULL), m_t(0.0f), m_point(0.0f, 0.0f), m_distance(0.0f), m_leg(-1) {}
    float GetWidth() const;        // 0x0045dd40
    MEVector2 GetDirection() const; // 0x0045dd60

    CPathNode* m_from;  // 0x00
    CPathNode* m_to;    // 0x04
    float m_t;          // 0x08, 0 at m_from, 1 at m_to
    MEVector2 m_point;  // 0x0c
    float m_distance;   // 0x14, from the point FindNearest was given
    int m_leg;          // 0x18
};

// A route through the waypoint graph: the start and, for each leg, which
// edge to take. Held by CRacerAIController at 0x10. Names guessed.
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

    CPathNode* m_start;         // 0x00
    std::vector<int> m_choices; // 0x04
    undefined4 m_unk0x14;       // 0x14
    undefined4 m_unk0x18;       // 0x18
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
    virtual void VTable0x04();                   // vtable+0x04
    virtual bool VTable0x08(int p_unk);          // vtable+0x08

    CController(); // 0x0045a020

    MEControl* m_control; // 0x04, name guessed: the boat it steers, set by the boat
};

class CAIController : public CController {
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
    // names guessed
    CUserController() : m_unk0x08(0) {}

    // The player's controller has nothing to update; the exe folds this with
    // the same "always false" of the ME3DAPI classes.
    bool VTable0x08(int p_unk);                  // vtable+0x08, name guessed

    undefined4 m_unk0x08; // 0x08, name guessed
    undefined4 m_unk0x0c; // 0x0c, name guessed
};

// GLOBAL: GRACHTEN 0x00509f38
// ??_R0?AVCRacerAIController@@@8

// VTABLE: GRACHTEN 0x004edc34
class CRacerAIController : public CAIController {
public:
    CRacerAIController(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x0045ff20
    // CRacerAIController::`scalar deleting destructor'
    virtual ~CRacerAIController();
    bool VTable0x08(int p_unk);        // vtable+0x08
    virtual void VTable0x0c(undefined4 p_unk); // vtable+0x0c, the pass at 0x00403520 calls it through the vtable

    undefined m_unk0x08[0x04];                // 0x08
    undefined4 m_unk0x0c;                     // 0x0c
    CPath m_unk0x10;                          // 0x10, name guessed: its route
    undefined m_unk0x2c[0x0c];                // 0x2c
    CBehaviour* m_unk0x38;                    // 0x38, type guessed; deleted by the destructor
    CBehaviour* m_unk0x3c;                    // 0x3c, type guessed; deleted by the destructor
    CBehaviour* m_unk0x40;                    // 0x40, type guessed; deleted by the destructor
    undefined m_unk0x44[0x14];                // 0x44, the object is 0x58: `new CRacerAIController' at 0x004035c6 pushes 0x58
};

#endif // AICONTROLLER_H
