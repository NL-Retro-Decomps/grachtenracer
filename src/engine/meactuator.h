#ifndef MEACTUATOR_H
#define MEACTUATOR_H

#include "decomp.h"
#include "engine/mereferencable.h"
#include "engine/mevector3.h"

class MEControl;
class MEPhysicsNavigator;

// Acts on a physics navigator. The class names come from the RTTI; the
// members are not known yet.
// VTABLE: GRACHTEN 0x004eeb58
class MEActuator : public MEReferencable {
public:
    virtual void Apply(MEPhysicsNavigator* p_navigator) = 0; // vtable+0x04, name guessed
    virtual void VTable0x08(undefined4) {}                   // vtable+0x08
    virtual void VTable0x0c(MEControl*) {}                   // vtable+0x0c, the control is going away
};

// The compiler's destructor; it only restores the MEReferencable vtable
// pointer, which is why it sits with the other implicit destructors.
// SYNTHETIC: GRACHTEN 0x00475720
// MEActuator::~MEActuator

// The compiler's scalar deleting destructor: it calls the destructor above
// and deletes the object when the flag says so.
// FUNCTION: GRACHTEN 0x00410650
// MEActuator::`scalar deleting destructor'

// VTABLE: GRACHTEN 0x004ec988
class MEGravityActuator : public MEActuator {
public:
    // The default constructor gives the gravity its default pull; the item
    // source's constructors (0x0040e470 and 0x0040e620) each make one. name guessed
    MEGravityActuator() : m_gravity(0.0f, -10.0f, 0.0f) {} // name guessed
    void Apply(MEPhysicsNavigator* p_navigator); // vtable+0x04

    MEVector3 m_gravity; // 0x08, name guessed
};

// One end of a spring: a point in the space of a control. name guessed
struct MESpringEnd {
    MESpringEnd(const MEVector3& p_point); // 0x00459400: no control, the point in world space
    // Inlined into CWaterArea::FUN_004591f0. name guessed
    MESpringEnd(MEControl* p_control, const MEVector3& p_point) : m_control(p_control), m_point(p_point) {}

    MEControl* m_control; // 0x00, name guessed
    MEVector3 m_point;    // 0x04, name guessed
};

// Pulls two points together. Each end is a point in the space of a control,
// or in world space when the control is NULL.
// VTABLE: GRACHTEN 0x004eeb44
class MESpringActuator : public MEActuator { // SIZE 0x34
public:
    MESpringActuator(const MESpringEnd& p_a, const MESpringEnd& p_b, float p_unk0x28, float p_unk0x2c, float p_unk0x30);
    void Apply(MEPhysicsNavigator* p_navigator); // vtable+0x04, not decompiled yet
    void VTable0x0c(MEControl* p_control);       // vtable+0x0c, keeps the end of a control that goes away where it is

    MEVector3 GetPointA() const; // name guessed: the first end in world space
    MEVector3 GetPointB() const; // name guessed

    MESpringEnd m_a;       // 0x08, name guessed
    MESpringEnd m_b;       // 0x18, name guessed
    float m_unk0x28;       // 0x28, the game passes 1.0
    float m_unk0x2c;       // 0x2c
    float m_unk0x30;       // 0x30
};

#endif // MEACTUATOR_H
