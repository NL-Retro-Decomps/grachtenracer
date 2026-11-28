#ifndef MEUTIL_H
#define MEUTIL_H

#include <afx.h>

// Name guessed. Turns a resource name into the form sources are stored under.
CString MENormalizeName(CString p_name);

// Name guessed. printf-style debug output.
void MEDebugPrint(const char* p_format, ...);

#endif // MEUTIL_H
