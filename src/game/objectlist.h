// The class of the object at 0x0051fc78 and the entries it keeps. The exe has
// no RTTI for them and never names them: every name here is a guess.

#ifndef OBJECTLIST_H
#define OBJECTLIST_H

#include "decomp.h"
#include "engine/mereferencable.h" // MEReferencable::ReleaseCount (0x00404530)
#include "engine/metransform.h"

// One entry of the list at 0x0c of CObjectList. The functions that search the
// list only read the first two dwords; the entry destructor (0x00404530)
// releases the reference counted object at 0x08. name guessed
class CObjectEntry { // SIZE 0x34
public:
    ~CObjectEntry(); // 0x004033b0

    unsigned long m_unk0x00; // 0x00, compared with 1 by 0x00403490
    unsigned long m_unk0x04; // 0x04, compared with the search key by 0x004034b0
    unsigned long m_unk0x08; // 0x08, a reference counted pointer
    unsigned long m_unk0x0c[10]; // 0x0c, what these hold is not known
};

// What the pointer at 0x04 of CObjectList points to. The comparator at
// 0x00403130 reads the counter at 0x04 and the array of two-float points at
// 0x1c; what the rest holds is not known. name guessed
class CItemListSource { // SIZE 0x84
public:
    ~CItemListSource(); // 0x00411620, body not decompiled yet

    unsigned long m_unk0x00; // 0x00
    long m_unk0x04; // 0x04, the value 0x00403130 compares against
    unsigned char m_unk0x08[0x14]; // 0x08
    float* m_unk0x1c[1]; // 0x1c, one point per value of m_unk0x04, name guessed
};

// The other object of the list: 0x00 of CObjectList. The loader at 0x00403d00
// makes it with `new 0x58` and the constructor at 0x0040e620. name guessed
class CItemSource { // SIZE 0x58
public:
    ~CItemSource(); // 0x0040e880, body not decompiled yet

    unsigned long m_unk0x00; // 0x00, placeholder: the real members are unknown
};

// The object behind the pointer at 0x08 of CSortItem. Only the transform at
// 0x64 is read, and only for the x and z of its translation. name guessed
class CItemObject { // SIZE unknown
public:
    unsigned char m_unk0x00[0x64]; // 0x00
    METransform m_unk0x64; // 0x64, name guessed
};

// One entry of the array of 0x3c-byte entries that the sort at 0x00422430
// walks with the comparator below; only the fields the comparator reads are
// known. names guessed
class CSortItem { // SIZE 0x3c
public:
    unsigned long m_unk0x00; // 0x00
    unsigned long m_unk0x04; // 0x04
    CItemObject* m_unk0x08; // 0x08, name guessed
    long m_unk0x0c; // 0x0c, the first thing the comparator compares
    unsigned long m_unk0x10[3]; // 0x10
    long m_unk0x1c; // 0x1c, index into CItemListSource::m_unk0x1c
    unsigned long m_unk0x20; // 0x20
    float m_unk0x24; // 0x24, only compared when m_unk0x0c is the last value
    unsigned long m_unk0x28[5]; // 0x28
};

// True when p_a comes before p_b in the order the sort at 0x00422430 builds:
// by m_unk0x0c, then by m_unk0x1c, and for equal values of m_unk0x1c by how
// near the translation of the entry's transform is to the point the list keeps
// for that value (nearest first). names guessed
bool SortItemLess(CSortItem* p_a, CSortItem* p_b); // 0x00403130, name guessed

// The block of 0x34-byte entries at 0x0c of CObjectList: the first entry, one
// past the last one and one past the storage. ~CObjectList (0x00403250) calls
// this destructor inline: it releases the reference counted object of every
// entry and frees the block with a bare operator delete, clearing the three
// pointers by hand, so this is not a std::vector (compare CEntryArray in
// unknowns.h). The release is a call to the out-of-line
// MEReferencable::ReleaseCount (0x00404530); the entry destructor 0x004033b0,
// which other functions of this file call, has the same code inlined.
// names guessed
class CEntryBlock { // SIZE 0x0c
public:
    ~CEntryBlock()
    {
        CObjectEntry* pLast = m_last;
        for (CObjectEntry* pEntry = m_first; pEntry != pLast; ++pEntry) {
            if (pEntry->m_unk0x08) {
                ((MEReferencable*) pEntry->m_unk0x08)->ReleaseCount();
                pEntry->m_unk0x08 = NULL;
            }
        }
        operator delete((void*) m_first);
        m_first = NULL;
        m_last = NULL;
        m_end = NULL;
    }

    CObjectEntry* m_first; // 0x00, name guessed
    CObjectEntry* m_last; // 0x04, name guessed
    CObjectEntry* m_end; // 0x08, name guessed
};

// The object at 0x0051fc78: two pointers, a byte and, at 0x0c, the block of
// 0x34-byte entries (0x0c first, 0x10 one past the last, 0x14 one past the
// storage). name guessed
class CObjectList { // SIZE 0x18
public:
    CObjectList(); // 0x00403230, name guessed
    ~CObjectList(); // 0x00403250

    // Drops the entries of the block. name guessed
    void DropEntries(); // 0x00403300, name guessed

    CItemSource* m_unk0x00; // 0x00, deleted by ~CObjectList (0x00403250)
    CItemListSource* m_unk0x04; // 0x04, deleted by ~CObjectList (0x00403250)
    unsigned char m_unk0x08; // 0x08
    CEntryBlock m_block; // 0x0c, name guessed
};

#endif // OBJECTLIST_H
