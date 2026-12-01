#include "mereferencable.h"

#include "decomp.h"

DECOMP_SIZE_ASSERT(MEReferencable, 0x08)

// FUNCTION: GRACHTEN 0x00404530
int MEReferencable::ReleaseCount() // name guessed
{
    int count = --m_refCount;
    if (m_refCount == 0) {
        delete this;
    }
    return count;
}
