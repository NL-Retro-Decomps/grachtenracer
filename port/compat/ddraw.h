/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_DDRAW_H
#define PORT_DDRAW_H

// The DirectDraw names in the declarations of the original's DirectX renderers
// (engine/me3dapi.h). The port has its own renderer and never uses them.

#include <windows.h>

#define DD_OK 0

struct IDirectDrawSurface;
typedef IDirectDrawSurface* LPDIRECTDRAWSURFACE;
struct IDirectDraw2 : public IUnknown {};

struct DDCOLORKEY {
    DWORD dwColorSpaceLowValue;
    DWORD dwColorSpaceHighValue;
};

struct DDPIXELFORMAT {
    DWORD m_fields[8];
};

#endif // PORT_DDRAW_H
