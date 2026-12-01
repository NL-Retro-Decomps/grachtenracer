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

// A pointer that holds one reference and drops it when it is destroyed. Name
// guessed; the shape comes from MEMaterial's member 0x50 and the copy
// constructor 0x0047c280.
template <class T>
class MERefPtr { // SIZE 0x04
public:
    MERefPtr() : m_ptr(NULL) {}
    ~MERefPtr() { Clear(); }

    // Drops the reference. Unlike MERelease it works on the member itself, not
    // on a copy, so the inlined delete keeps its own NULL test. name guessed
    void Clear()
    {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = NULL;
        }
    }

    T* m_ptr; // 0x00, name guessed
};

#endif // MEREFERENCABLE_H
