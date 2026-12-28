/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PROFILELIST_H
#define PROFILELIST_H

#include "grachtenapp.h"

// Each module records which hints the current profile has already seen.
// Keep this helper local to the modules. Adding it to grachtenapp.h changes
// register allocation in the track and championship menus.
inline void AddToList(CProfile* p_entry, const CString& p_name)
{
    bool known = p_entry->KnowsHelp(p_name);
    if (!known) {
        p_entry->m_list.push_back(p_name);
    }
}

#endif
