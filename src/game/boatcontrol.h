#ifndef BOATCONTROL_H
#define BOATCONTROL_H

#include "engine/mecontrol.h"

class CController;
class ME3DAudioSource;

// The class chain comes from the RTTI. Only what decompiled code uses is
// declared.

// VTABLE: GRACHTEN 0x004ed574
// SIZE 0xc8
class CFloatingControl : public MEModelControl {
public:
    CFloatingControl();
    static void CreateSplash(const METransform& p_matrix, const CThreeDwords& p_offset); // name guessed: the game module calls it
    // FUNCTION: GRACHTEN 0x00441da0
    // CFloatingControl::`scalar deleting destructor'
    virtual ~CFloatingControl();

    undefined4 m_unk0xb8;           // 0xb8
    ME3DAudioSource* m_splash;      // 0xbc, name guessed: Splash.wav
    ME3DAudioSource* m_bigSplash;   // 0xc0, name guessed: SplashBig.wav
    undefined4 m_unk0xc4;           // 0xc4
};

// Held by CBoatControl at 0xd0. Class name not known yet. name guessed
struct CBoatControlUnk0xd0 {
    undefined m_unk0x00[0x08]; // 0x00
    undefined4 m_unk0x08;      // 0x08
};

// GLOBAL: GRACHTEN 0x0050dcc0
// ??_R0?AVCBoatControl@@@8

// VTABLE: GRACHTEN 0x004ed19c
class CBoatControl : public CFloatingControl {
public:
    CBoatControl(undefined4 p_a, CController* p_b); // not decompiled yet, the second is the controller (0x00403520)
    // FUNCTION: GRACHTEN 0x004311a0
    // CBoatControl::`scalar deleting destructor'
    virtual ~CBoatControl();

    void SetController(CController* p_controller); // name guessed
    void FUN_00432b30(bool p_on);                   // notes the time it was switched on

    // The float at 0x124, read through an inline getter: the comparator at
    // 0x00403b80 pushes both values on the FPU stack (fld / fld / fcompp),
    // which is what a returned float does (docs/COMPILER.md). name guessed
    float GetUnk0x124() const { return m_unk0x124; }

    CController* m_controller;        // 0xc8, name guessed
    bool m_userControlled;            // 0xcc, name guessed: the controller is a CUserController
    undefined m_unk0xcd[0x03];        // 0xcd
    CBoatControlUnk0xd0* m_unk0xd0;   // 0xd0
    undefined m_unk0xd4[0x50];        // 0xd4
    float m_unk0x124;                 // 0x124, order key (0x00403b80), name guessed
    undefined m_unk0x128[0x2c];       // 0x128
    bool m_unk0x154;                  // 0x154, set by FUN_00432b30
    undefined m_unk0x155[0x03];       // 0x155
    unsigned int m_unk0x158;          // 0x158, the game time when m_unk0x154 went on
    undefined m_unk0x15c[0x30];       // 0x15c, the object is 0x18c: `new CBoatControl' at 0x00403621 pushes 0x18c
};

#endif // BOATCONTROL_H
