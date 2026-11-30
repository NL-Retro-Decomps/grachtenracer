#ifndef MEACTUATOR_H
#define MEACTUATOR_H

#include "decomp.h"
#include "engine/mereferencable.h"
#include "engine/mevector3.h"

class MEPhysicsNavigator;

// Acts on a physics navigator. The class names come from the RTTI; the
// members are not known yet.
// VTABLE: GRACHTEN 0x004eeb58
class MEActuator : public MEReferencable {
public:
    virtual void Apply(MEPhysicsNavigator* p_navigator) = 0; // vtable+0x04, name guessed
    virtual void VTable0x08(undefined4) {}                   // vtable+0x08
    virtual void VTable0x0c(undefined4) {}                   // vtable+0x0c
};

// VTABLE: GRACHTEN 0x004ec988
class MEGravityActuator : public MEActuator {
public:
    void Apply(MEPhysicsNavigator* p_navigator); // vtable+0x04

    MEVector3 m_gravity; // 0x08, name guessed
};

#endif // MEACTUATOR_H
