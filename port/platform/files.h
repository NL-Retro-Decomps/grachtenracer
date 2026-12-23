#ifndef PORT_FILES_H
#define PORT_FILES_H

#include <stdio.h>
#include <string>

// The game's files. To the game's code they are on drive C:, whatever folder
// they are really in: GetModulePath gives "C:". The names work with either
// slash and in any case, as on Windows.
void PortSetGameFolder(const std::string& p_folder);

// The real path of a file of the game, or an empty string if there is none.
std::string PortFindFile(const char* p_path);

// The real path for a file of the game to write: the one that is there, or a new
// one in its folder. An empty string if there is no such folder.
std::string PortPathToWrite(const char* p_path);

// When a file of the game was last written, in seconds; 0 when there is none.
unsigned long long PortGetFileTime(const char* p_path);

// fopen for a file of the game. NULL when there is none.
FILE* PortOpenFile(const char* p_path, const char* p_mode);

#endif // PORT_FILES_H
