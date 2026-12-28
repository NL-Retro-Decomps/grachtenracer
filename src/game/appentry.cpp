/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "grachtenapp.h"

#include <algorithm>
#include "advanceddlg.h"
#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/memixer.h"
#include "engine/audio/meaudio.h"
#include "gameinfo.h"
#include "module.h"
#include "objectlist.h"
#include "unknowns.h"

// FUNCTION: GRACHTEN 0x0040d540
CProfile::CProfile() : m_difficulty(1), m_rotateMap(1), m_extraHelp(1), m_useJoystick(0)
{
}

// A new profile: medium difficulty, the map rotates and the help is on.
// The name is cut to 15 characters by the caller.
// FUNCTION: GRACHTEN 0x0040d580
CProfile::CProfile(const char* p_name)
    : m_name(p_name), m_difficulty(1), m_rotateMap(1), m_extraHelp(1), m_useJoystick(0)
{
}

// True when the help text of p_name was shown before, or when the current
// profile has the extra help off.
// FUNCTION: GRACHTEN 0x0040d5f0
bool CProfile::KnowsHelp(const CString& p_name)
{
    if (!theApp.GetProfile()->m_extraHelp) {
        return true;
    }
    return std::find(m_list.begin(), m_list.end(), p_name) != m_list.end();
}
