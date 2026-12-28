/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "licence.h"

#include <SDL3/SDL.h>

#include <stdio.h>
#include <string>

static const char* const REPO_URL = "https://github.com/NL-Retro-Decomps/grachtenracer";
static const char* const LICENSE_URL = "https://github.com/NL-Retro-Decomps/grachtenracer/blob/main/LICENSE";
static const char* const NOTICE_URL = "https://github.com/NL-Retro-Decomps/grachtenracer/blob/main/NOTICE.md";

void PortOpenRepoUrl()
{
    SDL_OpenURL(REPO_URL);
}

static void OpenBundledDoc(const char* p_rel, const char* p_fallbackUrl)
{
    const char* base = SDL_GetBasePath();
    if (base) {
        std::string path = std::string(base) + p_rel;
        FILE* f = fopen(path.c_str(), "rb");
        if (f) {
            fclose(f);
            std::string uri = "file://" + path;
            SDL_OpenURL(uri.c_str());
            return;
        }
    }
    SDL_OpenURL(p_fallbackUrl);
}

void PortShowLicenceDialog(SDL_Window* p_window)
{
    static const SDL_MessageBoxButtonData buttons[] = {
        {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT | SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Close"},
        {0, 1, "Source (GitHub)"},
        {0, 2, "NOTICE.md"},
        {0, 3, "LICENSE"},
    };
    SDL_MessageBoxData data;
    SDL_zero(data);
    data.flags = SDL_MESSAGEBOX_INFORMATION;
    data.window = p_window;
    data.title = "Licence & source";
    data.message =
        "Based on the Grachten Racer decompilation by NL Retro Decomps\n"
        "https://github.com/NL-Retro-Decomps/grachtenracer\n\n"
        "Copyright (C) 2026 The Grachten Racer decomp contributors\n\n"
        "This program is free software under the GNU General Public License, "
        "version 3 or later (GPL-3.0-or-later), with an additional attribution "
        "term under GPL section 7(b) (see NOTICE.md). You are free to copy, "
        "modify, and redistribute it under the terms of the GPL.\n\n"
        "This program comes with ABSOLUTELY NO WARRANTY.\n\n"
        "The original game and its box cover remain Davilex's.";
    data.numbuttons = (int) (sizeof(buttons) / sizeof(buttons[0]));
    data.buttons = buttons;

    int chosen = 0;
    if (SDL_ShowMessageBox(&data, &chosen)) {
        if (chosen == 1) {
            PortOpenRepoUrl();
        }
        else if (chosen == 2) {
            OpenBundledDoc("NOTICE.md", NOTICE_URL);
        }
        else if (chosen == 3) {
            OpenBundledDoc("LICENSE", LICENSE_URL);
        }
    }
}
