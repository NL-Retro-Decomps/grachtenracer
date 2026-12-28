/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mereferencable.h"

#include "decomp.h"

DECOMP_SIZE_ASSERT(MEReferencable, 0x08)

// FUNCTION: GRACHTEN 0x00404530
int MEReferencable::ReleaseCount() // name guessed
{
    int count = --m_refCount;
    if (m_refCount == 0) {
        delete this;
    }
    return count;
}
