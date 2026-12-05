#include "menu.h"

// Keeps COptionsMenu's vtable and the compiler's destructor in the build;
// the original builds the menu inside 0x004060b0, which is not decompiled yet.
COptionsMenu::COptionsMenu()
{
}

// FUNCTION: GRACHTEN 0x00406a40
CString COptionsMenu::VTable0x18()
{
    return "OptionsMenu";
}

// FUNCTION: GRACHTEN 0x00406a70
undefined4 COptionsMenu::VTable0x1c()
{
    return 0x2739;
}

// FUNCTION: GRACHTEN 0x00406a80
int COptionsMenu::VTable0x24()
{
    return 0x23;
}
