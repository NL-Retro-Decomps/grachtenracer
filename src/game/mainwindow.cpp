#include "mainwindow.h"

// GLOBAL: GRACHTEN 0x00520004
bool g_unk0x520004;

// FUNCTION: GRACHTEN 0x0040cb90
CMainWindow::~CMainWindow()
{
}

// FUNCTION: GRACHTEN 0x0040cba0
LRESULT CMainWindow::WindowProc(UINT p_message, WPARAM p_wParam, LPARAM p_lParam)
{
    if (p_message == WM_SYSCOMMAND) {
        UINT command = p_wParam & 0xfff0;
        if ((command == SC_SCREENSAVE || command == SC_MONITORPOWER) && g_unk0x520004) {
            return 0;
        }
    }
    return CFrameWnd::WindowProc(p_message, p_wParam, p_lParam);
}
