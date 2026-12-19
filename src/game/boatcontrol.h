#ifndef BOATCONTROL_H
#define BOATCONTROL_H

#include "engine/mecontrol.h"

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
    static MEParticleSystem* CreateSplash(const METransform& p_matrix, const CThreeDwords& p_offset); // name guessed: the game module calls it
    // FUNCTION: GRACHTEN 0x00441da0
    // CFloatingControl::`scalar deleting destructor'
    virtual ~CFloatingControl();
    void VTable0x08(); // vtable+0x08, splashes when the boat lands in the water

    MEPhysicsNavigator* m_physics;  // 0xb8, name guessed: the loader (0x004420c0) makes it
    ME3DAudioSource* m_splash;      // 0xbc, name guessed: Splash.wav
    ME3DAudioSource* m_bigSplash;   // 0xc0, name guessed: SplashBig.wav
    float m_splashDelay;            // 0xc4, name guessed: seconds until the next splash
};

// Held by CBoatControl at 0xd0. Class name not known yet. name guessed
// It has a virtual destructor: SetUnk0xd0 deletes it through slot 0x00.
struct CBoatControlUnk0xd0 {
    virtual ~CBoatControlUnk0xd0(); // not decompiled yet
    int m_unk0x04; // 0x04, name guessed: how many are left
    int m_unk0x08; // 0x08, name guessed: the kind of power-up, 0 to 4
};

// GLOBAL: GRACHTEN 0x0050dcc0
// ??_R0?AVCBoatControl@@@8

class CGameInfoParams;
struct MEVector3;

// Reads x, y and z one after the other. The boat's loading code (0x004314ea)
// calls it. name guessed
void ReadVector(CGameInfoParams& p_params, MEVector3* p_out); // 0x00433330
void WriteVector(CGameInfoParams& p_params, const MEVector3* p_vector); // 0x00433360, name guessed
void WriteFloatingControl(CGameInfoParams& p_params, CFloatingControl* p_control); // 0x004421f0, name guessed
class CGameInfoFile;
class CBoatControl;
void ReadBoatControl(CGameInfoParams& p_params, CGameInfoFile& p_file, CBoatControl* p_boat); // 0x00431440, name guessed

class MEAudioSource;

// One element of the boat's list at 0x180: a name and seven floats; an ANIM
// chunk holds the name and the first five. The loader (0x00431440) builds one
// with these defaults (0x40490fdb is pi). names guessed
struct CBoatControlAnim { // SIZE 0x20
    CBoatControlAnim()
        : m_unk0x04(0.0f), m_unk0x08(0.0f), m_unk0x0c(0.0f), m_unk0x10(3.1415927f), m_unk0x14(12.566371f),
          m_unk0x18(0.0f), m_unk0x1c(3.1415927f)
    {
    }

    CString m_name;  // 0x00
    float m_unk0x04; // 0x04
    float m_unk0x08; // 0x08
    float m_unk0x0c; // 0x0c
    float m_unk0x10; // 0x10
    float m_unk0x14; // 0x14
    float m_unk0x18; // 0x18
    float m_unk0x1c; // 0x1c
};

// TEMPLATE: GRACHTEN 0x00433100
// ?clear@?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@QAEXXZ

// TEMPLATE: GRACHTEN 0x004331f0
// ?erase@?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@QAE?AViterator@12@V312@@Z

// The boat's loader (ReadBoatControl, call at 0x004316a5) calls insert; the
// exe keeps it out of line, see the holder in boatcontrol.cpp. name guessed
// TEMPLATE: GRACHTEN 0x00433160
// ?insert@?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@QAE?AViterator@12@V312@ABUCBoatControlAnim@@@Z

// The list's node allocator: the boat's constructor (0x00430be0, which inlines
// the list constructor) calls it for the sentinel node, with both default
// arguments pushed as zero; see the holder in boatcontrol.cpp. names guessed
// TEMPLATE: GRACHTEN 0x004331c0
// ?_Buynode@?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// The iterator's post-increment, which the boat's destructor (0x004311c0)
// calls; see the clear holder in boatcontrol.cpp. name guessed
// TEMPLATE: GRACHTEN 0x00433230
// ??Eiterator@?$list@UCBoatControlAnim@@V?$allocator@UCBoatControlAnim@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GRACHTEN 0x00433240
// ?_Construct@std@@YAXPAUCBoatControlAnim@@ABU2@@Z

// VTABLE: GRACHTEN 0x004ed19c
class CBoatControl : public CFloatingControl {
public:
    CBoatControl(const char* p_path, CController* p_controller); // 0x00430be0, names guessed
    // FUNCTION: GRACHTEN 0x004311a0
    // CBoatControl::`scalar deleting destructor'
    virtual ~CBoatControl();
    void VTable0x10(const MEHit& p_hit, const MEVector3& p_velocity); // vtable+0x10
    // One physics step: asks the controller every few steps, then pushes the
    // boat along and turns it upright. p_unk is the boat's
    // MEPhysicsNavigator. name guessed
    void VTable0x40(undefined4 p_unk); // vtable+0x40

    void SetController(CController* p_controller); // name guessed
    void FUN_00432b30(bool p_on);                   // notes the time it was switched on
    void SetUnk0xd0(CBoatControlUnk0xd0* p_unk);    // name guessed
    void UpdateJet();                               // name guessed: 0x00432b90, VTable0x08 runs it
    void UpdateWake();                              // name guessed: 0x00432d40, VTable0x08 runs it

    // The float at 0x124, read through an inline getter: the comparator at
    // 0x00403b80 pushes both values on the FPU stack (fld / fld / fcompp),
    // which is what a returned float does (docs/COMPILER.md). name guessed
    float GetUnk0x124() const { return m_unk0x124; }

    CController* m_controller;        // 0xc8, name guessed
    bool m_userControlled;            // 0xcc, name guessed: the controller is a CUserController
    undefined m_unk0xcd[0x03];        // 0xcd
    CBoatControlUnk0xd0* m_unk0xd0;   // 0xd0
    MEAudioSource* m_sound;           // 0xd4, name guessed: the save writes its name
    std::vector<MEAudioSource*> m_hardBumps; // 0xd8, name guessed
    std::vector<MEAudioSource*> m_softBumps; // 0xe8, name guessed
    MEAudioSource* m_scrape;          // 0xf8, name guessed
    float m_unk0xfc;                  // 0xfc, set to 0.1 while the boat scrapes
    MEAudioSource* m_turbo;           // 0x100, name guessed: Turboloop.wav
    MEVector3 m_unk0x104;             // 0x104, the boat's point tested against the water (VTable0x40)
    MEVector3 m_unk0x110;             // 0x110, the boat's point the engine pushes at (VTable0x40)
    float m_unk0x11c;                 // 0x11c, how far the steering turns the push
    float m_unk0x120;                 // 0x120
    float m_unk0x124;                 // 0x124, order key (0x00403b80), name guessed
    float m_unk0x128;                 // 0x128
    MERefPtr<MEParticleSystem> m_unk0x12c; // 0x12c, the engine's jet, in the world
    float m_unk0x130;                 // 0x130, the jet's 0xf0 when it was made
    MEVector3 m_unk0x134;             // 0x134
    MEVector3 m_unk0x140;             // 0x140
    // The CMissileTrail of the wake's two sides; the constructor builds the
    // pair as an array (`vector constructor iterator'). name guessed
    MERefPtr<MEControl> m_wake[2];    // 0x14c
    bool m_unk0x154;                  // 0x154, set by FUN_00432b30
    undefined m_unk0x155[0x03];       // 0x155
    unsigned int m_unk0x158;          // 0x158, the game time when m_unk0x154 went on
    float m_throttle;                 // 0x15c, name guessed: from the controller, -1 to 1
    float m_steering;                 // 0x160, name guessed: from the controller
    bool m_inWater;                   // 0x164, name guessed: the bow is below the water
    undefined m_unk0x165[0x03];       // 0x165
    float m_turboTime;                // 0x168, name guessed: CBoat (boat.h) names it too
    undefined4 m_unk0x16c;            // 0x16c
    float m_unk0x170;                 // 0x170, above 0 the boat is turned upright; -1 once it is
    bool m_unk0x174;                  // 0x174, the controller's fourth output
    bool m_unk0x175;                  // 0x175, the controller's third output
    undefined m_unk0x176[0x02];       // 0x176
    unsigned int m_unk0x178;          // 0x178, the game time when the boat was made
    int m_controlDelay;               // 0x17c, name guessed: steps since the controller was last asked
    std::list<CBoatControlAnim> m_anims; // 0x180, name guessed: one ANIM chunk each. The object is 0x18c: `new CBoatControl' at 0x00403621 pushes 0x18c
};

#endif // BOATCONTROL_H
