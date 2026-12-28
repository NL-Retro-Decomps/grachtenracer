/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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

    // Returns the new count, like the out-of-line copy below: where the inline
    // budget leaves Release a call, our copy then has the same code as the
    // exe's 0x00404530, which the linker folded them into. name guessed
    int Release()
    {
        int count = --m_refCount; // name guessed
        if (m_refCount == 0) {
            delete this;
        }
        return count;
    }

    // The exe also keeps one out-of-line copy (0x00404530) that hands back the
    // new count; some files call it instead of inlining Release. name guessed
    int ReleaseCount();

    int m_refCount; // 0x04, name guessed
};

// The compiler's copy constructor, which MELoadMaterial (0x00476e60) calls out
// of line. name guessed
// SYNTHETIC: GRACHTEN 0x00477140
// ??0MEReferencable@@QAE@ABV0@@Z

// Drops one reference and clears the pointer; the last reference deletes the
// object. Name guessed; the shape comes from the copies inlined in 0x4646a0
// and 0x48b1e0.
template <class T>
inline void MERelease(T*& p_object)
{
    if (p_object) {
        p_object->Release();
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

    MERefPtr(T* p_ptr) : m_ptr(p_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    MERefPtr(const MERefPtr<T>& p_other) : m_ptr(p_other.m_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    ~MERefPtr() { Clear(); }

    // The shape comes from the swap 0x0047dba0 and MEBackground's constructor.
    MERefPtr<T>& operator=(const MERefPtr<T>& p_other)
    {
        if (m_ptr != p_other.m_ptr) {
            Clear();
            m_ptr = p_other.m_ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }

    // The shape comes from CStaticCreditsModule::Open.
    MERefPtr<T>& operator=(T* p_ptr)
    {
        if (m_ptr != p_ptr) {
            Clear();
            m_ptr = p_ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }

    // The draw list assigns its material through AddRefHolder. name guessed
    MERefPtr<T>& Assign(const MERefPtr<T>& p_other)
    {
        if (m_ptr != p_other.m_ptr) {
            Clear();
            m_ptr = p_other.m_ptr;
            AddRefHolder();
        }
        return *this;
    }

    // Takes a reference on the held pointer, if there is one; same shape as
    // CRefHolder::AddRefHolder (0x00403f20). name guessed
    void AddRefHolder()
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    T* operator->() const { return m_ptr; }
    operator T*() const { return m_ptr; }

    // Lets std::find look for a plain pointer (MEControl::RemoveObserver).
    bool operator==(T* p_ptr) const { return m_ptr == p_ptr; }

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

// The engine's shared smart pointers assign through CRefHolder::AddRefHolder
// (0x00403f20): the texture loader, the draw list and its inserts and swaps
// keep it a call. The game's own MERefPtr assignments inline the AddRef, so
// only these types get this shape. name guessed
template <>
class MERefPtr<MEReferencable> { // SIZE 0x04
public:
    MERefPtr() : m_ptr(NULL) {}

    // ME3DAPI::AllocateFace calls AddRefHolder from here.
    MERefPtr(MEReferencable* p_ptr) : m_ptr(p_ptr) { AddRefHolder(); }

    MERefPtr(const MERefPtr<MEReferencable>& p_other) : m_ptr(p_other.m_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    ~MERefPtr() { Clear(); }

    MERefPtr<MEReferencable>& operator=(const MERefPtr<MEReferencable>& p_other)
    {
        if (m_ptr != p_other.m_ptr) {
            Clear();
            m_ptr = p_other.m_ptr;
            AddRefHolder(); // name guessed
        }
        return *this;
    }

    MERefPtr<MEReferencable>& operator=(MEReferencable* p_ptr)
    {
        if (m_ptr != p_ptr) {
            Clear();
            m_ptr = p_ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }

    void AddRefHolder(); // name guessed

    MEReferencable* operator->() const { return m_ptr; }
    operator MEReferencable*() const { return m_ptr; }

    bool operator==(MEReferencable* p_ptr) const { return m_ptr == p_ptr; }

    void Clear()
    {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = NULL;
        }
    }

    MEReferencable* m_ptr; // 0x00, name guessed
};

inline void MERefPtr<MEReferencable>::AddRefHolder()
{
    if (m_ptr) {
        m_ptr->AddRef();
    }
}


// The linker keeps one copy of Clear for all element types; the destructors
// of vectors of these pointers call it.
// TEMPLATE: GRACHTEN 0x0041b700
// MERefPtr<MEReferencable>::Clear

// The default constructor, passed to the array constructor helper (??_M)
// when CLevelEditor builds its six MERefPtr members.
// TEMPLATE: GRACHTEN 0x0042bc10
// ??0?$MERefPtr@VMEReferencable@@@@QAE@XZ

// The copy constructor, called by MEMaterial's (inlined into MELoadMaterial,
// 0x00476e60).
// TEMPLATE: GRACHTEN 0x0047c280
// ??0?$MERefPtr@VMEReferencable@@@@QAE@ABV0@@Z

// TEMPLATE: GRACHTEN 0x00477870
// MERefPtr<MEControl>::operator=

#endif // MEREFERENCABLE_H
