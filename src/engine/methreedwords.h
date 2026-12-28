/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// Three dwords passed by value to the camera controls' slots. Several menu
// functions build one as a local temporary through the out-of-line
// constructors at 0x00404520 and 0x00413490. Class and member names guessed.
//
// Open question: this may be the same class as MEVector3, with some
// constructors out of line in the original. The evidence so far:
// - CFloatingControl::Update (0x00441ee0) builds three floats inline and
//   passes them by value through the copy constructor 0x00419e20.
// - CLevelEditor zeroes the same member inline in 0x0042a450 and calls
//   0x00404520 for it in 0x0042a5a0; MEPivotFocusCam's constructor (0x0041e7d0)
//   and CWaterControl's (0x004553e0) zero such members inline too.
// - CUsePowerupBehaviour::UseTorpedo computes `velocity * 3 + position` with
//   both results built through 0x00413490, as a temporary: vector operators
//   that return through the out-of-line constructor.
// Tried without success: deeper inline nesting, out-of-class template members,
// inline bodies after the caller, and an inline operator+ here. /Ob0-style
// inline_depth(0) produces the calls but also un-inlines MEVector3's
// constructors, which the original keeps inline. Settling this touches shared
// headers: run the full regression check.

#ifndef METHREEDWORDS_H
#define METHREEDWORDS_H

#include "decomp.h"

class CThreeDwords { // SIZE 0x0c, name guessed
public:
    CThreeDwords();                                   // 0x00404520, name guessed
    CThreeDwords(float p_x, float p_y, float p_z);    // 0x00413490, name guessed
    CThreeDwords(const CThreeDwords& p_other);        // 0x00419e20

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

#endif // METHREEDWORDS_H
