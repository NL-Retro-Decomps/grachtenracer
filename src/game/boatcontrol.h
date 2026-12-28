/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef BOATCONTROL_H
#define BOATCONTROL_H

#include "engine/mecontrol.h"
#include "pickup.h"

#include <vector>

class MEPhysicsNavigator;

class CController;
class ME3DAudioSource;

// The class chain comes from the RTTI. Only what decompiled code uses is
// declared.

// VTABLE: GRACHTEN 0x004ed574
// SIZE 0xc8
class CFloatingControl : public MEModelControl {
public:
    CFloatingControl();
    static MEParticleSystem* CreateSplash(const METransform& p_matrix, const CThreeDwords& p_offset); // the game module calls it
    // FUNCTION: GRACHTEN 0x00441da0
    // CFloatingControl::`scalar deleting destructor'
    virtual ~CFloatingControl();
    void Update(); // vtable+0x08, splashes when the boat lands in the water

    MEPhysicsNavigator* m_physics; // 0xb8, the loader (0x004420c0) makes it
    ME3DAudioSource* m_splash;     // 0xbc, Splash.wav
    ME3DAudioSource* m_bigSplash;  // 0xc0, SplashBig.wav
    float m_splashDelay;           // 0xc4, seconds until the next splash
};

// GLOBAL: GRACHTEN 0x0050dcc0
// ??_R0?AVCBoatControl@@@8

class MEIFFReader;
class MEIFFOStream;
struct MEVector3;

// Reads x, y and z one after the other. The boat's loading code (0x004314ea)
// calls it.
void ReadVector(MEIFFReader& p_reader, MEVector3* p_out); // 0x00433330
void WriteVector(MEIFFOStream& p_writer, const MEVector3* p_vector); // 0x00433360
void WriteFloatingControl(MEIFFOStream& p_writer, CFloatingControl* p_control); // 0x004421f0
class MEIFFReadChunk;
class CBoatControl;
void ReadBoatControl(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CBoatControl* p_boat); // 0x00431440

class MEAudioSource;

// Each ANIM chunk holds a part name, its position and two rotation speeds.
// The boat keeps the angle and current speed with them.
struct CBoatControlAnim { // SIZE 0x20
    CBoatControlAnim()
        : m_position(0.0f, 0.0f, 0.0f), m_idleSpeed(3.1415927f), m_fullSpeed(12.566371f),
          m_angle(0.0f), m_speed(3.1415927f)
    {
    }

    CString m_name;       // 0x00
    MEVector3 m_position; // 0x04, passed to METransform at 0x004321c8
    float m_idleSpeed;    // 0x10, in radians per second
    float m_fullSpeed;    // 0x14
    float m_angle;        // 0x18
    float m_speed;        // 0x1c
};

// TEMPLATE: GRACHTEN 0x00433100
// ??1?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x004331f0
// ?erase@?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@QAE?AViterator@12@V312@@Z

// ReadBoatControl calls insert at 0x004316a5.
// TEMPLATE: GRACHTEN 0x00433160
// ?insert@?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@QAE?AViterator@12@V312@ABUCBoatControlAnim@@@Z

// The list's node allocator: the boat's constructor (0x00430be0, which inlines
// the list constructor) calls it for the sentinel node, with both default
// arguments pushed as zero.
// TEMPLATE: GRACHTEN 0x004331c0
// ?_Buynode@?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// The iterator's post-increment, which the boat's destructor (0x004311c0)
// calls.
// TEMPLATE: GRACHTEN 0x00433230
// ??Eiterator@?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GRACHTEN 0x00433240
// ?_Construct@std@@YAXPAUCBoatControlAnim@@ABU2@@Z

// VTABLE: GRACHTEN 0x004ed19c
class CBoatControl : public CFloatingControl {
public:
    CBoatControl(const char* p_path, CController* p_controller); // 0x00430be0
    // FUNCTION: GRACHTEN 0x004311a0
    // CBoatControl::`scalar deleting destructor'
    virtual ~CBoatControl();
    void Update();                                               // vtable+0x08
    void OnHit(const MEHit& p_hit, const MEVector3& p_velocity); // vtable+0x10
    // One physics step: asks the controller every few steps, then pushes the
    // boat along and turns it upright. p_navigator is the boat's
    // MEPhysicsNavigator.
    void ApplyForces(undefined4 p_navigator); // vtable+0x40

    void SetController(CController* p_controller);
    void SetRacing(bool p_on);                   // notes the time it was switched on
    void SetPickUp(CPickUp* p_pickUp);
    void UpdateJet();  // 0x00432b90, Update runs it
    void UpdateWake(); // 0x00432d40, Update runs it

    // The float at 0x124, read through an inline getter: the comparator at
    // 0x00403b80 pushes both values on the FPU stack (fld / fld / fcompp),
    // which is what a returned float does (docs/COMPILER.md).
    float GetTopSpeed() const { return m_topSpeed; }

    CController* m_controller;               // 0xc8
    bool m_userControlled;                   // 0xcc, the controller is a CUserController
    undefined m_unk0xcd[0x03];               // 0xcd
    CPickUp* m_pickUp;                       // 0xd0, from CPickUpControl::Collect
    MEAudioSource* m_sound;                  // 0xd4, the save writes its name
    std::vector<MEAudioSource*> m_hardBumps; // 0xd8
    std::vector<MEAudioSource*> m_softBumps; // 0xe8
    MEAudioSource* m_scrape;                 // 0xf8
    float m_scrapeTime;                      // 0xfc, set to 0.1 while the boat scrapes
    MEAudioSource* m_turbo;                  // 0x100, Turboloop.wav
    MEVector3 m_motorPosition;               // 0x104, the boat's point tested against the water, where the jet comes out
    MEVector3 m_pushPosition;                // 0x110, the boat's point the engine pushes at (ApplyForces)
    float m_steeringLimit;                   // 0x11c, how far the steering turns the push
    float m_engineForce;                     // 0x120, times the throttle
    float m_topSpeed;                        // 0x124, in m/s: 100 km/h; the start order goes by it (0x00403b80)
    float m_turboTopSpeed;                   // 0x128, 150 km/h
    MERefPtr<MEParticleSystem> m_jet;        // 0x12c, the engine's jet, in the world
    float m_jetRate;                         // 0x130, the jet's particles per second at full throttle
    MEVector3 m_bowPosition;                 // 0x134
    MEVector3 m_sternPosition;               // 0x140
    // The CMissileTrail of the wake's two sides; the constructor builds the
    // pair as an array (`vector constructor iterator').
    MERefPtr<MEControl> m_wake[2];       // 0x14c
    bool m_racing;                       // 0x154, set by SetRacing
    undefined m_unk0x155[0x03];          // 0x155
    unsigned int m_raceStartTime;        // 0x158, the game time when m_racing went on
    float m_throttle;                    // 0x15c, from the controller, -1 to 1
    float m_steering;                    // 0x160, from the controller
    bool m_inWater;                      // 0x164, the bow is below the water
    undefined m_unk0x165[0x03];          // 0x165
    float m_turboTime;                   // 0x168, CBoat (boat.h) names it too
    float m_capsizedTime;                // 0x16c, accumulated time upside down
    float m_uprightTime;                 // 0x170, above 0 the boat is turned upright; -1 once it is
    bool m_dropPickUp;                   // 0x174, the controller's fourth output: throws the pick-up away
    bool m_usePickUp;                    // 0x175, the controller's third output: uses the pick-up
    undefined m_unk0x176[0x02];          // 0x176
    unsigned int m_lastUseTime;          // 0x178, the game time a pick-up was last used; half a second between two
    int m_controlDelay;                  // 0x17c, steps since the controller was last asked
    std::list<CBoatControlAnim> m_anims; // 0x180, one ANIM chunk each. The object is 0x18c: `new CBoatControl' at 0x00403621 pushes 0x18c
};

#endif // BOATCONTROL_H
