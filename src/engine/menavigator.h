#ifndef MENAVIGATOR_H
#define MENAVIGATOR_H

#include "decomp.h"
#include "engine/mecontrol.h"

class MEControl;
class MEWorld;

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

    virtual void VTable0x04() = 0; // vtable+0x04

    void Attach(); // name guessed: adds the navigator to the current world if it is in none
    void Detach(); // name guessed

    MEControl* m_control; // 0x04, name guessed
    MEWorld* m_world;     // 0x08, name guessed
};

// VTABLE: GRACHTEN 0x004ee6f4
class MESplineNavigator : public MENavigator {
public:
    MESplineNavigator(MEControl* p_control, undefined4 p_unk);
    // FUNCTION: GRACHTEN 0x004801d0
    // MESplineNavigator::`scalar deleting destructor'
    virtual ~MESplineNavigator();
    void VTable0x04(); // vtable+0x04
};

// It has no destructor of its own.
// VTABLE: GRACHTEN 0x004eeb04
class MEPhysicsNavigator : public MENavigator {
public:
    MEPhysicsNavigator(MEControl* p_control);
    // FUNCTION: GRACHTEN 0x00493340
    // MEPhysicsNavigator::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00493360
    // MEPhysicsNavigator::~MEPhysicsNavigator

    void VTable0x04(); // vtable+0x04

    METransform GetRotation(); // name guessed: the control's
    void FUN_00493df0(); // clears two vectors
    MEVector3 GetVelocityAt(const MEVector3& p_point); // name guessed
    void AddForce(const MEVector3& p_force); // name guessed
    void AddForceAt(const MEVector3& p_force, const MEVector3& p_point); // name guessed
    void FUN_004940e0(const MEVector3& p_unk); // adds it, scaled by 0x40, to the control's 0x94

    undefined m_unk0x0c[0x0c]; // 0x0c
    float m_mass;              // 0x18, name guessed: the gravity actuator scales by it
    undefined m_unk0x1c[0x24]; // 0x1c
    float m_unk0x40;           // 0x40
    undefined m_unk0x44[0x34]; // 0x44
    MEVector3 m_force;         // 0x78, name guessed
    MEVector3 m_torque;        // 0x84, name guessed
    MEVector3 m_unk0x90;       // 0x90
    undefined m_unk0x9c[0x30]; // 0x9c
    MEVector3 m_spin;          // 0xcc, name guessed: the angular velocity
};

#endif // MENAVIGATOR_H
