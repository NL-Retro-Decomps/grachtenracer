#include "grachtenapp.h"
#include "engine/meinput.h"

// STUB: GRACHTEN 0x00404f30
CGrachtenApp::CGrachtenApp()
{
    // TODO
}

DECOMP_SIZE_ASSERT(CAppEntry, 0x20)
DECOMP_SIZE_ASSERT(CRefPtr, 0x04)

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

// FUNCTION: GRACHTEN 0x00408260
bool CGrachtenApp::HasJoystick() // name guessed
{
    return g_joystick && g_joystick->m_unk0x04;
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

// STUB: GRACHTEN 0x0040b980
CAppRecord::~CAppRecord()
{
    // TODO
}
