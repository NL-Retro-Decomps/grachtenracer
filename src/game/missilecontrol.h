#ifndef MISSILECONTROL_H
#define MISSILECONTROL_H

#include "engine/mecontrol.h"

class CBoat;
class ME3DAudioSource;

// The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004ee264
class CMissileControl : public MEModelControl {
public:
    // names guessed
    CMissileControl(const METransform& p_matrix, const MEVector3& p_position, CBoat* p_owner, CBoat* p_target, bool p_right);
    // FUNCTION: GRACHTEN 0x00463050
    // CMissileControl::`scalar deleting destructor'
    virtual ~CMissileControl();
    void VTable0x04(); // vtable+0x04, also lets go of the two objects below
    static void CreateExplosion(const METransform& p_matrix); // name guessed: the game module calls it
    static CBoat* FindTarget(CBoat* p_boat); // 0x00463270, not decompiled yet, name guessed

    unsigned int m_unk0xb8;             // 0xb8, name guessed: g_game's time when it was fired
    MERefPtr<MEReferencable> m_unk0xbc; // 0xbc, name guessed: the target
    MEVector3 m_unk0xc0;                // 0xc0
    undefined4 m_unk0xcc;               // 0xcc
    ME3DAudioSource* m_unk0xd0;         // 0xd0, name guessed: the sound while it flies; deleted by the destructor
    ME3DAudioSource* m_unk0xd4;         // 0xd4, name guessed: the sound when it hits; deleted by the destructor
    MERefPtr<MEControl> m_unk0xd8;      // 0xd8, name guessed: its CMissileTrail
};

#endif // MISSILECONTROL_H
