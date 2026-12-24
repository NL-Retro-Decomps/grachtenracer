#include "grachtenapp.h"

#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/meutil.h"
#include "gameinfo.h"
#include "objectlist.h"
#include "racemodule.h"
#include "screens.h"
#include "shuttercontrol.h"
#include "sound.h"

// The port's version of src/game/grachtenapp.cpp: the application object with the
// settings and what the race asks of it. The menus and the original's start-up are not here
// yet; the functions that are do the same as there.

undefined4 g_nextScreen = SCREEN_INTRO_MOVIE;

CGrachtenApp::CGrachtenApp()
    : m_screen(0), m_championship(NULL), m_track(NULL), m_character(NULL), m_module(NULL), m_highScores(), m_config(),
      m_active(true), m_freeMemory(0), m_menuMusic(NULL), m_loadTotal(0), m_loadStep(1.0f), m_savedVolume(1.0f),
      m_savedMuted(false), m_semaphore(NULL)
{
}

// Only for the log.
unsigned long CGrachtenApp::GetUsedMemory()
{
    return 0;
}

CGrachtenApp theApp;

CProfile* CGrachtenApp::GetProfile()
{
    if (m_config.m_profile >= 0 && m_config.m_profile < m_entries.size()) {
        return &m_entries[m_config.m_profile];
    }
    return NULL;
}

void CGrachtenApp::SelectProfile(const char* p_name)
{
    CString name = CString(p_name).Left(15);
    for (int i = 0; i < m_entries.size(); i++) {
        if (_stricmp(m_entries[i].m_name, name) == 0) {
            m_config.m_profile = i;
            return;
        }
    }

    m_entries.push_back(CProfile(name));
    m_config.m_profile = m_entries.size() - 1;
}

bool CGrachtenApp::IsChampionshipUnlocked(CChampionshipInfo* p_championship)
{
    CProfile* pEntry;
    if (m_config.m_profile >= 0 && m_config.m_profile < m_entries.size()) {
        pEntry = &m_entries[m_config.m_profile];
    }
    else {
        pEntry = NULL;
    }

    CGameInfo* pGameInfo = GetGameInfo();
    if (pEntry == NULL || pGameInfo == NULL) {
        return false;
    }

    int nIndex = pGameInfo->FindChampionshipByName(pEntry->m_championship);
    int nFound = pGameInfo->FindChampionship(p_championship);
    return nFound == 0 || nFound <= nIndex + 1;
}

bool CGrachtenApp::IsCharacterUnlocked(CCharacterInfo* p_character)
{
    CProfile* pEntry;
    if (m_config.m_profile >= 0 && m_config.m_profile < m_entries.size()) {
        pEntry = &m_entries[m_config.m_profile];
    }
    else {
        pEntry = NULL;
    }

    CGameInfo* pGameInfo = GetGameInfo();
    if (pEntry == NULL || pGameInfo == NULL) {
        return false;
    }

    std::vector<CChampionshipInfo*>& rBlocks =
        pGameInfo->GetChampionships();
    int nIndex = pGameInfo->FindChampionshipByName(pEntry->m_championship);
    if (nIndex >= 0 && rBlocks.begin() != NULL
            && nIndex < rBlocks.size()) {
        return rBlocks[nIndex]->IsCharacterUnlocked(p_character);
    }

    return pGameInfo->IsCharacterUnlocked(p_character);
}

void CGrachtenApp::ChooseRacers(bool p_opponents)
{
    g_objectList.DropEntries();
    if (m_character != NULL) {
        g_objectList.AddEntry(1, m_character);
    }

    if (p_opponents) {
        CObjectEntry* pFirst = g_objectList.m_block.m_first;
        for (unsigned long i = 0; i < m_championship->GetCharacters().size(); i++) {
            if (pFirst != NULL
                    && (unsigned long) (g_objectList.m_block.m_last - pFirst) >= 6) {
                break;
            }
            if (m_character == NULL
                    || m_championship->GetCharacters()[i] != pFirst->m_character) {
                g_objectList.AddEntry(2, m_championship->GetCharacters()[i]);
                pFirst = g_objectList.m_block.m_first;
            }
        }
    }
}

// The picture that is there while a track loads, with its name.
void CGrachtenApp::MakeLoadShutter(bool p_unk1, bool p_unk2)
{
    CShutterControl* shutter = new CShutterControl();
    m_loadShutter = shutter;
    shutter->FUN_0044f330(p_unk1);
    shutter->FUN_0044f360(p_unk2);
    shutter->m_unk0xa8 = true;
    shutter->m_unk0xac = 0.0f;
    m_loadTotal = 0.0f;
    m_loadStep = 1.0f;
    CString text = m_championship ? m_championship->m_info.m_name : CString("");
    if (m_track) {
        text += CString(", ") + g_stringTable.GetString(10008) + ": " + m_track->m_name;
    }
    shutter->SetText(text);
}

// Of the screens, only the race is here so far.
void CGrachtenApp::OpenScreen(int p_screen)
{
    if (m_module) {
        m_module->Close();
    }
    delete m_module;
    m_module = NULL;
    m_screen = p_screen;
    if (p_screen == SCREEN_QUICK_RACE) {
        MakeLoadShutter(true, false);
        g_objectList.SetSources(m_track);
        m_loadShutter = NULL;
        m_module = new CRaceModule;
    }
    MEClearInput();
    if (m_module) {
        m_module->Open();
    }
}

void ShowLoadProgress(float p_progress)
{
    if (theApp.m_loadShutter.m_ptr) {
        ((CShutterControl*) theApp.m_loadShutter.m_ptr)->m_unk0xac = theApp.m_loadStep * p_progress + theApp.m_loadTotal;
        ((CShutterControl*) theApp.m_loadShutter.m_ptr)->VTable0x08();
        g_3dAPI->BeginScene();
        ((CShutterControl*) theApp.m_loadShutter.m_ptr)->VTable0x0c();
        g_3dAPI->EndScene();
        g_3dAPI->Flip();
    }
}

bool CGrachtenApp::HasJoystick()
{
    return g_joystick && g_joystick->m_available;
}

bool CGrachtenApp::UsesJoystick()
{
    return m_config.m_profile >= 0 && m_config.m_profile < m_entries.size()
            && &m_entries[m_config.m_profile] != NULL
            && (m_config.m_profile < m_entries.size()
                ? &m_entries[m_config.m_profile] : NULL)->m_useJoystick
            && HasJoystick();
}
