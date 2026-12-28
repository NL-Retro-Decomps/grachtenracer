/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "grachtenapp.h"

#include <SDL3/SDL.h>

#include "awardmodule.h"
#include "demomodule.h"
#include "enhancedmenu.h"
#include "engine/audio/meaudio.h"
#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/memath.h"
#include "engine/mematerial.h"
#include "engine/memixer.h"
#include "engine/meutil.h"
#include "files.h"
#include "gameinfo.h"
#include "appfile.h"
#include "menu.h"
#include "moviemodule.h"
#include "objectlist.h"
#include "racemodule.h"
#include "screens.h"
#include "shuttercontrol.h"
#include "sound.h"
#include "unknowns.h"

#include <mbstring.h>

// The port's version of src/game/grachtenapp.cpp: the application object, without
// MFC. main.cpp does what the original does with Windows; which screen follows which
// is the same as there.

extern undefined4 g_skipTextureLevels; // engine/mematerial.cpp
void ClearMenuHistory();               // menumodule.cpp
void ReadHighScores(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CHighScores* p_list);
void WriteHighScores(MEIFFOStream* p_writer, CHighScores* p_list);
void ReadProfileEntry(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CProfile& p_entry);
bool SaveProfiles(const char* p_path, bool p_binary, std::vector<CProfile>* p_list);

// The app's copy of the IDs in game/meiffid.cpp.
extern MEIffID g_appIdHIGH;
extern MEIffID g_appIdLIST;
extern MEIffID g_appIdPLYR;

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

static void LoadHighScores(const char* p_path, CHighScores& p_scores)
{
    MEIFFReader reader(p_path);
    if (!reader.m_ok) {
        return;
    }
    MEIFFReadChunk root(reader);
    if (root.m_id.m_id != g_appIdHIGH.m_id) {
        MEDebugPrint("ERROR: %s has no high scores in it.\n", p_path);
        return;
    }
    ReadHighScores(reader, root, &p_scores);
}

static void LoadProfiles(const char* p_path, std::vector<CProfile>& p_entries)
{
    p_entries.clear();
    MEIFFReader reader(p_path);
    if (!reader.m_ok) {
        return;
    }
    MEIFFReadChunk root(reader);
    if (root.m_id.m_id != g_appIdLIST.m_id) {
        MEDebugPrint("ERROR: %s has no profiles in it.\n", p_path);
        return;
    }
    while (root.NextChunk()) {
        MEIFFReadChunk chunk(reader);
        CProfile entry;
        ReadProfileEntry(reader, chunk, entry);
        if (chunk.m_id.m_id != g_appIdPLYR.m_id) {
            MEDebugPrint("ERROR: %s has something else than a profile in it.\n", p_path);
            return;
        }
        p_entries.push_back(entry);
        chunk.Close();
    }
}

// The settings, the high scores and the profiles, in the original's three files.
BOOL CGrachtenApp::InitInstance()
{
    LoadHighScores("\\highscore.iff", m_highScores);
    LoadProfiles("\\profile.iff", m_entries);
    m_config.SetDefaults();
    m_config.SetTextureDetail(2); // the original starts with 1, for the video cards of 2000
    // Only what the port's menus can change, and whether to skip the videos. The rest is about the computer, and the file
    // may be the original's, with what was best for one of 2000.
    CGameConfig saved;
    if (saved.Load("\\GrachtenRacer.cfg")) {
        m_config.m_profile = saved.m_profile;
        m_config.m_audio.m_musicVolume = saved.m_audio.m_musicVolume;
        m_config.m_audio.m_effectsVolume = saved.m_audio.m_effectsVolume;
        m_config.m_skipVideos = saved.m_skipVideos;
    }
    ChooseFirstProfile();
    return TRUE;
}

// The original does this only at the end. gameshow.cpp also does it at the main menu, so
// that a crash costs one race at most.
void SaveGame()
{
    if (!PortHasSaveFolder()) {
        return;
    }
    // First under another name: a crash must not leave half a file.
    const char* temporary = "\\saving.tmp";
    bool ok = theApp.m_config.Save(temporary) && PortReplaceFile(temporary, "\\GrachtenRacer.cfg");
    if (!theApp.m_highScores.m_items.empty()) {
        theApp.m_highScores.Sort();
        bool written;
        {
            MEIFFOStream writer(temporary, false);
            WriteHighScores(&writer, &theApp.m_highScores);
            writer.flush();
            written = writer.good();
        }
        ok = written && PortReplaceFile(temporary, "\\highscore.iff") && ok;
    }
    if (!theApp.m_entries.empty()) {
        ok = SaveProfiles(temporary, false, &theApp.m_entries) && PortReplaceFile(temporary, "\\profile.iff") && ok;
    }
    if (!ok) {
        MEDebugPrint("ERROR: the settings, profiles or high scores could not be saved.\n");
    }
}

// The original takes the name that the installer asked for.
void CGrachtenApp::ChooseFirstProfile()
{
    if (!GetProfile()) {
        SelectProfile(g_stringTable.GetString(10148));
    }
}

// The menu music, what is chosen in the menus at first, and the first screen. The
// renderer and the sound are there already.
bool CGrachtenApp::Start()
{
    g_skipTextureLevels = 2 - m_config.GetTextureDetail();
    g_audioManager->SetVolume(m_config.m_audio.m_effectsVolume);
    MESetVolume(2, m_config.m_audio.m_musicVolume);
    m_menuMusic = g_audioManager->GetStereoSource("Media\\Menu\\MenuMusicLoop.wav", NULL, true);
    CGameInfo* info = GetGameInfo();
    m_championship = info->GetFirstChampionship();
    m_track = info->GetFirstTrack();
    m_character = info->GetFirstCharacter();
    OpenScreen(g_nextScreen);
    g_nextScreen = SCREEN_MAIN_MENU;
    return true;
}

int CGrachtenApp::ExitInstance()
{
    OpenScreen(SCREEN_NONE);
    g_objectList.Reset();
    delete m_menuMusic;
    m_menuMusic = NULL;
    SaveGame();
    ClearMenuHistory();
    return 0;
}

void CGrachtenApp::SetActive(bool p_active)
{
    if (m_module) {
        m_module->OnActivate(p_active);
    }
    m_active = p_active;
}

bool CGrachtenApp::TryClose()
{
    if (m_module && !m_module->CanClose()) {
        return false;
    }
    OpenScreen(SCREEN_NONE);
    return true;
}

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
void CGrachtenApp::MakeLoadShutter(bool p_showTexts, bool p_secretLevel)
{
    CShutterControl* shutter = new CShutterControl();
    m_loadShutter = shutter;
    shutter->ShowTexts(p_showTexts);
    shutter->ShowSecretLevel(p_secretLevel);
    shutter->m_showsBoat = true;
    shutter->m_progress = 0.0f;
    m_loadTotal = 0.0f;
    m_loadStep = 1.0f;
    CString text = m_championship ? m_championship->m_info.m_name : CString("");
    if (m_track) {
        text += CString(", ") + g_stringTable.GetString(10008) + ": " + m_track->m_name;
    }
    shutter->SetText(text);
}

// Inline in the original's file too.
inline COptionsMenu::COptionsMenu() {}
inline CProfileMenu::CProfileMenu() {}
inline CDifficultyMenu::CDifficultyMenu() {}
inline CControlsMenu::CControlsMenu() {}
inline CSoundVolumeMenu::CSoundVolumeMenu(bool p_cdMusic) : m_cdMusic(p_cdMusic) {}

// The level editor isn't in the port; no menu of the game opens it.
static CModule* MakeModule(int p_screen)
{
    switch (p_screen) {
    case SCREEN_MAIN_MENU:
        return new CMainMenu;
    case SCREEN_CHAMPIONSHIP_MENU:
    case SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU:
        return new CChampionshipMenu;
    case SCREEN_QUICK_RACE_TRACK_MENU:
    case SCREEN_SIGHTSEEING_TRACK_MENU:
    case SCREEN_EASTER_EGG_TRACK_MENU:
        return new CTrackMenu;
    case SCREEN_CHAMPIONSHIP_CHARACTER_MENU:
    case SCREEN_QUICK_RACE_CHARACTER_MENU:
    case SCREEN_SIGHTSEEING_CHARACTER_MENU:
    case SCREEN_EASTER_EGG_CHARACTER_MENU:
        return new CCharacterMenu;
    case SCREEN_CHAMPIONSHIP_RACE:
        return new CChampionshipRaceModule;
    case SCREEN_QUICK_RACE:
    case SCREEN_EASTER_EGG_RACE:
        return new CRaceModule;
    case SCREEN_SIGHTSEEING:
        return new CGameModule;
    case SCREEN_AWARD:
        return new CAwardModule;
    case SCREEN_STATIC_CREDITS:
        return new CStaticCreditsModule;
    case SCREEN_CREDITS:
        return new CCreditsModule;
    case SCREEN_HIGH_SCORES:
        return new CHighScoreModule;
    case SCREEN_DEMO: {
        CDemoModule* demo = new CDemoModule;
        demo->m_duration = 300000; // five minutes, then the next one
        return demo;
    }
    case SCREEN_INTRO_MOVIE:
        return new CMovieModule("Media/Movies/Intro.mpg");
    case SCREEN_WINNER_MOVIE:
        return new CMovieModule("Media/Movies/Winner.mpg");
    case SCREEN_OPTIONS_MENU:
        return new COptionsMenu;
    case SCREEN_PROFILE_MENU:
        return new CProfileMenu;
    case SCREEN_NEW_PROFILE_MENU:
        return new CNewProfileMenu;
    case SCREEN_DIFFICULTY_MENU:
        return new CDifficultyMenu;
    case SCREEN_CONTROLS_MENU:
        return new CControlsMenu;
    case SCREEN_MUSIC_VOLUME_MENU:
        return new CSoundVolumeMenu(true);
    case SCREEN_EFFECTS_VOLUME_MENU:
        return new CSoundVolumeMenu(false);
    case SCREEN_ENHANCED_MENU:
        return new CEnhancedMenu;
    }
    return NULL;
}

static void StopMenuMusic()
{
    if (theApp.m_menuMusic) {
        theApp.m_menuMusic->Stop();
        theApp.m_menuMusic->Rewind();
    }
}

static void LoadTrack(bool p_showTexts, bool p_secretLevel)
{
    theApp.MakeLoadShutter(p_showTexts, p_secretLevel);
    g_objectList.SetSources(theApp.m_track);
    theApp.m_loadShutter = NULL;
}

void CGrachtenApp::OpenScreen(int p_screen)
{
    if (m_module) {
        m_module->Close();
    }
    delete m_module;
    m_module = NULL;
    MEReleaseUnusedModels();
    MEReleaseUnusedMaterials();
    m_screen = p_screen;

    // The menus have music; what has a track of its own stops it and loads the track.
    bool menu = true;
    switch (p_screen) {
    case SCREEN_NONE:
    case SCREEN_WINNER_MOVIE:
        StopMenuMusic();
        // fall through
    case SCREEN_INTRO_MOVIE:
        menu = false;
        break;
    case SCREEN_CHAMPIONSHIP_RACE:
    case SCREEN_QUICK_RACE:
    case SCREEN_SIGHTSEEING:
        StopMenuMusic();
        LoadTrack(true, false);
        menu = false;
        break;
    case SCREEN_EASTER_EGG_RACE:
        StopMenuMusic();
        LoadTrack(false, true);
        menu = false;
        break;
    case SCREEN_CREDITS:
    case SCREEN_HIGH_SCORES:
    case SCREEN_DEMO:
        StopMenuMusic();
        LoadTrack(false, false);
        menu = false;
        break;
    case SCREEN_SIGHTSEEING_TRACK_MENU:
        m_championship = &GetGameInfo()->m_sightseeing;
        break;
    case SCREEN_EASTER_EGG_TRACK_MENU:
        m_championship = &GetGameInfo()->m_easterEggs;
        break;
    }
    m_module = MakeModule(p_screen);
    if (menu && m_module && m_menuMusic) {
        m_menuMusic->Play(true);
    }
    MEClearInput();
    if (m_module) {
        m_module->Open();
    }
}

// What a screen returned decides the next one.
void CGrachtenApp::HandleChoice(int p_choice)
{
    if (!p_choice) {
        return;
    }

    switch (m_screen) {
    case SCREEN_MAIN_MENU:
        HandleMainMenuChoice(p_choice);
        break;
    case SCREEN_CHAMPIONSHIP_MENU:
    case SCREEN_CHAMPIONSHIP_CHARACTER_MENU:
    case SCREEN_CHAMPIONSHIP_RACE:
    case SCREEN_AWARD:
        HandleChampionshipChoice(p_choice);
        break;
    case SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU:
    case SCREEN_QUICK_RACE_TRACK_MENU:
    case SCREEN_QUICK_RACE_CHARACTER_MENU:
    case SCREEN_QUICK_RACE:
        HandleQuickRaceChoice(p_choice);
        break;
    case SCREEN_SIGHTSEEING_TRACK_MENU:
    case SCREEN_SIGHTSEEING_CHARACTER_MENU:
    case SCREEN_SIGHTSEEING:
        HandleSightseeingChoice(p_choice);
        break;
    case SCREEN_EASTER_EGG_TRACK_MENU:
    case SCREEN_EASTER_EGG_CHARACTER_MENU:
    case SCREEN_EASTER_EGG_RACE:
        HandleEasterEggChoice(p_choice);
        break;
    case SCREEN_STATIC_CREDITS:
        switch (p_choice) {
        case CHOICE_MOVING_CREDITS:
            OpenScreen(SCREEN_CREDITS);
            break;
        case CHOICE_CREDITS_DONE:
            OpenScreen(SCREEN_MAIN_MENU);
            break;
        }
        break;
    case SCREEN_CREDITS:
        switch (p_choice) {
        case CHOICE_QUIT:
            OpenScreen(SCREEN_MAIN_MENU);
            break;
        case CHOICE_EASTER_EGGS:
            OpenScreen(SCREEN_EASTER_EGG_TRACK_MENU);
            break;
        }
        break;
    case SCREEN_LEVEL_EDITOR:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    case SCREEN_HIGH_SCORES:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    case SCREEN_DEMO:
        switch (p_choice) {
        case CHOICE_QUIT:
            OpenScreen(SCREEN_MAIN_MENU);
            break;
        case CHOICE_NEXT_DEMO: {
            CChampionshipInfo* championship = GetGameInfo()->GetRandomChampionship();
            m_championship = championship;
            m_track = championship->GetRandomTrack();
            OpenScreen(SCREEN_DEMO);
            break;
        }
        }
        break;
    case SCREEN_INTRO_MOVIE:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    case SCREEN_WINNER_MOVIE:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    case SCREEN_OPTIONS_MENU:
        HandleOptionsChoice(p_choice);
        break;
    case SCREEN_PROFILE_MENU:
        if (p_choice >= CHOICE_FIRST_PROFILE && p_choice < CHOICE_FIRST_PROFILE + 100) {
            SelectProfile(m_entries[p_choice - CHOICE_FIRST_PROFILE].m_name);
            OpenScreen(SCREEN_OPTIONS_MENU);
        }
        else {
            switch (p_choice) {
            case CHOICE_NEW_PROFILE:
                OpenScreen(SCREEN_NEW_PROFILE_MENU);
                break;
            case CHOICE_PROFILE_BACK:
                OpenScreen(SCREEN_OPTIONS_MENU);
                break;
            }
        }
        break;
    case SCREEN_NEW_PROFILE_MENU:
        switch (p_choice) {
        case CHOICE_NEW_PROFILE_BACK:
            OpenScreen(SCREEN_PROFILE_MENU);
            break;
        case CHOICE_NEW_PROFILE_DONE:
            OpenScreen(SCREEN_OPTIONS_MENU);
            break;
        }
        break;
    case SCREEN_DIFFICULTY_MENU:
        switch (p_choice) {
        case CHOICE_EASY:
            if (GetProfile()) {
                GetProfile()->m_difficulty = 0;
            }
            OpenScreen(SCREEN_OPTIONS_MENU);
            break;
        case CHOICE_MEDIUM:
            if (GetProfile()) {
                GetProfile()->m_difficulty = 1;
            }
            goto options;
        case CHOICE_HARD:
            if (GetProfile()) {
                GetProfile()->m_difficulty = 2;
            }
            goto options;
        case CHOICE_DIFFICULTY_BACK:
            goto options;
        }
        break;
    case SCREEN_CONTROLS_MENU:
        switch (p_choice) {
        case CHOICE_CONTROLS_BACK:
            break;
        case CHOICE_KEYBOARD:
            if (GetProfile()) {
                GetProfile()->m_useJoystick = false;
            }
            break;
        case CHOICE_JOYSTICK:
            if (GetProfile()) {
                GetProfile()->m_useJoystick = true;
            }
            OpenScreen(SCREEN_OPTIONS_MENU);
            return;
        default:
            return;
        }
    options: // The difficulty and controls menus share this return to the options.
        OpenScreen(SCREEN_OPTIONS_MENU);
        break;
    case SCREEN_MUSIC_VOLUME_MENU:
        HandleMusicVolumeChoice(p_choice);
        break;
    case SCREEN_EFFECTS_VOLUME_MENU:
        HandleEffectsVolumeChoice(p_choice);
        break;
    case SCREEN_ENHANCED_MENU:
        OpenScreen(SCREEN_OPTIONS_MENU);
        break;
    }
}

void CGrachtenApp::HandleMainMenuChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_CHAMPIONSHIP:
        OpenScreen(SCREEN_CHAMPIONSHIP_MENU);
        break;
    case CHOICE_QUICK_RACE:
        OpenScreen(SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU);
        break;
    case CHOICE_SIGHTSEEING:
        OpenScreen(SCREEN_SIGHTSEEING_TRACK_MENU);
        break;
    case CHOICE_OPTIONS:
        OpenScreen(SCREEN_OPTIONS_MENU);
        break;
    case CHOICE_HIGH_SCORES:
        ChooseDemoTrack();
        m_character = 0;
        ChooseRacers(true);
        OpenScreen(SCREEN_HIGH_SCORES);
        break;
    case CHOICE_CREDITS:
        ChooseDemoTrack();
        m_character = 0;
        ChooseRacers(true);
        OpenScreen(SCREEN_STATIC_CREDITS);
        break;
    case CHOICE_DEMO:
        ChooseDemoTrack();
        m_character = 0;
        ChooseRacers(true);
        OpenScreen(SCREEN_DEMO);
        break;
    case CHOICE_EXIT:
        {
            SDL_Event event = {SDL_EVENT_QUIT};
            SDL_PushEvent(&event);
        }
        break;
    }
}

void CGrachtenApp::HandleChampionshipChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_CHAMPIONSHIP_CHOSEN:
        m_championship = dynamic_cast<CChampionshipMenu*>(m_module)->GetSelected();
        m_track = m_championship->GetTracks()[0];
        OpenScreen(SCREEN_CHAMPIONSHIP_CHARACTER_MENU);
        break;
    case CHOICE_CHARACTER_CHOSEN: {
        m_character = dynamic_cast<CCharacterMenu*>(m_module)->GetSelectedEntry();
        ChooseRacers(true);
        // The original clears the first entry's score every time round.
        for (unsigned int i = 0; i < g_objectList.GetEntryCount(); i++) {
            g_objectList.GetEntry(0).m_raceWords[7] = 0;
        }
        OpenScreen(SCREEN_CHAMPIONSHIP_RACE);
        break;
    }
    case CHOICE_CHARACTER_BACK:
        OpenScreen(SCREEN_CHAMPIONSHIP_MENU);
        break;
    case CHOICE_RACE_DONE: {
        if (m_championship->GetTracks()[m_championship->GetTracks().size() - 1] != m_track) {
            // On to the track that follows this one in the championship.
            for (unsigned int j = 0; j < m_championship->GetTracks().size() - 1; j++) {
                if (m_championship->GetTracks()[j] == m_track) {
                    m_track = m_championship->GetTracks()[j + 1];
                    OpenScreen(SCREEN_CHAMPIONSHIP_RACE);
                    return;
                }
            }
            OpenScreen(SCREEN_CHAMPIONSHIP_RACE);
        }
        else {
            OpenScreen(SCREEN_AWARD);
        }
        break;
    }
    case CHOICE_AWARD_DONE: {
        CObjectEntry* pActive = g_objectList.FindPlayer();
        if (pActive == NULL) {
            OpenScreen(SCREEN_MAIN_MENU);
            break;
        }
        int score = (int) pActive->m_raceWords[7];
        bool bWon = true;
        for (unsigned int k = 0; k < g_objectList.GetEntryCount(); k++) {
            if ((int) g_objectList.GetEntry(k).m_raceWords[7] > score) {
                bWon = false;
            }
        }
        if (!bWon) {
            OpenScreen(SCREEN_MAIN_MENU);
            break;
        }
        CGameInfo* pInfo = GetGameInfo();
        int reached = pInfo->FindChampionshipByName(GetProfile()->m_championship);
        CChampionshipInfo* list = m_championship;
        int index = pInfo->FindChampionship(list);
        if (index > reached) {
            CChampionshipInfo* championship = m_championship;
            GetProfile()->m_championship = championship->m_info.m_name;
        }
        if (index == pInfo->GetChampionships().size() - 1) {
            OpenScreen(SCREEN_WINNER_MOVIE);
            break;
        }
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    }
    case CHOICE_CHAMPIONSHIP_BACK:
    case CHOICE_QUIT:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    }
}

void CGrachtenApp::HandleSightseeingChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_TRACK_CHOSEN:
        m_track = dynamic_cast<CTrackMenu*>(m_module)->GetSelected();
        OpenScreen(SCREEN_SIGHTSEEING_CHARACTER_MENU);
        break;
    case CHOICE_CHARACTER_CHOSEN:
        m_character = dynamic_cast<CCharacterMenu*>(m_module)->GetSelectedEntry();
        ChooseRacers(false);
        OpenScreen(SCREEN_SIGHTSEEING);
        break;
    case CHOICE_CHARACTER_BACK:
        OpenScreen(SCREEN_SIGHTSEEING_TRACK_MENU);
        break;
    case CHOICE_TRACK_BACK:
    case CHOICE_QUIT:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    }
}

void CGrachtenApp::HandleEasterEggChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_TRACK_CHOSEN:
        m_track = dynamic_cast<CTrackMenu*>(m_module)->GetSelected();
        OpenScreen(SCREEN_EASTER_EGG_CHARACTER_MENU);
        break;
    case CHOICE_TRACK_BACK:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    case CHOICE_CHARACTER_CHOSEN:
        m_character = dynamic_cast<CCharacterMenu*>(m_module)->GetSelectedEntry();
        ChooseRacers(true);
        OpenScreen(SCREEN_EASTER_EGG_RACE);
        break;
    case CHOICE_CHARACTER_BACK:
    case CHOICE_RACE_DONE:
    case CHOICE_QUIT:
        OpenScreen(SCREEN_EASTER_EGG_TRACK_MENU);
        break;
    }
}

void CGrachtenApp::HandleQuickRaceChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_CHAMPIONSHIP_CHOSEN:
        m_championship = dynamic_cast<CChampionshipMenu*>(m_module)->GetSelected();
        OpenScreen(SCREEN_QUICK_RACE_TRACK_MENU);
        break;
    case CHOICE_TRACK_CHOSEN:
        m_track = dynamic_cast<CTrackMenu*>(m_module)->GetSelected();
        OpenScreen(SCREEN_QUICK_RACE_CHARACTER_MENU);
        break;
    case CHOICE_TRACK_BACK:
        OpenScreen(SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU);
        break;
    case CHOICE_CHARACTER_CHOSEN:
        m_character = dynamic_cast<CCharacterMenu*>(m_module)->GetSelectedEntry();
        ChooseRacers(true);
        OpenScreen(SCREEN_QUICK_RACE);
        break;
    case CHOICE_CHARACTER_BACK:
    case CHOICE_RACE_DONE:
        OpenScreen(SCREEN_QUICK_RACE_TRACK_MENU);
        break;
    case CHOICE_CHAMPIONSHIP_BACK:
    case CHOICE_QUIT:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    }
}

// The original saves the settings and the profiles here first, which the port does in the
// main menu, and opens the MFC dialogs for CHOICE_ADVANCED.
void CGrachtenApp::HandleOptionsChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_OPTIONS_BACK:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    case CHOICE_PROFILE:
        OpenScreen(SCREEN_PROFILE_MENU);
        break;
    case CHOICE_DIFFICULTY:
        OpenScreen(SCREEN_DIFFICULTY_MENU);
        break;
    case CHOICE_CONTROLS:
        OpenScreen(SCREEN_CONTROLS_MENU);
        break;
    case CHOICE_ROTATE_MAP:
        GetProfile()->m_rotateMap = !GetProfile()->m_rotateMap;
        OpenScreen(SCREEN_OPTIONS_MENU);
        break;
    case CHOICE_EXTRA_HELP:
        GetProfile()->m_extraHelp = !GetProfile()->m_extraHelp;
        OpenScreen(SCREEN_OPTIONS_MENU);
        break;
    case CHOICE_MUSIC_VOLUME:
        OpenScreen(SCREEN_MUSIC_VOLUME_MENU);
        break;
    case CHOICE_EFFECTS_VOLUME:
        OpenScreen(SCREEN_EFFECTS_VOLUME_MENU);
        break;
    case CHOICE_ADVANCED:
        OpenScreen(SCREEN_ENHANCED_MENU);
        break;
    }
}

void CGrachtenApp::HandleMusicVolumeChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_VOLUME_20:
        m_config.m_audio.m_musicVolume = 0.2f;
        break;
    case CHOICE_VOLUME_40:
        m_config.m_audio.m_musicVolume = 0.4f;
        break;
    case CHOICE_VOLUME_60:
        m_config.m_audio.m_musicVolume = 0.6f;
        break;
    case CHOICE_VOLUME_80:
        m_config.m_audio.m_musicVolume = 0.8f;
        break;
    case CHOICE_VOLUME_100:
        m_config.m_audio.m_musicVolume = 1.0f;
        break;
    case CHOICE_VOLUME_BACK:
        break;
    default:
        return;
    }
    OpenScreen(SCREEN_OPTIONS_MENU);
    MESetVolume(2, m_config.m_audio.m_musicVolume);
}

void CGrachtenApp::HandleEffectsVolumeChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_VOLUME_20:
        m_config.m_audio.m_effectsVolume = 0.2f;
        break;
    case CHOICE_VOLUME_40:
        m_config.m_audio.m_effectsVolume = 0.4f;
        break;
    case CHOICE_VOLUME_60:
        m_config.m_audio.m_effectsVolume = 0.6f;
        break;
    case CHOICE_VOLUME_80:
        m_config.m_audio.m_effectsVolume = 0.8f;
        break;
    case CHOICE_VOLUME_100:
        m_config.m_audio.m_effectsVolume = 1.0f;
        break;
    case CHOICE_VOLUME_BACK:
        break;
    default:
        goto apply_volume;
    }
    OpenScreen(SCREEN_OPTIONS_MENU);
apply_volume:
    if (g_audioManager != NULL) {
        g_audioManager->SetVolume(m_config.m_audio.m_effectsVolume);
    }
}

// A random track with the scenery that is loaded, so that a demo starts sooner; else
// any track.
void CGrachtenApp::ChooseDemoTrack()
{
    if (g_objectList.m_scenery != NULL) {
        std::vector<CTrackInfo*> tracks;
        std::vector<CChampionshipInfo*> championships;
        unsigned long i;
        unsigned long j;

        for (i = 0; i < GetGameInfo()->GetChampionships().size(); i++) {
            for (j = 0;
                    j < GetGameInfo()->GetChampionships()[i]->GetTracks().size();
                    j++) {
                CTrackInfo* track =
                    GetGameInfo()->GetChampionships()[i]->GetTracks()[j];
                if (track != NULL && _mbscmp((const unsigned char*) (LPCTSTR) track->m_sceneryFile,
                        (const unsigned char*) (LPCTSTR) g_objectList.m_scenery->m_name) == 0) {
                    tracks.push_back(track);
                    championships.push_back(GetGameInfo()->GetChampionships()[i]);
                }
            }
        }

        if (tracks.size() != 0) {
            unsigned long pick = MERandom((int) tracks.size());
            m_track = tracks[pick];
            m_championship = championships[pick];
            return;
        }
    }

    CChampionshipInfo* championship = GetGameInfo()->GetRandomChampionship();
    m_championship = championship;
    m_track = championship->GetRandomTrack();
}

void ShowLoadProgress(float p_progress)
{
    if (theApp.m_loadShutter.m_ptr) {
        ((CShutterControl*) theApp.m_loadShutter.m_ptr)->m_progress = theApp.m_loadStep * p_progress + theApp.m_loadTotal;
        ((CShutterControl*) theApp.m_loadShutter.m_ptr)->Update();
        g_3dAPI->BeginScene();
        ((CShutterControl*) theApp.m_loadShutter.m_ptr)->Draw();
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
