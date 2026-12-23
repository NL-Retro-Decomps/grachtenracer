#include "engine/meutil.h"

#include <stdarg.h>

#include "files.h"
#include "game/gameinfo.h" // GetModulePath

// The port's version of src/engine/meutil.cpp: the helpers for files and names.
// What the port doesn't use yet is not here.

// The path in one case with backslashes only.
static CString NormalizePath(const CString& p_path)
{
    CString path = p_path;
    path.MakeUpper();
    path.Replace('/', '\\');
    return path;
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
