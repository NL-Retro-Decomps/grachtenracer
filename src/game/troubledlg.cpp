/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "troubledlg.h"
#include "grachtenapp.h" // theApp.m_config

#include "gameconfig.h"
#include "sound.h"

DECOMP_SIZE_ASSERT(CTroubleDlg, 0x200)

// The message map at 0x004ee108 has no entries.
BEGIN_MESSAGE_MAP(CTroubleDlg, CDialog)
END_MESSAGE_MAP()

// FUNCTION: GRACHTEN 0x00462520
CTroubleDlg::CTroubleDlg(CWnd* p_parent) : CDialog(0x70, p_parent)
{
}

// FUNCTION: GRACHTEN 0x00462630
void CTroubleDlg::DoDataExchange(CDataExchange* p_dx)
{
    DDX_Control(p_dx, IDOK, m_ok);
    DDX_Control(p_dx, IDCANCEL, m_cancel);
    DDX_Control(p_dx, 0x3fc, m_text);
    DDX_Control(p_dx, 0x3f8, m_directX7);
    DDX_Control(p_dx, 0x3f7, m_mipMapping);
    DDX_Control(p_dx, 0x3f6, m_playVideos);
    DDX_Control(p_dx, 0x3f5, m_8BitTextures);
}

// FUNCTION: GRACHTEN 0x004626c0
BOOL CTroubleDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetWindowText(g_stringTable.GetString(10167));
    m_text.SetWindowText(g_stringTable.GetString(10190));
    m_playVideos.SetWindowText(g_stringTable.GetString(10191));
    m_8BitTextures.SetWindowText(g_stringTable.GetString(10192));
    m_mipMapping.SetWindowText(g_stringTable.GetString(10193));
    m_directX7.SetWindowText(g_stringTable.GetString(10194));

    m_playVideos.SetCheck(!theApp.m_config.GetSkipVideosByte());
    m_8BitTextures.SetCheck(!theApp.m_config.m_display.m_no8BitTextures);
    m_mipMapping.SetCheck(!theApp.m_config.m_display.m_noMipMapping);
    m_directX7.SetCheck(!theApp.m_config.m_useDirectX5);

    m_ok.SetWindowText(g_stringTable.GetString(0));
    m_cancel.SetWindowText(g_stringTable.GetString(1));
    return TRUE;
}

// FUNCTION: GRACHTEN 0x00462820
void CTroubleDlg::OnOK()
{
    theApp.m_config.SetSkipVideos(m_playVideos.GetCheck() == 0);
    theApp.m_config.m_display.m_no8BitTextures = m_8BitTextures.GetCheck() == 0;
    theApp.m_config.m_display.m_noMipMapping = m_mipMapping.GetCheck() == 0;
    theApp.m_config.m_useDirectX5 = m_directX7.GetCheck() == 0;
    CDialog::OnOK();
}
