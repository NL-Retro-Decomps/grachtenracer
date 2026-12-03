#ifndef SOUND_H
#define SOUND_H

#include "decomp.h"

// The game's table of texts, looked up by number (10000 to 10004 are the
// pick-up names; the set-up dialogs use 100, 200 and numbers from 10145 on).
// It was first taken for a sound player. The class name is not known yet.
// An entry of the tree under m_unk0x04: the links at 0x00 (the smaller side)
// and 0x08 (the bigger side) are walked by the lookup, the number is at 0x0c
// and the text at 0x14. All names guessed.
class CStringTableEntry {
public:
    CStringTableEntry* m_unk0x00;      // 0x00, name guessed
    unsigned long m_unk0x04;           // 0x04
    CStringTableEntry* m_unk0x08;      // 0x08, name guessed
    int m_id;                          // 0x0c, name guessed
    unsigned long m_unk0x10;           // 0x10
    const char* m_text;                // 0x14, name guessed
};

// A place in that tree: only the entry it stands on. name guessed
class CStringTableIter {
public:
    CStringTableIter() {}
    CStringTableIter(CStringTableEntry* p_node) // name guessed
    {
        m_node = p_node;
    }
    CStringTableEntry* operator->() { return m_node; }

    CStringTableEntry* m_node;       // 0x00, name guessed
};

class CStringTable { // name guessed
public:
    const char* GetString(int p_id); // 0x0046d3a0, name guessed

private:
    // Walks the tree and returns the first entry whose number is not below
    // p_id, or the tree's own end marker when there is none. name guessed
    CStringTableEntry* FUN_0046e180(int& p_id); // 0x0046e180, name guessed

    unsigned long m_unk0x00;           // 0x00
    CStringTableEntry* m_unk0x04;      // 0x04, the tree's end marker, name guessed
    CStringTableEntry* m_unk0x08;      // 0x08, the tree's root, name guessed
};

extern CStringTable g_stringTable; // name guessed

#endif // SOUND_H
