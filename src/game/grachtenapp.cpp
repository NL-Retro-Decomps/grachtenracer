#include "grachtenapp.h"
#include "engine/meinput.h"
#include "engine/memixer.h"
#include "engine/audio/meaudio.h"
#include "gameinfo.h"
#include "objectlist.h"

// FUNCTION: GRACHTEN 0x00404f30
CGrachtenApp::CGrachtenApp()
    : m_unk0xc0(0), m_unk0xd0(0), m_unk0xe4(), m_config(), m_unk0x154(true), m_unk0x15c(NULL),
      m_unk0x160(0), m_unk0x164(1.0f), m_unk0x16c(1.0f), m_unk0x170(false), m_unk0x174(NULL)
{
    // GlobalMemoryStatus wants a MEMORYSTATUS; the original keeps 0x20 bytes
    // on the stack and reads the fourth dword, so it cannot have used the
    // 0x40-byte struct. name guessed
    unsigned long aMem[8]; // name guessed
    GlobalMemoryStatus((LPMEMORYSTATUS) aMem);
    m_unk0x158 = aMem[3]; // name guessed
}

DECOMP_SIZE_ASSERT(CAppEntry, 0x20)
DECOMP_SIZE_ASSERT(CAppRecord, 0x14)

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
        FUN_00408ad0("\\highscore.iff", 0, pRec);
    }
    std::vector<CAppEntry>* pProfiles = &m_entries; // name guessed
    if (pProfiles->begin() != NULL && pProfiles->end() - pProfiles->begin() != 0) {
        FUN_00409fa0("\\profile.iff", 0, pProfiles);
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

// The single instance of the application object; its constructor and
// destructor run through the CRT start-up table. name guessed
// GLOBAL: GRACHTEN 0x0051feb0
CGrachtenApp theApp;

// STUB: GRACHTEN 0x00405cc0
CAppEntry* CGrachtenApp::FUN_00405cc0()
{
    // TODO
    return NULL;
}

// STUB: GRACHTEN 0x00405d00
void CGrachtenApp::FUN_00405d00(const char* p_name)
{
    // TODO
}

// STUB: GRACHTEN 0x004060b0
void CGrachtenApp::FUN_004060b0(int p_unk)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00408260
bool CGrachtenApp::HasJoystick() // name guessed
{
    return g_joystick && g_joystick->m_unk0x04;
}

// STUB: GRACHTEN 0x00408ad0
void FUN_00408ad0(const char* p_path, int p_unk, CAppRecord* p_list)
{
    // TODO
}

// STUB: GRACHTEN 0x00409fa0
void FUN_00409fa0(const char* p_path, int p_unk, std::vector<CAppEntry>* p_list)
{
    // TODO
}

// The original exe has no decompiled function using these std::vector
// instantiations yet: the CGrachtenApp methods that call them (calls at
// 0x004055b8, 0x00405668 and 0x00405db2) are still to do. Taking the
// members' address here instantiates the shared copies the original obj
// kept and keeps the linker from dropping them. Delete these holders once
// those methods are decompiled.
static CAppEntry* (std::vector<CAppEntry>::*const g_insertOne)(CAppEntry*, const CAppEntry&) =
    &std::vector<CAppEntry>::insert;
static void (std::vector<CAppEntry>::*const g_insertMany)(CAppEntry*, unsigned int, const CAppEntry&) =
    &std::vector<CAppEntry>::insert;

// VC6 cannot take the address of a destructor, so the two ~vector copies
// are kept by static objects: their CRT start-up stubs register the
// destructors, as they did for the global objects in the original exe
// (the atexit thunks at 0x004e2331 and 0x004e2381 jump to ~vector).
// name guessed
static std::vector<CString> g_wordList; // name guessed
// name guessed
static std::vector<CAppEntry> g_entryList; // name guessed

// The static above did not keep ~vector<CString>; this explicit call does.
// Depth 0 keeps the call out of line. Delete this when the CGrachtenApp
// method that uses the word list is decompiled.
// not in the exe, name guessed
#pragma inline_depth(0)
void CGrachtenApp::DropWordList()
{
    g_wordList.~vector();
}
#pragma inline_depth()

// STUB: GRACHTEN 0x0040b960
CAppRecord::CAppRecord()
    : m_unk0x10(0)
{
    // TODO
}

// STUB: GRACHTEN 0x0040b980
CAppRecord::~CAppRecord()
{
    // TODO
}

// STUB: GRACHTEN 0x0040bc30
void CAppRecord::FUN_0040bc30()
{
    // TODO
}

// STUB: GRACHTEN 0x0041b560
void FUN_0041b560()
{
    // TODO
}
