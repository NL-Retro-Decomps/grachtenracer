/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_CHOOSER_H
#define PORT_CHOOSER_H

#include <string>

enum ChooserResult {
    CHOOSER_DONE,    // the game is in the folder now
    CHOOSER_STOPPED, // the player closed it
    CHOOSER_FAILED   // there is no window to ask it in
};

// A window that asks the player where the installed game is, and copies it to this folder.
ChooserResult ChooseGame(const std::string& p_to);

#endif // PORT_CHOOSER_H
