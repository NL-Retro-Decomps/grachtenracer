/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mevector3.h"
#include "engine/metransform.h" // shared stream initialization in the geometry modules

// Bounce gives the second body the opposite impulse. This folds with
// unary minus at 0x00459d40 and leaves that copy in waterphysics.obj.
// name guessed
MEVector3 MEVector3::Negated() const
{
    return -*this;
}

// The draw list calls this out of line. It folds with operator- without
// moving the operator's own copy out of fixedcamera.obj. name guessed
MEVector3 MEVector3::Difference(const MEVector3& p_other) const
{
    return *this - p_other;
}

// name guessed: the twin MEVector2::operator/ at 0x0042c750 has the same
// shape; the callers pass the length they measured with 0x00423230 and fsqrt
// FUNCTION: GRACHTEN 0x004332e0
MEVector3 MEVector3::operator/(float p_divisor) const
{
    float scale = 1.0f / p_divisor;
    return MEVector3(m_x * scale, m_y * scale, m_z * scale);
}
