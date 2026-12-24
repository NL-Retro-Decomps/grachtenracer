#include "grachtenapp.h"

#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/meutil.h"
#include "gameinfo.h"
#include "screens.h"
#include "shuttercontrol.h"

// The port's version of src/game/grachtenapp.cpp: the application object with the
// settings and what the race asks of it. The screens, the menus and the original's
// start-up are not here yet; the functions that are do the same as there.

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
