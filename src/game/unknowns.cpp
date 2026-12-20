#include "unknowns.h"
#include "menu.h" // CMenuControlHolder
#include "aicontroller.h" // CPathHit
#include "gameinfo.h" // the ReadParam functions, for the key loader

#include <fstream>

DECOMP_SIZE_ASSERT(CRefHolder, 0x04)
DECOMP_SIZE_ASSERT(CThreeDwords, 0x0c)
DECOMP_SIZE_ASSERT(CEntryArrayEntry, 0x10)
DECOMP_SIZE_ASSERT(CEntryArrayStorage, 0x10)
DECOMP_SIZE_ASSERT(CEntryArray, 0x10)
DECOMP_SIZE_ASSERT(std::streampos, 0x18)
DECOMP_SIZE_ASSERT(CEntryBufferEntry, 0x24)
DECOMP_SIZE_ASSERT(CEntryBuffer, 0x10)
DECOMP_SIZE_ASSERT(MESpline, 0x24)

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

// The virtual setbuf of the basic_streambuf layout: the VC6 source returns
// this. name guessed
// FUNCTION: GRACHTEN 0x00408f20
CStreambuf* CStreambuf::setbuf(char* p_buf, int p_n) // name guessed
{
    return this;
}

// 0x00408570 turned out to be std::vector<CAppEntry>::size: the matched
// insert at 0x00408590 calls it. It is claimed in grachtenapp.h.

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

// Two dwords, copied through the out-of-line copy constructor 0x0043ad50: by
// its place next to MEColor's (0x0043ad70) most likely MEVector2's own copy
// constructor, cut by the inline budget where MEVertex's constructor is
// inlined (CTextBoxControl::UpdateFrame). Defined here, not in a header: only
// this constructor uses it. Class and member names guessed.
class CTwoDwords { // SIZE 0x08, name guessed
public:
    CTwoDwords(const CTwoDwords& p_other);

    float m_unk0x00; // 0x00
    float m_unk0x04; // 0x04
};

// FUNCTION: GRACHTEN 0x0043ad50
CTwoDwords::CTwoDwords(const CTwoDwords& p_other) : m_unk0x00(p_other.m_unk0x00), m_unk0x04(p_other.m_unk0x04)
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
CEntryArrayEntry* CEntryArray::GetFirstEntry() // name guessed
{
    return begin();
}

// FUNCTION: GRACHTEN 0x0042bc40
CEntryArrayEntry* CEntryArray::GetLastEntry() // name guessed
{
    return end();
}

// Drops one record and returns the position of the following record. Name guessed.
// FUNCTION: GRACHTEN 0x0042bc60
CEntryArrayEntry* CEntryArray::Erase(CEntryArrayEntry* p_entry) // name guessed
{
    return CEntryArrayStorage::erase(p_entry);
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

// The copy the two AI path behaviours make of a point on the route, when
// they copy a CPathPosition; CPathHit's constructor (0x0045b890, next to it
// in the exe) clears the same members. It sits here, among the shared helpers,
// and not in path.cpp. name guessed
// FUNCTION: GRACHTEN 0x0045b8b0
CPathHit::CPathHit(const CPathHit& p_other) :
    m_from(p_other.m_from),
    m_to(p_other.m_to),
    m_t(p_other.m_t),
    m_point(p_other.m_point),
    m_distance(p_other.m_distance)
{
}

// The number of 0x24-sized entries in the block, 0 when it has no storage.
// The spline navigator's VTable0x04 (0x00480370) and the loaders around
// 0x004a9040 call it on their blocks. name guessed
// MESpline::Evaluate inlines it but for one call, where VC6's inline budget
// ran out.
// FUNCTION: GRACHTEN 0x00480740
inline unsigned int CEntryBuffer::GetCount() const
{
    if (m_unk0x04 == 0) {
        return 0;
    }
    return m_unk0x08 - m_unk0x04; // the pointer difference is the count: the entries are 0x24 bytes
}

// The empty callback MEPolygon::Clip (0x00499ed0, engine/mepolygon.cpp)
// passes to atexit for its static polygon: the polygon's destructor, which
// has nothing to do. Our build's own copy has a compiler name. name guessed
// FUNCTION: GRACHTEN 0x0049a150
void FUN_0049a150() // name guessed
{
}

void SortEntries(CEntryBufferEntry* p_first, CEntryBufferEntry* p_last); // 0x004aa520, below

// The values of the spline at p_time, which is kept between the first and
// the last key: a Kochanek-Bartels curve between the two keys around it, or
// a straight line when the later key asks for one. names guessed
// FUNCTION: GRACHTEN 0x004a92d0
void MESpline::Evaluate(float p_time)
{
    if (m_unk0x00) {
        SortEntries(m_keys.m_unk0x04, m_keys.m_unk0x08);
        m_unk0x00 = false;
    }
    int i; // name guessed
    if (m_keys.GetCount() < 1) {
        for (i = 0; i < (int) m_values.size(); i++) {
            m_values[i] = 0.0f;
        }
        return;
    }
    if (m_keys.GetCount() < 2) {
        for (i = 0; i < (int) m_values.size(); i++) {
            m_values[i] = m_keys.m_unk0x04[0].GetValue(i);
        }
        return;
    }

    float end; // name guessed
    if (m_keys.GetCount() != 0) {
#pragma inline_depth(0)
        end = m_keys.m_unk0x04[m_keys.GetCount() - 1].m_unk0x04;
#pragma inline_depth()
    }
    else {
        end = 0.0f;
    }
    float start = m_keys.GetCount() != 0 ? m_keys.m_unk0x04[0].m_unk0x04 : 0.0f; // name guessed
    if (p_time < start) {
        p_time = start;
    }
    else if (p_time > end) {
        p_time = end;
    }

    CEntryBufferEntry* from; // name guessed
    for (i = 0; i < m_keys.GetCount(); i++) {
        from = &m_keys.m_unk0x04[i];
        if (i < m_keys.GetCount() - 1 && from[1].m_unk0x04 > p_time) {
            break;
        }
    }
    if (i >= m_keys.GetCount()) {
        i = m_keys.GetCount() - 1;
    }
    CEntryBufferEntry* to = &m_keys.m_unk0x04[min((int) m_keys.GetCount() - 1, i + 1)]; // name guessed
    CEntryBufferEntry* before = i > 0 ? &m_keys.m_unk0x04[i - 1] : NULL; // name guessed
    CEntryBufferEntry* after = i < m_keys.GetCount() - 2 ? &m_keys.m_unk0x04[i + 2] : NULL; // name guessed

    float span = to->m_unk0x04 - from->m_unk0x04; // name guessed
    if (span == 0.0f) {
        for (i = 0; i < (int) m_values.size(); i++) {
            m_values[i] = from->GetValue(i);
        }
        return;
    }
    float t = (p_time - from->m_unk0x04) / span; // name guessed

    float fromIn, fromOut, toIn, toOut; // names guessed
    float beforeScale, afterScale; // names guessed
    float h1, h2, h3, h4; // names guessed
    if (!to->m_unk0x00) {
        fromOut = (1.0 - from->m_tension) * (1.0 + from->m_continuity) * (1.0 + from->m_bias);
        fromIn = (1.0 - from->m_tension) * (1.0 - from->m_continuity) * (1.0 - from->m_bias);
        toIn = (1.0 - to->m_tension) * (1.0 - to->m_continuity) * (1.0 + to->m_bias);
        toOut = (1.0 - to->m_tension) * (1.0 + to->m_continuity) * (1.0 - to->m_bias);
        if (before) {
            float range = to->m_unk0x04 - before->m_unk0x04; // name guessed
            beforeScale = span / (range == 0.0f ? 1.0 : range);
        }
        if (after) {
            float range = after->m_unk0x04 - from->m_unk0x04; // name guessed
            afterScale = span / (range == 0.0f ? 1.0 : range);
        }
        float t2 = t * t; // name guessed
        float t3 = t2 * t; // name guessed
        h2 = 3.0 * t2 - t3 - t3;
        h1 = 1.0 - h2;
        h4 = t3 - t2;
        h3 = h4 - t2 + t;
    }
    if (to->m_unk0x00) {
        for (i = 0; i < (int) m_values.size(); i++) {
            m_values[i] = (to->GetValue(i) - from->GetValue(i)) * t + from->GetValue(i);
        }
    }
    else {
        for (i = 0; i < (int) m_values.size(); i++) {
            float& p0 = from->GetValue(i); // name guessed
            float& p1 = to->GetValue(i); // name guessed
            float delta = p1 - p0; // name guessed
            if (delta == 0.0f) {
                m_values[i] = p0;
                continue;
            }
            float out; // name guessed
            if (before) {
                out = ((p0 - before->GetValue(i)) * fromOut + delta * fromIn) * beforeScale;
            }
            else {
                out = (fromIn + fromOut) * delta * 0.5;
            }
            float in; // name guessed
            if (after) {
                in = ((after->GetValue(i) - p1) * toOut + delta * toIn) * afterScale;
            }
            else {
                in = (toOut + toIn) * delta * 0.5;
            }
            m_values[i] = h1 * p0 + h2 * p1 + h3 * out + h4 * in;
        }
    }
}

// The defaults of a new key. names guessed
// GLOBAL: GRACHTEN 0x004ef7a4
static const float g_defaultTension = 0.0f;

// GLOBAL: GRACHTEN 0x004ef7a8
static const float g_defaultContinuity = 0.0f;

// GLOBAL: GRACHTEN 0x004ef7ac
static const float g_defaultBias = 0.0f;

inline CEntryBufferEntry::CEntryBufferEntry()
    : m_unk0x00(false), m_unk0x04(0.0f), m_tension(g_defaultTension), m_continuity(g_defaultContinuity),
      m_bias(g_defaultBias)
{
}

// Adds a key with as many values as the spline has; they are sorted again on
// the next Evaluate. name guessed
inline void AddKey(MESpline* p_spline, CEntryBufferEntry& p_key)
{
    p_spline->m_unk0x00 = true;
    p_key.m_unk0x14.resize(p_spline->m_values.size(), NULL);
    p_spline->m_keys.Insert(p_spline->m_keys.m_unk0x08, p_key);
}

// Value p_index of key p_key, when the spline has both. name guessed
inline void SetKeyValue(MESpline* p_spline, unsigned int p_key, int p_index, float p_value)
{
    if (p_key < p_spline->m_keys.GetCount() && p_index < (int) p_spline->m_values.size()) {
        p_spline->m_keys.m_unk0x04[p_key].GetValue(p_index) = p_value;
    }
}

extern MEIffID g_splineIdSPLN; // in engine/iffids/ids_004a8be0.cpp, name guessed

// Reads a SPLN chunk into p_spline: the number of values a key has, then the
// keys, each with its straight-line flag, time, tension, continuity, bias and
// values. names guessed
// 39%: the inline budget runs differently. The exe expands the values'
// vector constructor in MESpline's and its destructor (calling _Destroy),
// and calls size() in the assignment; ours does the opposite in each.
// FUNCTION: GRACHTEN 0x004a9820
void ReadSpline(CGameInfoParams& p_params, CGameInfoFile& p_file, MESpline* p_spline)
{
    if (!p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_splineIdSPLN.m_id) {
        unsigned char count = 0; // name guessed
        ReadParamByte(p_params, &count);
        *p_spline = MESpline(count);
        unsigned char unknown;   // name guessed: read and not used
        ReadParamByte(p_params, &unknown);
        unsigned short keys = 0; // name guessed
        ReadParamShort(p_params, &keys);
        for (int i = 0; i < keys; i++) {
            CEntryBufferEntry key; // name guessed
            unsigned char straight; // name guessed
            ReadParamByte(p_params, &straight);
            key.m_unk0x00 = straight != 0;
            ReadParamValue(p_params, &key.m_unk0x04);
            ReadParamValue(p_params, &key.m_tension);
            ReadParamValue(p_params, &key.m_continuity);
            ReadParamValue(p_params, &key.m_bias);
            AddKey(p_spline, key);
            int last = p_spline->m_keys.GetCount() - 1; // name guessed
            for (int j = 0; j < (int) p_spline->m_values.size(); j++) {
                float value; // name guessed
                ReadParamValue(p_params, &value);
                SetKeyValue(p_spline, last, j, value);
            }
        }
    }
    p_file.Close();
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

CEntryBuffer::~CEntryBuffer() // name guessed
{
    Free();
}

// Member destructors only: m_values first, then the entries and storage
// of m_keys. The original manually destroys m_values vector (at 0x14),
// then calls CEntryBuffer::Free() on m_keys (at 0x04). name guessed
// FUNCTION: GRACHTEN 0x004801f0
MESpline::~MESpline()
{
    // m_values is at offset 0x14, its _First at 0x18, _Last at 0x1c, _End at 0x20
    float* first = *(float**) ((char*) this + 0x18);
    operator delete(first);
    *(float**) ((char*) this + 0x18) = 0;
    *(float**) ((char*) this + 0x1c) = 0;
    *(float**) ((char*) this + 0x20) = 0;
    m_keys.Free();
}

// The copy assignment the loader at 0x004a90a0 and the grow code at
// 0x004aa2a0 call on their blocks: while the target has room the entries are
// assigned into its storage and the surplus is reset; a source with more
// entries than the storage holds gets a storage of exactly its size. name
// guessed
// FUNCTION: GRACHTEN 0x004a9de0
inline CEntryBuffer& CEntryBuffer::operator=(const CEntryBuffer& p_other) // name guessed
{
    if (this == &p_other) {
        return *this;
    }
    if (p_other.GetCount() <= GetCount()) {
        CEntryBufferEntry* it = std::copy(p_other.m_unk0x04, p_other.m_unk0x08, m_unk0x04); // name guessed
        CEntryBufferEntry* last = m_unk0x08; // name guessed
        while (it != last) {
            it->Delete(0);
            it++;
        }
        m_unk0x08 = m_unk0x04 + p_other.GetCount();
        return *this;
    }
    if (p_other.GetCount() <= (unsigned int) GetCapacity()) {
        CEntryBufferEntry* middle = p_other.Begin() + GetCount(); // name guessed
        std::copy(p_other.Begin(), middle, Begin());
        CopyEntries(middle, p_other.m_unk0x08, m_unk0x08);
        m_unk0x08 = m_unk0x04 + p_other.GetCount();
        return *this;
    }
    ClearEntries(m_unk0x04, m_unk0x08);
    operator delete(m_unk0x04);
    int count = (int) p_other.GetCount(); // name guessed
    if (count < 0) {
        count = 0;
    }
    m_unk0x04 = (CEntryBufferEntry*) operator new(count * sizeof(CEntryBufferEntry));
    m_unk0x08 = CopyEntries(p_other.m_unk0x04, p_other.m_unk0x08, m_unk0x04);
    m_unk0x0c = m_unk0x08;
    return *this;
}

// The vector's assignment of the newer STL, an inline template: the spline's
// assignment below expands it, the loaders call it out of line. The pointer
// and the holder keep that copy, like the entry's assignment's holder.
// names guessed
static CEntryBuffer& (CEntryBuffer::*g_assignBuffer)(const CEntryBuffer&) = &CEntryBuffer::operator=;

void FUN_buffer_assign_holder(CEntryBuffer& p_to, const CEntryBuffer& p_from) // name guessed
{
    (p_to.*g_assignBuffer)(p_from);
}

// Takes the other spline's keys and as many values; the values themselves
// are worked out again (the flag), so they are only sized. names guessed
// FUNCTION: GRACHTEN 0x004a90a0
MESpline& MESpline::operator=(const MESpline& p_other)
{
    m_unk0x00 = true;
    m_values.resize(p_other.m_values.size());
    m_keys = p_other.m_keys;
    return *this;
}

// The number of 0x24-sized entries the block's storage holds, 0 when it has
// no storage. name guessed
// FUNCTION: GRACHTEN 0x004aa270
int CEntryBuffer::GetCapacity()
{
    return m_unk0x04 == 0 ? 0 : m_unk0x0c - m_unk0x04;
}

// The allocator's allocate: no storage for a negative count. name guessed
static inline CEntryBufferEntry* Allocate(int p_count)
{
    if (p_count < 0) {
        p_count = 0;
    }
    return (CEntryBufferEntry*) operator new(p_count * sizeof(CEntryBufferEntry));
}

// p_count copies of p_entry in front of p_pos, as the STL's insert writes
// it. names guessed
inline void CEntryBuffer::InsertCopies(CEntryBufferEntry* p_pos, unsigned int p_count, const CEntryBufferEntry& p_entry)
{
    if ((unsigned int) (m_unk0x0c - m_unk0x08) < p_count) {
        unsigned int count = GetCount() + (p_count < GetCount() ? GetCount() : p_count); // name guessed
        CEntryBufferEntry* storage = Allocate(count); // name guessed
        CEntryBufferEntry* dest = CopyEntries(m_unk0x04, p_pos, storage); // name guessed
        FillEntries(dest, p_count, p_entry);
        CopyEntries(p_pos, m_unk0x08, dest + p_count);
        ClearEntries(m_unk0x04, m_unk0x08);
        operator delete(m_unk0x04);
        m_unk0x0c = storage + count;
        m_unk0x08 = storage + GetCount() + p_count;
        m_unk0x04 = storage;
    }
    else if ((unsigned int) (m_unk0x08 - p_pos) < p_count) {
        CopyEntries(p_pos, m_unk0x08, p_pos + p_count);
        FillEntries(m_unk0x08, p_count - (m_unk0x08 - p_pos), p_entry);
        std::fill(p_pos, m_unk0x08, p_entry);
        m_unk0x08 += p_count;
    }
    else if (0 < p_count) {
        CopyEntries(m_unk0x08 - p_count, m_unk0x08, m_unk0x08);
        std::copy_backward(p_pos, m_unk0x08 - p_count, m_unk0x08);
        std::fill(p_pos, p_pos + p_count, p_entry);
        m_unk0x08 += p_count;
    }
}

// The first entry, the vector's begin(). name guessed
inline CEntryBufferEntry* CEntryBuffer::Begin() const
{
    return m_unk0x04;
}

// The vector insert of one element, as the STL writes it: storage for twice
// the entries when it is full, else a shift of the entries behind p_pos by
// one. VC6's inline budget expands the first two helper calls of the grow
// branch and calls the rest, as in the exe. names guessed
// FUNCTION: GRACHTEN 0x004aa2a0
CEntryBufferEntry* CEntryBuffer::Insert(CEntryBufferEntry* p_pos, const CEntryBufferEntry& p_entry)
{
    unsigned int offset = p_pos - Begin(); // name guessed
    InsertCopies(p_pos, 1, p_entry);
    return Begin() + offset;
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

// The grow and merge code at 0x004aa2a0 and 0x004a90a0 moves a range of
// entries into storage that holds no entries yet, constructing each one with
// the entry copy at 0x004aab00, and keeps where the new entries end. name
// guessed
// FUNCTION: GRACHTEN 0x004aa4b0
CEntryBufferEntry* CEntryBuffer::CopyEntries(CEntryBufferEntry* p_first, CEntryBufferEntry* p_last, CEntryBufferEntry* p_dest) // name guessed
{
    while (p_first != p_last) {
        std::_Construct(p_dest, *p_first);
        p_first++;
        p_dest++;
    }
    return p_dest;
}

// The grow code at 0x004aa2a0 fills new entry slots with copies of one entry,
// constructing each with the entry copy at 0x004aab00. name guessed
// FUNCTION: GRACHTEN 0x004aa4f0
void CEntryBuffer::FillEntries(CEntryBufferEntry* p_dst, unsigned int p_count, const CEntryBufferEntry& p_src) // name guessed
{
    while (p_count > 0) {
        std::_Construct(p_dst, p_src);
        p_dst++;
        p_count--;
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
    CEntryBufferEntry* bound = p_last - 1; // name guessed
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

// The compiler's assignment of one entry (0x004aabb0), which the loaders at
// 0x004a90a0 and 0x004a9de0 (not decompiled yet) call. Called through a member
// pointer so VC6 generates it at the normal inline depth, with the vector's
// operator= inlined as in the exe (docs/COMPILER.md). Delete it once the
// loaders are decompiled. names guessed
static CEntryBufferEntry& (CEntryBufferEntry::*g_assignEntry)(const CEntryBufferEntry&) = &CEntryBufferEntry::operator=;

void FUN_entry_assign_holder(CEntryBufferEntry& p_to, const CEntryBufferEntry& p_from) // name guessed
{
    (p_to.*g_assignEntry)(p_from);
}

// The compiler's `scalar deleting destructor', which the loaders' `delete'
// calls with 0 (0x004a90a0 and 0x004a9de0, not decompiled yet). The shape is
// the one MEAudioSetting::Delete (0x0041c420) and MERefEntry::Delete
// (0x0047c030) have. name guessed
// FUNCTION: GRACHTEN 0x004aad70
void* CEntryBufferEntry::Delete(int p_flags) // name guessed
{
#pragma inline_depth(0)
    Reset();
#pragma inline_depth()
    if (p_flags & 1) {
        operator delete(this);
    }
    return this;
}

// The grow code at 0x004aa2a0 (Insert) moves entries with
// std::copy (0x004aa5c0, also called by 0x004a90a0), std::copy_backward
// (0x004aa940) and std::fill (0x004aa790), each with the entry's assignment
// inlined. These pointers keep the three in the build until those callers
// are decompiled. names guessed
static CEntryBufferEntry* (*const g_copyEntries)(CEntryBufferEntry*, CEntryBufferEntry*, CEntryBufferEntry*) =
    &std::copy<CEntryBufferEntry*, CEntryBufferEntry*>;
static CEntryBufferEntry* (*const g_copyEntriesBackward)(CEntryBufferEntry*, CEntryBufferEntry*, CEntryBufferEntry*) =
    &std::copy_backward<CEntryBufferEntry*, CEntryBufferEntry*>;
static void (*const g_fillEntries)(CEntryBufferEntry*, CEntryBufferEntry*, const CEntryBufferEntry&) =
    &std::fill<CEntryBufferEntry*, CEntryBufferEntry>;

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

// The save functions (the level editor's at 0x00429930 and 0x0042a040, and
// the save file's link writer) destroy their ofstream through the
// out-of-line destructor (0x00408f50, claimed in library/msvc6.h). This
// unused function opens one and closes it the same way, so that the build
// emits the destructor and the stream's deleting destructors; remove it once
// those callers are decompiled. name guessed
#pragma inline_depth(0)
void FUN_ofstream_dtor_holder(std::ofstream* p_file) // name guessed
{
    p_file->~basic_ofstream();
}
#pragma inline_depth()

std::ofstream* FUN_ofstream_ctor_holder(const char* p_name) // name guessed
{
    return new std::ofstream(p_name);
}

