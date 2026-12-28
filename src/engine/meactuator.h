/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
    virtual void OnAdded(undefined4 p_control) {}                   // vtable+0x08
    virtual void OnRemoved(MEControl*) {}                   // vtable+0x0c, the control is going away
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
    // Inlined into CWaterArea::PlaceBuoys. name guessed
    MESpringEnd(MEControl* p_control, const MEVector3& p_point) : m_control(p_control), m_point(p_point) {}

    MEControl* m_control; // 0x00, name guessed
    MEVector3 m_point;    // 0x04, name guessed
};

// Pulls two points together. Each end is a point in the space of a control,
// or in world space when the control is NULL.
// VTABLE: GRACHTEN 0x004eeb44
class MESpringActuator : public MEActuator { // SIZE 0x34
public:
    MESpringActuator(const MESpringEnd& p_a, const MESpringEnd& p_b, float p_restLength, float p_stiffness, float p_damping);
    void Apply(MEPhysicsNavigator* p_navigator); // vtable+0x04, name guessed
    void OnRemoved(MEControl* p_control);        // vtable+0x0c, detaches a control that goes away

    MEVector3 GetPointB() const; // name guessed

    MESpringEnd m_a;    // 0x08, name guessed
    MESpringEnd m_b;    // 0x18, name guessed
    float m_restLength; // 0x28, the game passes 1.0
    float m_stiffness;  // 0x2c
    float m_damping;    // 0x30
};

#endif // MEACTUATOR_H
