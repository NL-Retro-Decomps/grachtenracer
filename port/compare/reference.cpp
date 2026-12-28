/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// The Visual C++ 6.0 side of the comparison (see README.md here). build_reference.py
// compiles it into a copy of the program made from src/.

#include "racelog.h"

#include "game/grachtenapp.h"
#include "game/module.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long __stdcall Tick()
{
    return RaceLogTick();
}

// Puts Tick in the place of GetTickCount in the program's list of imports.
static void ReplaceClock()
{
    BYTE* base = (BYTE*) GetModuleHandle(NULL);
    IMAGE_NT_HEADERS* header = (IMAGE_NT_HEADERS*) (base + ((IMAGE_DOS_HEADER*) base)->e_lfanew);
    DWORD imports = header->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress;
    FARPROC clock = GetProcAddress(GetModuleHandle("kernel32.dll"), "GetTickCount");
    for (IMAGE_IMPORT_DESCRIPTOR* library = (IMAGE_IMPORT_DESCRIPTOR*) (base + imports); library->Name; library++) {
        for (FARPROC* function = (FARPROC*) (base + (DWORD) library->FirstThunk); *function; function++) {
            if (*function == clock) {
                DWORD old;
                VirtualProtect(function, sizeof(*function), PAGE_READWRITE, &old);
                *function = (FARPROC) Tick;
            }
        }
    }
}

static int Number(const char* p_name, int p_default)
{
    const char* text = getenv(p_name);
    return text ? atoi(text) : p_default;
}

// CGrachtenApp::Start calls this in the place of OpenScreen.
void ReferenceBegin()
{
    ReplaceClock();
    RaceLogOptions options;
    options.m_file = getenv("RACE_LOG");
    options.m_track = Number("RACE_TRACK", 1) - 1;
    options.m_character = Number("RACE_CHARACTER", 1) - 1;
    options.m_step = Number("RACE_STEP", 20);
    options.m_frames = Number("RACE_FRAMES", 3000);
    options.m_keys = Number("RACE_KEYS", 0) != 0;
    options.m_nudge = Number("RACE_NUDGE", 0) * 0.000001f;
    if (!options.m_file || !RaceLogBegin(options)) {
        exit(2);
    }
}

// The main loop calls this in the place of the module's Update.
int ReferenceUpdate(CModule* p_module)
{
    RaceLogBeforeFrame();
    int choice = p_module->Update();
    if (!RaceLogAfterFrame()) {
        Sleep(Number("RACE_HOLD", 0)); // for a picture of the last frame
        TerminateProcess(GetCurrentProcess(), 0); // nothing has to be saved
    }
    return choice;
}
