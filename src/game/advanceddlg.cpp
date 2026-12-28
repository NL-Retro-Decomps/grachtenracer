/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "advanceddlg.h"
#include "sound.h" // g_stringTable

DECOMP_SIZE_ASSERT(CAdvancedDlg, 0x188)

// FUNCTION: GRACHTEN 0x004608f0
CAdvancedDlg::CAdvancedDlg(CWnd* p_parent) : CDialog(0x81, p_parent)
{
}

// FUNCTION: GRACHTEN 0x004609d0
void CAdvancedDlg::DoDataExchange(CDataExchange* p_dx)
{
    DDX_Control(p_dx, IDOK, m_closeButton);
    DDX_Control(p_dx, 0x3f5, m_videoButton);
    DDX_Control(p_dx, 0x3f8, m_troubleButton);
    DDX_Control(p_dx, 0x3f6, m_audioButton);
    DDX_Control(p_dx, 0x3f7, m_detailsButton);
}

// FUNCTION: GRACHTEN 0x00460a40
BOOL CAdvancedDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetWindowText(g_stringTable.GetString(10145));
    m_videoButton.SetWindowText(g_stringTable.GetString(100));
    m_troubleButton.SetWindowText(g_stringTable.GetString(10167));
    m_audioButton.SetWindowText(g_stringTable.GetString(200));
    m_detailsButton.SetWindowText(g_stringTable.GetString(10166));
    m_closeButton.SetWindowText(g_stringTable.GetString(10168));
    return TRUE;
}
