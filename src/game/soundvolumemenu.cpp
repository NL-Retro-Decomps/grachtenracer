#include "menu.h"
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

// The real class declares no destructor: 0x00406bf0 is VC6's implicit body, the
// 135 bytes of CSimpleMenu's entry-table cleanup (0x0041d750) inlined and with
// no vtable store. Leaving ~CSoundVolumeMenu out of the class gives exactly
// those bytes, but VC6 then drops CSoundVolumeMenu's vtable (0x004ec654) and
// its scalar deleting destructor (0x00406bd0) from the build, because nothing
// here refers to them. This waits for the code that builds the menu.
// STUB: GRACHTEN 0x00406bf0
CSoundVolumeMenu::~CSoundVolumeMenu()
{
    // TODO
}

// The five volumes, from softest to loudest, with the item nearest the
// current volume chosen. names guessed
// 96.77%: the original calls insert(P, x) (0x0041e0e0) for the first three
// entries and inlines it for the last two; ours calls it for the first entry
// only. Moving the function to simplemenu.cpp did not change that.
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

    float volume = m_unk0x9c ? g_gameConfig.m_audio.m_unk0x08 : g_gameConfig.m_audio.m_unk0x0c; // name guessed
    int item; // name guessed
    if (volume < 0.3f) {
        item = 0;
    }
    else if (volume < 0.5f) {
        item = 1;
    }
    else if (volume < 0.7f) {
        item = 2;
    }
    else if (volume < 0.9f) {
        item = 3;
    }
    else {
        item = 4;
    }
    CMenuModuleUnk0x18* control = m_unk0x18; // name guessed
    control->m_unk0x24 = item;
    control->VTable0x00(control->GetCurrentItem(), false);
}
