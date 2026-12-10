#include "unknowns.h"
#include "menu.h" // CMenuControlHolder

#include <fstream>

DECOMP_SIZE_ASSERT(CRefHolder, 0x04)
DECOMP_SIZE_ASSERT(CPairArray, 0x0c)
DECOMP_SIZE_ASSERT(CThreeDwords, 0x0c)
DECOMP_SIZE_ASSERT(CPtrSource, 0x08)
DECOMP_SIZE_ASSERT(CEntryArray, 0x10)
DECOMP_SIZE_ASSERT(CStreampos, 0x18)
DECOMP_SIZE_ASSERT(CUnknownPathBlock, 0x18)
DECOMP_SIZE_ASSERT(CEntryBufferEntry, 0x24)
DECOMP_SIZE_ASSERT(CEntryBuffer, 0x10)

// FUNCTION: GRACHTEN 0x00403f20
void CRefHolder::AddRefHolder() // name guessed
{
    if (m_unk0x00) {
        m_unk0x00->AddRef();
    }
}

// FUNCTION: GRACHTEN 0x00404520
CThreeDwords::CThreeDwords() : // name guessed
    m_unk0x00(0), m_unk0x04(0), m_unk0x08(0)
{
}

// Returns true; many classes share this one virtual, so it is compiled once.
// The camera controls keep it at vtable+0x4c. Name guessed.
// FUNCTION: GRACHTEN 0x00406a30
bool MEPivotFocusCam::VTable0x4c() // name guessed
{
    return true;
}

// The virtual overflow of the basic_streambuf layout: the VC6 source returns
// _Tr::eof(), the char_traits<char> EOF, which is -1; pbackfail has the same
// body and the exe folds the two into this one function. name guessed
// FUNCTION: GRACHTEN 0x00408d50
int CStreambuf::overflow(int p_c) // name guessed
{
    return -1;
}

// The 4-byte virtual of the basic_streambuf layout: the VC6 source returns
// _Tr::eof(), the char_traits<char> EOF, which is -1. name guessed
// FUNCTION: GRACHTEN 0x00408d60
int CStreambuf::underflow() const // name guessed
{
    return -1;
}

// The uflow virtual of the basic_streambuf layout: it calls the virtual at
// vtable+0x10 (underflow) and, unless that returns the -1 EOF, steps the two
// buffer pointers and returns the char at the old get pointer. name guessed
// FUNCTION: GRACHTEN 0x00408d70
int CStreambufUflow::uflow() // name guessed
{
    int result = VTable0x10();
    if (result == -1)
        return result;
    *m_unk0x2c -= 1;
    char* p = *m_unk0x1c;
    *m_unk0x1c = p + 1;
    return (unsigned char)*p;
}

// The xsgetn virtual of the basic_streambuf layout, the VC6 STREAMBF source
// with gptr()/*_IGnext for m_unk0x1c, egptr() - gptr() (which is *_IGcnt) for
// m_unk0x2c, _Tr::copy as memcpy and gbump written out. name guessed
// FUNCTION: GRACHTEN 0x00408da0
int CStreambufUflow::xsgetn(char* p_s, int p_n) // name guessed
{
    int _C;
    int _M, _Ns;
    for (_Ns = 0; 0 < p_n; )
        if (*m_unk0x1c != 0 && 0 < (_M = *m_unk0x2c))
            {
            if (p_n < _M)
                _M = p_n;
            memcpy(p_s, *m_unk0x1c, _M);
            p_s += _M, _Ns += _M, p_n -= _M;
            *m_unk0x2c -= _M;
            *m_unk0x1c += _M;
            }
        else if (-1 == (_C = uflow()))
            break;
        else
            *p_s++ = (char) _C, ++_Ns, --p_n;
    return (_Ns);
}

// The xsputn virtual of the basic_streambuf layout, the VC6 STREAMBF source
// with pptr()/*_IPnext for m_unk0x20, epptr() - pptr() (which is *_IPcnt) for
// m_unk0x30, _Tr::copy as memcpy, pbump written out and the overflow virtual
// at vtable+0x04 taking the character as an unsigned char. name guessed
// FUNCTION: GRACHTEN 0x00408e40
int CStreambufUflow::xsputn(const char* p_s, int p_n) // name guessed
{
    int _C;
    int _M, _Ns;
    for (_Ns = 0; 0 < p_n; )
        if (*m_unk0x20 != 0 && 0 < (_M = *m_unk0x30))
            {
            if (p_n < _M)
                _M = p_n;
            memcpy(*m_unk0x20, p_s, _M);
            p_s += _M, _Ns += _M, p_n -= _M;
            *m_unk0x30 -= _M;
            *m_unk0x20 += _M;
            }
        else if (-1 == (_C = VTable0x04((unsigned char)*p_s)))
            break;
        else
            ++p_s, ++_Ns, --p_n;
    return (_Ns);
}

// The seekoff default of the basic_streambuf layout: the VC6 source returns
// streampos(_BADOFF); the constructor's out-of-line half is the STUB in
// unknowns.h. name guessed
// FUNCTION: GRACHTEN 0x00408ee0
CStreampos CStreambuf::seekoff(long p_off, int p_dir, int p_mode) // name guessed
{
    return CStreampos(std::_BADOFF);
}

// The seekpos default of the basic_streambuf layout: the VC6 source returns
// streampos(_BADOFF), like seekoff above; the constructor's out-of-line half
// is the STUB in unknowns.h. name guessed
// FUNCTION: GRACHTEN 0x00408f00
CStreampos CStreambuf::seekpos(CStreampos p_pos, int p_mode) // name guessed
{
    return CStreampos(std::_BADOFF);
}

// The virtual setbuf of the basic_streambuf layout: the VC6 source returns
// this. name guessed
// FUNCTION: GRACHTEN 0x00408f20
CStreambuf* CStreambuf::setbuf(char* p_buf, int p_n) // name guessed
{
    return this;
}

// The out-of-line half of the streampos constructor CStreampos inlines: the
// exe stores _BADOFF in the offset, then the file position from std::_Fpz and
// the zero conversion state under a _Lockit. Not decompiled yet; the two seek
// defaults above call it. name guessed
#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00409ad0
void CStreampos::Init(int p_off) // name guessed
{
    m_Off = p_off;
    m_Fpos = 0;
    m_State = 0;
}
#pragma auto_inline(on)

// 0x00408570 turned out to be std::vector<CAppEntry>::size: the matched
// insert at 0x00408590 calls it. It is claimed in grachtenapp.h.

// FUNCTION: GRACHTEN 0x0040ae00
void CPtrSource::GetPtr(void*& p_out) // name guessed
{
    p_out = *m_unk0x04;
}

// The menus build their camera vectors through this shared constructor.
// FUNCTION: GRACHTEN 0x00413490
CThreeDwords::CThreeDwords(float p_x, float p_y, float p_z) : // name guessed
    m_unk0x00(p_x), m_unk0x04(p_y), m_unk0x08(p_z)
{
}

// The copy that passing one by value makes.
// FUNCTION: GRACHTEN 0x00419e20
CThreeDwords::CThreeDwords(const CThreeDwords& p_other) :
    m_unk0x00(p_other.m_unk0x00), m_unk0x04(p_other.m_unk0x04), m_unk0x08(p_other.m_unk0x08)
{
}

// GetPosition's body, but called rather than inlined: the menus and the
// shutter use it.
// FUNCTION: GRACHTEN 0x00419e40
MEVector3 METransform::GetTranslation() const
{
    return MEVector3(m_unk0x00[3], m_unk0x00[7], m_unk0x00[11]);
}

// One-instruction pointer getter. The exe links one copy for this and for
// CString's conversion to char*, because both bodies are the same.
// FUNCTION: GRACHTEN 0x0042bc20
void* CMenuControlHolder::Get() // name guessed
{
    return m_unk0x00;
}


// The two pointer getters of CEntryArray. names guessed
// FUNCTION: GRACHTEN 0x0042bc30
unsigned char* CEntryArray::GetFirstEntry() // name guessed
{
    return m_unk0x04;
}

// FUNCTION: GRACHTEN 0x0042bc40
unsigned char* CEntryArray::GetLastEntry() // name guessed
{
    return m_unk0x08;
}

// Drops the 0x10-sized entry at p_entry by sliding the later entries one
// place down and shrinking the end. name guessed
// FUNCTION: GRACHTEN 0x0042bc60
unsigned char* CEntryArray::Erase(unsigned char* p_entry) // name guessed
{
    unsigned char* end = m_unk0x08;
    unsigned char* src = p_entry + 0x10;
    unsigned char* dst = p_entry;
    while (src != end) {
        memcpy(dst, src, 0x10);
        src += 0x10;
        dst += 0x10;
    }
    m_unk0x08 -= 0x10;
    return p_entry;
}

// The two char-returning virtuals of the numpunct<char> layout; everything
// is a guess.
// FUNCTION: GRACHTEN 0x00439da0
char CNumpunct::do_decimal_point() const // name guessed
{
    return m_Dp;
}

// FUNCTION: GRACHTEN 0x00439db0
char CNumpunct::do_thousands_sep() const // name guessed
{
    return m_Ks;
}

// The camera controls' VTable0x44 keeps its target behind m_unk0xa0 with
// this; the out-of-line copy at 0x00441410 is the one CFixedCamera's override
// calls. name guessed
// FUNCTION: GRACHTEN 0x00441410
CRefHolder* CRefHolder::SetRef(MEReferencable* p_ptr) // name guessed
{
    if (m_unk0x00 != p_ptr) {
        if (m_unk0x00) {
            m_unk0x00->Release();
            m_unk0x00 = NULL;
        }
        m_unk0x00 = p_ptr;
        if (m_unk0x00) {
            m_unk0x00->AddRef();
        }
    }
    return this;
}

// name guessed
// FUNCTION: GRACHTEN 0x00449050
void CPairArray::CopyPairs(unsigned long* p_dst, unsigned long* p_src) // name guessed
{
    unsigned long* end = m_unk0x08;
    while (p_src != end) {
        p_dst[0] = p_src[0];
        p_dst[1] = p_src[1];
        p_dst += 2;
        p_src += 2;
    }
    m_unk0x08 = p_dst;
}

// The two array cleanups that call it (0x00411620 and 0x0044d010) pass 0:
// they drop the references but keep the array. name guessed
// FUNCTION: GRACHTEN 0x0044d850
CRefHolder* CRefHolder::ClearRef(int p_flag) // name guessed
{
    if (m_unk0x00) {
        m_unk0x00->Release();
        m_unk0x00 = NULL;
    }
    if (p_flag & 1) {
        delete this;
    }
    return this;
}

// The copy the two AI path behaviours make of their block of six values;
// the zeroing helper next to it in the exe (0x0045b890) clears the same
// block. name guessed
// FUNCTION: GRACHTEN 0x0045b8b0
CUnknownPathBlock::CUnknownPathBlock(const CUnknownPathBlock& p_other) : // name guessed
    m_unk0x00(p_other.m_unk0x00),
    m_unk0x04(p_other.m_unk0x04),
    m_unk0x08(p_other.m_unk0x08),
    m_unk0x0c(p_other.m_unk0x0c),
    m_unk0x10(p_other.m_unk0x10),
    m_unk0x14(p_other.m_unk0x14)
{
}

// The number of 0x24-sized entries in the block, 0 when it has no storage.
// The spline navigator's VTable0x04 (0x00480370) and the loaders around
// 0x004a9040 call it on their blocks. name guessed
// FUNCTION: GRACHTEN 0x00480740
int CEntryBuffer::GetCount()
{
    if (m_unk0x04 == 0) {
        return 0;
    }
    return m_unk0x08 - m_unk0x04; // the pointer difference is the count: the entries are 0x24 bytes
}

// The empty callback the big game function at 0x00499ed0 passes to the
// shared helper at 0x004b6f77; its class is not known. name guessed
// FUNCTION: GRACHTEN 0x0049a150
void FUN_0049a150() // name guessed
{
}

// Resets the entry: the vector's destructor frees its buffer and zeroes the
// three pointers. The callers around 0x004a9040 and 0x004aa2a0 call it out
// of line, so the pragma keeps the copy from being inlined away. name guessed
#pragma auto_inline(off)
// FUNCTION: GRACHTEN 0x004a9b80
void CEntryBufferEntry::Reset()
{
    m_unk0x14.~vector();
}
#pragma auto_inline(on)

// Resets every entry, frees the storage and zeroes the three pointers. The
// loaders around 0x004a9040 call it out of line on the blocks they drop.
// name guessed
// FUNCTION: GRACHTEN 0x004a9da0
void CEntryBuffer::Free()
{
    CEntryBufferEntry* last = m_unk0x08; // name guessed
    CEntryBufferEntry* it = m_unk0x04;   // name guessed
    while (it != last) {
        it->Reset();
        it++;
    }
    operator delete(m_unk0x04);
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
}

// The number of 0x24-sized entries the block's storage holds, 0 when it has
// no storage. name guessed
// FUNCTION: GRACHTEN 0x004aa270
int CEntryBuffer::GetCapacity()
{
    if (m_unk0x04 == 0) {
        return 0;
    }
    return m_unk0x0c - m_unk0x04; // the pointer difference is the count: the entries are 0x24 bytes
}

// Resets the entries from p_first up to, but not including, p_last. The
// merge and grow code around 0x004a9140 and 0x004aa2a0 calls it on the
// ranges they drop. name guessed
// FUNCTION: GRACHTEN 0x004aa480
void CEntryBuffer::ClearEntries(CEntryBufferEntry* p_first, CEntryBufferEntry* p_last)
{
    while (p_first != p_last) {
        p_first->Reset();
        p_first++;
    }
}

void SwapEntries(CEntryBufferEntry* p_first, CEntryBufferEntry* p_second); // name guessed

// The sort the loader at 0x004a92d0 calls when its flag byte is set: bubble
// passes over the entries, ordered by the float at 0x04. It swaps two
// entries through the helper at 0x004aaf20, not decompiled yet. name guessed
// FUNCTION: GRACHTEN 0x004aa520
void SortEntries(CEntryBufferEntry* p_first, CEntryBufferEntry* p_last) // name guessed
{
    // the entries are 0x24 bytes: the count is the byte range over the entry size
    if (((char*) p_last - (char*) p_first) / 0x24 <= 1) {
        return;
    }
    CEntryBufferEntry* last = p_last - 1; // name guessed
    CEntryBufferEntry* bound = last;      // name guessed
    while (p_first < bound) {
        CEntryBufferEntry* mark = NULL; // name guessed: the last swap of a pass
        CEntryBufferEntry* it;          // name guessed
        for (it = p_first; it < bound; it++) {
            if (it[1].m_unk0x04 < it->m_unk0x04) {
                SwapEntries(it, it + 1);
                mark = it;
            }
        }
        bound = mark;
        mark = last;
        for (it = bound; it > p_first; it--) {
            if (it->m_unk0x04 < it[-1].m_unk0x04) {
                SwapEntries(it - 1, it);
                mark = it;
            }
        }
        p_first = mark;
    }
}

// The copy the loaders make of one entry (0x004aab00); taking its address
// keeps VC6 from inlining it into the loops around 0x004a9040 and
// 0x004aa2a0, the way the quad construct in bridgebounds.cpp does. name guessed
static void (*const g_constructEntry)(CEntryBufferEntry*, const CEntryBufferEntry&) =
    &std::_Construct<CEntryBufferEntry, CEntryBufferEntry>;

// Swaps two entries by copying them through a temporary: the copy ctor and
// the copy assignment the compiler generates for the entry. name guessed
#pragma auto_inline(off) // the exe keeps the call; do not inline it into the sort
// FUNCTION: GRACHTEN 0x004aaf20
void SwapEntries(CEntryBufferEntry* p_first, CEntryBufferEntry* p_second) // name guessed
{
    CEntryBufferEntry tmp = *p_first;
    *p_first = *p_second;
    *p_second = tmp;
}
#pragma auto_inline(on)

// A second empty callback. The initializer thunks at 0x004c9b65, 0x004c9e83,
// 0x004ca9e7, 0x004caaa2, 0x004cb4aa and 0x004cc364 pass it to the same helper
// at 0x004b6f77, next to 0x00403030. Its class is not known. name guessed
// FUNCTION: GRACHTEN 0x004b6320
void FUN_004b6320() // name guessed
{
}

// The exe keeps std::num_get<char> and the helpers of its do_get overloads
// (0x00436610 to 0x0043aab0, claimed in library/msvc6.h): a text reader that
// reads numbers from a file with operator>> instantiates them, and it is not
// decompiled yet. This unused function opens a file and reads an int and a
// float, the two operator>> the exe has, so that the build emits them, the
// facet and the file stream classes; nothing in the game calls it. Remove it
// once that reader is decompiled. name guessed
int FUN_num_get_holder(const char* p_name) // name guessed
{
    std::ifstream file(p_name); // name guessed
    int value;                  // name guessed
    float number;               // name guessed
    file >> value >> number;
    return value + (int) number;
}

// The number reader inlines its ifstream's constructor but calls the
// constructors of the file buffer (0x00435060) and of the input stream
// (0x004347a0) in it. This unused function keeps both calls, so that the
// build emits them; it allocates the objects so that no destructor is
// compiled under the depth-0 pragma. Remove it with the holder above.
// name guessed
#pragma inline_depth(0)
std::istream* FUN_stream_ctor_holder() // name guessed
{
    return new std::istream(new std::filebuf); // name guessed
}
#pragma inline_depth()
