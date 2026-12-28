/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef ADVANCEDDLG_H
#define ADVANCEDDLG_H

#include <afxwin.h>

#include "decomp.h"

// The game's "advanced" options dialog (resource 0x81): four buttons that
// open the video, audio, details and trouble dialogs, plus a close button.
// The class name comes from the RTTI; the base class and the member names
// are guesses.
// VTABLE: GRACHTEN 0x004edcec
// SIZE 0x188
class CAdvancedDlg : public CDialog {
public:
    CAdvancedDlg(CWnd* p_parent = NULL); // p_parent name guessed

    // FUNCTION: GRACHTEN 0x004609b0
    // CAdvancedDlg::`scalar deleting destructor'

protected:
    void DoDataExchange(CDataExchange* p_dx); // vtable+0x84
    BOOL OnInitDialog();                      // vtable+0xbc

public:
    DECLARE_MESSAGE_MAP()

    afx_msg void OnVideo(); // guessed name (command 0x3f5), opens the video dialog
    afx_msg void OnAudio(); // guessed name (command 0x3f6), opens the audio dialog
    afx_msg void OnDetails(); // guessed name (command 0x3f7), opens CDetailDlg
    afx_msg void OnTrouble(); // guessed name (command 0x3f8), opens CTroubleDlg

    CButton m_closeButton;   // 0x5c, IDOK
    CButton m_videoButton;   // 0x98, command 0x3f5
    CButton m_troubleButton; // 0xd4, command 0x3f8
    CButton m_audioButton;   // 0x110, command 0x3f6
    CButton m_detailsButton; // 0x14c, command 0x3f7
};
// SYNTHETIC: GRACHTEN 0x004608e0
// CAdvancedDlg::GetMessageMap

// The compiler's destructor. The linker kept the copy from the file of
// CGrachtenApp, which opens this dialog.
// SYNTHETIC: GRACHTEN 0x00405b90
// CAdvancedDlg::~CAdvancedDlg

// GLOBAL: GRACHTEN 0x004edc68
// CAdvancedDlg::messageMap

#endif // ADVANCEDDLG_H
