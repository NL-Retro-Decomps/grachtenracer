#ifndef PROFILELIST_H
#define PROFILELIST_H

#include "grachtenapp.h"

// Each module records which hints the current profile has already seen.
// Keep this helper local to the modules. Adding it to grachtenapp.h changes
// register allocation in the track and championship menus. Names guessed.
inline void AddToList(CAppEntry* p_entry, const CString& p_name)
{
    bool known = p_entry->FUN_0040d5f0(p_name);
    if (!known) {
        p_entry->m_list.push_back(p_name);
    }
}

#endif
