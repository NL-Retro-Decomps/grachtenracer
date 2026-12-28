/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
    void Kill();    // vtable+0x04, also lets go of the two objects below
    void Update();  // vtable+0x08, flies: steers, speeds up, leaves the trail, explodes
    void Explode(); // 0x004639a0, the explosion
    static MEParticleSystem* CreateExplosion(const METransform& p_matrix); // name guessed: the game module calls it
    static CBoat* FindTarget(MEModelControl* p_boat); // 0x00463270, name guessed; the base lets CBoatControl callers pass too

    unsigned int m_launchTime;         // 0xb8, g_game's time when it was fired
    MERefPtr<MEReferencable> m_target; // 0xbc, the target
    MEVector3 m_velocity;              // 0xc0, name guessed
    float m_speed;                     // 0xcc, name guessed: grows to 150 at 75 a second
    ME3DAudioSource* m_flySound;       // 0xd0, the sound while it flies; deleted by the destructor
    ME3DAudioSource* m_hitSound;       // 0xd4, the sound when it hits; deleted by the destructor
    MERefPtr<MEControl> m_trail;       // 0xd8, its CMissileTrail
};

#endif // MISSILECONTROL_H
