#include "engine/meinput.h"

// STUB: GRACHTEN 0x00486f70
MEWindowsMouse::MEWindowsMouse(undefined4 p_unk)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00487010
CString MEWindowsMouse::GetName()
{
    return "Windows Mouse";
}

// FUNCTION: GRACHTEN 0x00487060
MEWindowsMouse::~MEWindowsMouse()
{
    // Bring the cursor's display count back to zero.
    int diff = -ShowCursor(TRUE);
    if (diff != 0) {
        if (diff < 0) {
            for (int i = 0; i < -diff; i++) {
                ShowCursor(FALSE);
            }
        }
        else if (diff > 0) {
            for (int j = 0; j < diff; j++) {
                ShowCursor(TRUE);
            }
        }
    }
    ReleaseCapture();
}
