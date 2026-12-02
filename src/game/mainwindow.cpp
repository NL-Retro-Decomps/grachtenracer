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

// The window's message map. The exe maps WM_PAINT, WM_MOVE, WM_CLOSE,
// WM_MENUSELECT and WM_KEYDOWN (entries 0x004ec7e8 up to 0x004ec85c).
BEGIN_MESSAGE_MAP(CMainWindow, CFrameWnd)
    ON_WM_PAINT()
    ON_WM_MOVE()
    ON_WM_CLOSE()
    ON_WM_MENUSELECT()
    ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// STUB: GRACHTEN 0x0040cbf0
void CMainWindow::OnPaint() // name guessed
{
    // TODO
}

// STUB: GRACHTEN 0x0040cc00
void CMainWindow::OnMove(int x, int y) // name guessed
{
    // TODO
}

// STUB: GRACHTEN 0x0040cc20
void CMainWindow::OnClose() // name guessed
{
    // TODO
}

// STUB: GRACHTEN 0x0040cc40
void CMainWindow::OnMenuSelect(UINT nItemID, UINT nFlags, HMENU hMenu) // name guessed
{
    // TODO
}

// STUB: GRACHTEN 0x0040cc80
void CMainWindow::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) // name guessed
{
    // TODO
}
