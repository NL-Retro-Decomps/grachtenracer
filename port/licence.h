/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_LICENCE_H
#define PORT_LICENCE_H

struct SDL_Window;

// Opens the project repository in the user's normal browser.
void PortOpenRepoUrl();

// Shows the Licence & source panel with clickable buttons that open LICENSE,
// NOTICE.md, or the source repository in the user's normal browser.
void PortShowLicenceDialog(SDL_Window* p_window);

#endif // PORT_LICENCE_H
