/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_AFXWIN_H
#define PORT_AFXWIN_H

// The part of MFC's window header that the renderer's base class uses, and the
// names the declarations of the game's own windows need.

#include <afx.h>

class CBrush {
public:
    CBrush(COLORREF p_color) : m_brush(CreateSolidBrush(p_color)) {}
    ~CBrush() { DeleteObject(m_brush); }
    operator HBRUSH() const { return m_brush; }

private:
    CBrush(const CBrush&);
    CBrush& operator=(const CBrush&);

    HBRUSH m_brush;
};

class CWnd {};
class CDialog : public CWnd {};
class CWinApp {
public:
    CWnd* m_pMainWnd;
};

#endif // PORT_AFXWIN_H
