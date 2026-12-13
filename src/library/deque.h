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
            // The map grows; the game has this inside push_back.
            size_type _Count = 1;
            if (0xfffff - _Mapsize < _Count) {
                // The game throws length_error("deque<T> too long") here.
                // That throw puts logic_error's members into this object,
                // after which reccmp pairs neither guard initializer of
                // game/mainmenu.cpp; the library's string _Xlen stands in.
                _Xlen();
            }
            size_type _Inc = _Mapsize / 2;
            if (_Inc < _DEQUEMAPSIZ) {
                _Inc = _DEQUEMAPSIZ;
            }
            if (_Count < _Inc && _Mapsize <= 0xfffff - _Inc) {
                _Count = _Inc;
            }
            size_type _Myboff = _Myoff / _DEQUESIZ;
            _Mapptr _Newmap = _Allocate((ptrdiff_t) (_Mapsize + _Count), (_Ty**) 0);
            _Mapptr _Myptr = copy(_Map + _Myboff, _Map + _Mapsize, _Newmap + _Myboff);
            if (_Myboff <= _Count) {
                _Myptr = copy(_Map, _Map + _Myboff, _Myptr);
                fill_n(_Myptr, _Count - _Myboff, (_Ty*) 0);
                fill_n(_Newmap, _Myboff, (_Ty*) 0);
            }
            else {
                copy(_Map, _Map + _Count, _Myptr);
                _Myptr = copy(_Map + _Count, _Map + _Myboff, _Newmap);
                fill_n(_Myptr, _Count, (_Ty*) 0);
            }
            operator delete(_Map);
            _Map = _Newmap;
            _Mapsize += _Count;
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
        allocator.construct(_Map[_Block] + _Newoff % _DEQUESIZ, _X);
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
// std::deque<CMenuModuleUnk0x18::Page*>.

// TEMPLATE: GRACHTEN 0x004192c0
// ?push_back@?$deque@PAVPage@CMenuModuleUnk0x18@@V?$allocator@PAVPage@CMenuModuleUnk0x18@@@std@@@std@@QAEXABQAVPage@CMenuModuleUnk0x18@@@Z

// TEMPLATE: GRACHTEN 0x00419870
// ??Diterator@?$deque@PAVPage@CMenuModuleUnk0x18@@V?$allocator@PAVPage@CMenuModuleUnk0x18@@@std@@@std@@QBEAAPAVPage@CMenuModuleUnk0x18@@XZ

#endif // LIBRARY_DEQUE_H
