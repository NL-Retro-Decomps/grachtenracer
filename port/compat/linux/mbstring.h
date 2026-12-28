/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_MBSTRING_H
#define PORT_MBSTRING_H

#include <string.h>

inline int _mbscmp(const unsigned char* p_a, const unsigned char* p_b)
{
    return strcmp((const char*) p_a, (const char*) p_b);
}

#endif // PORT_MBSTRING_H
