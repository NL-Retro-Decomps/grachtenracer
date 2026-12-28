/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "menu.h"
#include "gameconfig.h"
#include "grachtenapp.h"
#include "sound.h"
#include "screens.h"

// FUNCTION: GRACHTEN 0x00406a40
CString COptionsMenu::GetName()
{
    return "OptionsMenu";
}

// FUNCTION: GRACHTEN 0x00406a70
undefined4 COptionsMenu::GetHelpTextId()
{
    return 0x2739;
}

// FUNCTION: GRACHTEN 0x00406a80
int COptionsMenu::GetBackChoice()
{
    return CHOICE_OPTIONS_BACK;
}

// The two volumes. Without these inline functions VC6 has budget left to
// inline one more vector size() in the last push_back below. names guessed
inline float GetMusicVolume()
{
    return theApp.m_config.m_audio.m_musicVolume;
}

inline float GetEffectsVolume()
{
    return theApp.m_config.m_audio.m_effectsVolume;
}

// The options, each with its current setting after the text: the profile's
// name, its difficulty, the controls, two switches of the profile, the CD
// and effects volumes in five steps, and the two entries that lead on.
// names guessed
// FUNCTION: GRACHTEN 0x0041cad0
void COptionsMenu::Open()
{
    CSimpleMenu::Open();

    CString profile = g_stringTable.GetString(10138); // name guessed
    if (theApp.GetProfile()) {
        profile += theApp.GetProfile()->m_name;
    }

    CString difficulty = g_stringTable.GetString(10139); // name guessed
    CString difficultyModel;                              // name guessed
    if (theApp.GetProfile()) {
        switch (theApp.GetProfile()->m_difficulty) {
        case 0:
            difficulty += g_stringTable.GetString(10152);
            difficultyModel = "Media/Menu/Options/Difficulty_Easy.meo";
            break;
        case 1:
            difficulty += g_stringTable.GetString(10153);
            difficultyModel = "Media/Menu/Options/Difficulty_Medium.meo";
            break;
        case 2:
            difficulty += g_stringTable.GetString(10154);
            difficultyModel = "Media/Menu/Options/Difficulty_Hard.meo";
            break;
        }
    }

    CString controls = g_stringTable.GetString(10140); // name guessed
    controls += theApp.UsesJoystick() ? g_stringTable.GetString(10157) : g_stringTable.GetString(10156);

    CString rotateMap = g_stringTable.GetString(10141); // name guessed
    rotateMap += g_stringTable.GetString(theApp.GetProfile()->m_rotateMap ? 2 : 3);

    CString extraHelp = g_stringTable.GetString(10142); // name guessed
    extraHelp += g_stringTable.GetString(theApp.GetProfile()->m_extraHelp ? 2 : 3);

    CString cdVolume = g_stringTable.GetString(10143); // name guessed
    CString cdModel;                                    // name guessed
    {
        float volume = GetMusicVolume(); // name guessed
        if (volume < 0.3f) {
            cdVolume += g_stringTable.GetString(10160);
            cdModel = "Media/Menu/Options/Sound_CD_Softest.meo";
        }
        else if (volume < 0.5f) {
            cdVolume += g_stringTable.GetString(10161);
            cdModel = "Media/Menu/Options/Sound_CD_Soft.meo";
        }
        else if (volume < 0.7f) {
            cdVolume += g_stringTable.GetString(10162);
            cdModel = "Media/Menu/Options/Sound_CD_Medium.meo";
        }
        else if (volume < 0.9f) {
            cdVolume += g_stringTable.GetString(10163);
            cdModel = "Media/Menu/Options/Sound_CD_Loud.meo";
        }
        else {
            cdVolume += g_stringTable.GetString(10164);
            cdModel = "Media/Menu/Options/Sound_CD_Loudest.meo";
        }
    }

    CString sfxVolume = g_stringTable.GetString(10144); // name guessed
    CString sfxModel;                                    // name guessed
    {
        float volume = GetEffectsVolume(); // name guessed
        if (volume < 0.3f) {
            sfxVolume += g_stringTable.GetString(10160);
            sfxModel = "Media/Menu/Options/Sound_SFX_Softest.meo";
        }
        else if (volume < 0.5f) {
            sfxVolume += g_stringTable.GetString(10161);
            sfxModel = "Media/Menu/Options/Sound_SFX_Soft.meo";
        }
        else if (volume < 0.7f) {
            sfxVolume += g_stringTable.GetString(10162);
            sfxModel = "Media/Menu/Options/Sound_SFX_Medium.meo";
        }
        else if (volume < 0.9f) {
            sfxVolume += g_stringTable.GetString(10163);
            sfxModel = "Media/Menu/Options/Sound_SFX_Loud.meo";
        }
        else {
            sfxVolume += g_stringTable.GetString(10164);
            sfxModel = "Media/Menu/Options/Sound_SFX_Loudest.meo";
        }
    }

    std::vector<CSimpleMenuEntry> entries; // name guessed
    entries.push_back(CSimpleMenuEntry(profile, true, "Media/Menu/Options/Profile.meo", CHOICE_PROFILE));
    entries.push_back(CSimpleMenuEntry(difficulty, true, difficultyModel, CHOICE_DIFFICULTY));
    entries.push_back(CSimpleMenuEntry(controls, true, "Media/Menu/Options/Controls.meo", CHOICE_CONTROLS));
    entries.push_back(CSimpleMenuEntry(rotateMap, true, "Media/Menu/Options/RotateMap.meo", CHOICE_ROTATE_MAP));
    entries.push_back(CSimpleMenuEntry(extraHelp, true, "Media/Menu/Options/ExtraHelp.meo", CHOICE_EXTRA_HELP));
    entries.push_back(CSimpleMenuEntry(cdVolume, true, cdModel, CHOICE_MUSIC_VOLUME));
    entries.push_back(CSimpleMenuEntry(sfxVolume, true, sfxModel, CHOICE_EFFECTS_VOLUME));
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10145), true, "Media/Menu/Options/Advanced.meo", CHOICE_ADVANCED));
    entries.push_back(CSimpleMenuEntry(g_stringTable.GetString(10146), true, "Media/Menu/Main/Exit.meo", CHOICE_OPTIONS_BACK));
    SetEntries(10137, entries);
}
