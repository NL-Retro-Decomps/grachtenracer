/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_VC6_H
#define PORT_VC6_H

// Included in front of every file of the game (see CMakeLists.txt). The game's
// code was written for the standard library of Visual C++ 6.0 and counts on
// how that is made: a vector's iterators are plain pointers, a vector is four
// words long, and a few files change its members or those of the tree behind
// map and set. This header gives them classes that work that way.
//
// The standard headers come first, so that the macros at the end of this file
// only change the game's code.

#include <algorithm>
#include <deque>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <new>
#include <queue>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <ctype.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <windows.h>
#undef rad2 // the number of a button in its dialogs, and a variable in the game

#include "clock.h"
#include "files.h"
#include "settings.h"
#include "widescreen.h"

namespace std {

template <class T>
class vc6_allocator {
public:
    typedef T value_type;
    template <class U>
    struct rebind {
        typedef vc6_allocator<U> other;
    };

    vc6_allocator() {}
    template <class U>
    vc6_allocator(const vc6_allocator<U>&) {}

    size_t max_size() const { return (size_t) -1 / sizeof(T); }
    T* allocate(size_t p_count, const void* = 0) { return (T*) ::operator new(p_count * sizeof(T)); }
    void deallocate(T* p_data, size_t) { ::operator delete(p_data); }
    void construct(T* p_dest, const T& p_value) { new ((void*) p_dest) T(p_value); }
    void destroy(T* p_object) { p_object->~T(); }
};

template <>
class vc6_allocator<void> {
};

template <class T, class U>
bool operator==(const vc6_allocator<T>&, const vc6_allocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const vc6_allocator<T>&, const vc6_allocator<U>&) { return false; }

template <class T>
T* _Allocate(ptrdiff_t p_count, T*)
{
    return (T*) ::operator new((p_count < 0 ? 0 : p_count) * sizeof(T));
}

#ifndef __GLIBCXX__
// GCC's library still has this one.
template <class T, class U>
void _Construct(T* p_dest, const U& p_value)
{
    new ((void*) p_dest) T(p_value);
}
#endif

// The members with an underscore have the names of VC6's: some files have
// their own version of one for one type.
template <class T, class A = vc6_allocator<T> >
class vc6_vector {
public:
    typedef A allocator_type;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T value_type;
    typedef T& reference;
    typedef const T& const_reference;
    typedef T* iterator;
    typedef const T* const_iterator;
    typedef std::reverse_iterator<iterator> reverse_iterator;
    typedef std::reverse_iterator<const_iterator> const_reverse_iterator;

    explicit vc6_vector(const A& p_allocator = A()) : vc6_allocator(p_allocator), _First(0), _Last(0), _End(0) {}
    explicit vc6_vector(size_type p_count, const T& p_value = T()) : _First(0), _Last(0), _End(0) { insert(end(), p_count, p_value); }
    vc6_vector(const vc6_vector& p_other) : _First(0), _Last(0), _End(0) { insert(end(), p_other.begin(), p_other.end()); }
    vc6_vector(const_iterator p_first, const_iterator p_last) : _First(0), _Last(0), _End(0) { insert(end(), p_first, p_last); }
    ~vc6_vector()
    {
        _Destroy(_First, _Last);
        vc6_allocator.deallocate(_First, _End - _First);
    }

    vc6_vector& operator=(const vc6_vector& p_other)
    {
        if (this != &p_other) {
            vc6_vector copy(p_other);
            swap(copy);
        }
        return *this;
    }

    iterator begin() { return _First; }
    const_iterator begin() const { return _First; }
    iterator end() { return _Last; }
    const_iterator end() const { return _Last; }
    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }
    size_type size() const { return _Last - _First; }
    size_type capacity() const { return _End - _First; }
    bool empty() const { return _First == _Last; }
    reference operator[](size_type p_index) { return _First[p_index]; }
    const_reference operator[](size_type p_index) const { return _First[p_index]; }
    reference at(size_type p_index) { return _First[p_index]; }
    const_reference at(size_type p_index) const { return _First[p_index]; }
    reference front() { return *_First; }
    const_reference front() const { return *_First; }
    reference back() { return _Last[-1]; }
    const_reference back() const { return _Last[-1]; }

    void reserve(size_type p_count)
    {
        if (p_count > capacity()) {
            iterator data = vc6_allocator.allocate(p_count);
            iterator last = _Ucopy(_First, _Last, data);
            _Destroy(_First, _Last);
            vc6_allocator.deallocate(_First, _End - _First);
            _First = data;
            _Last = last;
            _End = data + p_count;
        }
    }

    void push_back(const T& p_value) { insert(end(), p_value); }
    void pop_back() { erase(end() - 1); }
    void clear() { erase(begin(), end()); }
    void resize(size_type p_count, const T& p_value = T())
    {
        if (p_count > size()) {
            insert(end(), p_count - size(), p_value);
        }
        else {
            erase(begin() + p_count, end());
        }
    }
    void assign(size_type p_count, const T& p_value)
    {
        T value(p_value);
        clear();
        insert(end(), p_count, value);
    }

    iterator insert(iterator p_pos, const T& p_value)
    {
        size_type offset = p_pos - _First;
        insert(p_pos, (size_type) 1, p_value);
        return _First + offset;
    }

    void insert(iterator p_pos, size_type p_count, const T& p_value)
    {
        T value(p_value); // it can be an entry of this vector
        size_type offset = p_pos - _First;
        size_type old = Grow(p_count);
        _Ufill(_Last, p_count, value);
        _Last += p_count;
        std::rotate(_First + offset, _First + old, _Last);
    }

    void insert(iterator p_pos, const_iterator p_first, const_iterator p_last)
    {
        size_type offset = p_pos - _First;
        size_type old = Grow(p_last - p_first);
        _Last = _Ucopy(p_first, p_last, _Last);
        std::rotate(_First + offset, _First + old, _Last);
    }

    iterator erase(iterator p_pos)
    {
        std::copy(p_pos + 1, _Last, p_pos);
        _Destroy(_Last - 1, _Last);
        _Last--;
        return p_pos;
    }

    iterator erase(iterator p_first, iterator p_last)
    {
        if (p_first != p_last) {
            iterator last = std::copy(p_last, _Last, p_first);
            _Destroy(last, _Last);
            _Last = last;
        }
        return p_first;
    }

    void swap(vc6_vector& p_other)
    {
        std::swap(_First, p_other._First);
        std::swap(_Last, p_other._Last);
        std::swap(_End, p_other._End);
    }

protected:
    void _Destroy(iterator p_first, iterator p_last)
    {
        for (; p_first != p_last; ++p_first) {
            vc6_allocator.destroy(p_first);
        }
    }
    iterator _Ucopy(const_iterator p_first, const_iterator p_last, iterator p_dest)
    {
        for (; p_first != p_last; ++p_first, ++p_dest) {
            vc6_allocator.construct(p_dest, *p_first);
        }
        return p_dest;
    }
    void _Ufill(iterator p_dest, size_type p_count, const T& p_value)
    {
        for (; p_count > 0; --p_count, ++p_dest) {
            vc6_allocator.construct(p_dest, p_value);
        }
    }

    A vc6_allocator;
    iterator _First;
    iterator _Last;
    iterator _End;

private:
    // Makes room for p_count more; gives the size.
    size_type Grow(size_type p_count)
    {
        size_type old = size();
        if (old + p_count > capacity()) {
            reserve(old + (p_count > old ? p_count : old));
        }
        return old;
    }
};

template <class T, class A>
bool operator==(const vc6_vector<T, A>& p_a, const vc6_vector<T, A>& p_b)
{
    return p_a.size() == p_b.size() && std::equal(p_a.begin(), p_a.end(), p_b.begin());
}

// The tree behind VC6's map and set. Some files have their own version of
// _Init, the order in which an empty tree is set up. It makes no difference
// for our map and set, so nothing calls it: this class is only there to give
// those versions something to be a version of.
template <class K, class T, class Kfn, class Pr, class A>
class vc6_tree {
protected:
    enum _Redbl { _Red, _Black };
    struct _Node;
    typedef _Node* _Nodeptr;
    struct _Node {
        _Nodeptr _Left, _Parent, _Right;
        char _Isnil;
    };
    static char& _Isnil(_Nodeptr p_node) { return p_node->_Isnil; }
    static _Nodeptr& _Left(_Nodeptr p_node) { return p_node->_Left; }
    static _Nodeptr& _Right(_Nodeptr p_node) { return p_node->_Right; }
    _Nodeptr& _Lmost() { return _Head->_Left; }
    _Nodeptr& _Rmost() { return _Head->_Right; }
    _Nodeptr _Buynode(_Nodeptr, _Redbl) { return 0; }
    void _Init();

    static _Nodeptr _Nil;
    _Nodeptr _Head;
    size_t _Size;
};
template <class K, class T, class Kfn, class Pr, class A>
typename vc6_tree<K, T, Kfn, Pr, A>::_Nodeptr vc6_tree<K, T, Kfn, Pr, A>::_Nil;

// VC6's map takes an allocator of the mapped type, which today's refuses.
template <class K, class T, class Pr = less<K>, class A = vc6_allocator<T> >
class vc6_map : public map<K, T, Pr> {
public:
    struct _Kfn {};
    vc6_map() {}
};

template <class K, class Pr = less<K>, class A = vc6_allocator<K> >
class vc6_set : public set<K, Pr> {
public:
    struct _Kfn {};
    vc6_set() {}
};

// The game writes its files with this. VC6's takes the mode as a number.
template <class E, class Tr = char_traits<E> >
class vc6_basic_ofstream : public basic_ofstream<E, Tr> {
public:
    vc6_basic_ofstream(const char* p_path, int p_mode = ios_base::out)
        : basic_ofstream<E, Tr>(PortPathToWrite(p_path), (ios_base::openmode) p_mode)
    {
    }
};
typedef vc6_basic_ofstream<char> vc6_ofstream;

// It reads the bounds of the bridges with this.
template <class E, class Tr = char_traits<E> >
class vc6_basic_ifstream : public basic_ifstream<E, Tr> {
public:
    vc6_basic_ifstream(const char* p_path, int p_mode = ios_base::in)
        : basic_ifstream<E, Tr>(PortFindFile(p_path), (ios_base::openmode) p_mode)
    {
    }
};
typedef vc6_basic_ifstream<char> vc6_ifstream;

} // namespace std

#define allocator vc6_allocator
#define _Tree vc6_tree
#define vector vc6_vector
#define map vc6_map
#define set vc6_set
#define basic_ofstream vc6_basic_ofstream
#define ofstream vc6_ofstream
#define basic_ifstream vc6_basic_ifstream
#define ifstream vc6_ifstream

#ifndef min
// The windows.h of Visual C++ has these; they have to come after the standard headers.
#define min(p_a, p_b) ((p_a) < (p_b) ? (p_a) : (p_b))
#define max(p_a, p_b) ((p_a) > (p_b) ? (p_a) : (p_b))
#endif

// The game opens its files by the names it knows them under.
#define fopen PortOpenFile

// The clock and the random numbers are the port's own, so that a race can be repeated.
#define GetTickCount PortGetTickCount
#define rand PortRandom
#define srand PortSetRandomSeed

#endif // PORT_VC6_H
