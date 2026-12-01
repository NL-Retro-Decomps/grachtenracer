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

// VTABLE: GRACHTEN 0x004ec988
class MEGravityActuator : public MEActuator {
public:
    void Apply(MEPhysicsNavigator* p_navigator); // vtable+0x04

    MEVector3 m_gravity; // 0x08, name guessed
};

// Pulls two points together. Each end is a point in the space of a control,
// or in world space when the control is NULL.
// VTABLE: GRACHTEN 0x004eeb44
class MESpringActuator : public MEActuator {
public:
    void Apply(MEPhysicsNavigator* p_navigator); // vtable+0x04, not decompiled yet
    void VTable0x0c(MEControl* p_control);       // vtable+0x0c, keeps the end of a control that goes away where it is

    MEVector3 GetPointA() const; // name guessed: the first end in world space
    MEVector3 GetPointB() const; // name guessed

    MEControl* m_controlA; // 0x08, name guessed
    MEVector3 m_pointA;    // 0x0c, name guessed
    MEControl* m_controlB; // 0x18, name guessed
    MEVector3 m_pointB;    // 0x1c, name guessed
};

#endif // MEACTUATOR_H
