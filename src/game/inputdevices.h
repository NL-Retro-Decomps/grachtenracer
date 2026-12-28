/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef INPUTDEVICES_H
#define INPUTDEVICES_H

#include <afxwin.h>

// Creates the mouse, joystick and keyboard: through DirectInput when p_type
// is 1, through Windows messages when it is 0. CGrachtenApp calls it.
// names guessed
bool CreateInputDevices(int p_type, CWnd* p_window); // 0x00414510

#endif // INPUTDEVICES_H
