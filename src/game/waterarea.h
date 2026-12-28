/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef WATERAREA_H
#define WATERAREA_H

#include "decomp.h"
#include "engine/me3dapi.h" // MEVector2
#include "engine/mecontrol.h"
#include "engine/meactuator.h"

// A plain class (no vtable, so no RTTI name) whose functions sit just before
// CWaterActuator's (0x00458c50 to 0x00459380). The level editor sets its
// position, size and a third value, and each setter rebuilds it through
// PlaceBuoys, which works with MEVector2 sums and holds two controls at
// 0x1c and 0x20. Everything here is a guess.
class CWaterArea { // name guessed, SIZE 0x24
public:
    CWaterArea() : m_position(0.0f, 0.0f), m_size(0.0f, 0.0f) {} // inlined into the item list loader (0x00411d30)
    CWaterArea(const MEVector2& p_position, const MEVector2& p_size, float p_width); // 0x00458990, name guessed
    void SetPosition(const MEVector2& p_position); // 0x00427ec0, name guessed
    void SetSize(const MEVector2& p_size);         // 0x00427ee0, name guessed
    float GetWidth() const;                        // 0x00427f00, name guessed
    void SetWidth(float p_width);                  // 0x00427f10
    ~CWaterArea();                                 // 0x00411910
    void CreateBuoys(bool p_finish);               // 0x00458c50, name guessed: the finish line gets two finish buoys
    void Destroy();                                // 0x00459180, name guessed: the destructor at 0x00411910 runs it first
    void PlaceBuoys();                           // puts the controls and the springs at the two sides
    bool Crosses(const MEVector2& p_from, const MEVector2& p_to); // name guessed: the line through the area, within its width
    bool Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick); // 0x00459380, name guessed

    MEVector2 m_position;                      // 0x00, name guessed
    MEVector2 m_size;                          // 0x08, name guessed
    float m_width;                             // 0x10, how far the sides are apart, across m_size
    MERefPtr<MESpringActuator> m_firstSpring;  // 0x14, its first end follows the control at 0x1c
    MERefPtr<MESpringActuator> m_secondSpring; // 0x18, and this one's the control at 0x20
    MERefPtr<MEControl> m_firstBuoy;           // 0x1c, made by PlaceBuoys
    MERefPtr<MEControl> m_secondBuoy;          // 0x20, made by PlaceBuoys
};

// The editor calls this copy when removing a waypoint.
// SYNTHETIC: GRACHTEN 0x00428060
// CWaterArea::`scalar deleting destructor'

// The water's actuator; the RTTI names it. Its functions sit just after
// CWaterArea's (Apply is 0x00459420, in waterphysics.cpp). The
// scenery's constructors make one each (0x0040e470) and 0x0040eae0 hands
// it to AddObserver. name guessed
// VTABLE: GRACHTEN 0x004ec974
class CWaterActuator : public MEActuator { // SIZE 0x08, name guessed
public:
    void Apply(MEPhysicsNavigator* p_navigator); // vtable+0x04, name guessed: lifts and slows the boat
};

#endif // WATERAREA_H
