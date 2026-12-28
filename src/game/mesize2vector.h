/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MESIZE2VECTOR_H
#define MESIZE2VECTOR_H

#include "hudstyle.h"

#include <vector>

// The map and sector point lists share the vector insert at 0x00448de0.
// Its copy loops call the two-dword _Construct at 0x004b13e0 out of line.
namespace std {
template<>
inline void allocator<MESize2>::construct(MESize2* p_dest, const MESize2& p_size)
{
#pragma inline_depth(0)
    _Construct(p_dest, p_size);
#pragma inline_depth()
}
}

// UpdateMapQuad's resize calls these out of line.
// TEMPLATE: GRACHTEN 0x00448dc0
// ?size@?$vector@UMESize2@@V?$allocator@UMESize2@@@std@@@std@@QBEIXZ

// TEMPLATE: GRACHTEN 0x00448de0
// ?insert@?$vector@UMESize2@@V?$allocator@UMESize2@@@std@@@std@@QAEXPAUMESize2@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00449050
// ?erase@?$vector@UMESize2@@V?$allocator@UMESize2@@@std@@@std@@QAEPAUMESize2@@PAU3@0@Z

#endif // MESIZE2VECTOR_H
