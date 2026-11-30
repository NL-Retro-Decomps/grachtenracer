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

    void AddForce(const MEVector3& p_force); // name guessed

    undefined m_unk0x0c[0x0c]; // 0x0c
    float m_mass;              // 0x18, name guessed: the gravity actuator scales by it
    undefined m_unk0x1c[0x5c]; // 0x1c
    MEVector3 m_force;         // 0x78, name guessed
};

#endif // MENAVIGATOR_H
