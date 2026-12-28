/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEROUND_H
#define MEROUND_H

// INLINE ASSEMBLY EXCEPTION: this project does not allow inline assembly. The
// exe rounds 14 times with fld, frndint, fistp, always through memory and always
// in a function with an ebp frame. VC6 calls _ftol for an (int) cast and never
// writes frndint itself, so the original must have had inline assembly here.
// Only for those places; everything around it is C++. Names guessed.
inline int MERound(float p_value)
{
    int result; // name guessed
    __asm { // MERound: fld, frndint, fistp
        fld p_value
        frndint
        fistp result
    }
    return result;
}

#endif // MEROUND_H
