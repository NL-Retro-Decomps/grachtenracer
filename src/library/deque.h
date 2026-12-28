/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef LIBRARY_DEQUE_H
#define LIBRARY_DEQUE_H

// The game's std::deque. Like its std::set and std::map (tools/build/
// stl_patch.py), it comes from a newer Dinkumware library than VC6 SP4's
// <deque>, which keeps first and last iterators instead. This one keeps a map
// of blocks, the map's size, the offset of the first element and the element
// count; a block holds 1024 elements of a pointer type. Rebuilt from the
// main menu's page walk (0x004189b0), its push_back (0x004192c0) and its
// iterator's operator* (0x00419870); only what the game uses is here. Do not
// include VC6's <deque> next to it. names guessed

#include <xmemory>
#include <stdexcept>

int* CopyInts(int* p_first, int* p_last, int* p_dest); // 0x0047bd20, name guessed

namespace std {

template <class _Ty, class _A = allocator<_Ty> >
class deque {
public:
    typedef deque<_Ty, _A> _Myt;
    typedef unsigned int size_type;
    typedef _Ty& reference;
    typedef _Ty** _Mapptr;

    enum {
        _DEQUESIZ = 1024, // elements in a block
        _DEQUEMAPSIZ = 8  // blocks the map grows by at least
    };

    class iterator;
    friend class iterator;

    class iterator {
    public:
        iterator(size_type _Off, const _Myt* _Deque) : _Myoff(_Off), _Mycont(_Deque) {}

        reference operator*() const
        {
            size_type _Block = _Myoff / _DEQUESIZ;
            size_type _Off = _Myoff - _Block * _DEQUESIZ;
            if (_Mycont->_Mapsize <= _Block) {
                _Block -= _Mycont->_Mapsize;
            }
            return _Mycont->_Map[_Block][_Off];
        }

        size_type _Myoff;     // 0x00
        const _Myt* _Mycont;  // 0x04
    };

    explicit deque(const _A& _Al = _A()) : allocator(_Al), _Map(0), _Mapsize(0), _Myoff(0), _Mysize(0) {}
    ~deque() { _Tidy(); }

    iterator begin() { return iterator(_Myoff, this); }
    size_type size() const { return _Mysize; }
    bool empty() const { return size() == 0; }
    reference front() { return *begin(); }

    void push_back(const _Ty& _X)
    {
        if ((_Myoff + _Mysize) % _DEQUESIZ == 0 && _Mapsize <= (_Mysize + _DEQUESIZ) / _DEQUESIZ) {
            // Grow the map before allocating the next block.
            size_type _Count = 1;
            if (allocator.max_size() / _DEQUESIZ - _Mapsize < _Count) {
#pragma inline_depth(0)
                throw length_error("deque<T> too long");
#pragma inline_depth()
            }
            _Growmap(_Count);
        }
        size_type _Newoff = _Myoff + _Mysize;
        size_type _Block = _Newoff / _DEQUESIZ;
        if (_Mapsize <= _Block) {
            _Block -= _Mapsize;
        }
        if (_Map[_Block] == 0) {
            _Map[_Block] = allocator.allocate(_DEQUESIZ, (void*) 0);
        }
        ++_Mysize;
        try {
            allocator.construct(_Map[_Block] + _Newoff % _DEQUESIZ, _X);
        }
        catch (...) {
            --_Mysize;
            throw;
        }
    }

    void pop_front()
    {
        if (!empty()) {
            if (_Mapsize * _DEQUESIZ <= ++_Myoff) {
                _Myoff = 0;
            }
            if (--_Mysize == 0) {
                _Myoff = 0;
            }
        }
    }

    void pop_back()
    {
        if (!empty()) {
            if (--_Mysize == 0) {
                _Myoff = 0;
            }
        }
    }

protected:
    // As in engine/me3dstack.cpp, the first copy and fill are inline.
    // The remaining calls copy or clear the 32-bit block pointers.
    // name guessed
    void _Growmap(size_type& _Count)
    {
        size_type _Inc = _Mapsize / 2;
        if (_Inc < _DEQUEMAPSIZ) {
            _Inc = _DEQUEMAPSIZ;
        }
        if (_Count < _Inc && _Mapsize <= allocator.max_size() / _DEQUESIZ - _Inc) {
            _Count = _Inc;
        }
        size_type _Myboff = _Myoff / _DEQUESIZ;
        _Mapptr _Newmap = (_Mapptr) allocator._Charalloc((_Mapsize + _Count) * sizeof(_Ty*));
        int* _Myptr = (int*) copy(_Map + _Myboff, _Map + _Mapsize, _Newmap + _Myboff);
        if (_Myboff <= _Count) {
            _Myptr = CopyInts((int*) _Map, (int*) (_Map + _Myboff), _Myptr);
            fill_n(_Myptr, _Count - _Myboff, 0);
#pragma inline_depth(0)
            fill_n((int*) _Newmap, _Myboff, 0);
        }
        else {
            CopyInts((int*) _Map, (int*) (_Map + _Count), _Myptr);
            _Myptr = CopyInts((int*) (_Map + _Count), (int*) (_Map + _Myboff), (int*) _Newmap);
            fill_n(_Myptr, _Count, 0);
        }
#pragma inline_depth()
        operator delete(_Map);
        _Map = _Newmap;
        _Mapsize += _Count;
    }

    void _Tidy()
    {
        while (!empty()) {
            pop_back();
        }
        for (size_type _N = _Mapsize; 0 < _N;) {
            allocator.deallocate(_Map[--_N], _DEQUESIZ);
        }
        allocator.deallocate(_Map, _Mapsize);
        _Mapsize = 0;
        _Map = 0;
    }

    _A allocator;         // 0x00
    _Mapptr _Map;         // 0x04
    size_type _Mapsize;   // 0x08
    size_type _Myoff;     // 0x0c
    size_type _Mysize;    // 0x10
};

} // namespace std

// The menu's page walk (game/mainmenu.cpp) instantiates these for
// std::deque<C3DMenuControl::Page*>.

// TEMPLATE: GRACHTEN 0x004192c0
// ?push_back@?$deque@PAVPage@C3DMenuControl@@V?$allocator@PAVPage@C3DMenuControl@@@std@@@std@@QAEXABQAVPage@C3DMenuControl@@@Z

// TEMPLATE: GRACHTEN 0x00419870
// ??Diterator@?$deque@PAVPage@C3DMenuControl@@V?$allocator@PAVPage@C3DMenuControl@@@std@@@std@@QBEAAPAVPage@C3DMenuControl@@XZ

#endif // LIBRARY_DEQUE_H
