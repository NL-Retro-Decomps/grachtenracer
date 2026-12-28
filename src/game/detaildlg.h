/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef DETAILDLG_H
#define DETAILDLG_H

#include <afxwin.h>

#include "decomp.h"

// The game's "details" dialog (resource 0x68): five combo boxes with their
// labels, plus OK and Cancel. The class name comes from the RTTI; the base
// class and the member names are guesses.
// VTABLE: GRACHTEN 0x004edea4
// SIZE 0x32c
class CDetailDlg : public CDialog {
public:
    CDetailDlg(CWnd* p_parent = NULL);

    // FUNCTION: GRACHTEN 0x00461310
    // CDetailDlg::`scalar deleting destructor'

protected:
    void DoDataExchange(CDataExchange* p_dx); // vtable+0x84
    BOOL OnInitDialog();                      // vtable+0xbc
    void OnOK();                              // vtable+0xc4
    void OnCancel();                          // vtable+0xc8

public:
    CStatic m_waterLabel;        // 0x5c
    CStatic m_viewDistanceLabel; // 0x98
    CStatic m_textureLabel;      // 0xd4
    CStatic m_effectsLabel;      // 0x110
    CStatic m_sceneryLabel;      // 0x14c
    CButton m_ok;                // 0x188, IDOK
    CButton m_cancel;            // 0x1c4, IDCANCEL
    CComboBox m_textureDetail;   // 0x200, three choices
    CComboBox m_sceneryDetail;   // 0x23c, four choices
    CComboBox m_effects;         // 0x278, three choices
    CComboBox m_viewDistance;    // 0x2b4, three choices
    CComboBox m_waterDetail;     // 0x2f0, three choices

    DECLARE_MESSAGE_MAP()
};
// SYNTHETIC: GRACHTEN 0x00461190
// CDetailDlg::GetMessageMap

// The compiler's destructor. The linker kept the copy from the file of
// CAdvancedDlg, which opens this dialog.
// SYNTHETIC: GRACHTEN 0x00460e90
// CDetailDlg::~CDetailDlg

// GLOBAL: GRACHTEN 0x004ede80
// CDetailDlg::messageMap

#endif // DETAILDLG_H
