// Small game functions whose original class is not known yet. The shapes
// below only say what the code does, not what it was called. Every name
// here is a guess.

#ifndef UNKNOWNS_H
#define UNKNOWNS_H

#include "decomp.h"
#include "engine/mereferencable.h"

// Holds a pointer to a reference counted object at 0x00. name guessed
class CRefHolder { // SIZE 0x04, name guessed
public:
    // AddRef() on the object behind m_unk0x00, if there is one.
    void AddRefHolder(); // 0x00403f20, name guessed

    MEReferencable* m_unk0x00; // 0x00, name guessed
};

// A three-dword struct that several menu functions build as local
// temporaries. name guessed
class CThreeDwords { // SIZE 0x0c, name guessed
public:
    CThreeDwords(); // 0x00404520, name guessed

    unsigned long m_unk0x00; // 0x00
    unsigned long m_unk0x04; // 0x04
    unsigned long m_unk0x08; // 0x08
};

// Copy-outs the first dword behind the pointer at 0x04 into the argument.
// name guessed
class CPtrSource { // SIZE 0x08, name guessed
public:
    void GetPtr(void*& p_out); // 0x0040ae00, name guessed

    unsigned long m_unk0x00; // 0x00, placeholder: the real member is unknown
    void** m_unk0x04; // 0x04, name guessed
};

#endif // UNKNOWNS_H
