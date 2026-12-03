#include "menu.h"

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
