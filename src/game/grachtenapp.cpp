#include "grachtenapp.h"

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

// STUB: GRACHTEN 0x0040b980
CAppRecord::~CAppRecord()
{
    // TODO
}
