/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEIFFIDS_MEIFFID_H
#define MEIFFIDS_MEIFFID_H

#include "decomp.h"

#include <windows.h>
#include <mmsystem.h>

// The chunk-ID class for the copies of the ID list in this folder. The same
// class is also written out in engine/assets/meiffid.cpp and game/gameinfo.h. The
// class name is a guess.
class MEIffID {
public:
    MEIffID(unsigned long p_id) : m_id(p_id) {}

    unsigned long m_id; // 0x00
};

#endif // MEIFFIDS_MEIFFID_H
