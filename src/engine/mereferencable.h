#ifndef MEREFERENCABLE_H
#define MEREFERENCABLE_H

#include <afx.h>

#include "decomp.h"

// Reference counted: the count sits at 0x04, and the last release deletes the
// object through its virtual destructor.
// VTABLE: GRACHTEN 0x004ec99c
class MEReferencable {
public:
    MEReferencable() : m_refCount(0) {}

    // FUNCTION: GRACHTEN 0x004105e0
    // MEReferencable::`scalar deleting destructor'
    virtual ~MEReferencable() {} // vtable+0x00

    void AddRef() { m_refCount++; } // name guessed

    void Release() // name guessed
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04, name guessed
};

// Drops one reference and clears the pointer; the last reference deletes the
// object. Name guessed; the shape comes from the copies inlined in 0x4646a0
// and 0x48b1e0.
template <class T>
inline void MERelease(T*& p_object)
{
    T* object = p_object;
    if (object) {
        object->Release();
        p_object = NULL;
    }
}

#endif // MEREFERENCABLE_H
