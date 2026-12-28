/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef TORPEDOCONTROL_H
#define TORPEDOCONTROL_H

#include "engine/mecontrol.h"
#include "missiletrail.h"

class ME3DAudioSource;

// The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004ed4a8
class CFakeFloatingControl : public MEModelControl {
public:
    CFakeFloatingControl(METransform p_matrix, const char* p_model); // p_model name guessed
    void Update(); // vtable+0x08
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x00440430
    // CFakeFloatingControl::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00440450
    // CFakeFloatingControl::~CFakeFloatingControl

};

// VTABLE: GRACHTEN 0x004ee324
class CTorpedoControl : public CFakeFloatingControl {
public:
    CTorpedoControl(const METransform& p_matrix, MEControl* p_owner); // p_owner name guessed
    // FUNCTION: GRACHTEN 0x00464560
    // CTorpedoControl::`scalar deleting destructor'
    virtual ~CTorpedoControl();
    void Kill();   // vtable+0x04
    void Update(); // vtable+0x08: swims on, splashes, tests for a hit
    // name guessed: forwards along the owner's heading, flat, at 20 plus how
    // fast the owner moves backwards
    static MEVector3 GetLaunchVelocity(MEControl* p_owner);
    static MEParticleSystem* CreateExplosion(const METransform& p_matrix); // name guessed, like the mine's and the missile's
    void Explode(); // name guessed, like the mine's

    MEControl* m_owner;              // 0xb8, name guessed: the boat that fired it
    unsigned int m_launchTime;       // 0xbc, g_game's time when it was fired
    MEVector3 m_velocity;            // 0xc0, name guessed: where it flies
    ME3DAudioSource* m_runSound;     // 0xcc, the sound while it runs; deleted by the destructor
    ME3DAudioSource* m_hitSound;     // 0xd0, the explosion sound; deleted by the destructor
    MERefPtr<CMissileTrail> m_trail; // 0xd4, its trail; released by slot 0x04
};

// The mine and the torpedo call this with their blast. in game/racerai.cpp for now
void ApplyBlast(const MEVector3& p_position, float p_radius, float p_edge, float p_centre); // in game/racerai.cpp for now

#endif // TORPEDOCONTROL_H
