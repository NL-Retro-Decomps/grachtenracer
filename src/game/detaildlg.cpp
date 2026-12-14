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
    DDX_Control(p_dx, 0x3fa, m_unk0x5c);
    DDX_Control(p_dx, 0x3f7, m_unk0x98);
    DDX_Control(p_dx, 0x3fb, m_unk0xd4);
    DDX_Control(p_dx, 0x3f8, m_unk0x110);
    DDX_Control(p_dx, 0x3f9, m_unk0x14c);
    DDX_Control(p_dx, IDOK, m_unk0x188);
    DDX_Control(p_dx, IDCANCEL, m_unk0x1c4);
    DDX_Control(p_dx, 0x3ef, m_unk0x200);
    DDX_Control(p_dx, 0x3ee, m_unk0x23c);
    DDX_Control(p_dx, 0x3ed, m_unk0x278);
    DDX_Control(p_dx, 0x3eb, m_unk0x2b4);
    DDX_Control(p_dx, 0x3ec, m_unk0x2f0);
}

// FUNCTION: GRACHTEN 0x00461410
BOOL CDetailDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    SetWindowText(g_stringTable.GetString(10166));

    m_unk0xd4.SetWindowText(g_stringTable.GetString(10169));
    m_unk0x200.AddString(g_stringTable.GetString(10170));
    m_unk0x200.AddString(g_stringTable.GetString(10171));
    m_unk0x200.AddString(g_stringTable.GetString(10172));

    m_unk0x14c.SetWindowText(g_stringTable.GetString(10173));
    m_unk0x23c.AddString(g_stringTable.GetString(10174));
    m_unk0x23c.AddString(g_stringTable.GetString(10175));
    m_unk0x23c.AddString(g_stringTable.GetString(10176));
    m_unk0x23c.AddString(g_stringTable.GetString(10177));

    m_unk0x110.SetWindowText(g_stringTable.GetString(10178));
    m_unk0x278.AddString(g_stringTable.GetString(10179));
    m_unk0x278.AddString(g_stringTable.GetString(10180));
    m_unk0x278.AddString(g_stringTable.GetString(10181));

    m_unk0x98.SetWindowText(g_stringTable.GetString(10182));
    m_unk0x2b4.AddString(g_stringTable.GetString(10183));
    m_unk0x2b4.AddString(g_stringTable.GetString(10184));
    m_unk0x2b4.AddString(g_stringTable.GetString(10185));

    m_unk0x5c.SetWindowText(g_stringTable.GetString(10186));
    m_unk0x2f0.AddString(g_stringTable.GetString(10187));
    m_unk0x2f0.AddString(g_stringTable.GetString(10188));
    m_unk0x2f0.AddString(g_stringTable.GetString(10189));

    m_unk0x188.SetWindowText(g_stringTable.GetString(0));
    m_unk0x1c4.SetWindowText(g_stringTable.GetString(1));

    switch (theApp.m_config.GetUnk0x4c()) {
    case 3:
        m_unk0x23c.SetCurSel(0);
        break;
    case 0:
        m_unk0x23c.SetCurSel(1);
        break;
    case 1:
        m_unk0x23c.SetCurSel(2);
        break;
    case 2:
        m_unk0x23c.SetCurSel(3);
        break;
    }

    m_unk0x2b4.SetCurSel(theApp.m_config.GetUnk0x44());
    m_unk0x2f0.SetCurSel(theApp.m_config.GetUnk0x50());
    m_unk0x200.SetCurSel(theApp.m_config.GetUnk0x54());

    if (theApp.m_config.m_display.HasNoAPI()) {
        m_unk0x278.SetCurSel(0);
        m_unk0x278.EnableWindow(FALSE);
    }
    else {
        m_unk0x278.SetCurSel(theApp.m_config.GetUnk0x48());
    }
    return TRUE;
}

// FUNCTION: GRACHTEN 0x00461800
void CDetailDlg::OnOK()
{
    switch (m_unk0x23c.GetCurSel()) {
    case 0:
        theApp.m_config.SetUnk0x4c(3);
        break;
    case 1:
        theApp.m_config.SetUnk0x4c(0);
        break;
    case 2:
        theApp.m_config.SetUnk0x4c(1);
        break;
    case 3:
        theApp.m_config.SetUnk0x4c(2);
        break;
    }

    theApp.m_config.SetUnk0x48(m_unk0x278.GetCurSel());
    theApp.m_config.SetUnk0x44(m_unk0x2b4.GetCurSel());
    theApp.m_config.SetUnk0x50(m_unk0x2f0.GetCurSel());
    theApp.m_config.SetUnk0x54(m_unk0x200.GetCurSel());
    CDialog::OnOK();
}

// FUNCTION: GRACHTEN 0x004618d0
void CDetailDlg::OnCancel()
{
    CDialog::OnCancel();
}
