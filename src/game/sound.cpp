#include "sound.h"

// GLOBAL: GRACHTEN 0x005226e0
CStringTable g_stringTable; // name guessed

// The text the table returns for an entry that has none. name guessed
// GLOBAL: GRACHTEN 0x004ecba4
const char g_emptyText[] = "";

// The text that belongs to a string table number: the entry the tree lookup
// finds for it, "UNTRANSLATED!" when the number is not in the table and an
// empty string when the entry has no text. names guessed
// FUNCTION: GRACHTEN 0x0046d3a0
const char* CStringTable::GetString(int p_id) // name guessed
{
    CStringTableIter iter = CStringTableIter(FUN_0046e180(p_id)); // names guessed
    CStringTableIter found = (iter.m_node != m_unk0x04 && p_id >= iter->m_id)
        ? iter : CStringTableIter(m_unk0x04);
    if (found.m_node != m_unk0x04) {
        return found->m_text != 0 ? found->m_text : g_emptyText;
    }
    return "UNTRANSLATED!";
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0046e180
CStringTableEntry* CStringTable::FUN_0046e180(int& p_id) // name guessed
{
    // TODO: walks the tree below m_unk0x08 (its end marker is m_unk0x04) and
    // returns the first entry whose number is not below p_id.
    return 0;
}
#pragma auto_inline(on)
