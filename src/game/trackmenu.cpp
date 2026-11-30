#include "menu.h"

// FUNCTION: GRACHTEN 0x0041e2b0
CString CTrackMenu::VTable0x18()
{
    return IsUnk0x51ff70(6, 7, 8, 9) ? "TrackMenu" : "SightTrackMenu";
}

// FUNCTION: GRACHTEN 0x0041e310
undefined4 CTrackMenu::VTable0x1c()
{
    return IsUnk0x51ff70(6, 7, 8, 9) ? 0x272d : 0x272f;
}

// FUNCTION: GRACHTEN 0x0041e370
int CTrackMenu::VTable0x24()
{
    return 13;
}
