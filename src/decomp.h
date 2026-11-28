#ifndef DECOMP_H
#define DECOMP_H

// Placeholder types for data whose meaning is not known yet.
typedef unsigned char undefined;
typedef unsigned short undefined2;
typedef unsigned int undefined4;

// Checks a class size at compile time. Usage: DECOMP_SIZE_ASSERT(CPickUp, 0x08)
#define DECOMP_STATIC_ASSERT(V) namespace { typedef int foo[(V) ? 1 : -1]; }
#define DECOMP_SIZE_ASSERT(T, S) DECOMP_STATIC_ASSERT(sizeof(T) == S)

#endif // DECOMP_H
