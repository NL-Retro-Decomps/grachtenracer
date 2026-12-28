/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_WIDESCREEN_H
#define PORT_WIDESCREEN_H

// The game is made for screens of 4 by 3. It still gets one: the biggest that fits in the
// window (MEFrameAPI::UpdateSize). In a race the picture goes on beside it, to the edges
// of the window; around the menus it is black.

// How far the picture goes on at each side, in widths of the 4 by 3 screen. 0 in the menus.
float PortSideSpace();
void PortSetSideSpace(float p_space);

// The horizontal angle of the whole picture, for one of p_fov on the 4 by 3 screen.
float PortWideAngle(float p_fov);

#endif // PORT_WIDESCREEN_H
