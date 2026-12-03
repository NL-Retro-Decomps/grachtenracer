#ifndef BEHAVIOUR_H
#define BEHAVIOUR_H

#include <vector>

#include "decomp.h"

class CBoatControl;

// What a behaviour returns from slot 0x04: floats written through a hidden
// pointer, so the original type has a constructor. Not every behaviour uses
// the same fields, and 0x45a4a0 reads them before writing one, so it can be
// default constructed. Name not known.
struct CBehaviourResult { // name guessed
    CBehaviourResult() {} // name guessed
    CBehaviourResult(float p_a, float p_b) : m_a(p_a), m_b(p_b) {}

    float m_a;         // 0x00
    float m_b;         // 0x04
    float m_unk0x08;   // 0x08
    float m_unk0x0c;   // 0x0c
    float m_unk0x10;   // 0x10
    float m_unk0x14;   // 0x14
    float m_unk0x18;   // 0x18
    float m_unk0x1c;   // 0x1c
};

// The AI behaviours. The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004edaf8
class CBehaviour { // SIZE 0x08
public:
    CBehaviour(undefined4 p_unk);
    // FUNCTION: GRACHTEN 0x0045a480
    // CBehaviour::`scalar deleting destructor'
    virtual ~CBehaviour() {}                   // vtable+0x00
    virtual CBehaviourResult VTable0x04() = 0; // vtable+0x04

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

    std::vector<CBehaviour*> m_behaviours; // 0x08
};

// VTABLE: GRACHTEN 0x004edc10
class CPedalToTheMetalBehaviour : public CBehaviour {
public:
    CBehaviourResult VTable0x04(); // vtable+0x04
};

// Straight out of the RTTI; what they do is not known yet. Names come from
// the RTTI, the members are guesses.
// VTABLE: GRACHTEN 0x004edaec
class CAntiBackFlipBehaviour : public CBehaviour {
public:
    CBehaviourResult VTable0x04(); // vtable+0x04
};

// SYNTHETIC: GRACHTEN 0x0045c4a0
// CUsePowerupBehaviour::~CUsePowerupBehaviour

// VTABLE: GRACHTEN 0x004edc1c
class CAvoidBoatsBehaviour : public CBehaviour {
public:
    CBehaviourResult VTable0x04(); // vtable+0x04

    float FUN_0045a560(CBoatControl* p_boat); // 0x0045a560, not decompiled yet
};

// The implicit destructor; the exe folds it with the ones of the other
// behaviours, which all restore CBehaviour's vtable pointer.
// SYNTHETIC: GRACHTEN 0x0045ff10
// CMachoBehaviour::~CMachoBehaviour

// VTABLE: GRACHTEN 0x004edc28
class CMachoBehaviour : public CBehaviour {
public:
    CMachoBehaviour(undefined4 p_unk) : CBehaviour(p_unk) {} // name guessed
    CBehaviourResult VTable0x04(); // vtable+0x04

    float m_unk0x08; // 0x08, name guessed: added to a slow wave
};

// VTABLE: GRACHTEN 0x004edbcc
// SIZE 0x14
class CUsePowerupBehaviour : public CBehaviour {
public:
    CUsePowerupBehaviour(undefined4 p_unk, undefined4 p_unk2);
    CBehaviourResult VTable0x04(); // vtable+0x04

    undefined4 m_unk0x08; // 0x08
    undefined4 m_unk0x0c; // 0x0c
    undefined4 m_unk0x10; // 0x10
};

#endif // BEHAVIOUR_H
