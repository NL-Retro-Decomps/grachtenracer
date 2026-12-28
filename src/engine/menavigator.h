/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MENAVIGATOR_H
#define MENAVIGATOR_H

#include "decomp.h"
#include "engine/mecontrol.h"

class MEControl;
class MEWorld;

// GLOBAL: GRACHTEN 0x00509f60
// ??_R0?AVMENavigator@@@8

// Moves a control around. It adds itself to the current world when it is made
// and hands itself to its control. The class name comes from the RTTI; the
// members are not known yet.
// VTABLE: GRACHTEN 0x004ef79c
// SIZE 0x0c
class MENavigator {
public:
    MENavigator(MEControl* p_control);

    // FUNCTION: GRACHTEN 0x004a8b40
    // MENavigator::`scalar deleting destructor'
    virtual ~MENavigator();

    virtual void Update() = 0; // vtable+0x04

    void Attach(); // name guessed: adds the navigator to the current world if it is in none
    void Detach(); // name guessed

    MEControl* m_control; // 0x04, name guessed
    MEWorld* m_world;     // 0x08, name guessed
};

// GLOBAL: GRACHTEN 0x00509f80
// ??_R0?AVMEPhysicsNavigator@@@8

// It has no destructor of its own.
// VTABLE: GRACHTEN 0x004eeb04
// SIZE 0x114
class MEPhysicsNavigator : public MENavigator {
public:
    MEPhysicsNavigator(MEControl* p_control);
    // FUNCTION: GRACHTEN 0x00493340
    // MEPhysicsNavigator::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00493360
    // MEPhysicsNavigator::~MEPhysicsNavigator

    void Update(); // vtable+0x04

    METransform GetRotation(); // name guessed: the control's
    void StopSpin(); // clears two vectors; inline, in engine/iffids/ids_00492d70.cpp
    void Step(); // the step after the collision test: moves and turns the body
    MEVector3 GetVelocityAt(const MEVector3& p_point); // name guessed
    void AddForce(const MEVector3& p_force); // name guessed
    void AddForceAt(const MEVector3& p_force, const MEVector3& p_point); // name guessed
    void ApplyImpulse(const MEVector3& p_impulse); // adds it, over the mass, to the control's velocity
    void ApplyImpulseAt(const MEVector3& p_impulse, const MEVector3& p_point); // name guessed
    bool Bounce(const struct MEHit& p_hit, MEVector3& p_velocity); // name guessed
    void SetBody(const MEVector3& p_size, float p_mass, float p_elasticity, const MEVector3& p_friction, const MEVector3& p_friction2); // name guessed

    // The inverse of a box's moment of inertia about one axis, from the two
    // sides across it. name guessed
    // The parentheses around the return expression decide where VC6 pops the registers.
    float InverseInertia(float p_a, float p_b) { return (3.0f / ((p_a * p_a + p_b * p_b) * m_mass)); }

    // The save function (0x00493540) reads these two through inline getters:
    // their values go through the FPU, the others are pushed as dwords.
    float GetMass() { return m_mass; } // name guessed
    float GetElasticity() { return m_elasticity; }
    // The loader (0x00493370) stores the CDMP values through the FPU, which is
    // what floats passed to an inline function do. name guessed
    void SetDamping(float p_slide, float p_spin)
    {
        m_slideDamping = p_slide;
        m_spinDamping = p_spin;
    }

    MEVector3 m_size;                  // 0x0c, name guessed: the box the inertia is worked out from
    float m_mass;                      // 0x18, name guessed: the gravity actuator scales by it
    float m_elasticity;                // 0x1c
    MEVector3 m_friction;              // 0x20
    MEVector3 m_friction2;             // 0x2c
    float m_slideDamping;              // 0x38, saved in the CDMP chunk
    float m_spinDamping;               // 0x3c, saved in the CDMP chunk
    float m_inverseMass;               // 0x40, one over the mass
    METransform m_inverseInertia;      // 0x44, name guessed: only the diagonal is set
    float m_stepTime;                  // 0x74
    MEVector3 m_force;                 // 0x78, name guessed
    MEVector3 m_torque;                // 0x84, name guessed
    MEVector3 m_angularMomentum;       // 0x90, the angular momentum? ApplyImpulseAt adds the arm cross the impulse
    METransform m_worldInverseInertia; // 0x9c, turns 0x90 into the spin
    MEVector3 m_spin;                  // 0xcc, name guessed: the angular velocity
    METransform m_freeMatrix;          // 0xd8, the control's matrix when the navigator was made
    undefined4 m_freeTime;             // 0x108
    undefined4 m_stuckSteps;           // 0x10c
    bool m_repeatForces;               // 0x110
    bool m_onlyInView;                 // 0x111
    bool m_canSleep;                   // 0x112
};

class MEIFFReader;
class MEIFFOStream;
class MEIFFReadChunk;
void ReadPhysics(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MEPhysicsNavigator* p_navigator); // 0x00493370, name guessed
void WritePhysics(MEIFFOStream& p_writer, MEPhysicsNavigator* p_navigator); // 0x00493540, name guessed

#endif // MENAVIGATOR_H
