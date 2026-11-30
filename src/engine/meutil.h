#ifndef MEUTIL_H
#define MEUTIL_H

#include <afx.h>

#include "decomp.h"

// Name guessed. Turns a resource name into the form sources are stored under.
CString MENormalizeName(CString p_name);

// Name guessed. printf-style debug output.
void MEDebugPrint(const char* p_format, ...);

// Name and arguments not known yet. MEControl::VTable0x0c calls it between
// pushing and popping the 3D API's transform.
void FUN_0048e640(void* p_a, undefined4* p_b, bool p_c);

// Arguments not known yet. ME3DAPI::FUN_00478f30 calls both after setting up
// the API; the first walks a vector at 0x522d3c.
void FUN_00477510();
void FUN_004968b0();

#endif // MEUTIL_H
