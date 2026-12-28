/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef TROUBLEDLG_H
#define TROUBLEDLG_H

#include <afxwin.h>

#include "decomp.h"

// The game's "trouble" dialog (resource 0x70): four check boxes that switch
// off settings that can cause problems, plus OK and Cancel. The class name
// comes from the RTTI; the base class and the member names are guesses.
// VTABLE: GRACHTEN 0x004ee124
// SIZE 0x200
class CTroubleDlg : public CDialog {
public:
    CTroubleDlg(CWnd* p_parent = NULL);

    // FUNCTION: GRACHTEN 0x00462610
    // CTroubleDlg::`scalar deleting destructor'

protected:
    void DoDataExchange(CDataExchange* p_dx); // vtable+0x84
    BOOL OnInitDialog();                      // vtable+0xbc
    void OnOK();                              // vtable+0xc4

public:
    CButton m_ok;           // 0x5c, IDOK
    CButton m_cancel;       // 0x98, IDCANCEL
    CStatic m_text;         // 0xd4
    CButton m_directX7;     // 0x110
    CButton m_mipMapping;   // 0x14c
    CButton m_playVideos;   // 0x188
    CButton m_8BitTextures; // 0x1c4

    DECLARE_MESSAGE_MAP()
};
// SYNTHETIC: GRACHTEN 0x00462510
// CTroubleDlg::GetMessageMap

// The compiler's destructor. The linker kept the copy from the file of
// CAdvancedDlg, which opens this dialog.
// SYNTHETIC: GRACHTEN 0x00461080
// CTroubleDlg::~CTroubleDlg

// GLOBAL: GRACHTEN 0x004ee100
// CTroubleDlg::messageMap

#endif // TROUBLEDLG_H
