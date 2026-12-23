#include "grachtenapp.h"

#include <algorithm>
#include "advanceddlg.h"
#include "awardmodule.h"
#include "demomodule.h"
#include "leveleditor.h"
#include "menu.h"
#include "moviemodule.h"
#include "racemodule.h"
#include "appfile.h"
#include "shuttercontrol.h"
#include "engine/mematerial.h" // MEReleaseUnusedMaterials
#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/memixer.h"
#include "engine/audio/meaudio.h"
#include "gameinfo.h"
#include "module.h"
#include "objectlist.h"
#include "screens.h"
#include "sound.h" // g_stringTable
#include "unknowns.h"
#include "engine/meutil.h" // MEDebugPrint
#include "engine/memath.h" // MERandom (0x0046b720)
#include <mbstring.h> // _mbscmp (0x004b6e4a)
#include "mainwindow.h"
#include "inputdevices.h"
#include "engine/metextureinfo.h"
#include <stdlib.h>

void ClearMenuHistory(); // in menumodule.cpp

void MEDeleteLog(); // 0x00469df0
void MEDebugCPUInfo(); // 0x00472fc0
void SetGameStrings(); // 0x00413530
void ReadHighScores(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CHighScores* p_list);
void ReadProfileEntry(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CProfile& p_entry);

// The app's copy of the IDs in game/meiffid.cpp.
extern MEIffID g_appIdHIGH;
extern MEIffID g_appIdLIST;
extern MEIffID g_appIdPLYR;

// The 3D API in use; defined in engine/mecontrol.cpp.
extern ME3DAPI* g_3dAPI;
// The MEMaterial default of 0x34; defined in engine/mematerial.cpp.
extern undefined4 g_skipTextureLevels;

// The two saves that CGrachtenApp::ExitInstance (0x00405750) calls when a
// list is not empty, and the last thing it calls.
bool SaveHighScores(const char* p_path, bool p_binary, CHighScores* p_list);
bool SaveProfiles(const char* p_path, bool p_binary, std::vector<CProfile>* p_list); // in meiffid.cpp

// The first screen: the intro, and after a restart from the options the menu.
// GLOBAL: GRACHTEN 0x00509fa4
undefined4 g_nextScreen = SCREEN_INTRO_MOVIE;

DECOMP_SIZE_ASSERT(CTrackList, 0x5c)

// FUNCTION: GRACHTEN 0x00404f30
CGrachtenApp::CGrachtenApp()
    : m_screen(0), m_module(NULL), m_highScores(), m_config(), m_active(true), m_menuMusic(NULL),
      m_loadTotal(0), m_loadStep(1.0f), m_savedVolume(1.0f), m_savedMuted(false), m_semaphore(NULL)
{
    // GlobalMemoryStatus wants a MEMORYSTATUS; the original keeps 0x20 bytes
    // on the stack and reads the fourth dword, so it cannot have used the
    // 0x40-byte struct.
    unsigned long aMem[8];
    GlobalMemoryStatus((LPMEMORYSTATUS) aMem);
    m_freeMemory = aMem[3];
}

DECOMP_SIZE_ASSERT(CProfile, 0x20)
DECOMP_SIZE_ASSERT(CHighScoreEntry, 0x08)
DECOMP_SIZE_ASSERT(CHighScores, 0x14)

static inline void LoadHighScores(const char* p_path, CHighScores& p_scores)
{
    MEIFFReader reader(p_path);
    if (!reader.m_ok) {
        return;
    }
    reader.SetProgress(NULL, 0.1f);
    MEIFFReadChunk root(reader);
    if (root.m_id.m_id != g_appIdHIGH.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                     root.m_id.GetText(), g_appIdHIGH.GetText());
        return;
    }
    ReadHighScores(reader, root, &p_scores);
    root.Close();
}

// Keep the entries read before an unexpected chunk, as in ReadLevelNames.
static inline void LoadProfiles(const char* p_path, std::vector<CProfile>& p_entries)
{
    p_entries.clear();
    MEIFFReader reader(p_path);
    if (!reader.m_ok) {
        return;
    }
    reader.SetProgress(NULL, 0.1f);
    MEIFFReadChunk root(reader);
    if (root.m_id.m_id != g_appIdLIST.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected a list.\n", p_path,
                     root.m_id.GetText());
        return;
    }
    while (root.NextChunk()) {
        MEIFFReadChunk chunk(reader);
        CProfile entry;
        ReadProfileEntry(reader, chunk, entry);
        if (chunk.m_id.m_id != g_appIdPLYR.m_id) {
            MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                         chunk.m_id.GetText(), g_appIdPLYR.GetText());
            return;
        }
        p_entries.push_back(entry);
        chunk.Close();
        // The loop calls ~CProfile. The error return inlines it.
#pragma inline_depth(0)
    }
#pragma inline_depth()
}

// The game runs its own message loop here and returns FALSE to MFC.
// FUNCTION: GRACHTEN 0x00405030
BOOL CGrachtenApp::InitInstance()
{
    m_semaphore = OpenSemaphore(SEMAPHORE_ALL_ACCESS, TRUE, "GrachtenRacerSemaphore");
    if (m_semaphore) {
        // The original passes a zero release count and uses the previous
        // count as the window handle without checking for failure.
        LONG window;
        ReleaseSemaphore(m_semaphore, 0, &window);
        MEDebugPrint("Another instance of GrachtenRacer is running, calling show for window handle 0x%x.\n", window);
        SetForegroundWindow((HWND) window);
        exit(0);
    }

    m_pMainWnd = new CMainWindow;
    m_semaphore = CreateSemaphore(NULL, (LONG) m_pMainWnd->m_hWnd, (LONG) m_pMainWnd->m_hWnd, "GrachtenRacerSemaphore");
    MEDeleteLog();
    MEDebugPrint("====================== GRACHTENRACER STARTED ======================\n");
    OSVERSIONINFO version;
    memset(&version, 0, sizeof(version));
    version.dwOSVersionInfoSize = sizeof(version);
    GetVersionEx(&version);
    MEDebugPrint("OS: Major version: %d, minor version: %d, service packs: %s\n",
                 version.dwMajorVersion, version.dwMinorVersion, version.szCSDVersion);
    MEDebugCPUInfo();
    MEInitialize();
    m_savedVolume = MEGetVolume(2);
    m_savedMuted = MEIsMuted(2);
    g_textureCache.m_rootFolder = GetModulePath() + "\\";
    g_textureCache.LoadIndex("Media\\TextureDB.idx", "Media\\TextureDB.dat");
    SetGameStrings();
    g_stringTable.Load("\\media\\language.iff");
    if (!IsCDPresent()) {
        AfxMessageBox(g_stringTable.GetString(10165));
        exit(0);
    }
    CreateInputDevices(0, m_pMainWnd);
    g_activeInput = g_mouse;
    LoadHighScores("\\highscore.iff", m_highScores);
    LoadProfiles("\\profile.iff", m_entries);
    if (!m_config.Load("\\GrachtenRacer.cfg")) {
        m_config.SetDefaults();
    }
    ChooseFirstProfile();

    if (__argc > 1) {
        m_pMainWnd->ShowWindow(SW_SHOWMINIMIZED);
        CAdvancedDlg dialog(m_pMainWnd);
        dialog.DoModal();
        m_config.UpdateAPI();
        m_config.Save("\\GrachtenRacer.cfg");
        // Keep both size() calls out of line, as in the original.
#pragma inline_depth(0)
        if (m_highScores.m_items.size() != 0) {
            m_highScores.Sort();
            SaveHighScores("\\highscore.iff", false, &m_highScores);
        }
        if (m_entries.size() != 0) {
            SaveProfiles("\\profile.iff", false, &m_entries);
        }
#pragma inline_depth()
        int show = m_nCmdShow;
        m_pMainWnd->ShowWindow(show);
        m_pMainWnd->UpdateWindow();
        // Keep the call to CAdvancedDlg::~CAdvancedDlg.
#pragma inline_depth(0)
    }
#pragma inline_depth()
    m_pMainWnd->ShowWindow(m_nCmdShow);
    m_pMainWnd->UpdateWindow();
    if (!Start()) {
        AfxMessageBox("Unable to initialize, please reconfigure the game or if that doesn't work, reinstall it.");
        return FALSE;
    }

    MSG* message = &AfxGetThread()->m_msgCur;
    bool quit = false;
    do {
        while (PeekMessage(message, NULL, 0, 0, PM_NOREMOVE)) {
            if (message->message == WM_QUIT) {
                quit = true;
                break;
            }
            if (!AfxGetThread()->PumpMessage()) {
                AfxPostQuitMessage(0);
            }
        }
        if (m_module && m_active) {
            int choice = m_module->Update();
            if (choice) {
                HandleChoice(choice);
            }
        }
    } while (!quit);
    return FALSE;
}

// The original owner of this one-line function is unknown. It frees its
// argument through operator delete. The `ret 4` (the callee pops the
// argument) means the original used the __stdcall convention: it is
// called that way from library-side glue at 0x004e8aae.
// FUNCTION: GRACHTEN 0x00405740
void __stdcall DeleteUnknownPtr(void* p_ptr)
{
    delete p_ptr;
}

// Closes the game down. It drops the world and the audio manager, switches
// the input devices off, writes the settings, the high scores and the
// profiles, sets the mixer back to the stored volume and mute flag, and
// deletes the main window. Returns 0.
// FUNCTION: GRACHTEN 0x00405750
int CGrachtenApp::ExitInstance()
{
    OpenScreen(SCREEN_NONE);
    g_objectList.Reset();
    DeleteGameInfo();

    if (m_menuMusic != NULL) {
        delete m_menuMusic;
    }
    m_menuMusic = NULL;

    MEShutdown3D();
    MEDeleteAudioManager();
    if (g_mouse) {
        g_mouse->SetActive(false);
    }
    if (g_joystick) {
        g_joystick->SetActive(false);
    }
    if (g_keyboard) {
        g_keyboard->SetActive(false);
    }

    m_config.Save("\\GrachtenRacer.cfg");
    CHighScores* pRec = &m_highScores;
    if (m_highScores.m_items.begin() != NULL && pRec->m_items.end() - m_highScores.m_items.begin() != 0) {
        pRec->Sort();
        SaveHighScores("\\highscore.iff", false, pRec);
    }
    std::vector<CProfile>* pProfiles = &m_entries;
    if (pProfiles->begin() != NULL && pProfiles->end() - pProfiles->begin() != 0) {
        SaveProfiles("\\profile.iff", false, pProfiles);
    }

    MESetVolume(2, m_savedVolume);
    MESetMuted(2, m_savedMuted);
    MEShutdown();

    if (m_pMainWnd != NULL) {
        delete m_pMainWnd;
    }
    m_pMainWnd = NULL;
    if (m_semaphore != NULL) {
        CloseHandle(m_semaphore);
        m_semaphore = NULL;
    }

    ClearMenuHistory();
    return 0;
}

// Brings the game up: switches the three input devices on, hands the main
// window to the settings, reads the audio settings and starts the audio
// manager with the menu music, and copies what CGameInfo loaded into the app.
// Returns false when the 3D API or the audio manager is not ready.
// FUNCTION: GRACHTEN 0x00405890
bool CGrachtenApp::Start()
{
    if (g_mouse != NULL) {
        g_mouse->SetActive(true);
    }
    if (g_joystick != NULL) {
        g_joystick->SetActive(true);
    }
    if (g_keyboard != NULL) {
        g_keyboard->SetActive(true);
    }

    m_config.m_display.CreateAPI(m_pMainWnd->m_hWnd);
    if (!g_3dAPI->m_ok) {
        return false;
    }

    switch (m_config.GetTextureDetail()) {
    case 0:
        g_skipTextureLevels = 2;
        break;
    case 1:
        g_skipTextureLevels = 1;
        break;
    case 2:
        g_skipTextureLevels = 0;
        break;
    }

    m_config.m_audio.CreateManager(m_pMainWnd->m_hWnd, "Media\\audioinfo.iff");
    if (!g_audioManager->m_ready) {
        return false;
    }
    m_menuMusic = g_audioManager->GetStereoSource(
        "Media\\Menu\\MenuMusicLoop.wav", NULL, true);
    MESetVolume(2, m_config.m_audio.m_musicVolume);
    MESetMuted(2, false);

    CGameInfo* pInfo = GetGameInfo();
    if (pInfo == NULL) {
        return false;
    }
    m_championship = (CTrackList*) pInfo->GetFirstBlock();
    m_track = pInfo->GetUnk();
    m_character = (unsigned long) pInfo->GetFirstString();
    m_screen = 0;

    OpenScreen(g_nextScreen);
    g_nextScreen = SCREEN_MAIN_MENU;
    return true;
}

// Opens the "advanced" options dialog with the main window minimized, and
// afterwards writes the settings, the high scores and the profiles and puts
// the main window back the way the command line asked for. Returns whether
// the dialog ended with OK.
// FUNCTION: GRACHTEN 0x004059e0
bool CGrachtenApp::ShowAdvancedDialog()
{
    m_pMainWnd->ShowWindow(SW_SHOWMINIMIZED);

    CAdvancedDlg aDlg(m_pMainWnd);
    bool bOk = (aDlg.DoModal() == IDOK);

    m_config.UpdateAPI();
    m_config.Save("\\GrachtenRacer.cfg");

    CHighScores* pRec = &m_highScores;
    if (!pRec->m_items.empty()) {
        pRec->Sort();
        MEIFFOStream aFile("\\highscore.iff", false);
        if (aFile.rdstate() == std::ios::goodbit) {
            WriteHighScores(&aFile, pRec);
        }
// The original calls MEIFFOStream's destructor here; /Ob2 would inline it.
#pragma inline_depth(0)
    }
#pragma inline_depth()

    std::vector<CProfile>* pProfiles = &m_entries;
#pragma inline_depth(0)
    if (pProfiles->size() != 0) {
        SaveProfiles("\\profile.iff", false, pProfiles);
    }
#pragma inline_depth()

    m_pMainWnd->ShowWindow(m_nCmdShow);
    m_pMainWnd->UpdateWindow();
    return bOk;
}

// CMainWindow's OnActivate calls this with true when the window becomes active
// and false when it no longer is. The current module hears about it first; without one,
// the flag is only stored.
// FUNCTION: GRACHTEN 0x00405c20
void CGrachtenApp::SetActive(bool p_active)
{
    if (m_module != NULL) {
        m_module->OnActivate(p_active);
        m_active = p_active;
    }
    else {
        m_active = p_active;
    }
}

// CMainWindow's OnClose calls this: it asks the current module whether the
// window may close, and runs OpenScreen when the module says yes.
// Returns true when there is no module.
// FUNCTION: GRACHTEN 0x00405c60
bool CGrachtenApp::TryClose()
{
    bool bClose = true;
    if (m_module != NULL) {
        bClose = m_module->CanClose();
        if (bClose) {
            OpenScreen(SCREEN_NONE);
        }
    }
    return bClose;
}

// Asks GlobalMemoryStatus again and returns the difference with the number
// the constructor stored at m_freeMemory: how much memory has been used since
// the game started. The debug string at 0x0050dc5c prints it.
// FUNCTION: GRACHTEN 0x00405c90
unsigned long CGrachtenApp::GetUsedMemory()
{
    unsigned long aMem[8];
    GlobalMemoryStatus((LPMEMORYSTATUS) aMem);
    return m_freeMemory - aMem[3];
}

// The single instance of the application object; its constructor and
// destructor run through the CRT start-up table.
// GLOBAL: GRACHTEN 0x0051feb0
CGrachtenApp theApp;

// The profile the game is playing: CGameConfig::m_profile holds the index of
// the entry in m_entries, -1 when there is none. Out of range gives NULL.
// FUNCTION: GRACHTEN 0x00405cc0
CProfile* CGrachtenApp::GetProfile()
{
    if (m_config.m_profile >= 0 && m_config.m_profile < m_entries.size()) {
        return &m_entries[m_config.m_profile];
    }
    return NULL;
}

// The profile menus use this to make the named profile the current one. The
// name is cut to 15 characters and compared with the second CString of every
// entry (case insensitive). A match stores its index in the settings;
// without one a fresh CProfile is appended to m_entries first.
// FUNCTION: GRACHTEN 0x00405d00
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

// The first championship is always open. The profile keeps the name of the last
// one it won; everything up to the one after that is open too.
// FUNCTION: GRACHTEN 0x00405ee0
bool CGrachtenApp::IsChampionshipUnlocked(unsigned long p_championship)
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

    int nIndex = pGameInfo->FindIndexByName(pEntry->m_championship);
    int nFound = pGameInfo->FindValue(p_championship);
    return nFound == 0 || nFound <= nIndex + 1;
}

// The championship the profile won last says which characters are open. Without
// one, the game info has a list of its own.
// FUNCTION: GRACHTEN 0x00405f60
bool CGrachtenApp::IsCharacterUnlocked(unsigned long p_character)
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

    std::vector<CGameInfoBlock*>& rBlocks =
        *(std::vector<CGameInfoBlock*>*) &pGameInfo->m_unk0x00;
    int nIndex = pGameInfo->FindIndexByName(pEntry->m_championship);
    if (nIndex >= 0 && rBlocks.begin() != NULL
            && nIndex < rBlocks.size()) {
        return rBlocks[nIndex]->HasValue(p_character);
    }

    return pGameInfo->HasValue(p_character);
}

// Refills the object list: the player's character with 1 and, with p_opponents,
// the other characters of the championship with 2, until there are six.
// FUNCTION: GRACHTEN 0x00406000
void CGrachtenApp::ChooseRacers(bool p_opponents)
{
    g_objectList.DropEntries();
    if (m_character != 0) {
        g_objectList.AddEntry(1, m_character);
    }

    if (p_opponents) {
        CObjectEntry* pFirst = g_objectList.m_block.m_first;
        for (unsigned long i = 0; i < m_championship->m_characters.size(); i++) {
            if (pFirst != NULL
                    && (unsigned long) (g_objectList.m_block.m_last - pFirst) >= 6) {
                break;
            }
            if (m_character == 0
                    || (unsigned long) m_championship->m_characters[i] != pFirst->m_unk0x04) {
                g_objectList.AddEntry(2, (unsigned long) m_championship->m_characters[i]);
                pFirst = g_objectList.m_block.m_first;
            }
        }
    }
}

// The five menus that are only made here; the exe has these inlined.
inline COptionsMenu::COptionsMenu() {}
inline CProfileMenu::CProfileMenu() {}
inline CDifficultyMenu::CDifficultyMenu() {}
inline CControlsMenu::CControlsMenu() {}
inline CSoundVolumeMenu::CSoundVolumeMenu(bool p_cdMusic) : m_unk0x9c(p_cdMusic) {}

// Closes the module that is on screen and opens another: a menu, a race, the
// award, a movie or the level editor. The menus start the music, the modules
// with a world of their own stop it and load their track.
// FUNCTION: GRACHTEN 0x004060b0
void CGrachtenApp::OpenScreen(int p_screen)
{
    if (m_module) {
        m_module->Close();
    }
    delete m_module;
    m_module = NULL;
    FUN_0047d020();
    MEReleaseUnusedMaterials();
    m_screen = p_screen;
    switch (p_screen) {
    case SCREEN_NONE:
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        break;
    case SCREEN_MAIN_MENU:
        m_module = new CMainMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_CHAMPIONSHIP_MENU:
        m_module = new CChampionshipMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_CHAMPIONSHIP_CHARACTER_MENU:
        m_module = new CCharacterMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_CHAMPIONSHIP_RACE:
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        MakeLoadShutter(true, false);
        g_objectList.SetSources(m_track);
        if (m_loadShutter.m_ptr) {
#pragma inline_depth(0)
            m_loadShutter.Clear();
#pragma inline_depth()
            m_loadShutter.m_ptr = NULL;
        }
        {
            CModule* module = new CChampionshipRaceModule;
            m_module = module;
        }
        break;
    case SCREEN_AWARD:
        m_module = new CAwardModule;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU:
        m_module = new CChampionshipMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_QUICK_RACE_TRACK_MENU:
        m_module = new CTrackMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_QUICK_RACE_CHARACTER_MENU:
        m_module = new CCharacterMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_QUICK_RACE:
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        MakeLoadShutter(true, false);
        g_objectList.SetSources(m_track);
        if (m_loadShutter.m_ptr) {
            m_loadShutter.m_ptr->ReleaseCount();
            m_loadShutter.m_ptr = NULL;
            ((CRefHolder*) &m_loadShutter)->AddRefHolder();
        }
        {
            CModule* module = new CRaceModule;
            m_module = module;
        }
        break;
    case SCREEN_SIGHTSEEING_TRACK_MENU:
        m_championship = (CTrackList*) &GetGameInfo()->m_unk0x20;
        m_module = new CTrackMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_SIGHTSEEING_CHARACTER_MENU:
        m_module = new CCharacterMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_SIGHTSEEING:
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        MakeLoadShutter(true, false);
        g_objectList.SetSources(m_track);
        if (m_loadShutter.m_ptr) {
            m_loadShutter.m_ptr->ReleaseCount();
            m_loadShutter.m_ptr = NULL;
            ((CRefHolder*) &m_loadShutter)->AddRefHolder();
        }
        {
            CModule* module = new CGameModule;
            m_module = module;
        }
        break;
    case SCREEN_EASTER_EGG_TRACK_MENU:
        m_championship = (CTrackList*) &GetGameInfo()->m_unk0x8c;
        m_module = new CTrackMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_EASTER_EGG_CHARACTER_MENU:
        m_module = new CCharacterMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_EASTER_EGG_RACE:
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        MakeLoadShutter(false, true);
        g_objectList.SetSources(m_track);
        if (m_loadShutter.m_ptr) {
            m_loadShutter.m_ptr->ReleaseCount();
            m_loadShutter.m_ptr = NULL;
            ((CRefHolder*) &m_loadShutter)->AddRefHolder();
        }
        {
            CModule* module = new CRaceModule;
            m_module = module;
        }
        break;
    case SCREEN_LEVEL_EDITOR:
        m_module = new CLevelEditor;
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        break;
    case SCREEN_STATIC_CREDITS:
        m_module = new CStaticCreditsModule;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_CREDITS:
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        MakeLoadShutter(false, false);
        g_objectList.SetSources(m_track);
        if (m_loadShutter.m_ptr) {
            m_loadShutter.m_ptr->ReleaseCount();
            m_loadShutter.m_ptr = NULL;
        }
        {
            CModule* module = new CCreditsModule;
            m_module = module;
        }
        break;
    case SCREEN_HIGH_SCORES:
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        MakeLoadShutter(false, false);
        g_objectList.SetSources(m_track);
        if (m_loadShutter.m_ptr) {
            m_loadShutter.m_ptr->ReleaseCount();
            m_loadShutter.m_ptr = NULL;
        }
        {
            CModule* module = new CHighScoreModule;
            m_module = module;
        }
        break;
    case SCREEN_DEMO:
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        MakeLoadShutter(false, false);
        g_objectList.SetSources(m_track);
        if (m_loadShutter.m_ptr) {
            m_loadShutter.m_ptr->ReleaseCount();
            m_loadShutter.m_ptr = NULL;
        }
        {
            CDemoModule* demo = new CDemoModule;
            if (demo) {
                demo->m_unk0x64 = 300000;
            }
            m_module = demo;
        }
        break;
    case SCREEN_INTRO_MOVIE:
        {
            CModule* module = new CMovieModule("Media/Movies/Intro.mpg");
            m_module = module;
        }
        break;
    case SCREEN_WINNER_MOVIE:
        m_module = new CMovieModule("Media/Movies/Winner.mpg");
        if (m_menuMusic) {
            m_menuMusic->Stop();
            m_menuMusic->Rewind();
        }
        break;
    case SCREEN_OPTIONS_MENU:
        m_module = new COptionsMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_PROFILE_MENU:
        m_module = new CProfileMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_NEW_PROFILE_MENU:
        m_module = new CNewProfileMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_DIFFICULTY_MENU:
        m_module = new CDifficultyMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_CONTROLS_MENU:
        m_module = new CControlsMenu;
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_MUSIC_VOLUME_MENU:
        m_module = new CSoundVolumeMenu(true);
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    case SCREEN_EFFECTS_VOLUME_MENU:
        m_module = new CSoundVolumeMenu(false);
        if (m_menuMusic) {
            m_menuMusic->Play(true);
        }
        break;
    default:
        break;
    }
    MEClearInput();
    if (m_module) {
        m_module->Open();
    }
}

// The first three lookups in the difficulty menu inline GetProfile but
// keep size a call. GetProfile itself inlines size.
#pragma inline_depth(0)
static inline unsigned int ProfileCount(const CGrachtenApp* p_app)
{
    return p_app->m_entries.size();
}
#pragma inline_depth()

static inline CProfile* CurrentProfile(CGrachtenApp* p_app)
{
    return p_app->m_config.m_profile >= 0 && p_app->m_config.m_profile < ProfileCount(p_app)
        ? &p_app->m_entries[p_app->m_config.m_profile] : NULL;
}

// Dispatch a nonzero choice from the current module. The profile, difficulty
// and controls menus return to the options menu (23).
// FUNCTION: GRACHTEN 0x00406f40
void CGrachtenApp::HandleChoice(int p_choice)
{
    if (!p_choice) {
        return;
    }

#pragma inline_depth(0)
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
            unsigned long value = GetGameInfo()->GetRandomValue();
            m_championship = (CTrackList*) value;
            m_track = ((CGameInfoBlock*) value)->GetRandomValue();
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
#pragma inline_depth()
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
            if (CurrentProfile(this)) {
                CurrentProfile(this)->m_difficulty = 0;
            }
            OpenScreen(SCREEN_OPTIONS_MENU);
            break;
        case CHOICE_MEDIUM:
            if (CurrentProfile(this)) {
#pragma inline_depth(0)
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
    }
#pragma inline_depth()
}

// The main menu. The high scores, the credits and the demo show a race without
// a player behind them.
// FUNCTION: GRACHTEN 0x004072b0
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
        if (m_pMainWnd != NULL) {
            PostMessageA(m_pMainWnd->m_hWnd, WM_CLOSE, 0, 0);
        }
        break;
    }
}

// The object list's entries as the vector they are.
static inline std::vector<CObjectEntry>& ObjectEntries()
{
    return (std::vector<CObjectEntry>&) g_objectList.m_unk0x08;
}

// A championship: choose it, choose a character, race its tracks one by one and
// see the award. When the player won, the profile keeps the championship, and the
// last one shows the winner's movie.
// Each way out shows its screen itself: VC6 merges the equal calls again, but
// they are what puts this in esi.
// FUNCTION: GRACHTEN 0x004073b0
void CGrachtenApp::HandleChampionshipChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_CHAMPIONSHIP_CHOSEN:
        m_championship = (CTrackList*) dynamic_cast<CChampionshipMenu*>(m_module)->GetSelected();
        m_track = (unsigned long) m_championship->m_entries[0];
        OpenScreen(SCREEN_CHAMPIONSHIP_CHARACTER_MENU);
        break;
    case CHOICE_CHARACTER_CHOSEN: {
        m_character = (unsigned long) dynamic_cast<CCharacterMenu*>(m_module)->GetSelectedEntry();
        ChooseRacers(true);
        // The original clears the first entry's score every time round.
        for (unsigned int i = 0; i < ObjectEntries().size(); i++) {
            ObjectEntries()[0].m_unk0x0c[7] = 0;
        }
        OpenScreen(SCREEN_CHAMPIONSHIP_RACE);
        break;
    }
    case CHOICE_CHARACTER_BACK:
        OpenScreen(SCREEN_CHAMPIONSHIP_MENU);
        break;
    case CHOICE_RACE_DONE: {
        if ((unsigned long) m_championship->m_entries[m_championship->m_entries.size() - 1] != m_track) {
            // On to the track that follows this one in the championship.
            for (unsigned int j = 0; j < m_championship->m_entries.size() - 1; j++) {
                if ((unsigned long) m_championship->m_entries[j] == m_track) {
                    m_track = (unsigned long) m_championship->m_entries[j + 1];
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
        CObjectEntry* pActive = g_objectList.FindActive();
        if (pActive == NULL) {
            OpenScreen(SCREEN_MAIN_MENU);
            break;
        }
        int score = (int) pActive->m_unk0x0c[7];
        bool bWon = true;
        std::vector<CObjectEntry>& entries = ObjectEntries();
        for (unsigned int k = 0; k < entries.size(); k++) {
            if ((int) entries[k].m_unk0x0c[7] > score) {
                bWon = false;
            }
        }
        if (!bWon) {
            OpenScreen(SCREEN_MAIN_MENU);
            break;
        }
        CGameInfo* pInfo = GetGameInfo();
        int reached = pInfo->FindIndexByName(GetProfile()->m_championship);
        CTrackList* list = m_championship;
        int index = pInfo->FindValue((unsigned long) list);
        if (index > reached) {
            CGameInfoBlock* championship = (CGameInfoBlock*) m_championship;
            GetProfile()->m_championship = championship->m_unk0x00.m_unk0x38;
        }
        if (index == ((std::vector<unsigned long>*) &pInfo->m_unk0x00)->size() - 1) {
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

// Sightseeing: choose a track and a character, and sail without opponents.
// FUNCTION: GRACHTEN 0x00407690
void CGrachtenApp::HandleSightseeingChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_TRACK_CHOSEN:
        m_track = (unsigned long) dynamic_cast<CTrackMenu*>(m_module)->GetSelected();
        OpenScreen(SCREEN_SIGHTSEEING_CHARACTER_MENU);
        break;
    case CHOICE_CHARACTER_CHOSEN:
        m_character = (unsigned long) dynamic_cast<CCharacterMenu*>(m_module)->GetSelectedEntry();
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

// The hidden tracks (the EEGG chunk of the game info), reached from the credits.
// FUNCTION: GRACHTEN 0x00407760
void CGrachtenApp::HandleEasterEggChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_TRACK_CHOSEN:
        m_track = (unsigned long) dynamic_cast<CTrackMenu*>(m_module)->GetSelected();
        OpenScreen(SCREEN_EASTER_EGG_CHARACTER_MENU);
        break;
    case CHOICE_TRACK_BACK:
        OpenScreen(SCREEN_MAIN_MENU);
        break;
    case CHOICE_CHARACTER_CHOSEN:
        m_character = (unsigned long) dynamic_cast<CCharacterMenu*>(m_module)->GetSelectedEntry();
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

// A quick race: choose a championship, one of its tracks and a character.
// FUNCTION: GRACHTEN 0x00407830
void CGrachtenApp::HandleQuickRaceChoice(int p_choice)
{
    switch (p_choice) {
    case CHOICE_CHAMPIONSHIP_CHOSEN:
        m_championship = (CTrackList*) dynamic_cast<CChampionshipMenu*>(m_module)->GetSelected();
        OpenScreen(SCREEN_QUICK_RACE_TRACK_MENU);
        break;
    case CHOICE_TRACK_CHOSEN:
        m_track = (unsigned long) dynamic_cast<CTrackMenu*>(m_module)->GetSelected();
        OpenScreen(SCREEN_QUICK_RACE_CHARACTER_MENU);
        break;
    case CHOICE_TRACK_BACK:
        OpenScreen(SCREEN_QUICK_RACE_CHAMPIONSHIP_MENU);
        break;
    case CHOICE_CHARACTER_CHOSEN:
        m_character = (unsigned long) dynamic_cast<CCharacterMenu*>(m_module)->GetSelectedEntry();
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

// The options menus hand over their choice here. The settings, the high
// scores and the profiles are saved first; then a choice opens another
// menu, switches one of two settings of the current profile, or (34) takes
// the 3D and audio down and brings the game up again with the advanced
// settings dialog, quitting when that fails.
// FUNCTION: GRACHTEN 0x00407940
void CGrachtenApp::HandleOptionsChoice(int p_choice)
{
    m_config.Save("\\GrachtenRacer.cfg");
    CHighScores* pRec = &m_highScores;
    if (m_highScores.m_items.begin() != NULL && pRec->m_items.end() - m_highScores.m_items.begin() != 0) {
        pRec->Sort();
        SaveHighScores("\\highscore.iff", false, pRec);
    }
    std::vector<CProfile>* pProfiles = &m_entries;
    if (pProfiles->begin() != NULL && pProfiles->end() - pProfiles->begin() != 0) {
        SaveProfiles("\\profile.iff", false, pProfiles);
    }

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
        OpenScreen(SCREEN_NONE);
        g_objectList.Reset();
        DeleteGameInfo();
        if (m_menuMusic != NULL) {
            delete m_menuMusic;
        }
        m_menuMusic = NULL;
        MEShutdown3D();
        MEDeleteAudioManager();
        if (g_mouse) {
            g_mouse->SetActive(false);
        }
        if (g_joystick) {
            g_joystick->SetActive(false);
        }
        if (g_keyboard) {
            g_keyboard->SetActive(false);
        }
        ShowAdvancedDialog();
        if (!Start()) {
            PostQuitMessage(0);
        }
        break;
    }
}

// The CD music volume menu (menu 28) hands over the choice: 0x90 to 0x94 are
// the five volumes, 0x95 changes nothing. A known choice reopens the menu, an
// unknown ID skips that; either way the CD line of the mixer gets the volume.
// FUNCTION: GRACHTEN 0x00407bc0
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
        goto apply_volume;
    }
    OpenScreen(SCREEN_OPTIONS_MENU);
apply_volume:
    MESetVolume(2, m_config.m_audio.m_musicVolume);
}

// The sound volume menu (menu 29) hands over the choice the same way; a known
// choice reopens the menu, an unknown ID skips that. Either way the audio
// manager, not the mixer, gets the volume.
// FUNCTION: GRACHTEN 0x00407c50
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


// Picks a random track block and object of its own whose name at 0x3c is the
// name of the item source the list holds, and makes the two the championship and the track.
// When there is no match, a random block and a random value of it do.
// FUNCTION: GRACHTEN 0x00407ce0
void CGrachtenApp::ChooseDemoTrack()
{
    if (g_objectList.m_unk0x00 != NULL) {
        std::vector<CGameInfoPair*> pairs;
        std::vector<CGameInfoBlock*> slots;
        unsigned long i;
        unsigned long j;

        for (i = 0; i < (*(std::vector<CGameInfoBlock*>*) &GetGameInfo()->m_unk0x00).size(); i++) {
            for (j = 0;
                    j < (*(std::vector<CGameInfoPair*>*)
                            &(*(std::vector<CGameInfoBlock*>*) &GetGameInfo()->m_unk0x00)[i]->m_unk0x3c).size();
                    j++) {
                CGameInfoPair* pair =
                    (*(std::vector<CGameInfoPair*>*)
                        &(*(std::vector<CGameInfoBlock*>*) &GetGameInfo()->m_unk0x00)[i]->m_unk0x3c)[j];
                if (pair != NULL && _mbscmp((const unsigned char*) (LPCTSTR) pair->m_unk0x3c,
                        (const unsigned char*) (LPCTSTR) g_objectList.m_unk0x00->m_unk0x00) == 0) {
                    pairs.push_back(pair);
                    slots.push_back((*(std::vector<CGameInfoBlock*>*) &GetGameInfo()->m_unk0x00)[i]);
                }
            }
        }

        if (pairs.size() != 0) {
            unsigned long pick = MERandom((int) pairs.size());
            m_track = (unsigned long) pairs[pick];
            m_championship = (CTrackList*) slots[pick];
            return;
        }
    }

    unsigned long value = GetGameInfo()->GetRandomValue();
    m_championship = (CTrackList*) value;
    m_track = ((CGameInfoBlock*) value)->GetRandomValue();
}

// Setters of the shutter, inlined below.
inline void SetShutterUnk0xa8(CShutterControl* p_shutter, bool p_value)
{
    p_shutter->m_unk0xa8 = p_value;
}

inline void SetShutterUnk0xac(CShutterControl* p_shutter, float p_value)
{
    p_shutter->m_unk0xac = p_value;
}

static inline CShutterControl* ShutterOf(CGrachtenApp* p_app)
{
    return (CShutterControl*) (MEReferencable*) p_app->m_loadShutter;
}

// The track block and the track that the caption below names. Each use calls
// the getter again; a local for the track moves four registers.
static inline CGameInfoRecord* BlockOf(CGrachtenApp* p_app)
{
    return (CGameInfoRecord*) p_app->m_championship;
}

static inline CGameInfoRecord* TrackOf(CGrachtenApp* p_app)
{
    return (CGameInfoRecord*) p_app->m_track;
}

// Puts a new shutter in place and sets its caption: the name of the track
// championship, then ", ", string 10008, ": " and the name of the track
// when there is one.
// FUNCTION: GRACHTEN 0x00407ec0
void CGrachtenApp::MakeLoadShutter(bool p_unk1, bool p_unk2)
{
    CShutterControl* shutter = new CShutterControl();
    if (m_loadShutter.m_ptr != shutter) {
        if (m_loadShutter.m_ptr) {
            m_loadShutter.m_ptr->ReleaseCount();
            m_loadShutter.m_ptr = NULL;
        }
        m_loadShutter.m_ptr = shutter;
        ((CRefHolder*) &m_loadShutter)->AddRefHolder();
    }
    ShutterOf(this)->FUN_0044f330(p_unk1);
    ShutterOf(this)->FUN_0044f360(p_unk2);
    SetShutterUnk0xa8(ShutterOf(this), true);
    SetShutterUnk0xac(ShutterOf(this), 0.0f);
    m_loadTotal = 0.0f;
    m_loadStep = 1.0f;
    CString caption;
    CString first = BlockOf(&theApp) ? BlockOf(&theApp)->m_unk0x38 : CString("");
    CString second = TrackOf(&theApp)
                         ? CString(", ") + CString(g_stringTable.GetString(10008)) + CString(": ") +
                               TrackOf(&theApp)->m_unk0x38
                         : CString("");
    caption.Format("%s%s", first, second);
    ShutterOf(&theApp)->SetText(caption);
}
// The progress callback while a level loads: moves the shutter's second
// sprite to the next step and draws one frame.
// FUNCTION: GRACHTEN 0x00408200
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

// FUNCTION: GRACHTEN 0x00408260
bool CGrachtenApp::HasJoystick()
{
    return g_joystick && g_joystick->m_available;
}

// The options menu (COptionsMenu::Open) and CUserController::VTable0x04
// ask this: whether the current profile allows the joystick. The entry's
// m_unk0x0c byte and the joystick itself must both be set. The second bounds
// check before the entry read is redundant but the original has it: the
// ternary makes VC6 mask the pointer branchlessly (docs/COMPILER.md).
// FUNCTION: GRACHTEN 0x00408280
bool CGrachtenApp::UsesJoystick()
{
    return m_config.m_profile >= 0 && m_config.m_profile < m_entries.size()
            && &m_entries[m_config.m_profile] != NULL
            && (m_config.m_profile < m_entries.size()
                ? &m_entries[m_config.m_profile] : NULL)->m_useJoystick
            && HasJoystick();
}

// The registration key of the game holds the player's name; the profile menus
// hand it to SelectProfile the same way. When the current profile already has
// an entry the name is not read again.
// FUNCTION: GRACHTEN 0x00408300
void CGrachtenApp::ChooseFirstProfile()
{
    HKEY hKey;
    DWORD nSize = 0x100;
    DWORD nType = 0;
    char aName[0x100];

    if (m_config.m_profile >= 0 && m_config.m_profile < m_entries.size()
            ? &m_entries[m_config.m_profile] : NULL) {
        return;
    }

    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software\\Davilex\\Shared\\Registration", 0,
            KEY_READ, &hKey) != 0) {
        MEDebugPrint(
            "Unable to open HKEY_LOCAL_MACHINE\\Software\\Davilex\\Shared\\Registration\n");
    }
    else {
        if (RegQueryValueExA(hKey, "FullName", NULL, &nType, (LPBYTE) aName, &nSize) == 0
                && nType == REG_SZ) {
            RegCloseKey(hKey);
            SelectProfile(aName);
            return;
        }
        RegCloseKey(hKey);
        MEDebugPrint("Unable to read FullName from the registry\n");
    }
    SelectProfile(g_stringTable.GetString(0x27a4));
}

// The game looks for both Blaze manager files on CD-ROM drives at startup.
// The caller shows a message when this returns false.
// FUNCTION: GRACHTEN 0x00408400
bool CGrachtenApp::IsCDPresent()
{
    CString idxPath;
    CString datPath;
    bool ok;
    {
        CString name("MEDIA\\BLAZEMGR.idx");
        ok = MEFindOnCD(name, idxPath) & 1;
    }
    {
        CString name("MEDIA\\BLAZEMGR.dat");
        ok = ok & MEFindOnCD(name, datPath);
    }
    ok = ok & MEFileExists(idxPath);
    ok = ok & MEFileExists(datPath);
    return ok;
}

#pragma auto_inline(off) // the original's body is too big to inline
// Saves the high scores.
// FUNCTION: GRACHTEN 0x00408ad0
bool SaveHighScores(const char* p_path, bool p_binary, CHighScores* p_list)
{
    MEIFFOStream writer(p_path, p_binary);
    if (!writer.good()) {
        return false;
    }
    WriteHighScores(&writer, p_list);
    return true;
}
#pragma auto_inline(on)

// VC6 cannot take the address of a destructor, so the two ~vector copies
// are kept by static objects: their CRT start-up stubs register the
// destructors, as they did for the global objects in the original exe
// (the atexit thunks at 0x004e2331 and 0x004e2381 jump to ~vector).
static std::vector<CString> g_wordList;
static std::vector<CProfile> g_entryList;
