#ifndef BEHAVIOUR_H
#define BEHAVIOUR_H

#include <vector>

#include "decomp.h"
#include "aicontroller.h" // CPath
#include "engine/memath.h"

class CBoatControl;
class MEControl;

// One steering value with its weight. The constructor is not inline: the
// behaviour set calls it (0x0045a9b0) for every member. name guessed
struct CBehaviourPair { // name guessed
    CBehaviourPair();

    // name guessed
    void Add(const CBehaviourPair& p_other)
    {
        m_value += p_other.m_value * p_other.m_weight;
        m_weight += p_other.m_weight;
    }

    float m_value;  // 0x00, name guessed
    float m_weight; // 0x04, name guessed
};

// What a behaviour fills in through slot 0x04. The caller constructs it and
// a behaviour writes only the pairs it cares about; the behaviour set adds
// them up, each value times its weight (0x0045a9c0). Names guessed.
struct CBehaviourResult { // name guessed
    void Add(const CBehaviourResult& p_other); // name guessed
    // Turns the pairs into the controller's outputs, each clamped. names guessed
    void FUN_0045aa50(float* p_throttle, float* p_steering, bool* p_unk3, bool* p_unk4);

    CBehaviourPair m_unk0x00; // 0x00
    CBehaviourPair m_unk0x08; // 0x08
    CBehaviourPair m_unk0x10; // 0x10
    CBehaviourPair m_unk0x18; // 0x18
    CBehaviourPair m_unk0x20; // 0x20
    CBehaviourPair m_unk0x28; // 0x28
};

// The AI behaviours. The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004edaf8
class CBehaviour { // SIZE 0x08
public:
    CBehaviour(undefined4 p_unk);
    // FUNCTION: GRACHTEN 0x0045a480
    // CBehaviour::`scalar deleting destructor'
    virtual ~CBehaviour() {}                   // vtable+0x00
    virtual void VTable0x04(CBehaviourResult& p_result) = 0; // vtable+0x04

    undefined4 m_unk0x04; // 0x04
};

// A behaviour made of other behaviours; the destructor deletes them, last
// first. name of the member guessed
// VTABLE: GRACHTEN 0x004edb24
class CBehaviourSet : public CBehaviour { // SIZE 0x18
public:
    CBehaviourSet(undefined4 p_unk);
    // FUNCTION: GRACHTEN 0x0045ac70
    // CBehaviourSet::`scalar deleting destructor'
    virtual ~CBehaviourSet();
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04

    std::vector<CBehaviour*> m_behaviours; // 0x08
};

// The constructors of the next four store a second value at 0x08; what it
// is, is not known yet. names of the members guessed
// VTABLE: GRACHTEN 0x004edb30
class CCollisionAvoidanceBehaviour : public CBehaviour {
public:
    CCollisionAvoidanceBehaviour(undefined4 p_unk, undefined4 p_unk2);
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04
    float FUN_0045b1a0(const MEVector3& p_position, MEVector3 p_direction, float p_length, float p_margin, float p_angle); // name guessed: how near the canal's wall is along a turned ray

    undefined4 m_unk0x08; // 0x08
};

// VTABLE: GRACHTEN 0x004edb44
class CPathFollowingBehaviour : public CBehaviour {
public:
    CPathFollowingBehaviour(undefined4 p_unk, undefined4 p_unk2);
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04

    undefined4 m_unk0x08; // 0x08
};

// VTABLE: GRACHTEN 0x004edb74
class CSpeedLimitBehaviour : public CBehaviour {
public:
    CSpeedLimitBehaviour(undefined4 p_unk, undefined4 p_unk2);
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04

    undefined4 m_unk0x08; // 0x08
    bool m_unk0x0c;       // 0x0c
};

// VTABLE: GRACHTEN 0x004edb8c
class CStayOnPathBehaviour : public CBehaviour {
public:
    CStayOnPathBehaviour(undefined4 p_unk, undefined4 p_unk2);
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04

    undefined4 m_unk0x08; // 0x08
};

// VTABLE: GRACHTEN 0x004edc10
class CPedalToTheMetalBehaviour : public CBehaviour {
public:
    CPedalToTheMetalBehaviour(undefined4 p_unk) : CBehaviour(p_unk) {} // name guessed
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04
};

// Straight out of the RTTI; what they do is not known yet. Names come from
// the RTTI, the members are guesses.
// VTABLE: GRACHTEN 0x004edaec
class CAntiBackFlipBehaviour : public CBehaviour {
public:
    CAntiBackFlipBehaviour(undefined4 p_unk); // name guessed
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04
};

// SYNTHETIC: GRACHTEN 0x0045c4a0
// CUsePowerupBehaviour::~CUsePowerupBehaviour

// VTABLE: GRACHTEN 0x004edc1c
class CAvoidBoatsBehaviour : public CBehaviour {
public:
    CAvoidBoatsBehaviour(undefined4 p_unk) : CBehaviour(p_unk) {} // name guessed
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04

    float FUN_0045a560(CBoatControl* p_boat); // name guessed
    float FUN_0045a660(CBoatControl* p_boat, MEControl* p_other); // name guessed
};

// The implicit destructor; the exe folds it with the ones of the other
// behaviours, which all restore CBehaviour's vtable pointer.
// SYNTHETIC: GRACHTEN 0x0045ff10
// CMachoBehaviour::~CMachoBehaviour

// VTABLE: GRACHTEN 0x004edc28
class CMachoBehaviour : public CBehaviour {
public:
    // The folded copy calls the destructor at 0x0045ff10.
    // FUNCTION: GRACHTEN 0x0045fe80
    // CMachoBehaviour::`scalar deleting destructor'
    // Each boat gets its own phase of the wave. name guessed
    CMachoBehaviour(undefined4 p_unk) : CBehaviour(p_unk) { m_unk0x08 = MERandomFloat(6.28f); }
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04

    float m_unk0x08; // 0x08, name guessed: added to a slow wave
};

// VTABLE: GRACHTEN 0x004edbcc
// SIZE 0x14
class CUsePowerupBehaviour : public CBehaviour {
public:
    // The folded copy calls the destructor at 0x0045c4a0.
    // FUNCTION: GRACHTEN 0x0045a460
    // CUsePowerupBehaviour::`scalar deleting destructor'
    CUsePowerupBehaviour(undefined4 p_unk, CPath* p_path);
    void VTable0x04(CBehaviourResult& p_result); // vtable+0x04

    // One for each kind of power-up (CPickUp::m_unk0x08, 0 to 4):
    // true when the power-up should be used now. Not decompiled yet.
    bool FUN_0045c5f0(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool FUN_0045c830(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool FUN_0045ca60(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool FUN_0045cc00(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool FUN_0045ce30(CBoatControl* p_boat, CBehaviourResult& p_result);
    bool FUN_0045d3b0(); // not decompiled yet

    int m_unk0x08;        // 0x08, name guessed: milliseconds to wait before the next power-up
    int m_unk0x0c;        // 0x0c, name guessed: milliseconds since the last one
    CPath* m_unk0x10;     // 0x10, name guessed: the AI's route
};

#endif // BEHAVIOUR_H
