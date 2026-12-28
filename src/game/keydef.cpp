/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "gameinfo.h"

DECOMP_SIZE_ASSERT(CKeyDef, 0x10)

// Passing the allocator explicitly keeps the call in the block loader.
// FUNCTION: GRACHTEN 0x0048d010
CKeyDef::CKeyDef(const CKeyAllocator& p_allocator)
{
    m_allocator = p_allocator;
    m_first = NULL;
    m_last = NULL;
    m_end = NULL;
}
