#include "menu.h"
#include "grachtenapp.h" // theApp.m_config
#include "gameconfig.h"
#include "sound.h"

// FUNCTION: GRACHTEN 0x00406b80
CString CSoundVolumeMenu::VTable0x18()
{
    return "SoundVolumeMenu";
}

// FUNCTION: GRACHTEN 0x00406bb0
undefined4 CSoundVolumeMenu::VTable0x1c()
{
    return 0x2741;
}

// FUNCTION: GRACHTEN 0x00406bc0
int CSoundVolumeMenu::VTable0x24()
{
    return 0x95;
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
void CSoundVolumeMenu::VTable0x0c()
{
    CSimpleMenu::VTable0x0c();
    std::vector<CSimpleMenuEntry> entries; // name guessed
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10160),
        true,
        m_unk0x9c ? "Media/Menu/Options/Sound_CD_Softest.meo" : "Media/Menu/Options/Sound_SFX_Softest.meo",
        0x90
    ));
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10161),
        true,
        m_unk0x9c ? "Media/Menu/Options/Sound_CD_Soft.meo" : "Media/Menu/Options/Sound_SFX_Soft.meo",
        0x91
    ));
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10162),
        true,
        m_unk0x9c ? "Media/Menu/Options/Sound_CD_Medium.meo" : "Media/Menu/Options/Sound_SFX_Medium.meo",
        0x92
    ));
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10163),
        true,
        m_unk0x9c ? "Media/Menu/Options/Sound_CD_Loud.meo" : "Media/Menu/Options/Sound_SFX_Loud.meo",
        0x93
    ));
    entries.push_back(CSimpleMenuEntry(
        g_stringTable.GetString(10164),
        true,
        m_unk0x9c ? "Media/Menu/Options/Sound_CD_Loudest.meo" : "Media/Menu/Options/Sound_SFX_Loudest.meo",
        0x94
    ));
    SetEntries(m_unk0x9c ? 10158 : 10159, entries);

    float volume = m_unk0x9c ? GetMusicVolume() : GetEffectsVolume(); // name guessed
    int item = GetVolumeItem(volume);        // name guessed
    CMenuModuleUnk0x18* control = m_unk0x18; // name guessed
    control->m_unk0x24 = item;
    control->VTable0x00(control->GetCurrentItem(), false);
}
