/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef DECOMP_H
#define DECOMP_H

// Placeholder types for data whose meaning is not known yet.
typedef unsigned char undefined;
typedef unsigned short undefined2;
typedef unsigned int undefined4;

// The port's version of src/decomp.h: it doesn't check the class sizes. Classes
// with a map, a string or a stream have another size with today's library. The
// sizes the code counts on are checked in tests/tests.cpp.
#define DECOMP_STATIC_ASSERT(V)
#define DECOMP_SIZE_ASSERT(T, S)

#endif // DECOMP_H
