#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <afxwin.h>

#include "decomp.h"

// The game's MFC frame window. The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004ec87c
class CMainWindow : public CFrameWnd {
public:
    // FUNCTION: GRACHTEN 0x0040cb70
    // CMainWindow::`scalar deleting destructor'
    virtual ~CMainWindow();

protected:
    virtual LRESULT WindowProc(UINT p_message, WPARAM p_wParam, LPARAM p_lParam); // vtable+0x98
};

// While set, the window refuses the screen saver and monitor power-off.
// name guessed
extern bool g_unk0x520004;

#endif // MAINWINDOW_H
