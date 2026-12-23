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
#include "engine/mematerial.h" // FUN_004776c0
#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/memixer.h"
#include "engine/audio/meaudio.h"
#include "gameinfo.h"
#include "module.h"
#include "objectlist.h"
#include "sound.h" // g_stringTable
#include "unknowns.h"
#include "engine/meutil.h" // MEDebugPrint
#include "engine/memath.h" // MERandom (0x0046b720)
#include <mbstring.h> // _mbscmp (0x004b6e4a)
#include "mainwindow.h"
#include "inputdevices.h"
#include "engine/metextureinfo.h"
#include <stdlib.h>

void FUN_0041b560(); // in menumodule.cpp

void MEDeleteLog(); // 0x00469df0, name guessed
void MEDebugCPUInfo(); // 0x00472fc0, name guessed
void SetGameStrings(); // 0x00413530, name guessed
void ReadHighScores(CGameInfoParams& p_params, CGameInfoFile& p_file, CAppRecord* p_list); // name guessed
void ReadProfileEntry(CGameInfoParams& p_params, CGameInfoFile& p_file, CAppEntry& p_entry); // name guessed

// The app's copy of the IDs in game/meiffid.cpp. names guessed
extern MEIffID g_appIdHIGH;
extern MEIffID g_appIdLIST;
extern MEIffID g_appIdPLYR;

// The 3D API in use; defined in engine/mecontrol.cpp. name guessed
extern ME3DAPI* g_unk0x522e6c;
// The MEMaterial default of 0x34; defined in engine/mematerial.cpp. name guessed
extern undefined4 g_unk0x522d4c;
bool MEInputVTable0x10(); // 0x004725d0, name guessed

// The two saves that CGrachtenApp::ExitInstance (0x00405750) calls when a
// list is not empty, and the last thing it calls. names guessed
bool FUN_00408ad0(const char* p_path, bool p_binary, CAppRecord* p_list);
bool FUN_00409fa0(const char* p_path, bool p_binary, std::vector<CAppEntry>* p_list); // in meiffid.cpp

// FUN_00405890 passes this to FUN_004060b0, then sets it to 1.
// GLOBAL: GRACHTEN 0x00509fa4
undefined4 g_unk0x509fa4 = 21; // name guessed

DECOMP_SIZE_ASSERT(CTrackList, 0x5c)

// FUNCTION: GRACHTEN 0x00404f30
CGrachtenApp::CGrachtenApp()
    : m_unk0xc0(0), m_unk0xd0(NULL), m_unk0xe4(), m_config(), m_unk0x154(true), m_unk0x15c(NULL),
      m_loadTotal(0), m_loadStep(1.0f), m_unk0x16c(1.0f), m_unk0x170(false), m_unk0x174(NULL)
{
    // GlobalMemoryStatus wants a MEMORYSTATUS; the original keeps 0x20 bytes
    // on the stack and reads the fourth dword, so it cannot have used the
    // 0x40-byte struct. name guessed
    unsigned long aMem[8]; // name guessed
    GlobalMemoryStatus((LPMEMORYSTATUS) aMem);
    m_unk0x158 = aMem[3]; // name guessed
}

DECOMP_SIZE_ASSERT(CAppEntry, 0x20)
DECOMP_SIZE_ASSERT(CHighScoreEntry, 0x08)
DECOMP_SIZE_ASSERT(CAppRecord, 0x14)

// names guessed
static inline void LoadHighScores(const char* p_path, CAppRecord& p_scores)
{
    CGameInfoParams params(p_path);
    if (!params.m_unk0x00) {
        return;
    }
    params.SetRange(NULL, 0.1f);
    CGameInfoFile file(params);
    if (file.m_unk0x04.m_id != g_appIdHIGH.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                     file.m_unk0x04.GetIdString(), g_appIdHIGH.GetIdString());
        return;
    }
    ReadHighScores(params, file, &p_scores);
    file.Close();
}

// Keep the entries read before an unexpected chunk, as in ReadLevelNames.
// names guessed
static inline void LoadProfiles(const char* p_path, std::vector<CAppEntry>& p_entries)
{
    p_entries.clear();
    CGameInfoParams params(p_path);
    if (!params.m_unk0x00) {
        return;
    }
    params.SetRange(NULL, 0.1f);
    CGameInfoFile file(params);
    if (file.m_unk0x04.m_id != g_appIdLIST.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected a list.\n", p_path,
                     file.m_unk0x04.GetIdString());
        return;
    }
    while (file.NextChunk()) {
        CGameInfoFile chunk(params);
        CAppEntry entry;
        ReadProfileEntry(params, chunk, entry);
        if (chunk.m_unk0x04.m_id != g_appIdPLYR.m_id) {
            MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                         chunk.m_unk0x04.GetIdString(), g_appIdPLYR.GetIdString());
            return;
        }
        p_entries.push_back(entry);
        chunk.Close();
        // The loop calls ~CAppEntry. The error return inlines it.
#pragma inline_depth(0)
    }
#pragma inline_depth()
}

// The game runs its own message loop here and returns FALSE to MFC.
// names guessed
// FUNCTION: GRACHTEN 0x00405030
BOOL CGrachtenApp::InitInstance()
{
    m_unk0x174 = OpenSemaphore(SEMAPHORE_ALL_ACCESS, TRUE, "GrachtenRacerSemaphore");
    if (m_unk0x174) {
        // The original passes a zero release count and uses the previous
        // count as the window handle without checking for failure.
        LONG window;
        ReleaseSemaphore(m_unk0x174, 0, &window);
        MEDebugPrint("Another instance of GrachtenRacer is running, calling show for window handle 0x%x.\n", window);
        SetForegroundWindow((HWND) window);
        exit(0);
    }

    m_pMainWnd = new CMainWindow;
    m_unk0x174 = CreateSemaphore(NULL, (LONG) m_pMainWnd->m_hWnd, (LONG) m_pMainWnd->m_hWnd, "GrachtenRacerSemaphore");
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
    m_unk0x16c = MEGetVolume(2);
    m_unk0x170 = MEIsMuted(2);
    g_textureCache.m_unk0x00 = GetModulePath() + "\\";
    g_textureCache.LoadIndex("Media\\TextureDB.idx", "Media\\TextureDB.dat");
    SetGameStrings();
    g_stringTable.Load("\\media\\language.iff");
    if (!FUN_00408400()) {
        AfxMessageBox(g_stringTable.GetString(10165));
        exit(0);
    }
    CreateInputDevices(0, m_pMainWnd);
    g_unk0x5226d4 = g_mouse;
    LoadHighScores("\\highscore.iff", m_unk0xe4);
    LoadProfiles("\\profile.iff", m_entries);
    if (!m_config.Load("\\GrachtenRacer.cfg")) {
        m_config.SetDefaults();
    }
    FUN_00408300();

    if (__argc > 1) {
        m_pMainWnd->ShowWindow(SW_SHOWMINIMIZED);
        CAdvancedDlg dialog(m_pMainWnd);
        dialog.DoModal();
        m_config.UpdateAPI();
        m_config.FUN_00462020("\\GrachtenRacer.cfg");
        // Keep both size() calls out of line, as in the original.
#pragma inline_depth(0)
        if (m_unk0xe4.m_items.size() != 0) {
            m_unk0xe4.FUN_0040bc30();
            FUN_00408ad0("\\highscore.iff", false, &m_unk0xe4);
        }
        if (m_entries.size() != 0) {
            FUN_00409fa0("\\profile.iff", false, &m_entries);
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
    if (!FUN_00405890()) {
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
        if (m_unk0xd0 && m_unk0x154) {
            int choice = m_unk0xd0->UpdateMusic();
            if (choice) {
                FUN_00406f40(choice);
            }
        }
    } while (!quit);
    return FALSE;
}

// The original owner of this one-line function is unknown. It frees its
// argument through operator delete. The `ret 4` (the callee pops the
// argument) means the original used the __stdcall convention: it is
// called that way from library-side glue at 0x004e8aae.
// name guessed
// FUNCTION: GRACHTEN 0x00405740
void __stdcall DeleteUnknownPtr(void* p_ptr) // name guessed
{
    delete p_ptr;
}

// Closes the game down. It drops the world and the audio manager, switches
// the input devices off, writes the settings, the high scores and the
// profiles, sets the mixer back to the stored volume and mute flag, and
// deletes the main window. Returns 0. name guessed
// FUNCTION: GRACHTEN 0x00405750
int CGrachtenApp::ExitInstance()
{
    FUN_004060b0(0);
    g_objectList.Reset();
    DeleteGameInfo();

    if (m_unk0x15c != NULL) {
        delete m_unk0x15c;
    }
    m_unk0x15c = NULL;

    MEShutdown3D();
    MEDeleteAudioManager();
    if (g_mouse) {
        g_mouse->VTable0x0c(false);
    }
    if (g_joystick) {
        g_joystick->VTable0x0c(false);
    }
    if (g_keyboard) {
        g_keyboard->VTable0x0c(false);
    }

    m_config.FUN_00462020("\\GrachtenRacer.cfg");
    CAppRecord* pRec = &m_unk0xe4; // name guessed
    if (m_unk0xe4.m_items.begin() != NULL && pRec->m_items.end() - m_unk0xe4.m_items.begin() != 0) {
        pRec->FUN_0040bc30();
        FUN_00408ad0("\\highscore.iff", false, pRec);
    }
    std::vector<CAppEntry>* pProfiles = &m_entries; // name guessed
    if (pProfiles->begin() != NULL && pProfiles->end() - pProfiles->begin() != 0) {
        FUN_00409fa0("\\profile.iff", false, pProfiles);
    }

    MESetVolume(2, m_unk0x16c);
    MESetMuted(2, m_unk0x170);
    MEShutdown();

    if (m_pMainWnd != NULL) {
        delete m_pMainWnd;
    }
    m_pMainWnd = NULL;
    if (m_unk0x174 != NULL) {
        CloseHandle(m_unk0x174);
        m_unk0x174 = NULL;
    }

    FUN_0041b560();
    return 0;
}

// Brings the game up: switches the three input devices on, hands the main
// window to the settings, reads the audio settings and starts the audio
// manager with the menu music, and copies what CGameInfo loaded into the app.
// Returns false when the 3D API or the audio manager is not ready.
// name guessed
// FUNCTION: GRACHTEN 0x00405890
bool CGrachtenApp::FUN_00405890() // name guessed
{
    if (g_mouse != NULL) {
        g_mouse->VTable0x0c(true);
    }
    if (g_joystick != NULL) {
        g_joystick->VTable0x0c(true);
    }
    if (g_keyboard != NULL) {
        g_keyboard->VTable0x0c(true);
    }

    m_config.m_display.CreateAPI(m_pMainWnd->m_hWnd);
    if (!g_unk0x522e6c->m_unk0x04) {
        return false;
    }

    switch (m_config.GetUnk0x54()) {
    case 0:
        g_unk0x522d4c = 2;
        break;
    case 1:
        g_unk0x522d4c = 1;
        break;
    case 2:
        g_unk0x522d4c = 0;
        break;
    }

    m_config.m_audio.CreateManager(m_pMainWnd->m_hWnd, "Media\\audioinfo.iff");
    if (!g_audioManager->m_ready) {
        return false;
    }
    m_unk0x15c = g_audioManager->GetStereoSource(
        "Media\\Menu\\MenuMusicLoop.wav", NULL, true);
    MESetVolume(2, m_config.m_audio.m_unk0x08);
    MESetMuted(2, false);

    CGameInfo* pInfo = GetGameInfo(); // name guessed
    if (pInfo == NULL) {
        return false;
    }
    m_unk0xc4 = (CTrackList*) pInfo->GetFirstBlock();
    m_unk0xc8[0] = pInfo->GetUnk();
    m_unk0xc8[1] = (unsigned long) pInfo->GetFirstString();
    m_unk0xc0 = 0;

    FUN_004060b0(g_unk0x509fa4);
    g_unk0x509fa4 = 1;
    return true;
}

// Opens the "advanced" options dialog with the main window minimized, and
// afterwards writes the settings, the high scores and the profiles and puts
// the main window back the way the command line asked for. Returns whether
// the dialog ended with OK. name guessed
// FUNCTION: GRACHTEN 0x004059e0
bool CGrachtenApp::FUN_004059e0() // name guessed
{
    m_pMainWnd->ShowWindow(SW_SHOWMINIMIZED);

    CAdvancedDlg aDlg(m_pMainWnd); // name guessed
    bool bOk = (aDlg.DoModal() == IDOK); // name guessed

    m_config.UpdateAPI();
    m_config.FUN_00462020("\\GrachtenRacer.cfg");

    CAppRecord* pRec = &m_unk0xe4; // name guessed
    if (!pRec->m_items.empty()) {
        pRec->FUN_0040bc30();
        CAppFile aFile("\\highscore.iff", false); // name guessed
        if (aFile.rdstate() == std::ios::goodbit) {
            FUN_0040c3e0(&aFile, pRec);
        }
// The original calls CAppFile's destructor here; /Ob2 would inline it.
#pragma inline_depth(0)
    }
#pragma inline_depth()

    std::vector<CAppEntry>* pProfiles = &m_entries; // name guessed
#pragma inline_depth(0)
    if (pProfiles->size() != 0) {
        FUN_00409fa0("\\profile.iff", false, pProfiles);
    }
#pragma inline_depth()

    m_pMainWnd->ShowWindow(m_nCmdShow);
    m_pMainWnd->UpdateWindow();
    return bOk;
}

// CMainWindow's OnActivate calls this with true when the window becomes active
// and false when it no longer is. The current module hears about it first; without one,
// the flag is only stored. name guessed
// FUNCTION: GRACHTEN 0x00405c20
void CGrachtenApp::FUN_00405c20(bool p_flag) // name guessed
{
    if (m_unk0xd0 != NULL) {
        m_unk0xd0->VTable0x04(p_flag);
        m_unk0x154 = p_flag;
    }
    else {
        m_unk0x154 = p_flag;
    }
}

// CMainWindow's OnClose calls this: it asks the current module whether the
// window may close, and runs FUN_004060b0 when the module says yes.
// Returns true when there is no module. name guessed
// FUNCTION: GRACHTEN 0x00405c60
bool CGrachtenApp::FUN_00405c60() // name guessed
{
    bool bClose = true; // name guessed
    if (m_unk0xd0 != NULL) {
        bClose = m_unk0xd0->VTable0x08();
        if (bClose) {
            FUN_004060b0(0);
        }
    }
    return bClose;
}

// Asks GlobalMemoryStatus again and returns the difference with the number
// the constructor stored at m_unk0x158: how much memory has been used since
// the game started. The debug string at 0x0050dc5c prints it.
// name guessed
// FUNCTION: GRACHTEN 0x00405c90
unsigned long CGrachtenApp::FUN_00405c90() // name guessed
{
    unsigned long aMem[8]; // name guessed
    GlobalMemoryStatus((LPMEMORYSTATUS) aMem);
    return m_unk0x158 - aMem[3];
}

// The single instance of the application object; its constructor and
// destructor run through the CRT start-up table. name guessed
// GLOBAL: GRACHTEN 0x0051feb0
CGrachtenApp theApp;

// The profile the game is playing: CGameConfig::m_unk0x3c holds the index of
// the entry in m_entries, -1 when there is none. Out of range gives NULL.
// name guessed
// FUNCTION: GRACHTEN 0x00405cc0
CAppEntry* CGrachtenApp::FUN_00405cc0() // name guessed
{
    if (m_config.m_unk0x3c >= 0 && m_config.m_unk0x3c < m_entries.size()) {
        return &m_entries[m_config.m_unk0x3c];
    }
    return NULL;
}

// The profile menus use this to make the named profile the current one. The
// name is cut to 15 characters and compared with the second CString of every
// entry (case insensitive). A match stores its index in the settings;
// without one a fresh CAppEntry is appended to m_entries first. name guessed
// FUNCTION: GRACHTEN 0x00405d00
void CGrachtenApp::FUN_00405d00(const char* p_name)
{
    CString name = CString(p_name).Left(15); // name guessed
    for (int i = 0; i < m_entries.size(); i++) {
        if (_stricmp(m_entries[i].m_unk0x04, name) == 0) { // name guessed
            m_config.m_unk0x3c = i;
            return;
        }
    }

    m_entries.push_back(CAppEntry(name));
    m_config.m_unk0x3c = m_entries.size() - 1;
}

// The first CString of the current profile names a CGameInfoBlock; the
// function looks up that block's index in the list at CGameInfo+0x04 and
// the index of p_value in the same list, and says false only when p_value
// comes after the block there. What it is used for is not known yet.
// name guessed
// FUNCTION: GRACHTEN 0x00405ee0
bool CGrachtenApp::FUN_00405ee0(unsigned long p_value) // name guessed
{
    CAppEntry* pEntry; // name guessed
    if (m_config.m_unk0x3c >= 0 && m_config.m_unk0x3c < m_entries.size()) {
        pEntry = &m_entries[m_config.m_unk0x3c];
    }
    else {
        pEntry = NULL;
    }

    CGameInfo* pGameInfo = GetGameInfo();
    if (pEntry == NULL || pGameInfo == NULL) {
        return false;
    }

    int nIndex = pGameInfo->FindIndexByName(pEntry->m_unk0x00); // name guessed
    int nFound = pGameInfo->FindValue(p_value); // name guessed
    return nFound == 0 || nFound <= nIndex + 1;
}

// Same lookup of the current profile's CGameInfoBlock: when it is in the
// list its own list of dwords (0x004028e0) is searched for p_value, and
// otherwise the list at CGameInfo+0xfc is. name guessed
// FUNCTION: GRACHTEN 0x00405f60
bool CGrachtenApp::FUN_00405f60(unsigned long p_value) // name guessed
{
    CAppEntry* pEntry; // name guessed
    if (m_config.m_unk0x3c >= 0 && m_config.m_unk0x3c < m_entries.size()) {
        pEntry = &m_entries[m_config.m_unk0x3c];
    }
    else {
        pEntry = NULL;
    }

    CGameInfo* pGameInfo = GetGameInfo();
    if (pEntry == NULL || pGameInfo == NULL) {
        return false;
    }

    std::vector<CGameInfoBlock*>& rBlocks =
        *(std::vector<CGameInfoBlock*>*) &pGameInfo->m_unk0x00; // name guessed
    int nIndex = pGameInfo->FindIndexByName(pEntry->m_unk0x00); // name guessed
    if (nIndex >= 0 && rBlocks.begin() != NULL
            && nIndex < rBlocks.size()) {
        return rBlocks[nIndex]->HasValue(p_value);
    }

    return pGameInfo->HasValue(p_value);
}

// Refills the global object list: the old entries are dropped, the app's
// dword at 0xcc goes in first with 1, and the dwords of the current track
// block's key slot at 0x4c follow with 2. Filling stops when the list holds
// six entries, and an entry is skipped when it is the object the list's first
// entry points at. What the numbers mean is not known yet. name guessed
// FUNCTION: GRACHTEN 0x00406000
void CGrachtenApp::FUN_00406000(bool p_flag) // name guessed
{
    g_objectList.DropEntries();
    if (m_unk0xc8[1] != 0) {
        g_objectList.AddEntry(1, m_unk0xc8[1]);
    }

    if (p_flag) {
        CObjectEntry* pFirst = g_objectList.m_block.m_first; // name guessed
        for (unsigned long i = 0; i < m_unk0xc4->m_characters.size(); i++) {
            if (pFirst != NULL
                    && (unsigned long) (g_objectList.m_block.m_last - pFirst) >= 6) {
                break;
            }
            if (m_unk0xc8[1] == 0
                    || (unsigned long) m_unk0xc4->m_characters[i] != pFirst->m_unk0x04) {
                g_objectList.AddEntry(2, (unsigned long) m_unk0xc4->m_characters[i]);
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
inline CSoundVolumeMenu::CSoundVolumeMenu(bool p_cdMusic) : m_unk0x9c(p_cdMusic) {} // name guessed

// Closes the module that is on screen and opens another: a menu, a race, the
// award, a movie or the level editor. The menus start the music, the modules
// with a world of their own stop it and load their track. names guessed
// FUNCTION: GRACHTEN 0x004060b0
void CGrachtenApp::FUN_004060b0(int p_unk)
{
    if (m_unk0xd0) {
        m_unk0xd0->VTable0x10();
    }
    delete m_unk0xd0;
    m_unk0xd0 = NULL;
    FUN_0047d020();
    FUN_004776c0();
    m_unk0xc0 = p_unk;
    switch (p_unk) {
    case 0:
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        break;
    case 1:
        m_unk0xd0 = new CMainMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 2:
        m_unk0xd0 = new CChampionshipMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 3:
        m_unk0xd0 = new CCharacterMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 4:
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        FUN_00407ec0(true, false);
        g_objectList.SetSources(m_unk0xc8[0]);
        if (m_unk0x168.m_ptr) {
#pragma inline_depth(0)
            m_unk0x168.Clear();
#pragma inline_depth()
            m_unk0x168.m_ptr = NULL;
        }
        {
            CModule* module = new CChampionshipRaceModule; // name guessed
            m_unk0xd0 = module;
        }
        break;
    case 5:
        m_unk0xd0 = new CAwardModule;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 6:
        m_unk0xd0 = new CChampionshipMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 7:
        m_unk0xd0 = new CTrackMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 8:
        m_unk0xd0 = new CCharacterMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 9:
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        FUN_00407ec0(true, false);
        g_objectList.SetSources(m_unk0xc8[0]);
        if (m_unk0x168.m_ptr) {
            m_unk0x168.m_ptr->ReleaseCount();
            m_unk0x168.m_ptr = NULL;
            ((CRefHolder*) &m_unk0x168)->AddRefHolder();
        }
        {
            CModule* module = new CRaceModule; // name guessed
            m_unk0xd0 = module;
        }
        break;
    case 10:
        m_unk0xc4 = (CTrackList*) &GetGameInfo()->m_unk0x20;
        m_unk0xd0 = new CTrackMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 11:
        m_unk0xd0 = new CCharacterMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 12:
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        FUN_00407ec0(true, false);
        g_objectList.SetSources(m_unk0xc8[0]);
        if (m_unk0x168.m_ptr) {
            m_unk0x168.m_ptr->ReleaseCount();
            m_unk0x168.m_ptr = NULL;
            ((CRefHolder*) &m_unk0x168)->AddRefHolder();
        }
        {
            CModule* module = new CGameModule; // name guessed
            m_unk0xd0 = module;
        }
        break;
    case 13:
        m_unk0xc4 = (CTrackList*) &GetGameInfo()->m_unk0x8c;
        m_unk0xd0 = new CTrackMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 14:
        m_unk0xd0 = new CCharacterMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 15:
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        FUN_00407ec0(false, true);
        g_objectList.SetSources(m_unk0xc8[0]);
        if (m_unk0x168.m_ptr) {
            m_unk0x168.m_ptr->ReleaseCount();
            m_unk0x168.m_ptr = NULL;
            ((CRefHolder*) &m_unk0x168)->AddRefHolder();
        }
        {
            CModule* module = new CRaceModule; // name guessed
            m_unk0xd0 = module;
        }
        break;
    case 16:
        m_unk0xd0 = new CLevelEditor;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        break;
    case 17:
        m_unk0xd0 = new CStaticCreditsModule;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 18:
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        FUN_00407ec0(false, false);
        g_objectList.SetSources(m_unk0xc8[0]);
        if (m_unk0x168.m_ptr) {
            m_unk0x168.m_ptr->ReleaseCount();
            m_unk0x168.m_ptr = NULL;
        }
        {
            CModule* module = new CCreditsModule; // name guessed
            m_unk0xd0 = module;
        }
        break;
    case 19:
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        FUN_00407ec0(false, false);
        g_objectList.SetSources(m_unk0xc8[0]);
        if (m_unk0x168.m_ptr) {
            m_unk0x168.m_ptr->ReleaseCount();
            m_unk0x168.m_ptr = NULL;
        }
        {
            CModule* module = new CHighScoreModule; // name guessed
            m_unk0xd0 = module;
        }
        break;
    case 20:
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        FUN_00407ec0(false, false);
        g_objectList.SetSources(m_unk0xc8[0]);
        if (m_unk0x168.m_ptr) {
            m_unk0x168.m_ptr->ReleaseCount();
            m_unk0x168.m_ptr = NULL;
        }
        {
            CDemoModule* demo = new CDemoModule; // name guessed
            if (demo) {
                demo->m_unk0x64 = 300000;
            }
            m_unk0xd0 = demo;
        }
        break;
    case 21:
        {
            CModule* module = new CMovieModule("Media/Movies/Intro.mpg"); // name guessed
            m_unk0xd0 = module;
        }
        break;
    case 22:
        m_unk0xd0 = new CMovieModule("Media/Movies/Winner.mpg");
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x24();
            m_unk0x15c->VTable0x2c();
        }
        break;
    case 23:
        m_unk0xd0 = new COptionsMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 24:
        m_unk0xd0 = new CProfileMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 25:
        m_unk0xd0 = new CNewProfileMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 26:
        m_unk0xd0 = new CDifficultyMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 27:
        m_unk0xd0 = new CControlsMenu;
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 28:
        m_unk0xd0 = new CSoundVolumeMenu(true);
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    case 29:
        m_unk0xd0 = new CSoundVolumeMenu(false);
        if (m_unk0x15c) {
            m_unk0x15c->VTable0x1c(true);
        }
        break;
    default:
        break;
    }
    MEInputVTable0x10();
    if (m_unk0xd0) {
        m_unk0xd0->VTable0x0c();
    }
}

// The first three lookups in the difficulty menu inline FUN_00405cc0 but
// keep size a call. FUN_00405cc0 itself inlines size.
#pragma inline_depth(0)
static inline unsigned int ProfileCount(const CGrachtenApp* p_app) // name guessed
{
    return p_app->m_entries.size();
}
#pragma inline_depth()

static inline CAppEntry* CurrentProfile(CGrachtenApp* p_app) // name guessed
{
    return p_app->m_config.m_unk0x3c >= 0 && p_app->m_config.m_unk0x3c < ProfileCount(p_app)
        ? &p_app->m_entries[p_app->m_config.m_unk0x3c] : NULL;
}

// Dispatch a nonzero choice from the current module. The profile, difficulty
// and controls menus return to the options menu (23). Names guessed.
// FUNCTION: GRACHTEN 0x00406f40
void CGrachtenApp::FUN_00406f40(int p_id)
{
    if (!p_id) {
        return;
    }

#pragma inline_depth(0)
    switch (m_unk0xc0) {
    case 1:
        FUN_004072b0(p_id);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        FUN_004073b0(p_id);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        FUN_00407830(p_id);
        break;
    case 10:
    case 11:
    case 12:
        FUN_00407690(p_id);
        break;
    case 13:
    case 14:
    case 15:
        FUN_00407760(p_id);
        break;
    case 17:
        switch (p_id) {
        case 21:
            FUN_004060b0(18);
            break;
        case 22:
            FUN_004060b0(1);
            break;
        }
        break;
    case 18:
        switch (p_id) {
        case 19:
            FUN_004060b0(1);
            break;
        case 20:
            FUN_004060b0(13);
            break;
        }
        break;
    case 16:
        FUN_004060b0(1);
        break;
    case 19:
        FUN_004060b0(1);
        break;
    case 20:
        switch (p_id) {
        case 19:
            FUN_004060b0(1);
            break;
        case 26: {
            unsigned long value = GetGameInfo()->GetRandomValue(); // name guessed
            m_unk0xc4 = (CTrackList*) value;
            m_unk0xc8[0] = ((CGameInfoBlock*) value)->GetRandomValue();
            FUN_004060b0(20);
            break;
        }
        }
        break;
    case 21:
        FUN_004060b0(1);
        break;
    case 22:
        FUN_004060b0(1);
        break;
    case 23:
        FUN_00407940(p_id);
        break;
#pragma inline_depth()
    case 24:
        if (p_id >= 37 && p_id < 137) {
            FUN_00405d00(m_entries[p_id - 37].m_unk0x04);
            FUN_004060b0(23);
        }
        else {
            switch (p_id) {
            case 36:
                FUN_004060b0(25);
                break;
            case 138:
                FUN_004060b0(23);
                break;
            }
        }
        break;
    case 25:
        switch (p_id) {
        case 139:
            FUN_004060b0(24);
            break;
        case 140:
            FUN_004060b0(23);
            break;
        }
        break;
    case 26:
        switch (p_id) {
        case 150:
            if (CurrentProfile(this)) {
                CurrentProfile(this)->m_unk0x08 = 0;
            }
            FUN_004060b0(23);
            break;
        case 151:
            if (CurrentProfile(this)) {
#pragma inline_depth(0)
                FUN_00405cc0()->m_unk0x08 = 1;
            }
            goto options;
        case 152:
            if (FUN_00405cc0()) {
                FUN_00405cc0()->m_unk0x08 = 2;
            }
            goto options;
        case 153:
            goto options;
        }
        break;
    case 27:
        switch (p_id) {
        case 141:
            break;
        case 142:
            if (FUN_00405cc0()) {
                FUN_00405cc0()->m_unk0x0c = false;
            }
            break;
        case 143:
            if (FUN_00405cc0()) {
                FUN_00405cc0()->m_unk0x0c = true;
            }
            FUN_004060b0(23);
            return;
        default:
            return;
        }
    options: // The difficulty and controls menus share this return to the options.
        FUN_004060b0(23);
        break;
    case 28:
        FUN_00407bc0(p_id);
        break;
    case 29:
        FUN_00407c50(p_id);
        break;
    }
#pragma inline_depth()
}

// The choice the menu hands over: 1 to 4 open a menu of their own, 5, 7 and 8
// reload the track and open one, and 9 closes the main window. The numbers
// handed to FUN_004060b0 are the menus it opens. names guessed
// FUNCTION: GRACHTEN 0x004072b0
void CGrachtenApp::FUN_004072b0(int p_id) // name guessed
{
    switch (p_id) {
    case 1:
        FUN_004060b0(2);
        break;
    case 2:
        FUN_004060b0(6);
        break;
    case 3:
        FUN_004060b0(10);
        break;
    case 4:
        FUN_004060b0(0x17);
        break;
    case 5:
        FUN_00407ce0();
        m_unk0xc8[1] = 0;
        FUN_00406000(true);
        FUN_004060b0(0x13);
        break;
    case 7:
        FUN_00407ce0();
        m_unk0xc8[1] = 0;
        FUN_00406000(true);
        FUN_004060b0(0x11);
        break;
    case 8:
        FUN_00407ce0();
        m_unk0xc8[1] = 0;
        FUN_00406000(true);
        FUN_004060b0(0x14);
        break;
    case 9:
        if (m_pMainWnd != NULL) {
            PostMessageA(m_pMainWnd->m_hWnd, WM_CLOSE, 0, 0);
        }
        break;
    }
}

// The object list's entries as the vector they are. name guessed
static inline std::vector<CObjectEntry>& ObjectEntries()
{
    return (std::vector<CObjectEntry>&) g_objectList.m_unk0x08;
}

// The championship menus hand over their choice: 10 starts the chosen
// championship at its first track, 14 records the character and clears the
// scores, 16 goes on to the next track or to the end, and 24, after the last
// race, moves the profile's reached championship on when the player won.
// names guessed
// Each way out shows its screen itself: VC6 merges the equal calls again, but
// they are what puts this in esi.
// FUNCTION: GRACHTEN 0x004073b0
void CGrachtenApp::FUN_004073b0(int p_id) // name guessed
{
    switch (p_id) {
    case 10:
        m_unk0xc4 = (CTrackList*) dynamic_cast<CChampionshipMenu*>(m_unk0xd0)->GetSelected();
        m_unk0xc8[0] = (unsigned long) m_unk0xc4->m_entries[0];
        FUN_004060b0(3);
        break;
    case 14: {
        m_unk0xc8[1] = (unsigned long) dynamic_cast<CCharacterMenu*>(m_unk0xd0)->GetSelectedEntry();
        FUN_00406000(true);
        // The original clears the first entry's score every time round.
        for (unsigned int i = 0; i < ObjectEntries().size(); i++) {
            ObjectEntries()[0].m_unk0x0c[7] = 0;
        }
        FUN_004060b0(4);
        break;
    }
    case 15:
        FUN_004060b0(2);
        break;
    case 16: {
        if ((unsigned long) m_unk0xc4->m_entries[m_unk0xc4->m_entries.size() - 1] != m_unk0xc8[0]) {
            // On to the track that follows this one in the championship.
            for (unsigned int j = 0; j < m_unk0xc4->m_entries.size() - 1; j++) {
                if ((unsigned long) m_unk0xc4->m_entries[j] == m_unk0xc8[0]) {
                    m_unk0xc8[0] = (unsigned long) m_unk0xc4->m_entries[j + 1];
                    FUN_004060b0(4);
                    return;
                }
            }
            FUN_004060b0(4);
        }
        else {
            FUN_004060b0(5);
        }
        break;
    }
    case 24: {
        CObjectEntry* pActive = g_objectList.FindActive(); // name guessed
        if (pActive == NULL) {
            FUN_004060b0(1);
            break;
        }
        int score = (int) pActive->m_unk0x0c[7];              // name guessed
        bool bWon = true;                                     // name guessed
        std::vector<CObjectEntry>& entries = ObjectEntries(); // name guessed
        for (unsigned int k = 0; k < entries.size(); k++) {
            if ((int) entries[k].m_unk0x0c[7] > score) {
                bWon = false;
            }
        }
        if (!bWon) {
            FUN_004060b0(1);
            break;
        }
        CGameInfo* pInfo = GetGameInfo(); // name guessed
        int reached = pInfo->FindIndexByName(FUN_00405cc0()->m_unk0x00); // name guessed
        CTrackList* list = m_unk0xc4;                                    // name guessed
        int index = pInfo->FindValue((unsigned long) list);              // name guessed
        if (index > reached) {
            CGameInfoBlock* championship = (CGameInfoBlock*) m_unk0xc4; // name guessed
            FUN_00405cc0()->m_unk0x00 = championship->m_unk0x00.m_unk0x38;
        }
        if (index == ((std::vector<unsigned long>*) &pInfo->m_unk0x00)->size() - 1) {
            FUN_004060b0(22);
            break;
        }
        FUN_004060b0(1);
        break;
    }
    case 11:
    case 19:
        FUN_004060b0(1);
        break;
    }
}

// The same as FUN_00407830 for another pair of menus: records the track and
// the character and opens the next module. names guessed
// FUNCTION: GRACHTEN 0x00407690
void CGrachtenApp::FUN_00407690(int p_id) // name guessed
{
    switch (p_id) {
    case 12:
        m_unk0xc8[0] = (unsigned long) dynamic_cast<CTrackMenu*>(m_unk0xd0)->GetSelected();
        FUN_004060b0(11);
        break;
    case 14:
        m_unk0xc8[1] = (unsigned long) dynamic_cast<CCharacterMenu*>(m_unk0xd0)->GetSelectedEntry();
        FUN_00406000(false);
        FUN_004060b0(12);
        break;
    case 15:
        FUN_004060b0(10);
        break;
    case 13:
    case 19:
        FUN_004060b0(1);
        break;
    }
}

// And once more for a third pair. names guessed
// FUNCTION: GRACHTEN 0x00407760
void CGrachtenApp::FUN_00407760(int p_id) // name guessed
{
    switch (p_id) {
    case 12:
        m_unk0xc8[0] = (unsigned long) dynamic_cast<CTrackMenu*>(m_unk0xd0)->GetSelected();
        FUN_004060b0(14);
        break;
    case 13:
        FUN_004060b0(1);
        break;
    case 14:
        m_unk0xc8[1] = (unsigned long) dynamic_cast<CCharacterMenu*>(m_unk0xd0)->GetSelectedEntry();
        FUN_00406000(true);
        FUN_004060b0(15);
        break;
    case 15:
    case 16:
    case 19:
        FUN_004060b0(13);
        break;
    }
}

// Records what the menu points at -- the championship, the track or the
// character -- and then opens the next module. names guessed
// FUNCTION: GRACHTEN 0x00407830
void CGrachtenApp::FUN_00407830(int p_id) // name guessed
{
    switch (p_id) {
    case 10:
        m_unk0xc4 = (CTrackList*) dynamic_cast<CChampionshipMenu*>(m_unk0xd0)->GetSelected();
        FUN_004060b0(7);
        break;
    case 12:
        m_unk0xc8[0] = (unsigned long) dynamic_cast<CTrackMenu*>(m_unk0xd0)->GetSelected();
        FUN_004060b0(8);
        break;
    case 13:
        FUN_004060b0(6);
        break;
    case 14:
        m_unk0xc8[1] = (unsigned long) dynamic_cast<CCharacterMenu*>(m_unk0xd0)->GetSelectedEntry();
        FUN_00406000(true);
        FUN_004060b0(9);
        break;
    case 15:
    case 16:
        FUN_004060b0(7);
        break;
    case 11:
    case 19:
        FUN_004060b0(1);
        break;
    }
}

// The options menus hand over their choice here. The settings, the high
// scores and the profiles are saved first; then a choice opens another
// menu, switches one of two settings of the current profile, or (34) takes
// the 3D and audio down and brings the game up again with the advanced
// settings dialog, quitting when that fails. names guessed
// FUNCTION: GRACHTEN 0x00407940
void CGrachtenApp::FUN_00407940(int p_id) // name guessed
{
    m_config.FUN_00462020("\\GrachtenRacer.cfg");
    CAppRecord* pRec = &m_unk0xe4; // name guessed
    if (m_unk0xe4.m_items.begin() != NULL && pRec->m_items.end() - m_unk0xe4.m_items.begin() != 0) {
        pRec->FUN_0040bc30();
        FUN_00408ad0("\\highscore.iff", false, pRec);
    }
    std::vector<CAppEntry>* pProfiles = &m_entries; // name guessed
    if (pProfiles->begin() != NULL && pProfiles->end() - pProfiles->begin() != 0) {
        FUN_00409fa0("\\profile.iff", false, pProfiles);
    }

    switch (p_id) {
    case 35:
        FUN_004060b0(1);
        break;
    case 27:
        FUN_004060b0(24);
        break;
    case 28:
        FUN_004060b0(26);
        break;
    case 29:
        FUN_004060b0(27);
        break;
    case 30:
        FUN_00405cc0()->m_unk0x0d = !FUN_00405cc0()->m_unk0x0d;
        FUN_004060b0(23);
        break;
    case 31:
        FUN_00405cc0()->m_unk0x0e = !FUN_00405cc0()->m_unk0x0e;
        FUN_004060b0(23);
        break;
    case 32:
        FUN_004060b0(28);
        break;
    case 33:
        FUN_004060b0(29);
        break;
    case 34:
        FUN_004060b0(0);
        g_objectList.Reset();
        DeleteGameInfo();
        if (m_unk0x15c != NULL) {
            delete m_unk0x15c;
        }
        m_unk0x15c = NULL;
        MEShutdown3D();
        MEDeleteAudioManager();
        if (g_mouse) {
            g_mouse->VTable0x0c(false);
        }
        if (g_joystick) {
            g_joystick->VTable0x0c(false);
        }
        if (g_keyboard) {
            g_keyboard->VTable0x0c(false);
        }
        FUN_004059e0();
        if (!FUN_00405890()) {
            PostQuitMessage(0);
        }
        break;
    }
}

// The CD music volume menu (menu 28) hands over the choice: 0x90 to 0x94 are
// the five volumes, 0x95 changes nothing. A known choice reopens the menu, an
// unknown ID skips that; either way the CD line of the mixer gets the volume.
// names guessed
// FUNCTION: GRACHTEN 0x00407bc0
void CGrachtenApp::FUN_00407bc0(int p_id) // name guessed
{
    switch (p_id) {
    case 0x90:
        m_config.m_audio.m_unk0x08 = 0.2f;
        break;
    case 0x91:
        m_config.m_audio.m_unk0x08 = 0.4f;
        break;
    case 0x92:
        m_config.m_audio.m_unk0x08 = 0.6f;
        break;
    case 0x93:
        m_config.m_audio.m_unk0x08 = 0.8f;
        break;
    case 0x94:
        m_config.m_audio.m_unk0x08 = 1.0f;
        break;
    case 0x95:
        break;
    default:
        goto apply_volume;
    }
    FUN_004060b0(0x17);
apply_volume:
    MESetVolume(2, m_config.m_audio.m_unk0x08);
}

// The sound volume menu (menu 29) hands over the choice the same way; a known
// choice reopens the menu, an unknown ID skips that. Either way the audio
// manager, not the mixer, gets the volume. names guessed
// FUNCTION: GRACHTEN 0x00407c50
void CGrachtenApp::FUN_00407c50(int p_id) // name guessed
{
    switch (p_id) {
    case 0x90:
        m_config.m_audio.m_unk0x0c = 0.2f;
        break;
    case 0x91:
        m_config.m_audio.m_unk0x0c = 0.4f;
        break;
    case 0x92:
        m_config.m_audio.m_unk0x0c = 0.6f;
        break;
    case 0x93:
        m_config.m_audio.m_unk0x0c = 0.8f;
        break;
    case 0x94:
        m_config.m_audio.m_unk0x0c = 1.0f;
        break;
    case 0x95:
        break;
    default:
        goto apply_volume;
    }
    FUN_004060b0(0x17);
apply_volume:
    if (g_audioManager != NULL) {
        g_audioManager->SetVolume(m_config.m_audio.m_unk0x0c);
    }
}


// Picks a random track block and object of its own whose name at 0x3c is the
// name of the item source the list holds, and puts the two at 0xc4 and 0xc8.
// When there is no match, a random block and a random value of it do. names guessed
// FUNCTION: GRACHTEN 0x00407ce0
void CGrachtenApp::FUN_00407ce0() // name guessed
{
    if (g_objectList.m_unk0x00 != NULL) {
        std::vector<CGameInfoPair*> pairs; // name guessed
        std::vector<CGameInfoBlock*> slots; // name guessed
        unsigned long i; // name guessed
        unsigned long j; // name guessed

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
            unsigned long pick = MERandom((int) pairs.size()); // name guessed
            m_unk0xc8[0] = (unsigned long) pairs[pick];
            m_unk0xc4 = (CTrackList*) slots[pick];
            return;
        }
    }

    unsigned long value = GetGameInfo()->GetRandomValue(); // name guessed
    m_unk0xc4 = (CTrackList*) value;
    m_unk0xc8[0] = ((CGameInfoBlock*) value)->GetRandomValue();
}

// Setters of the shutter, inlined below. names guessed
inline void SetShutterUnk0xa8(CShutterControl* p_shutter, bool p_value)
{
    p_shutter->m_unk0xa8 = p_value;
}

inline void SetShutterUnk0xac(CShutterControl* p_shutter, float p_value)
{
    p_shutter->m_unk0xac = p_value;
}

static inline CShutterControl* ShutterOf(CGrachtenApp* p_app) // name guessed
{
    return (CShutterControl*) (MEReferencable*) p_app->m_unk0x168;
}

// The track block and the track that the caption below names. Each use calls
// the getter again; a local for the track moves four registers.
static inline CGameInfoRecord* BlockOf(CGrachtenApp* p_app) // name guessed
{
    return (CGameInfoRecord*) p_app->m_unk0xc4;
}

static inline CGameInfoRecord* TrackOf(CGrachtenApp* p_app) // name guessed
{
    return (CGameInfoRecord*) p_app->m_unk0xc8[0];
}

// Puts a new shutter in place and sets its caption: the name of the track
// block at 0xc4, then ", ", string 10008, ": " and the name of the one at 0xc8
// when there is one. names guessed
// FUNCTION: GRACHTEN 0x00407ec0
void CGrachtenApp::FUN_00407ec0(bool p_unk1, bool p_unk2)
{
    CShutterControl* shutter = new CShutterControl(); // name guessed
    if (m_unk0x168.m_ptr != shutter) {
        if (m_unk0x168.m_ptr) {
            m_unk0x168.m_ptr->ReleaseCount();
            m_unk0x168.m_ptr = NULL;
        }
        m_unk0x168.m_ptr = shutter;
        ((CRefHolder*) &m_unk0x168)->AddRefHolder();
    }
    ShutterOf(this)->FUN_0044f330(p_unk1);
    ShutterOf(this)->FUN_0044f360(p_unk2);
    SetShutterUnk0xa8(ShutterOf(this), true);
    SetShutterUnk0xac(ShutterOf(this), 0.0f);
    m_loadTotal = 0.0f;
    m_loadStep = 1.0f;
    CString caption; // name guessed
    CString first = BlockOf(&theApp) ? BlockOf(&theApp)->m_unk0x38 : CString(""); // name guessed
    CString second = TrackOf(&theApp)
                         ? CString(", ") + CString(g_stringTable.GetString(10008)) + CString(": ") +
                               TrackOf(&theApp)->m_unk0x38
                         : CString(""); // name guessed
    caption.Format("%s%s", first, second);
    ShutterOf(&theApp)->SetText(caption);
}
// The progress callback while a level loads: moves the shutter's second
// sprite to the next step and draws one frame. names guessed
// FUNCTION: GRACHTEN 0x00408200
void FUN_00408200(float p_progress) // name guessed
{
    if (theApp.m_unk0x168.m_ptr) {
        ((CShutterControl*) theApp.m_unk0x168.m_ptr)->m_unk0xac = theApp.m_loadStep * p_progress + theApp.m_loadTotal;
        ((CShutterControl*) theApp.m_unk0x168.m_ptr)->VTable0x08();
        g_unk0x522e6c->VTable0x38();
        ((CShutterControl*) theApp.m_unk0x168.m_ptr)->VTable0x0c();
        g_unk0x522e6c->VTable0x3c();
        g_unk0x522e6c->VTable0x40();
    }
}

// FUNCTION: GRACHTEN 0x00408260
bool CGrachtenApp::HasJoystick() // name guessed
{
    return g_joystick && g_joystick->m_unk0x04;
}

// The options menu (COptionsMenu::VTable0x0c) and CUserController::VTable0x04
// ask this: whether the current profile allows the joystick. The entry's
// m_unk0x0c byte and the joystick itself must both be set. The second bounds
// check before the entry read is redundant but the original has it: the
// ternary makes VC6 mask the pointer branchlessly (docs/COMPILER.md). name guessed
// FUNCTION: GRACHTEN 0x00408280
bool CGrachtenApp::FUN_00408280() // name guessed
{
    return m_config.m_unk0x3c >= 0 && m_config.m_unk0x3c < m_entries.size()
            && &m_entries[m_config.m_unk0x3c] != NULL
            && (m_config.m_unk0x3c < m_entries.size()
                ? &m_entries[m_config.m_unk0x3c] : NULL)->m_unk0x0c
            && HasJoystick();
}

// The registration key of the game holds the player's name; the profile menus
// hand it to FUN_00405d00 the same way. When the current profile already has
// an entry the name is not read again. name guessed
// FUNCTION: GRACHTEN 0x00408300
void CGrachtenApp::FUN_00408300() // name guessed
{
    HKEY hKey;       // name guessed
    DWORD nSize = 0x100; // name guessed
    DWORD nType = 0; // name guessed
    char aName[0x100]; // name guessed

    if (m_config.m_unk0x3c >= 0 && m_config.m_unk0x3c < m_entries.size()
            ? &m_entries[m_config.m_unk0x3c] : NULL) {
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
            FUN_00405d00(aName);
            return;
        }
        RegCloseKey(hKey);
        MEDebugPrint("Unable to read FullName from the registry\n");
    }
    FUN_00405d00(g_stringTable.GetString(0x27a4));
}

// The game looks for both Blaze manager files on CD-ROM drives at startup.
// The caller shows a message when this returns false. name guessed
// FUNCTION: GRACHTEN 0x00408400
bool CGrachtenApp::FUN_00408400() // name guessed
{
    CString idxPath; // name guessed
    CString datPath; // name guessed
    bool ok; // name guessed
    {
        CString name("MEDIA\\BLAZEMGR.idx"); // name guessed
        ok = FUN_00469f20(name, idxPath) & 1;
    }
    {
        CString name("MEDIA\\BLAZEMGR.dat"); // name guessed
        ok = ok & FUN_00469f20(name, datPath);
    }
    ok = ok & MEFileExists(idxPath);
    ok = ok & MEFileExists(datPath);
    return ok;
}

#pragma auto_inline(off) // the original's body is too big to inline
// Saves the high scores. name guessed
// FUNCTION: GRACHTEN 0x00408ad0
bool FUN_00408ad0(const char* p_path, bool p_binary, CAppRecord* p_list)
{
    CAppFile file(p_path, p_binary); // name guessed
    if (!file.good()) {
        return false;
    }
    FUN_0040c3e0(&file, p_list);
    return true;
}
#pragma auto_inline(on)

// VC6 cannot take the address of a destructor, so the two ~vector copies
// are kept by static objects: their CRT start-up stubs register the
// destructors, as they did for the global objects in the original exe
// (the atexit thunks at 0x004e2331 and 0x004e2381 jump to ~vector).
// name guessed
static std::vector<CString> g_wordList; // name guessed
// name guessed
static std::vector<CAppEntry> g_entryList; // name guessed
