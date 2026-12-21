#include "engine/medialog.h"

#include <map>
#include "engine/mecontrol.h"

class MEDialog;

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. The dialog map's
// constructor (0x0041b690) builds its tree with it.
template<>
inline void _Tree<HWND, pair<HWND__* const, MEDialog*>, map<HWND, MEDialog*, less<HWND>, allocator<MEDialog*> >::_Kfn,
    less<HWND>, allocator<MEDialog*> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}

// An empty window title. Declared in src/game/module.cpp.
extern char g_unk0x520028[];

// Every open dialog by its window; the window procedure hands the messages
// to the dialog it finds here. name guessed
// GLOBAL: GRACHTEN 0x005248e0
std::map<HWND, MEDialog*> MEDialog::s_dialogs; // name guessed

LRESULT CALLBACK MEDialogWindowProc(HWND p_hwnd, UINT p_msg, WPARAM p_wParam, LPARAM p_lParam); // name guessed

// Registers the window class, opens a window of the size asked for in the
// middle of the work area and gives it the dialog font. names guessed
// FUNCTION: GRACHTEN 0x004b0400
MEDialog::MEDialog(HWND p_parent, int p_width, int p_height, const char* p_title)
    : m_hwnd(NULL), m_font(NULL), m_done(false), m_result(0)
{
    InitCommonControls();
    WNDCLASSA windowClass; // name guessed
    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.style = CS_HREDRAW | CS_VREDRAW;
    windowClass.lpfnWndProc = MEDialogWindowProc;
    windowClass.hInstance = GetModuleHandleA(NULL);
    windowClass.hCursor = LoadCursorA(NULL, IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH) (COLOR_MENU + 1);
    windowClass.lpszClassName = "MEDialog";
    RegisterClassA(&windowClass);
    RECT area; // name guessed
    SystemParametersInfoA(SPI_GETWORKAREA, 0, &area, 1);
    int x = area.left + (area.right - area.left - p_width) / 2;  // name guessed
    int y = area.top + (area.bottom - area.top - p_height) / 2; // name guessed
    m_hwnd = CreateWindowExA(
        0,
        "MEDialog",
        p_title,
        WS_POPUP | WS_CAPTION,
        x,
        y,
        p_width,
        p_height,
        p_parent,
        NULL,
        GetModuleHandleA(NULL),
        NULL
    );
    m_font = CreateFontA(8, 0, 0, 0, 0, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, 0, 0, "MS Sans Serif");
    SendMessageA(m_hwnd, WM_SETFONT, (WPARAM) m_font, 0);
    s_dialogs.insert(std::make_pair(m_hwnd, this));
}

// FUNCTION: GRACHTEN 0x004b0700
MEDialog::~MEDialog()
{
    s_dialogs.erase(m_hwnd);
    DestroyWindow(m_hwnd);
    DeleteObject(m_font);
}

// FUNCTION: GRACHTEN 0x004b0820
void MEDialog::CreateLabel(int p_id, int p_x, int p_y, int p_width, int p_height, bool p_center, const char* p_text)
{
    HWND item = CreateWindowExA(
        0,
        "STATIC",
        p_text,
        WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_TABSTOP | (p_center ? SS_CENTER : SS_SIMPLE),
        p_x,
        p_y,
        p_width,
        p_height,
        m_hwnd,
        (HMENU) p_id,
        GetModuleHandleA(NULL),
        NULL
    );
    SendMessageA(item, WM_SETFONT, (WPARAM) m_font, 0);
    SetWindowLongA(item, GWL_USERDATA, c_label);
}

// FUNCTION: GRACHTEN 0x004b08a0
void MEDialog::CreateButton(int p_id, int p_x, int p_y, int p_width, int p_height, const char* p_text)
{
    HWND item = CreateWindowExA(
        0,
        "BUTTON",
        p_text,
        WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_TABSTOP | BS_PUSHBUTTON,
        p_x,
        p_y,
        p_width,
        p_height,
        m_hwnd,
        (HMENU) p_id,
        GetModuleHandleA(NULL),
        NULL
    );
    SendMessageA(item, WM_SETFONT, (WPARAM) m_font, 0);
    SetWindowLongA(item, GWL_USERDATA, c_button);
}

// FUNCTION: GRACHTEN 0x004b0910
void MEDialog::CreateComboBox(int p_id, int p_x, int p_y, int p_width, int p_height)
{
    HWND item = CreateWindowExA(
        0,
        "COMBOBOX",
        g_unk0x520028,
        WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_VSCROLL | WS_TABSTOP | CBS_HASSTRINGS | CBS_DROPDOWNLIST,
        p_x,
        p_y,
        p_width,
        p_height,
        m_hwnd,
        (HMENU) p_id,
        GetModuleHandleA(NULL),
        NULL
    );
    SendMessageA(item, WM_SETFONT, (WPARAM) m_font, 0);
    SetWindowLongA(item, GWL_USERDATA, c_comboBox);
}

// FUNCTION: GRACHTEN 0x004b0980
void MEDialog::FillComboBox(int p_id, const std::vector<const char*>& p_items)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (item) {
        SendMessageA(item, CB_RESETCONTENT, 0, 0);
        for (std::vector<const char*>::const_iterator it = p_items.begin(); it != p_items.end(); it++) {
            SendMessageA(item, CB_ADDSTRING, 0, (LPARAM) *it);
        }
        HWND combo = GetDlgItem(m_hwnd, p_id);
        if (combo) {
            SendMessageA(combo, CB_SETCURSEL, 0, 0);
        }
    }
}

// FUNCTION: GRACHTEN 0x004b0a00
void MEDialog::SetComboSelection(int p_id, int p_index)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (item) {
        SendMessageA(item, CB_SETCURSEL, p_index, 0);
    }
}

// FUNCTION: GRACHTEN 0x004b0a30
int MEDialog::GetComboSelection(int p_id)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (!item) {
        return -1;
    }
    return SendMessageA(item, CB_GETCURSEL, 0, 0);
}

// FUNCTION: GRACHTEN 0x004b0a60
void MEDialog::CreateCheckBox(int p_id, int p_x, int p_y, int p_width, int p_height, const char* p_text)
{
    HWND item = CreateWindowExA(
        0,
        "BUTTON",
        p_text,
        WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_TABSTOP | BS_AUTOCHECKBOX,
        p_x,
        p_y,
        p_width,
        p_height,
        m_hwnd,
        (HMENU) p_id,
        GetModuleHandleA(NULL),
        NULL
    );
    SendMessageA(item, WM_SETFONT, (WPARAM) m_font, 0);
    SetWindowLongA(item, GWL_USERDATA, c_checkBox);
}

// FUNCTION: GRACHTEN 0x004b0ad0
void MEDialog::SetCheck(int p_id, bool p_check)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (item) {
        SendMessageA(item, BM_SETCHECK, p_check ? BST_CHECKED : BST_UNCHECKED, 0);
    }
}

// FUNCTION: GRACHTEN 0x004b0b00
bool MEDialog::IsChecked(int p_id)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (!item) {
        return false;
    }
    return SendMessageA(item, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

// FUNCTION: GRACHTEN 0x004b0b40
void MEDialog::CreateSlider(int p_id, int p_x, int p_y, int p_width, int p_height)
{
    HWND item = CreateWindowExA(
        0,
        "msctls_trackbar32",
        g_unk0x520028,
        WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_TABSTOP | TBS_AUTOTICKS,
        p_x,
        p_y,
        p_width,
        p_height,
        m_hwnd,
        (HMENU) p_id,
        GetModuleHandleA(NULL),
        NULL
    );
    SendMessageA(item, WM_SETFONT, (WPARAM) m_font, 0);
    SetWindowLongA(item, GWL_USERDATA, c_slider);
}

// FUNCTION: GRACHTEN 0x004b0bb0
void MEDialog::SetupSlider(int p_id, int p_min, int p_max, int p_tickFrequency)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (item) {
        SendMessageA(item, TBM_SETTICFREQ, p_tickFrequency, 0);
        SendMessageA(item, TBM_SETRANGEMIN, FALSE, p_min);
        SendMessageA(item, TBM_SETRANGEMAX, TRUE, p_max);
        HWND slider = GetDlgItem(m_hwnd, p_id);
        if (slider) {
            SendMessageA(slider, TBM_SETPOS, TRUE, p_min);
        }
    }
}

// FUNCTION: GRACHTEN 0x004b0c30
int MEDialog::GetSliderPos(int p_id)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (!item) {
        return 0;
    }
    return SendMessageA(item, TBM_GETPOS, 0, 0);
}

// FUNCTION: GRACHTEN 0x004b0c60
void MEDialog::SetSliderPos(int p_id, int p_pos)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (item) {
        SendMessageA(item, TBM_SETPOS, TRUE, p_pos);
    }
}

// FUNCTION: GRACHTEN 0x004b0c90
void MEDialog::SetItemText(int p_id, const char* p_text)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (item) {
        SendMessageA(item, WM_SETTEXT, 0, (LPARAM) p_text);
    }
}

// FUNCTION: GRACHTEN 0x004b0cc0
void MEDialog::EnableItem(int p_id, bool p_enable)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (item) {
        EnableWindow(item, p_enable);
    }
}

// FUNCTION: GRACHTEN 0x004b0cf0
bool MEDialog::IsItemEnabled(int p_id)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (!item) {
        return false;
    }
    return IsWindowEnabled(item) != 0;
}

// FUNCTION: GRACHTEN 0x004b0d20
int MEDialog::Run()
{
    ShowWindow(m_hwnd, SW_SHOW);
    if (!m_done) {
        do {
            MSG msg;
            if (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        } while (!m_done);
    }
    return m_result;
}

// The window procedure of every dialog. name guessed
// FUNCTION: GRACHTEN 0x004b0d90
LRESULT CALLBACK MEDialogWindowProc(HWND p_hwnd, UINT p_msg, WPARAM p_wParam, LPARAM p_lParam)
{
    std::map<HWND, MEDialog*>::iterator it = MEDialog::s_dialogs.find(p_hwnd); // name guessed
    if (it != MEDialog::s_dialogs.end()) {
        return MEDialog::HandleMessage((*it).second, p_hwnd, p_msg, p_wParam, p_lParam);
    }
    return DefWindowProcA(p_hwnd, p_msg, p_wParam, p_lParam);
}

// FUNCTION: GRACHTEN 0x004b0e10
LRESULT CALLBACK MEDialog::HandleMessage(MEDialog* p_dialog, HWND p_hwnd, UINT p_msg, WPARAM p_wParam, LPARAM p_lParam)
{
    HWND control = (HWND) p_lParam;
    if (!p_dialog->m_done) {
        switch (p_msg) {
        case WM_COMMAND:
            switch (HIWORD(p_wParam)) {
            case CBN_SELCHANGE:
                if (GetWindowLongA(control, GWL_USERDATA) == c_comboBox) {
                    p_dialog->VTable0x08(GetDlgCtrlID(control));
                }
                break;
            case BN_CLICKED:
                if (GetWindowLongA(control, GWL_USERDATA) == c_checkBox) {
                    p_dialog->VTable0x0c(LOWORD(p_wParam));
                }
                else if (GetWindowLongA(control, GWL_USERDATA) == c_button) {
                    p_dialog->VTable0x04(LOWORD(p_wParam));
                }
                break;
            }
            // No break: a command also goes through the slider check.
        case WM_HSCROLL:
            if (GetWindowLongA(control, GWL_USERDATA) == c_slider) {
                p_dialog->VTable0x10(GetDlgCtrlID(control));
            }
            break;
        }
    }
    return DefWindowProcA(p_hwnd, p_msg, p_wParam, p_lParam);
}

// FUNCTION: GRACHTEN 0x004b0ee0
void MEDialog::End(int p_result)
{
    m_done = true;
    m_result = p_result;
}

// FUNCTION: GRACHTEN 0x004b0f00
void MEDialog::VTable0x08(int p_id)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (item) {
        SendMessageA(item, CB_GETCURSEL, 0, 0);
    }
}

// FUNCTION: GRACHTEN 0x004b0f30
void MEDialog::VTable0x10(int p_id)
{
    HWND item = GetDlgItem(m_hwnd, p_id);
    if (item) {
        SendMessageA(item, TBM_GETPOS, 0, 0);
    }
}
