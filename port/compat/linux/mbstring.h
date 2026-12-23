#ifndef PORT_MBSTRING_H
#define PORT_MBSTRING_H

#include <string.h>

inline int _mbscmp(const unsigned char* p_a, const unsigned char* p_b)
{
    return strcmp((const char*) p_a, (const char*) p_b);
}

#endif // PORT_MBSTRING_H
