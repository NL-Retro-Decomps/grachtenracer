/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"
#include "grachtenapp.h" // theApp.m_config
#include "gameconfig.h"
#include "sound.h"
#include "screens.h"

// FUNCTION: GRACHTEN 0x00406b80
CString CSoundVolumeMenu::GetName()
{
    return "SoundVolumeMenu";
}

// FUNCTION: GRACHTEN 0x00406bb0
undefined4 CSoundVolumeMenu::GetHelpTextId()
{
    return 0x2741;
}

// FUNCTION: GRACHTEN 0x00406bc0
int CSoundVolumeMenu::GetBackChoice()
{
    return CHOICE_VOLUME_BACK;
}

// The two volumes, as in optionsmenu.cpp. names guessed
inline float GetMusicVolume()
{
    return theApp.m_config.m_audio.m_musicVolume;
}

inline float GetEffectsVolume()
{
    return theApp.m_config.m_audio.m_effectsVolume;
}

// The entry of the five nearest to a volume. name guessed
inline int GetVolumeItem(float p_volume)
{
    if (p_volume < 0.3f) {
        return 0;
    }
    else if (p_volume < 0.5f) {
        return 1;
    }
    else if (p_volume < 0.7f) {
        return 2;
    }
    else if (p_volume < 0.9f) {
        return 3;
    }
    else {
        return 4;
    }
}

// The five volumes, from softest to loudest, with the item nearest the
// current volume chosen. names guessed
// The original calls insert(P, x) (0x0041e0e0) for the first three entries
// and inlines it for the last two: the inline budget. The volume getters and
// GetVolumeItem add the inline calls after the entries that bring the share
// of the second and third push_back below insert's size.
// FUNCTION: GRACHTEN 0x0041ddc0
void CSoundVolumeMenu::Open()
{
    CSimpleMenu::Open();
    std::vector<CSimpleMenuEntry> entries; // name guessed
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10160),
        true,
        m_cdMusic ? "Media/Menu/Options/Sound_CD_Softest.meo" : "Media/Menu/Options/Sound_SFX_Softest.meo",
        CHOICE_VOLUME_20
    ));
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10161),
        true,
        m_cdMusic ? "Media/Menu/Options/Sound_CD_Soft.meo" : "Media/Menu/Options/Sound_SFX_Soft.meo",
        CHOICE_VOLUME_40
    ));
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10162),
        true,
        m_cdMusic ? "Media/Menu/Options/Sound_CD_Medium.meo" : "Media/Menu/Options/Sound_SFX_Medium.meo",
        CHOICE_VOLUME_60
    ));
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10163),
        true,
        m_cdMusic ? "Media/Menu/Options/Sound_CD_Loud.meo" : "Media/Menu/Options/Sound_SFX_Loud.meo",
        CHOICE_VOLUME_80
    ));
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10164),
        true,
        m_cdMusic ? "Media/Menu/Options/Sound_CD_Loudest.meo" : "Media/Menu/Options/Sound_SFX_Loudest.meo",
        CHOICE_VOLUME_100
    ));
    SetEntries(m_cdMusic ? 10158 : 10159, entries);

    float volume = m_cdMusic ? GetMusicVolume() : GetEffectsVolume(); // name guessed
    int item = GetVolumeItem(volume);        // name guessed
    C3DMenuControl* control = m_menu;
    control->m_index = item;
    control->ShowItem(control->GetCurrentItem(), false);
}
