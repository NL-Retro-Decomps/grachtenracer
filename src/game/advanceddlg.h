#ifndef ADVANCEDDLG_H
#define ADVANCEDDLG_H

#include <afxwin.h>

#include "decomp.h"

// The game's "advanced" options dialog. Only the message map is placed
// so far; the class name comes from the RTTI, the base class is guessed.
// SIZE: unknown, the members are not decompiled yet
class CAdvancedDlg : public CDialog {
public:
    DECLARE_MESSAGE_MAP()

    afx_msg void OnCmd1013(); // guessed name (command 0x3f5)
    afx_msg void OnCmd1014(); // guessed name (command 0x3f6)
    afx_msg void OnCmd1015(); // guessed name (command 0x3f7)
    afx_msg void OnCmd1016(); // guessed name (command 0x3f8)
};
// SYNTHETIC: GRACHTEN 0x004608e0
// CAdvancedDlg::GetMessageMap


#endif // ADVANCEDDLG_H
