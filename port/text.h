/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_TEXT_H
#define PORT_TEXT_H

#include <SDL3/SDL.h>
#include <string>

#include <afx.h>

// The game's texts are in the Windows code page 1252.
inline std::string ToUtf8(const CString& p_text)
{
    char* converted = SDL_iconv_string("UTF-8", "CP1252", p_text, p_text.GetLength() + 1);
    std::string text = converted ? converted : (const char*) p_text;
    SDL_free(converted);
    return text;
}

#endif // PORT_TEXT_H
