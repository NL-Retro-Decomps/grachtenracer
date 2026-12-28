/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MESPLINE_H
#define MESPLINE_H

// The spline and the buffer of its keys, apart from game/unknowns.h: the
// spline navigator needs them without <ostream>, whose guard initializer
// would be a second one in its file.

#include <vector>

#include "decomp.h"

// One key of the spline. ReadSpline reads the time, the curve parameters
// and one float per component. Evaluate interpolates those values. name guessed
class CEntryBufferEntry { // SIZE 0x24, name guessed
public:
    // A key at time 0 with the default tension, continuity and bias; the key
    // loader (0x004a9820) builds one per key. In game/unknowns.cpp. name guessed
    CEntryBufferEntry();
    // Member destructors only: the values' vector frees its buffer. name guessed
    // FUNCTION: GRACHTEN 0x004a9b80
    ~CEntryBufferEntry() {}

    // The compiler's `scalar deleting destructor', which the loaders' `delete'
    // calls with 0; the shape is the one MEAudioSetting::Delete (0x0041c420)
    // has. 0x004aad70, name guessed
    void* Delete(int p_flags);

    float& GetValue(int p_index) { return m_values[p_index]; }

    char m_linear;               // 0x00, the entry copy at 0x004aab00 takes it as one byte; a straight line to this key when set (MESpline::Evaluate)
    float m_time;                // 0x04, the sort at 0x004aa520 orders the entries by this float; the key's time
    float m_tension;             // 0x08, name guessed: as MESpline::Evaluate uses it
    float m_continuity;          // 0x0c, name guessed
    float m_bias;                // 0x10, name guessed
    std::vector<float> m_values; // 0x14, the key's values
};

// CopyEntries and FillEntries construct each new key with this. names guessed
// TEMPLATE: GRACHTEN 0x004aab00
// ?_Construct@std@@YAXPAVCEntryBufferEntry@@ABV2@@Z

// The compiler's assignment of one entry, called from the spline and buffer
// assignments at 0x004a90a0 and 0x004a9de0. name guessed
// TEMPLATE: GRACHTEN 0x004aabb0
// ??4CEntryBufferEntry@@QAEAAV0@ABV0@@Z

// The entry moves of the grow code at 0x004aa2a0 (and of 0x004a90a0 for the
// copy), each with the entry's assignment inlined. names guessed
// TEMPLATE: GRACHTEN 0x004aa5c0
// ?copy@std@@YAPAVCEntryBufferEntry@@PAV2@00@Z

// TEMPLATE: GRACHTEN 0x004aa790
// ?fill@std@@YAXPAVCEntryBufferEntry@@0ABV2@@Z

// TEMPLATE: GRACHTEN 0x004aa940
// ?copy_backward@std@@YAPAVCEntryBufferEntry@@PAV2@00@Z

// The vector member's copy assignment, which SwapEntries (0x004aaf20) calls
// out of line. The exe folds the four-byte element construct with that for
// MEAudioSource pointers (0x0044b920). names guessed
// TEMPLATE: GRACHTEN 0x004aad90
// ??4?$vector@MV?$allocator@M@std@@@std@@QAEAAV01@ABV01@@Z

// The key vectors' deallocate, which the spline navigator's constructor
// (0x00480020) and destructor (0x004802a0) call out of line. name guessed
// TEMPLATE: GRACHTEN 0x00480770
// ?deallocate@?$allocator@M@std@@QAEXPAXI@Z

// The values' resize, which the key loader (0x004a9820, game/unknowns.cpp)
// calls. name guessed
// TEMPLATE: GRACHTEN 0x004a9bb0
// ?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z

// A hand-written array of CEntryBufferEntry's, like CEntryArray above but
// with 0x24-sized entries: the first entry, one past the last entry
// and one past the storage. The spline navigator (0x00480370)
// and the loaders around 0x004a9040 keep their parsed entries in one.
// name guessed
class CEntryBuffer { // SIZE 0x10, name guessed
public:
    // As the vector's constructor: the allocator is copied in. name guessed
    CEntryBuffer(const std::allocator<CEntryBufferEntry>& p_allocator = std::allocator<CEntryBufferEntry>())
        : m_allocator(p_allocator), m_first(NULL), m_last(NULL), m_end(NULL)
    {
    }
    // As the vector's destructor: each entry destroyed in place (its own
    // vector freed), then the storage, and the three pointers zeroed. Inlined
    // in ~MESpline and the spline navigator's destructor; the key loader
    // (0x004a9820) and the loaders around 0x004a9040 call this copy for the
    // blocks they drop. name guessed
    // FUNCTION: GRACHTEN 0x004a9da0
    ~CEntryBuffer()
    {
        Destroy(m_first, m_last);
        m_allocator.deallocate(m_first, m_end - m_first);
        m_first = 0;
        m_last = 0;
        m_end = 0;
    }

    // The vector's _Destroy: each entry of [p_first, p_last) destroyed in
    // place. ClearEntries (0x004aa480) is the out-of-line copy the loaders
    // call. name guessed
    void Destroy(CEntryBufferEntry* p_first, CEntryBufferEntry* p_last)
    {
        for (; p_first != p_last; p_first++) {
            m_allocator.destroy(p_first);
        }
    }

    // The number of entries in use: (last - first) / 0x24, or 0 when there
    // is no storage. 0x00480740, name guessed
    unsigned int GetCount() const;

    // The number of entries the storage holds: (storage_end - first) / 0x24.
    // 0x004aa270, name guessed
    int GetCapacity();

    // Puts a copy of p_entry in front of p_pos and returns where it is now:
    // the vector insert of one element. 0x004aa2a0, name guessed
    CEntryBufferEntry* Insert(CEntryBufferEntry* p_pos, const CEntryBufferEntry& p_entry);
    CEntryBufferEntry* Begin() const; // name guessed
    void InsertCopies(CEntryBufferEntry* p_pos, unsigned int p_count, const CEntryBufferEntry& p_entry); // name guessed

    // Destroys the entries from p_first up to, but not including, p_last.
    // 0x004aa480, name guessed
    void ClearEntries(CEntryBufferEntry* p_first, CEntryBufferEntry* p_last);

    // Constructs each entry of [p_first, p_last) into the storage at p_dest,
    // which holds no entries yet, and returns where the new entries end. The
    // grow and merge code calls it. 0x004aa4b0, name guessed
    CEntryBufferEntry* CopyEntries(CEntryBufferEntry* p_first, CEntryBufferEntry* p_last, CEntryBufferEntry* p_dest);

    // Constructs p_count copies of p_src at p_dst, which holds no entries
    // yet. The grow code calls it. 0x004aa4f0, name guessed
    void FillEntries(CEntryBufferEntry* p_dst, unsigned int p_count, const CEntryBufferEntry& p_src);

    // The copy assignment the loaders call on their blocks. 0x004a9de0,
    // name guessed
    CEntryBuffer& operator=(const CEntryBuffer& p_other); // 0x004a9de0, name guessed

    std::allocator<CEntryBufferEntry> m_allocator; // 0x00, name guessed: empty, as the vector's
    CEntryBufferEntry* m_first;                    // 0x04, the first entry
    CEntryBufferEntry* m_last;                     // 0x08, one past the last entry
    CEntryBufferEntry* m_end;                      // 0x0c, one past the storage
};

// The count expression inlined in the navigator's constructor and Evaluate.
// The navigator's update calls GetCount (0x00480740) out of line. name guessed
static inline unsigned int KeyCount(const CEntryBuffer& p_keys)
{
    return p_keys.m_first == NULL ? 0 : p_keys.m_last - p_keys.m_first;
}

// A spline through keys with tension, continuity and bias: Evaluate writes
// the values at a time to m_values. The spline navigator (0x00480370) keeps
// one at 0x10. The members are worked out from Evaluate; names guessed
class MESpline { // SIZE 0x24, name guessed
public:
    // No keys and no values; the spline navigator's constructor
    // (0x00480020) builds its member and its temporary with it. name guessed
    MESpline(); // 0x004a9040, in engine/iffids/ids_004a8be0.cpp
    // p_count values a key; the key loader (0x004a9820) assigns one built
    // with the count it reads and inlines the vector constructor. name guessed
    __forceinline MESpline(int p_count) : m_unsorted(false) { m_values.resize(p_count); }
    // Member destructors only: m_values first, then the entries and storage
    // of m_keys. name guessed
    // FUNCTION: GRACHTEN 0x004801f0
    ~MESpline() {}
    MESpline& operator=(const MESpline& p_other); // 0x004a90a0, name guessed
    void Evaluate(float p_time); // 0x004a92d0, name guessed
    // Value p_index of the last Evaluate, 0 when the keys have fewer.
    // name guessed
    __forceinline float GetValue(int p_index)
    {
#pragma inline_depth(2) // SplineValue calls size out of line at 0x0044b240.
        if (p_index < (int) m_values.size()) {
#pragma inline_depth()
            return m_values[p_index];
        }
        return 0.0f;
    }

    bool m_unsorted;             // 0x00, set when the keys must be sorted again
    undefined m_unk0x01[0x03];   // 0x01
    CEntryBuffer m_keys;         // 0x04, name guessed
    std::vector<float> m_values; // 0x14, name guessed: one per value of a key
};

class MEIFFReader;
class MEIFFReadChunk;

// Reads a spline chunk (SPLN): the value count, the keys and their values.
// In game/unknowns.cpp. 0x004a9820, name guessed
void ReadSpline(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MESpline* p_spline);

#endif // MESPLINE_H
