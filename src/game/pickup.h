/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PICKUP_H
#define PICKUP_H

#include "decomp.h"
#include "boat.h" // CBoat

// VTABLE: GRACHTEN 0x004ecf98
// SIZE 0x0c
class CPickUp {
public:
    CPickUp(int p_type);
    virtual ~CPickUp() {}                                    // vtable+0x00
    // Looks the name up in the string table and does nothing with it.
    virtual void LoadName() = 0; // vtable+0x04
    virtual bool IsUsedUp() const { return m_count <= 0; }  // vtable+0x08
    virtual void Use(CBoat* p_boat) = 0;                     // vtable+0x0c

    int m_count; // 0x04
    int m_type;  // 0x08, 0 turbo, 1 torpedo, 2 missile, 3 mine, 4 jump
};

// VTABLE: GRACHTEN 0x004ecf84
// SIZE 0x0c
class CTurboPickUp : public CPickUp {
public:
    CTurboPickUp();
    virtual void LoadName();         // vtable+0x04
    virtual void Use(CBoat* p_boat); // vtable+0x0c
};

// VTABLE: GRACHTEN 0x004ecfac
class CJumpPickUp : public CPickUp {
public:
    CJumpPickUp();
    virtual void LoadName();         // vtable+0x04
    virtual void Use(CBoat* p_boat); // vtable+0x0c
};

// VTABLE: GRACHTEN 0x004ee24c
class CMinePickUp : public CPickUp {
public:
    CMinePickUp();
    virtual void LoadName();         // vtable+0x04
    virtual void Use(CBoat* p_boat); // vtable+0x0c
};

// VTABLE: GRACHTEN 0x004ecfc0
class CMissilePickUp : public CPickUp {
public:
    CMissilePickUp();
    virtual void LoadName();         // vtable+0x04
    virtual void Use(CBoat* p_boat); // vtable+0x0c
};

// VTABLE: GRACHTEN 0x004ee370
class CTorpedoPickUp : public CPickUp {
public:
    CTorpedoPickUp();
    virtual void LoadName();         // vtable+0x04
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
