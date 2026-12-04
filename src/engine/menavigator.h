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

    void VTable0x04(); // vtable+0x04

    METransform GetRotation(); // name guessed: the control's
    void FUN_00493df0(); // clears two vectors
    MEVector3 GetVelocityAt(const MEVector3& p_point); // name guessed
    void AddForce(const MEVector3& p_force); // name guessed
    void AddForceAt(const MEVector3& p_force, const MEVector3& p_point); // name guessed
    void FUN_004940e0(const MEVector3& p_unk); // adds it, scaled by 0x40, to the control's 0x94
    void ApplyImpulseAt(const MEVector3& p_impulse, const MEVector3& p_point); // name guessed
    void SetBody(const MEVector3& p_size, float p_mass, float p_unk, const MEVector3& p_a, const MEVector3& p_b); // name guessed

    // The inverse of a box's moment of inertia about one axis, from the two
    // sides across it. name guessed
    float InverseInertia(float p_a, float p_b) { return 3.0f / ((p_a * p_a + p_b * p_b) * m_mass); }

    // The save function (0x00493540) reads these two through inline getters:
    // their values go through the FPU, the others are pushed as dwords.
    float GetMass() { return m_mass; } // name guessed
    float GetUnk0x1c() { return m_unk0x1c; }
    // The loader (0x00493370) stores the CDMP values through the FPU, which is
    // what floats passed to an inline function do. name guessed
    void SetDamping(float p_unk0x38, float p_unk0x3c)
    {
        m_unk0x38 = p_unk0x38;
        m_unk0x3c = p_unk0x3c;
    }

    MEVector3 m_size;          // 0x0c, name guessed: the box the inertia is worked out from
    float m_mass;              // 0x18, name guessed: the gravity actuator scales by it
    float m_unk0x1c;           // 0x1c
    MEVector3 m_unk0x20;       // 0x20
    MEVector3 m_unk0x2c;       // 0x2c
    float m_unk0x38;           // 0x38, saved in the CDMP chunk
    float m_unk0x3c;           // 0x3c, saved in the CDMP chunk
    float m_unk0x40;           // 0x40, one over the mass
    METransform m_inverseInertia; // 0x44, name guessed: only the diagonal is set
    float m_unk0x74;           // 0x74
    MEVector3 m_force;         // 0x78, name guessed
    MEVector3 m_torque;        // 0x84, name guessed
    MEVector3 m_unk0x90;       // 0x90, the angular momentum? ApplyImpulseAt adds the arm cross the impulse
    METransform m_unk0x9c;     // 0x9c, turns 0x90 into the spin
    MEVector3 m_spin;          // 0xcc, name guessed: the angular velocity
    METransform m_unk0xd8;     // 0xd8, the control's matrix when the navigator was made
    undefined4 m_unk0x108;     // 0x108
    undefined4 m_unk0x10c;     // 0x10c
    bool m_unk0x110;           // 0x110
    bool m_unk0x111;           // 0x111
    bool m_unk0x112;           // 0x112
};

class CGameInfoParams;
class CGameInfoFile;
void ReadPhysics(CGameInfoParams& p_params, CGameInfoFile& p_file, MEPhysicsNavigator* p_navigator); // 0x00493370, name guessed
void WritePhysics(CGameInfoParams& p_params, MEPhysicsNavigator* p_navigator); // 0x00493540, name guessed

#endif // MENAVIGATOR_H
