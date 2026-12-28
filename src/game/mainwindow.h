/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <afxwin.h>

#include "decomp.h"

// The game's MFC frame window. The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004ec87c
class CMainWindow : public CFrameWnd {
public:
    CMainWindow();
    // FUNCTION: GRACHTEN 0x0040cb70
    // CMainWindow::`scalar deleting destructor'
    virtual ~CMainWindow();

protected:
    virtual LRESULT WindowProc(UINT p_message, WPARAM p_wParam, LPARAM p_lParam); // vtable+0x98

    afx_msg void OnPaint();     // guessed name
    afx_msg void OnMove(int x, int y); // guessed name
    afx_msg void OnClose();     // guessed name
    afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized); // guessed name
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags); // guessed name

    DECLARE_MESSAGE_MAP()
};
// SYNTHETIC: GRACHTEN 0x0040ca50
// CMainWindow::GetMessageMap


// GLOBAL: GRACHTEN 0x004ec7e0
// CMainWindow::messageMap

#endif // MAINWINDOW_H
