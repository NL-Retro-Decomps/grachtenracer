#ifndef BEHAVIOUR_H
#define BEHAVIOUR_H

#include "decomp.h"

// What a behaviour returns from slot 0x04: two floats, returned through a
// hidden pointer, so the original type has a constructor. Name not known.
struct CBehaviourResult { // name guessed
    CBehaviourResult(float p_a, float p_b) : m_a(p_a), m_b(p_b) {}

    float m_a; // 0x00
    float m_b; // 0x04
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

// VTABLE: GRACHTEN 0x004edc10
class CPedalToTheMetalBehaviour : public CBehaviour {
public:
    CBehaviourResult VTable0x04(); // vtable+0x04
};

#endif // BEHAVIOUR_H
