/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/megl.h"
#include "engine/meutil.h"

#define ME_GL_ENTRY(name, pointer, result, args) result(APIENTRY* pointer) args;
#include "meglfunctions.h"
#undef ME_GL_ENTRY

// GLOBAL: GRACHTEN 0x00524ef8
static int g_glLoadCount; // name guessed

// GLOBAL: GRACHTEN 0x00524efc
static HMODULE g_glLibrary; // name guessed

// Only the first call tries to load the library, even if it fails.
// Missing exports are logged individually. name guessed
// FUNCTION: GRACHTEN 0x004b2830
bool MELoadOpenGL(const char* p_library)
{
    if (++g_glLoadCount > 1) {
        return true;
    }

    g_glLibrary = LoadLibrary(p_library);
    if (!g_glLibrary) {
        MEDebugPrint("OPENGL: LoadLibrary failed.\n");
        return false;
    }

#define ME_GL_ENTRY(name, pointer, result, args)                            \
    pointer = (result(APIENTRY*) args) GetProcAddress(g_glLibrary, #name);  \
    if (!pointer) {                                                         \
        MEDebugPrint("OPENGL: Unable to import: " #name "\n");              \
    }
#include "meglfunctions.h"
#undef ME_GL_ENTRY

    // Fall back to GDI for the pixel format and buffer functions.
    if (!g_SwapBuffers) {
        g_SwapBuffers = SwapBuffers;
    }
    if (!g_ChoosePixelFormat) {
        g_ChoosePixelFormat = ChoosePixelFormat;
    }
    if (!g_DescribePixelFormat) {
        g_DescribePixelFormat = DescribePixelFormat;
    }
    if (!g_SetPixelFormat) {
        g_SetPixelFormat = SetPixelFormat;
    }
    return true;
}

void MEGLRelease()
{
}
