/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MESPLINENAVIGATOR_H
#define MESPLINENAVIGATOR_H

#include "decomp.h"
#include "engine/menavigator.h"
#include "engine/mespline.h"

// Moves its control along a spline: values 0 to 2 are the position, 3 to 5
// the rotation angles. Only its own source file uses it, so it has its own
// header. The members come from Update and the constructor; names guessed
// VTABLE: GRACHTEN 0x004ee6f4
// SIZE 0x3c
class MESplineNavigator : public MENavigator {
public:
    MESplineNavigator(MEControl* p_control, const char* p_name); // p_name: the spline file, may be NULL, name guessed
    // The compiler writes the destructor: the spline's values and keys, then
    // MENavigator's. It sets no vtable of its own, as the exe's has it.
    // SYNTHETIC: GRACHTEN 0x004802a0
    // MESplineNavigator::~MESplineNavigator

    // SYNTHETIC: GRACHTEN 0x004801d0
    // MESplineNavigator::`scalar deleting destructor'
    void Update(); // vtable+0x04

    int m_speed;       // 0x0c, name guessed: starts at 1, times the frame time
    MESpline m_spline; // 0x10, name guessed
    float m_time;      // 0x34, name guessed: where on the spline it is
    bool m_loop;       // 0x38, name guessed: starts on
    bool m_active;     // 0x39, name guessed: starts on
    undefined m_unk0x3a[0x02]; // 0x3a
};

#endif // MESPLINENAVIGATOR_H
