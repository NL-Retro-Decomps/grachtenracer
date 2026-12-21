#include "library/newxstringcopy.h"
#include "library/newxstringerase.h"
#include <stdexcept>
#include <algorithm>

#include "engine/me3dapi.h"

DECOMP_SIZE_ASSERT(ME3DProjection, 0x10)

int* CopyInts(int* p_first, int* p_last, int* p_dest); // 0x0047bd20, name guessed

// Moves the blocks to a map with p_count more entries, keeping them in place
// around the first one. name guessed
static inline void GrowMap(ME3DMatrixSet& p_set, unsigned int& p_count,
                           unsigned int p_block, unsigned int p_limit) // name guessed
{
    unsigned int inc = p_set.m_count / 2; // name guessed
    if (inc < 8) {
        inc = 8;
    }
    if (p_count < inc && p_set.m_count <= p_limit - inc) {
        p_count = inc;
    }
    unsigned int first = p_set.m_unk0x0c / p_block; // name guessed
    // The allocator checks the byte count for the map itself.
    METransform** map = (METransform**) std::_Allocate(
        (ptrdiff_t) ((p_set.m_count + p_count) * sizeof(METransform*)), (char*) NULL); // name guessed
    int* it = (int*) std::copy(p_set.m_arrays + first, p_set.m_arrays + p_set.m_count, map + first); // name guessed
    if (first <= p_count) {
        it = CopyInts((int*) p_set.m_arrays, (int*) (p_set.m_arrays + first), it);
        std::fill_n(it, p_count - first, 0);
#pragma inline_depth(0) // The remaining fills call the dword fill at 0x0047bd50.
        std::fill_n((int*) map, first, 0);
    }
    else {
        CopyInts((int*) p_set.m_arrays, (int*) (p_set.m_arrays + p_count), it);
        it = CopyInts((int*) (p_set.m_arrays + p_count), (int*) (p_set.m_arrays + first), (int*) map);
        std::fill_n(it, p_count, 0);
    }
#pragma inline_depth()
    ::operator delete(p_set.m_arrays);
    p_set.m_arrays = map;
    p_set.m_count += p_count;
}

// The array holding entry p_offset and its place in that array. Each
// block holds 85 transforms or 256 projections. Names guessed.
static inline unsigned int ArrayOf(const ME3DMatrixSet& p_set, unsigned int p_offset, unsigned int p_block) // name guessed
{
    unsigned int array = p_offset / p_block; // name guessed
    if (p_set.m_count <= array) {
        array -= p_set.m_count;
    }
    return array;
}

static inline unsigned int EntryOf(unsigned int p_offset, unsigned int p_block) // name guessed
{
    return p_offset % p_block;
}

// Adds p_transform at the end, as the game's newer std::deque does it
// (see library/deque.h). A full map grows by half, with a minimum of
// eight more blocks when space permits. Names guessed.
// FUNCTION: GRACHTEN 0x0047aee0
void ME3DMatrixSet::FUN_0047aee0(METransform& p_transform) // name guessed
{
    std::allocator<METransform> allocator; // name guessed
    if ((m_unk0x0c + m_unk0x10) % 85 == 0 && m_count <= (m_unk0x10 + 85) / 85) {
        unsigned int count = 1; // name guessed
        unsigned int limit = allocator.max_size() / 85; // name guessed
        if (limit - m_count < count) {
#pragma inline_depth(0)
            throw std::length_error("deque<T> too long");
#pragma inline_depth()
        }
        GrowMap(*this, count, 85, limit);
    }
    unsigned int offset = m_unk0x0c + m_unk0x10; // name guessed
    unsigned int array = ArrayOf(*this, offset, 85); // name guessed
    if (m_arrays[array] == NULL) {
        m_arrays[array] = allocator.allocate(85, NULL);
    }
    ++m_unk0x10;
    try {
        allocator.construct(m_arrays[array] + EntryOf(offset, 85), p_transform);
    }
    catch (...) {
        --m_unk0x10;
        throw;
    }
}

// The projection stack uses the same block map with 16-byte entries.
// FUNCTION: GRACHTEN 0x0047b100
void ME3DMatrixSet::FUN_0047b100(const ME3DProjection& p_projection) // name guessed
{
    std::allocator<ME3DProjection> allocator; // name guessed
    if ((m_unk0x0c + m_unk0x10) % 256 == 0 && m_count <= (m_unk0x10 + 256) / 256) {
        unsigned int count = 1; // name guessed
        unsigned int limit = allocator.max_size() / 256; // name guessed
        if (limit - m_count < count) {
#pragma inline_depth(0)
            throw std::length_error("deque<T> too long");
#pragma inline_depth()
        }
        GrowMap(*this, count, 256, limit);
    }
    unsigned int offset = m_unk0x0c + m_unk0x10; // name guessed
    unsigned int array = ArrayOf(*this, offset, 256); // name guessed
    if (m_arrays[array] == NULL) {
        m_arrays[array] = (METransform*) allocator.allocate(256, NULL);
    }
    ++m_unk0x10;
    try {
        allocator.construct((ME3DProjection*) m_arrays[array] + EntryOf(offset, 256), p_projection);
    }
    catch (...) {
        --m_unk0x10;
        throw;
    }
}
