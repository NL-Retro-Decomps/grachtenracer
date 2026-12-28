/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_FILES_H
#define PORT_FILES_H

#include <stdio.h>
#include <string>

// The game's files. To the game's code they are on drive C:, whatever folder
// they are really in: GetModulePath gives "C:". The names work with either
// slash and in any case, as on Windows.
void PortSetGameFolder(const std::string& p_folder);

// What the game saves is not in one of its folders but next to the program, where
// today's players often can't write. Those files go here instead. Reading looks here
// first and then in the game's folder, where the original left them. Without this
// the program has to save nothing.
void PortSetSaveFolder(const std::string& p_folder);
bool PortHasSaveFolder();

// The real path of a file of the game, or an empty string if there is none.
std::string PortFindFile(const char* p_path);

// The same on a CD that is in the computer, or an image of one that is mounted. The
// original looks there for what its installer doesn't copy.
std::string PortFindFileOnCD(const char* p_path);

// The real path for a file of the game to write: the one that is there, or a new
// one in its folder. An empty string if there is no such folder.
std::string PortPathToWrite(const char* p_path);

// Gives a file of the game the name of another one, which it replaces. False when that
// fails; then the other one is still there.
bool PortReplaceFile(const char* p_from, const char* p_to);

// When a file of the game was last written, in seconds; 0 when there is none.
unsigned long long PortGetFileTime(const char* p_path);

// fopen for a file of the game. NULL when there is none.
FILE* PortOpenFile(const char* p_path, const char* p_mode);

// Whether the installed game is in this folder: it has Media/GameInfo.iff in it.
bool PortHasGame(const std::string& p_folder);

// Told how much of the game is copied. False stops the copying.
typedef bool (*PortCopyProgress)(unsigned long long p_done, unsigned long long p_total, void* p_data);

// Copies the installed game from one folder to another, which must not be there yet: Media, Music
// if there is any, and what the original saved. The first folder may also be Media itself. The
// second one is only there when all of it worked. When not, p_error says why; it stays empty when
// p_progress stopped it.
bool PortCopyGame(const std::string& p_from, const std::string& p_to, PortCopyProgress p_progress, void* p_data,
                  std::string& p_error);

#endif // PORT_FILES_H
