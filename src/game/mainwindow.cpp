/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "mainwindow.h"
#include "gameconfig.h"

#include "editcontrol.h"
#include "engine/me3dapi.h"
#include "game/grachtenapp.h"

// Makes a small window first, then centres it at the configured size, or at
// the screen's size when that is smaller.
// The configured width and height are read into locals before the comparison:
// that gives the two tests their opposite jumps (docs/COMPILER.md).
// FUNCTION: GRACHTEN 0x0040ca60
CMainWindow::CMainWindow()
{
    CRect rect(0, 0, 50, 50);
    CreateEx(
        WS_EX_OVERLAPPEDWINDOW,
        AfxRegisterWndClass(0, LoadCursor(NULL, IDC_ARROW)),
        "GrachtenRacer",
        WS_SYSMENU | WS_MINIMIZEBOX,
        rect,
        NULL,
        0
    );
    SendMessage(WM_SETICON, ICON_BIG, (LPARAM) LoadIcon(AfxGetResourceHandle(), MAKEINTRESOURCE(101)));

    int screenWidth = GetSystemMetrics(SM_CXSCREEN);  // name guessed
    int screenHeight = GetSystemMetrics(SM_CYSCREEN); // name guessed
    int maxWidth = theApp.m_config.m_display.m_width;   // name guessed
    int width = screenWidth < maxWidth ? screenWidth : maxWidth; // name guessed
    int maxHeight = theApp.m_config.m_display.m_height; // name guessed
    int height = screenHeight < maxHeight ? screenHeight : maxHeight; // name guessed
    int x = (screenWidth - width) / 2;   // name guessed
    int y = (screenHeight - height) / 2; // name guessed
    CRect windowRect(x, y, x + width, y + height); // name guessed
    MoveWindow(&windowRect);
}

// FUNCTION: GRACHTEN 0x0040cb90
CMainWindow::~CMainWindow()
{
}

// FUNCTION: GRACHTEN 0x0040cba0
LRESULT CMainWindow::WindowProc(UINT p_message, WPARAM p_wParam, LPARAM p_lParam)
{
    if (p_message == WM_SYSCOMMAND) {
        UINT command = p_wParam & 0xfff0;
        if ((command == SC_SCREENSAVE || command == SC_MONITORPOWER) && theApp.m_active) {
            return 0;
        }
    }
    return CFrameWnd::WindowProc(p_message, p_wParam, p_lParam);
}

// The window's message map. The exe maps WM_PAINT, WM_MOVE, WM_CLOSE,
// WM_ACTIVATE and WM_KEYDOWN (entries 0x004ec7e8 up to 0x004ec85c).
BEGIN_MESSAGE_MAP(CMainWindow, CFrameWnd)
    ON_WM_PAINT()
    ON_WM_MOVE()
    ON_WM_CLOSE()
    ON_WM_ACTIVATE()
    ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// FUNCTION: GRACHTEN 0x0040cbf0
void CMainWindow::OnPaint() // name guessed
{
    ::ValidateRect(m_hWnd, NULL);
}

// FUNCTION: GRACHTEN 0x0040cc00
void CMainWindow::OnMove(int x, int y) // name guessed
{
    if (g_3dAPI != NULL) {
        g_3dAPI->UpdateSize();
    }
}

// FUNCTION: GRACHTEN 0x0040cc20
void CMainWindow::OnClose() // name guessed
{
    if (theApp.TryClose()) {
        CFrameWnd::OnClose();
    }
}

// Tells the application object whether the window is the active one; a
// minimised window does not count as active. name guessed
// FUNCTION: GRACHTEN 0x0040cc40
void CMainWindow::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized) // name guessed
{
    theApp.SetActive(nState != WA_INACTIVE && bMinimized != TRUE && !::IsIconic(m_hWnd));
}

// A key goes to the edit control that is being typed into, if any, and then
// on to the base class. name guessed
// FUNCTION: GRACHTEN 0x0040cc80
void CMainWindow::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) // name guessed
{
    if (g_activeEdit != NULL) {
        g_activeEdit->OnKeyDown(nChar, nRepCnt, nFlags);
    }
    CFrameWnd::OnKeyDown(nChar, nRepCnt, nFlags);
}
