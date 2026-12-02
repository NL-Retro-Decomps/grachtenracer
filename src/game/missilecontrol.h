#ifndef MISSILECONTROL_H
#define MISSILECONTROL_H

#include "engine/mecontrol.h"

class CBoat;

// The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004ee264
class CMissileControl : public MEModelControl {
public:
    // not decompiled yet; names guessed
    CMissileControl(const METransform& p_matrix, const MEVector3& p_position, CBoat* p_owner, CBoat* p_target, bool p_right);
    // FUNCTION: GRACHTEN 0x00463050
    // CMissileControl::`scalar deleting destructor'
    virtual ~CMissileControl();
    void VTable0x04(); // vtable+0x04, also lets go of the two objects below
    static void CreateExplosion(const METransform& p_matrix); // name guessed: the game module calls it
    static CBoat* FindTarget(CBoat* p_boat); // 0x00463270, not decompiled yet, name guessed

    undefined4 m_unk0xb8;      // 0xb8
    MERefPtr<MEReferencable> m_unk0xbc; // 0xbc
    undefined m_unk0xc0[0x10];          // 0xc0
    MEReferencable* m_unk0xd0;          // 0xd0, deleted by the destructor; the type is not known yet
    MEReferencable* m_unk0xd4;          // 0xd4, deleted by the destructor; the type is not known yet
    MERefPtr<MEControl> m_unk0xd8;      // 0xd8
};

#endif // MISSILECONTROL_H
