#ifndef PORT_WINDOWS_H
#define PORT_WINDOWS_H

// The Windows types the game's code uses, for systems without <windows.h>.
// Types only: the port replaces the code that calls Windows.

#include <stddef.h>
#include <stdint.h>

typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef uint32_t DWORD;
typedef int32_t HRESULT;

struct GUID {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t Data4[8];
};

struct FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
};

#define __forceinline inline

#endif // PORT_WINDOWS_H
