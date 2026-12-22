#ifndef PICKUP_H
#define PICKUP_H

#include "decomp.h"
#include "boat.h" // CBoat

// VTABLE: GRACHTEN 0x004ecf98
// SIZE 0x0c
class CPickUp {
public:
    CPickUp(int p_unk0x08);
    virtual ~CPickUp() {}                                    // vtable+0x00
    virtual void VTable0x04() = 0;                           // vtable+0x04
    virtual bool IsUsedUp() const { return m_count <= 0; }  // vtable+0x08
    virtual void Use(CBoat* p_boat) = 0;                     // vtable+0x0c

    int m_count;         // 0x04
    int m_unk0x08;       // 0x08, name guessed: kind of power-up (0 to 4)
};

// The turbo, jump and missile constructors are inline: CPickUpControl's
// Collect (0x00464170) inlines them, and the out-of-line copies are the ones
// the editor's slot 0x14 (0x004247f0) calls; a holder in game/pickup.cpp keeps
// those in the build until that is decompiled.

// VTABLE: GRACHTEN 0x004ecf84
// SIZE 0x0c
class CTurboPickUp : public CPickUp {
public:
    // FUNCTION: GRACHTEN 0x00427f20
    CTurboPickUp() : CPickUp(0) {}
    virtual void VTable0x04();           // vtable+0x04
    virtual void Use(CBoat* p_boat);     // vtable+0x0c
};

// VTABLE: GRACHTEN 0x004ecfac
class CJumpPickUp : public CPickUp {
public:
    // FUNCTION: GRACHTEN 0x00427f70
    CJumpPickUp() : CPickUp(4) {}
    virtual void VTable0x04(); // vtable+0x04
    virtual void Use(CBoat* p_boat); // vtable+0x0c
};

// VTABLE: GRACHTEN 0x004ee24c
class CMinePickUp : public CPickUp {
public:
    CMinePickUp();
    virtual void VTable0x04(); // vtable+0x04
    virtual void Use(CBoat* p_boat); // vtable+0x0c
};

// VTABLE: GRACHTEN 0x004ecfc0
class CMissilePickUp : public CPickUp {
public:
    // FUNCTION: GRACHTEN 0x00427f90
    CMissilePickUp() : CPickUp(2) {}
    virtual void VTable0x04(); // vtable+0x04
    virtual void Use(CBoat* p_boat); // vtable+0x0c
};

// VTABLE: GRACHTEN 0x004ee370
class CTorpedoPickUp : public CPickUp {
public:
    CTorpedoPickUp();
    virtual void VTable0x04(); // vtable+0x04
    virtual void Use(CBoat* p_boat); // vtable+0x0c
};

// FUNCTION: GRACHTEN 0x00427f40
// CPickUp::IsUsedUp

// SYNTHETIC: GRACHTEN 0x00427f50
// CPickUp::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x00462da0
// CTurboPickUp::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x00464b80
// CTurboPickUp::~CTurboPickUp

#endif // PICKUP_H
