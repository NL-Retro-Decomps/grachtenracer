/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_WINDOWS_H
#define PORT_WINDOWS_H

// The Windows types the game's code uses, for systems without <windows.h>.
// The handles and interfaces are here because class declarations mention them;
// windows.cpp has the few functions the port uses.

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef uint32_t DWORD;
typedef int32_t LONG;
typedef unsigned int UINT;
typedef int32_t HRESULT;
typedef DWORD* LPDWORD;
typedef DWORD COLORREF;
typedef void* LPVOID;
typedef const char* LPCTSTR;
typedef UINT WPARAM;
typedef LONG LPARAM;
typedef LONG LRESULT;

typedef struct HWND__* HWND;
typedef struct HDC__* HDC;
typedef struct HBITMAP__* HBITMAP;
typedef struct HBRUSH__* HBRUSH;
typedef struct HPEN__* HPEN;
typedef struct HINSTANCE__* HINSTANCE;
typedef struct HINSTANCE__* HMODULE;
typedef struct HGLRC__* HGLRC;
typedef void* HGDIOBJ;
typedef void* HANDLE;

struct GUID {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t Data4[8];
};
typedef GUID IID;
typedef const GUID& REFIID;
typedef const GUID& REFGUID;
typedef const GUID& REFCLSID;

struct FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

struct RECT {
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
};

struct POINT {
    LONG x;
    LONG y;
};

struct SIZE {
    LONG cx;
    LONG cy;
};

// The headers of a .bmp file.
#pragma pack(push, 2)
struct BITMAPFILEHEADER {
    WORD bfType;
    DWORD bfSize;
    WORD bfReserved1;
    WORD bfReserved2;
    DWORD bfOffBits;
};
#pragma pack(pop)

struct BITMAPINFOHEADER {
    DWORD biSize;
    LONG biWidth;
    LONG biHeight;
    WORD biPlanes;
    WORD biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    LONG biXPelsPerMeter;
    LONG biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
};

struct RGBQUAD {
    BYTE rgbBlue;
    BYTE rgbGreen;
    BYTE rgbRed;
    BYTE rgbReserved;
};

#define BI_RGB 0

struct WIN32_FIND_DATA {
    DWORD dwFileAttributes;
    FILETIME ftLastWriteTime;
    char cFileName[260];
};

#define FILE_ATTRIBUTE_DIRECTORY 0x10
#define INVALID_HANDLE_VALUE ((HANDLE) -1)

#define TRUE 1
#define FALSE 0

#define __forceinline inline
#define __stdcall
#define __fastcall
#define __cdecl
#define WINAPI
#define CALLBACK

struct IUnknown {
    virtual HRESULT QueryInterface(REFIID p_id, void** p_object) = 0;
    virtual DWORD AddRef() = 0;
    virtual DWORD Release() = 0;
};

LONG CompareFileTime(const FILETIME* p_a, const FILETIME* p_b);

// Only the level editor looks for files. These find none.
HANDLE FindFirstFile(const char* p_pattern, WIN32_FIND_DATA* p_data);
BOOL FindNextFile(HANDLE p_find, WIN32_FIND_DATA* p_data);
BOOL FindClose(HANDLE p_find);

#define MB_OK 0
int MessageBox(HWND p_window, const char* p_text, const char* p_title, UINT p_type); // prints it

BOOL GetClientRect(HWND p_window, RECT* p_rect); // the window is an SDL_Window here

// The numbers Windows gives the keys.
#define VK_BACK 0x08
#define VK_TAB 0x09
#define VK_RETURN 0x0d
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define VK_PAUSE 0x13
#define VK_CAPITAL 0x14
#define VK_ESCAPE 0x1b
#define VK_SPACE 0x20
#define VK_PRIOR 0x21
#define VK_NEXT 0x22
#define VK_END 0x23
#define VK_HOME 0x24
#define VK_LEFT 0x25
#define VK_UP 0x26
#define VK_RIGHT 0x27
#define VK_DOWN 0x28
#define VK_SNAPSHOT 0x2c
#define VK_INSERT 0x2d
#define VK_DELETE 0x2e
#define VK_NUMPAD0 0x60
#define VK_NUMPAD1 0x61
#define VK_NUMPAD2 0x62
#define VK_NUMPAD3 0x63
#define VK_NUMPAD4 0x64
#define VK_NUMPAD5 0x65
#define VK_NUMPAD6 0x66
#define VK_NUMPAD7 0x67
#define VK_NUMPAD8 0x68
#define VK_NUMPAD9 0x69
#define VK_MULTIPLY 0x6a
#define VK_ADD 0x6b
#define VK_SEPARATOR 0x6c
#define VK_SUBTRACT 0x6d
#define VK_DECIMAL 0x6e
#define VK_DIVIDE 0x6f
#define VK_F1 0x70
#define VK_F2 0x71
#define VK_F3 0x72
#define VK_F4 0x73
#define VK_F5 0x74
#define VK_F6 0x75
#define VK_F7 0x76
#define VK_F8 0x77
#define VK_F9 0x78
#define VK_F10 0x79
#define VK_F11 0x7a
#define VK_F12 0x7b
#define VK_NUMLOCK 0x90
#define VK_SCROLL 0x91

// Drawing with Windows itself (GDI). There is no such thing here: these do
// nothing, and GetPixel gives black.
#define RGB(p_red, p_green, p_blue) ((COLORREF) ((BYTE) (p_red) | (BYTE) (p_green) << 8 | (BYTE) (p_blue) << 16))
#define GetRValue(p_color) ((BYTE) (p_color))
#define GetGValue(p_color) ((BYTE) ((p_color) >> 8))
#define GetBValue(p_color) ((BYTE) ((p_color) >> 16))
#define PS_SOLID 0
#define TRANSPARENT 1
inline HDC GetDC(HWND) { return NULL; }
inline int ReleaseDC(HWND, HDC) { return 0; }
inline HPEN CreatePen(int, int, COLORREF) { return NULL; }
inline HBRUSH CreateSolidBrush(COLORREF) { return NULL; }
inline HGDIOBJ SelectObject(HDC, HGDIOBJ) { return NULL; }
inline BOOL DeleteObject(HGDIOBJ) { return TRUE; }
inline BOOL MoveToEx(HDC, int, int, POINT*) { return TRUE; }
inline BOOL LineTo(HDC, int, int) { return TRUE; }
inline int FillRect(HDC, const RECT*, HBRUSH) { return 1; }
inline COLORREF SetPixel(HDC, int, int, COLORREF p_color) { return p_color; }
inline COLORREF GetPixel(HDC, int, int) { return 0; }
inline COLORREF SetTextColor(HDC, COLORREF p_color) { return p_color; }
inline int SetBkMode(HDC, int) { return 0; }
inline BOOL TextOut(HDC, int, int, const char*, int) { return TRUE; }

// COM, for DirectX and the videos. There is nothing to start.
#define FAILED(p_result) ((HRESULT) (p_result) < 0)
inline HRESULT CoInitialize(void*) { return 0; }
inline void CoUninitialize() {}

// What the keyboard writes. The port gets its text from SDL, so these give none.
typedef unsigned short* LPWORD;
inline BOOL GetKeyboardState(unsigned char* p_keys) { memset(p_keys, 0, 256); return TRUE; }

// Microsoft's names in the C library.
char* _strupr(char* p_text);
char* _strlwr(char* p_text);
int _stricmp(const char* p_a, const char* p_b);

#endif // PORT_WINDOWS_H
