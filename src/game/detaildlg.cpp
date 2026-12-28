/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "detaildlg.h"
#include "grachtenapp.h" // theApp.m_config

#include "gameconfig.h"
#include "sound.h"

DECOMP_SIZE_ASSERT(CDetailDlg, 0x32c)

// The message map at 0x004ede88 has no entries: BEGIN_MESSAGE_MAP straight
// followed by END_OF_MESSAGE_MAP.
BEGIN_MESSAGE_MAP(CDetailDlg, CDialog)
END_MESSAGE_MAP()

// FUNCTION: GRACHTEN 0x004611a0
CDetailDlg::CDetailDlg(CWnd* p_parent) : CDialog(0x68, p_parent)
{
}

// FUNCTION: GRACHTEN 0x00461330
void CDetailDlg::DoDataExchange(CDataExchange* p_dx)
{
    DDX_Control(p_dx, 0x3fa, m_waterLabel);
    DDX_Control(p_dx, 0x3f7, m_viewDistanceLabel);
    DDX_Control(p_dx, 0x3fb, m_textureLabel);
    DDX_Control(p_dx, 0x3f8, m_effectsLabel);
    DDX_Control(p_dx, 0x3f9, m_sceneryLabel);
    DDX_Control(p_dx, IDOK, m_ok);
    DDX_Control(p_dx, IDCANCEL, m_cancel);
    DDX_Control(p_dx, 0x3ef, m_textureDetail);
    DDX_Control(p_dx, 0x3ee, m_sceneryDetail);
    DDX_Control(p_dx, 0x3ed, m_effects);
    DDX_Control(p_dx, 0x3eb, m_viewDistance);
    DDX_Control(p_dx, 0x3ec, m_waterDetail);
}

// FUNCTION: GRACHTEN 0x00461410
BOOL CDetailDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetWindowText(g_stringTable.GetString(10166));

    m_textureLabel.SetWindowText(g_stringTable.GetString(10169));
    m_textureDetail.AddString(g_stringTable.GetString(10170));
    m_textureDetail.AddString(g_stringTable.GetString(10171));
    m_textureDetail.AddString(g_stringTable.GetString(10172));

    m_sceneryLabel.SetWindowText(g_stringTable.GetString(10173));
    m_sceneryDetail.AddString(g_stringTable.GetString(10174));
    m_sceneryDetail.AddString(g_stringTable.GetString(10175));
    m_sceneryDetail.AddString(g_stringTable.GetString(10176));
    m_sceneryDetail.AddString(g_stringTable.GetString(10177));

    m_effectsLabel.SetWindowText(g_stringTable.GetString(10178));
    m_effects.AddString(g_stringTable.GetString(10179));
    m_effects.AddString(g_stringTable.GetString(10180));
    m_effects.AddString(g_stringTable.GetString(10181));

    m_viewDistanceLabel.SetWindowText(g_stringTable.GetString(10182));
    m_viewDistance.AddString(g_stringTable.GetString(10183));
    m_viewDistance.AddString(g_stringTable.GetString(10184));
    m_viewDistance.AddString(g_stringTable.GetString(10185));

    m_waterLabel.SetWindowText(g_stringTable.GetString(10186));
    m_waterDetail.AddString(g_stringTable.GetString(10187));
    m_waterDetail.AddString(g_stringTable.GetString(10188));
    m_waterDetail.AddString(g_stringTable.GetString(10189));

    m_ok.SetWindowText(g_stringTable.GetString(0));
    m_cancel.SetWindowText(g_stringTable.GetString(1));

    switch (theApp.m_config.GetSceneryDetail()) {
    case 3:
        m_sceneryDetail.SetCurSel(0);
        break;
    case 0:
        m_sceneryDetail.SetCurSel(1);
        break;
    case 1:
        m_sceneryDetail.SetCurSel(2);
        break;
    case 2:
        m_sceneryDetail.SetCurSel(3);
        break;
    }

    m_viewDistance.SetCurSel(theApp.m_config.GetViewDistance());
    m_waterDetail.SetCurSel(theApp.m_config.GetWaterDetail());
    m_textureDetail.SetCurSel(theApp.m_config.GetTextureDetail());

    if (theApp.m_config.m_display.IsSoftwareMode()) {
        m_effects.SetCurSel(0);
        m_effects.EnableWindow(FALSE);
    }
    else {
        m_effects.SetCurSel(theApp.m_config.GetEffects());
    }
    return TRUE;
}

// FUNCTION: GRACHTEN 0x00461800
void CDetailDlg::OnOK()
{
    switch (m_sceneryDetail.GetCurSel()) {
    case 0:
        theApp.m_config.SetSceneryDetail(3);
        break;
    case 1:
        theApp.m_config.SetSceneryDetail(0);
        break;
    case 2:
        theApp.m_config.SetSceneryDetail(1);
        break;
    case 3:
        theApp.m_config.SetSceneryDetail(2);
        break;
    }

    theApp.m_config.SetEffects(m_effects.GetCurSel());
    theApp.m_config.SetViewDistance(m_viewDistance.GetCurSel());
    theApp.m_config.SetWaterDetail(m_waterDetail.GetCurSel());
    theApp.m_config.SetTextureDetail(m_textureDetail.GetCurSel());
    CDialog::OnOK();
}

// FUNCTION: GRACHTEN 0x004618d0
void CDetailDlg::OnCancel()
{
    CDialog::OnCancel();
}
