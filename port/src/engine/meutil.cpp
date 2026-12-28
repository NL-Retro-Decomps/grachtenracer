/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meutil.h"

#include <stdarg.h>
#include <stdint.h>

#include "engine/me3dapi.h"
#include "files.h"
#include "game/gameinfo.h" // GetModulePath

// The port's version of src/engine/meutil.cpp: the helpers for files and names.
// What the port doesn't use yet is not here.

// The path in one case with backslashes only.
CString NormalizePath(const CString& p_path)
{
    CString path = p_path;
    path.MakeUpper();
    path.Replace('/', '\\');
    return path;
}

// The names below don't depend on it.
void MESetWorkingDirectory()
{
}

// The folder of the game's files; platform/files.h says how it is a drive.
CString GetModulePath()
{
    return "C:";
}

CString MENormalizeName(CString p_name)
{
    CString path;
    if (p_name.GetLength() > 2 && p_name[1] == ':') {
        path = p_name;
    }
    else if (p_name.GetLength() > 2 && p_name[0] == '\\' && p_name[1] == '\\') {
        path = p_name;
    }
    else if (p_name.GetLength() > 2 && p_name[0] == '.' && (p_name[1] == '/' || p_name[1] == '\\')) {
        path = GetModulePath() + p_name.Right(p_name.GetLength() - 1);
    }
    else if (p_name.GetLength() > 1 && (p_name[0] == '/' || p_name[0] == '\\')) {
        path = GetModulePath() + p_name;
    }
    else {
        path = GetModulePath() + "\\" + p_name;
    }
    return NormalizePath(path);
}

CString MEGetFolder(CString p_path)
{
    for (int i = p_path.GetLength() - 1; i >= 0; i--) {
        char c = p_path[i];
        if (c == '\\' || c == ':' || c == '/') {
            return p_path.Left(i + 1);
        }
    }
    return p_path;
}

CString MEGetFileName(CString p_path)
{
    int start = 0;
    int length = p_path.GetLength();
    const char* text = p_path;
    for (int i = 0; i < length; i++) {
        if (text[i] == '\\' || text[i] == ':' || text[i] == '/') {
            start = i + 1;
        }
    }
    if (start > 0) {
        return p_path.Right(length - start);
    }
    return p_path;
}

// The text after the last dot of the file name; empty without one.
CString MEGetExtension(const CString& p_path)
{
    CString extension;
    for (int i = p_path.GetLength() - 1; i >= 0; i--) {
        char c = p_path[i];
        if (c == '.') {
            extension = p_path.Right(p_path.GetLength() - i - 1);
            break;
        }
        if (c == ':' || c == '\\' || c == '/') {
            break;
        }
    }
    return extension;
}

// Normalizes the path and strips the base folder at the start.
void MakeRelativePath(CString& p_path, const CString& p_base)
{
    CString base = p_base;
    base = NormalizePath(base);
    if (!base.IsEmpty() && base[base.GetLength() - 1] != '\\') {
        base += '\\';
    }
    p_path = NormalizePath(p_path);
    int pos = p_path.Find(base);
    if (pos == 0) {
        p_path = p_path.Right(p_path.GetLength() - base.GetLength());
    }
}

FILETIME MEGetFileTime(const char* p_path)
{
    // Only used to see which of two files is newer.
    uint64_t seconds = PortGetFileTime(MENormalizeName(p_path));
    FILETIME time;
    time.dwLowDateTime = (DWORD) seconds;
    time.dwHighDateTime = (DWORD) (seconds >> 32);
    return time;
}

bool MEFileExists(const char* p_path)
{
    return !PortFindFile(MENormalizeName(p_path)).empty();
}

// The original writes to log.txt next to the game; the port to the terminal.
void MEDebugPrint(const char* p_format, ...)
{
    va_list args;
    va_start(args, p_format);
    vfprintf(stderr, p_format, args);
    va_end(args);
}

// Pixels of this colour in an image are see-through.
MEColor g_colorKey(0x7a, 0xa1, 0xb3);
