/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef BEHAVIOUR_H
#define BEHAVIOUR_H

#include <vector>

#include "decomp.h"
#include "aicontroller.h" // CPath
#include "engine/memath.h"

class CBoatControl;
class MEControl;

// One steering value with its weight. The constructor is not inline: the
// behaviour set calls it (0x0045a9b0) for every member.
struct CBehaviourPair {
    CBehaviourPair();

    void Add(const CBehaviourPair& p_other)
    {
        m_value += p_other.m_value * p_other.m_weight;
        m_weight += p_other.m_weight;
    }

    float m_value;  // 0x00
    float m_weight; // 0x04
};

// What a behaviour fills in through Decide. The caller constructs it and
// a behaviour writes only the pairs it cares about; the behaviour set adds
// them up, each value times its weight (0x0045a9c0).
struct CBehaviourResult {
    void Add(const CBehaviourResult& p_other);
    // Turns the pairs into the controller's outputs, each clamped.
    void GetInput(float* p_throttle, float* p_steering, bool* p_use, bool* p_drop);

    CBehaviourPair m_ahead;      // 0x00
    CBehaviourPair m_back;       // 0x08
    CBehaviourPair m_left;       // 0x10
    CBehaviourPair m_right;      // 0x18
    CBehaviourPair m_usePickUp;  // 0x20
    CBehaviourPair m_dropPickUp; // 0x28
};

// The AI behaviours. The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004edaf8
class CBehaviour { // SIZE 0x08
public:
    CBehaviour(CController* p_controller);
    // FUNCTION: GRACHTEN 0x0045a480
    // CBehaviour::`scalar deleting destructor'
    virtual ~CBehaviour() {}                   // vtable+0x00
    virtual void Decide(CBehaviourResult& p_result) = 0; // vtable+0x04

    CController* m_controller; // 0x04
};

// A behaviour made of other behaviours; the destructor deletes them, last
// first.
// VTABLE: GRACHTEN 0x004edb24
class CBehaviourSet : public CBehaviour { // SIZE 0x18
public:
    CBehaviourSet(CController* p_controller);
    // FUNCTION: GRACHTEN 0x0045ac70
    // CBehaviourSet::`scalar deleting destructor'
    virtual ~CBehaviourSet();
    void Decide(CBehaviourResult& p_result); // vtable+0x04

    std::vector<CBehaviour*> m_behaviours; // 0x08
};

// The next four look at the route the controller follows, or at none.
// VTABLE: GRACHTEN 0x004edb30
class CCollisionAvoidanceBehaviour : public CBehaviour {
public:
    CCollisionAvoidanceBehaviour(CController* p_controller, CPath* p_path);
    void Decide(CBehaviourResult& p_result); // vtable+0x04
    float ProbeWall(const MEVector3& p_position, MEVector3 p_direction, float p_length, float p_margin, float p_angle); // how near the canal's wall is along a turned ray

    CPath* m_path; // 0x08
};

// VTABLE: GRACHTEN 0x004edb44
class CPathFollowingBehaviour : public CBehaviour {
public:
    CPathFollowingBehaviour(CController* p_controller, CPath* p_path);
    void Decide(CBehaviourResult& p_result); // vtable+0x04

    CPath* m_path; // 0x08
};

// VTABLE: GRACHTEN 0x004edb74
class CSpeedLimitBehaviour : public CBehaviour {
public:
    CSpeedLimitBehaviour(CController* p_controller, CPath* p_path);
    void Decide(CBehaviourResult& p_result); // vtable+0x04

    CPath* m_path;  // 0x08
    bool m_unk0x0c; // 0x0c
};

// VTABLE: GRACHTEN 0x004edb8c
class CStayOnPathBehaviour : public CBehaviour {
public:
    CStayOnPathBehaviour(CController* p_controller, CPath* p_path);
    void Decide(CBehaviourResult& p_result); // vtable+0x04

    CPath* m_path; // 0x08
};

// Pushes the boat back when its bow goes up too far.
// VTABLE: GRACHTEN 0x004edaec
class CAntiBackFlipBehaviour : public CBehaviour {
public:
    CAntiBackFlipBehaviour(CController* p_controller);
    void Decide(CBehaviourResult& p_result); // vtable+0x04
};

// SYNTHETIC: GRACHTEN 0x0045c4a0
// CUsePowerupBehaviour::~CUsePowerupBehaviour

// VTABLE: GRACHTEN 0x004edc1c
class CAvoidBoatsBehaviour : public CBehaviour {
public:
    CAvoidBoatsBehaviour(CController* p_controller) : CBehaviour(p_controller) {}
    void Decide(CBehaviourResult& p_result); // vtable+0x04

    // In parts of the 2 seconds it looks ahead; -1 when nothing comes near.
    float TimeToNearestCollision(CBoatControl* p_boat);
    float TimeToCollision(CBoatControl* p_boat, MEControl* p_other);
};

// VTABLE: GRACHTEN 0x004edbcc
// SIZE 0x14
class CUsePowerupBehaviour : public CBehaviour {
public:
    // The folded copy calls the destructor at 0x0045c4a0.
    // FUNCTION: GRACHTEN 0x0045a460
    // CUsePowerupBehaviour::`scalar deleting destructor'
    CUsePowerupBehaviour(CController* p_controller, CPath* p_path);
    void Decide(CBehaviourResult& p_result); // vtable+0x04

    // One for each kind of power-up (CPickUp::m_type, 0 to 4):
    // true when the power-up should be used now.
    bool UseTurbo(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool UseTorpedo(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool UseMissile(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool UseMine(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool UseJump(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool IsPlayerFarAhead(); // the AI then drops what it could shoot at the player

    int m_waitTime;     // 0x08, milliseconds to wait before the next power-up
    int m_timeSinceUse; // 0x0c, milliseconds since the last one
    CPath* m_path;      // 0x10, the AI's route
};

#endif // BEHAVIOUR_H
