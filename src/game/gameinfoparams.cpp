#include "library/newfstream.h"
#include "library/newxstringerase.h"
#include "gameinfo.h"
#include "appfile.h"
#include "grachtenapp.h"

#include "../engine/memath.h"
#include "../engine/meutil.h"

#include <ostream>

// The readers and writers of the parameter files, a separate block of the exe
// (0x00464f20 to about 0x00469550) from CGameInfo's (0x00401870 to 0x00403040).

// The writers' stream is a std::ostream underneath: their text goes through the
// iostream inserter std::operator<<(ostream&, const char*), 0x00467fd0.
// Until CGameInfoParams models the writing side, the writers cast to it.
// name guessed
typedef std::basic_ostream<char, std::char_traits<char> > CGameInfoStream;

static inline void RewindFile(CGameInfoParams& p_params) // name guessed
{
    fseek((FILE*) p_params.m_unk0x04, 0, SEEK_SET);
}

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. The constructor below builds
// the link map inline, so its _Init gets the newer order (as the set<int> in
// iffids/ids_00449150.cpp does).
template<>
inline void _Tree<long, pair<const long, void*>, map<long, void*, less<long>, allocator<void*> >::_Kfn,
    less<long>, allocator<void*> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}

// FUNCTION: GRACHTEN 0x00464f20
CGameInfoParams::CGameInfoParams(const char* p_name)
    : m_unk0x00(0), m_unk0x0c(1), m_unk0x10(0), m_unk0x14(0)
{
    SetRange(NULL, 0.0f);
    m_progress = -1.0f;

    CString name = MENormalizeName(p_name);
    m_unk0x04 = (unsigned long) fopen(name, "rb");
    if (m_unk0x04 == 0) {
        MEDebugPrint("IFF: %s, unable to open stream.\n", name);
    }
    else {
        fseek((FILE*) m_unk0x04, 0, SEEK_END);
        m_unk0x08 = ftell((FILE*) m_unk0x04);
        RewindFile(*this);
        if ((long) m_unk0x08 < 4) {
            fclose((FILE*) m_unk0x04);
            MEDebugPrint("IFF: %s, file is too small to be IFF.\n", name);
        }
        else {
            CGameInfoFile gameInfoFile(*this); // name guessed
            m_unk0x0c = gameInfoFile.m_unk0x08 + 8 == m_unk0x08;
            RewindFile(*this);
            m_unk0x00 = 1;
        }
    }
}

// Closes the parameter file if one is open; the m_links map is destroyed by
// its own member destructor. names guessed
// FUNCTION: GRACHTEN 0x00465160
CGameInfoParams::~CGameInfoParams()
{
    if (m_unk0x04) {
        fclose((FILE*) m_unk0x04);
    }
}

// FUNCTION: GRACHTEN 0x00465230
void CGameInfoParams::SetRange(CGameInfoProgressFunc p_callback, float p_step)
{
    m_progressFunc = p_callback;
    m_progressStep = p_step;
}

// FUNCTION: GRACHTEN 0x00465250
char CGameInfoParams::GetChar()
{
    char c = fgetc((FILE*) m_unk0x04); // name guessed
    if (m_unk0x14 != 0) {
        if (c == '"') {
            m_unk0x14 = 0;
        }
    }
    else if (c == '{') {
        m_unk0x10++;
    }
    else if (c == '}') {
        m_unk0x10--;
    }
    else if (c == '"') {
        m_unk0x14 = 1;
    }
    return c;
}

// FUNCTION: GRACHTEN 0x004652a0
void CGameInfoParams::UngetChar(char p_c)
{
    ungetc(p_c, (FILE*) m_unk0x04);
    if (m_unk0x14 != 0) {
        if (p_c == '"') {
            m_unk0x14 = 0;
        }
    }
    else if (p_c == '{') {
        m_unk0x10--;
    }
    else if (p_c == '}') {
        m_unk0x10++;
    }
    else if (p_c == '"') {
        m_unk0x14 = 1;
    }
}

// FUNCTION: GRACHTEN 0x00465300
void CGameInfoParams::AddLink(long p_id, void* p_object)
{
    m_links.insert(std::make_pair(p_id, p_object));
}

// FUNCTION: GRACHTEN 0x004653d0
void* CGameInfoParams::FindLink(long p_id)
{
    if (p_id == 0) {
        return NULL;
    }
    std::map<long, void*>::iterator it = m_links.find(p_id); // name guessed
    if (it == m_links.end()) {
        return NULL;
    }
    return (*it).second;
}

DECOMP_SIZE_ASSERT(CAppFile, 0xac)

// The original inlines the map's and basic_ostream's constructors and calls
// basic_filebuf's; our build does the opposite. names guessed
// FUNCTION: GRACHTEN 0x00465440
CAppFile::CAppFile(const char* p_path, bool p_binary)
    : std::basic_ofstream<char, std::char_traits<char> >(MENormalizeName(p_path), (p_binary ? std::ios::binary : 0) | std::ios::out),
      m_binary(p_binary), m_unk0x5c(0), m_nextLinkId(1)
{
    if (!good()) {
        MEDebugPrint("IFF: %s, unable to open stream.\n", (const char*) MENormalizeName(p_path));
    }
}

// The exe shares _Lbound (0x00467fa0) and erase (called at 0x0040aa72)
// with the dialog map. Use that specialization only to compare pointer
// keys. The values are link IDs and IsLinked never reads them.
class MEDialog;
typedef std::map<HWND, MEDialog*> PointerMap; // name guessed
DECOMP_SIZE_ASSERT(PointerMap, 0x14)

static inline const PointerMap& GetLinks(const CAppFile& p_file) // name guessed
{
    return *(const PointerMap*) &p_file.m_links;
}

// FUNCTION: GRACHTEN 0x00465700
bool CAppFile::IsLinked(void* p_object)
{
    return GetLinks(*this).find((const HWND&) p_object) != GetLinks(*this).end();
}

// FUNCTION: GRACHTEN 0x00465760
unsigned long CAppFile::GetLinkId(void* p_object) // name guessed
{
    if (p_object == NULL) {
        return 0;
    }
    PointerMap& links = *(PointerMap*) &m_links; // name guessed
    std::pair<PointerMap::iterator, bool> result =
        links.insert(std::make_pair((const HWND&) p_object, (MEDialog*) m_nextLinkId));
    if (result.second) {
        unsigned long id = m_nextLinkId; // name guessed
        m_nextLinkId = id + 1;
        return id;
    }
    return (unsigned long) result.first->second; // name guessed
}

// Keep the two checks together so VC6 tests the parser at the top of
// each whitespace loop.
static inline bool CanRead(const CGameInfoParams& p_params) // name guessed
{
    return p_params.m_unk0x00 && !feof((FILE*) p_params.m_unk0x04);
}

extern MEIffID g_idFORM; // name guessed

// FORM is followed by the group ID. Binary chunk sizes are big-endian.
// Our byte swaps use separate byte loads where the original loads a word.
// FUNCTION: GRACHTEN 0x004658a0
CGameInfoFile::CGameInfoFile(CGameInfoParams& p_params)
    : m_unk0x00(&p_params), m_unk0x04(0x20202020), // four spaces
      m_unk0x08(0), m_unk0x10(0), m_unk0x14(p_params.m_unk0x10)
{
    if (!GetParams()->m_unk0x0c) {
        ReadParamId(*GetParams(), &m_unk0x04.m_id);
        if (m_unk0x04.m_id == g_idFORM.m_id) {
            m_unk0x10 = 1;
            ReadParamId(*GetParams(), &m_unk0x04.m_id);
        }
        CGameInfoParams* params = GetParams(); // name guessed
        while (CanRead(*params)) {
            char c = params->GetChar(); // name guessed
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t') {
                continue;
            }
#pragma inline_depth(0) // The whitespace loop calls UngetChar out of line.
            params->UngetChar(c);
#pragma inline_depth()
            break;
        }
        GetParams()->GetChar();
    }
    else {
        ReadParamId(*GetParams(), &m_unk0x04.m_id);
        m_unk0x0c = ftell((FILE*) GetParams()->m_unk0x04);
        ReadParamSignedLong(*GetParams(), &m_unk0x08);
        long size = m_unk0x08; // name guessed
        unsigned char* bytes = (unsigned char*) &size; // name guessed
        unsigned char temp = bytes[0]; // name guessed
        bytes[0] = bytes[3];
        bytes[3] = temp;
        temp = bytes[1];
        bytes[1] = bytes[2];
        bytes[2] = temp;
        m_unk0x08 = size;
        if (m_unk0x04.m_id == g_idFORM.m_id) {
            m_unk0x10 = 1;
            ReadParamId(*GetParams(), &m_unk0x04.m_id);
        }
    }
}

// FUNCTION: GRACHTEN 0x00465a50
bool CGameInfoFile::NextChunk()
{
    if (!GetParams()->m_unk0x0c) {
        CGameInfoParams* params = GetParams(); // name guessed
        while (CanRead(*params)) {
            char c = params->GetChar(); // name guessed
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t') {
                continue;
            }
#pragma inline_depth(0) // The whitespace loop calls UngetChar out of line.
            params->UngetChar(c);
#pragma inline_depth()
            break;
        }
        char c = GetParams()->GetChar(); // name guessed
        if (c != '}') {
            GetParams()->UngetChar(c);
        }
        return GetParams()->m_unk0x10 > m_unk0x14;
    }
    long position = ftell((FILE*) GetParams()->m_unk0x04); // name guessed
    return position >= m_unk0x0c + 4 && position < m_unk0x0c + m_unk0x08 + 4;
}

// The end of a chunk: while the file has more to read and is not at its end,
// it reads characters until the braces are back to the depth in m_unk0x14,
// skipping text between quotes. For a binary file it only seeks past the
// chunk. names guessed
// FUNCTION: GRACHTEN 0x00465b90
void CGameInfoFile::Close()
{
    if (GetParams()->m_unk0x0c == 0) {
        while (CanRead(*GetParams()) && GetParams()->m_unk0x10 > m_unk0x14) {
            GetParams()->GetChar();
        }
    }
    else {
        fseek((FILE*) GetParams()->m_unk0x04, m_unk0x0c + m_unk0x08 + 4, SEEK_SET);
    }
}

DECOMP_SIZE_ASSERT(CGameInfoChunk, 0x28)

// The existing writer interface takes a mutable ID but only reads it.
// FUNCTION: GRACHTEN 0x00465c10
CGameInfoChunk::CGameInfoChunk(CGameInfoParams& p_params, const MEIffID& p_id, bool p_group)
    : m_unk0x00(&p_params), m_unk0x04(p_id), m_sizePosition(0), m_unk0x20(p_group)
{
    MEIffID& id = const_cast<MEIffID&>(p_id); // name guessed
    if (*(unsigned char*) ((undefined*) m_unk0x00 + 0x58) == 0) {
        CGameInfoParams* params = m_unk0x00; // name guessed
        for (int i = 0; i < *(int*) ((undefined*) params + 0x5c); i++) {
            ((CGameInfoStream*) params)->put('\t');
        }
        if (m_unk0x20) {
            WriteParamId(*m_unk0x00, g_idFORM);
        }
        WriteParamId(*m_unk0x00, id);
        *(CGameInfoStream*) m_unk0x00 << "{\n";
        ++*(int*) ((undefined*) m_unk0x00 + 0x5c);
        if (!m_unk0x20) {
            params = m_unk0x00;
            for (int j = 0; j < *(int*) ((undefined*) params + 0x5c); j++) {
                ((CGameInfoStream*) params)->put('\t');
            }
        }
    }
    else {
        if (m_unk0x20) {
            WriteParamId(*m_unk0x00, g_idFORM);
        }
        else {
            WriteParamId(*m_unk0x00, id);
        }
        m_sizePosition = ((CGameInfoStream*) m_unk0x00)->tellp();
        WriteParamInt(*m_unk0x00, (unsigned long) -1);
        if (m_unk0x20) {
            WriteParamId(*m_unk0x00, id);
        }
    }
}

// FUNCTION: GRACHTEN 0x00465d80
void CGameInfoChunk::End()
{
    if (*(unsigned char*) ((undefined*) m_unk0x00 + 0x58) == 0) {
        --*(int*) ((undefined*) m_unk0x00 + 0x5c);
        *(CGameInfoStream*) m_unk0x00 << "\n";
        CGameInfoParams* params = m_unk0x00; // name guessed
        for (int i = 0; i < *(int*) ((undefined*) params + 0x5c); i++) {
            ((CGameInfoStream*) params)->put('\t');
        }
        *(CGameInfoStream*) m_unk0x00 << "}\n";
    }
    else {
        std::streampos end = ((CGameInfoStream*) m_unk0x00)->tellp(); // name guessed
        unsigned long length = end - m_sizePosition - 4; // name guessed
        if (length & 1) {
            WriteParamUByte(*m_unk0x00, 0);
            ++length;
            end = ((CGameInfoStream*) m_unk0x00)->tellp();
        }
        ((CGameInfoStream*) m_unk0x00)->seekp(m_sizePosition);

        unsigned long encoded; // name guessed
        const unsigned char* from = (const unsigned char*) &length; // name guessed
        unsigned char* to = (unsigned char*) &encoded; // name guessed
        to[0] = from[3];
        to[1] = from[2];
        to[2] = from[1];
        to[3] = from[0];
        WriteParamInt(*m_unk0x00, encoded);
        ((CGameInfoStream*) m_unk0x00)->seekp(end);
    }
}

// A flag: one raw byte for a binary file, otherwise a number read with "%d"
// that is set when it is not 0. name guessed
// FUNCTION: GRACHTEN 0x00465f70
void ReadParamBool(CGameInfoParams& p_params, bool* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        int value; // name guessed
        fscanf((FILE*) p_params.m_unk0x04, "%d", &value);
        *p_out = value != 0;
    }
    else {
        fread(p_out, 1, 1, (FILE*) p_params.m_unk0x04);
    }
}

// A byte: the raw byte for a binary file, "%u" otherwise. name guessed
// FUNCTION: GRACHTEN 0x00465fc0
void ReadParamByte(CGameInfoParams& p_params, unsigned char* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        unsigned int value; // name guessed
        fscanf((FILE*) p_params.m_unk0x04, "%u", &value);
        *p_out = value;
    }
    else {
        fread(p_out, 1, 1, (FILE*) p_params.m_unk0x04);
    }
}

// A short: the two raw bytes for a binary file, "%u" otherwise. name guessed
// FUNCTION: GRACHTEN 0x00466010
void ReadParamShort(CGameInfoParams& p_params, unsigned short* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        unsigned int value; // name guessed
        fscanf((FILE*) p_params.m_unk0x04, "%u", &value);
        *p_out = value;
    }
    else {
        fread(p_out, 2, 1, (FILE*) p_params.m_unk0x04);
    }
}

// A whole number, the same way: the raw four bytes for a binary file, "%d"
// otherwise. name guessed
// FUNCTION: GRACHTEN 0x00466060
void ReadParamLong(CGameInfoParams& p_params, long* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        fscanf((FILE*) p_params.m_unk0x04, "%d", p_out);
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// A signed long, the same way: the raw four bytes for a binary file, "%ld"
// otherwise. name guessed
// FUNCTION: GRACHTEN 0x004660a0
void ReadParamSignedLong(CGameInfoParams& p_params, long* p_out) // name guessed
{
    if (p_params.m_unk0x0c == 0) {
        fscanf((FILE*) p_params.m_unk0x04, "%ld", p_out);
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// An unsigned long, the same way: the raw four bytes for a binary file, "%lu"
// otherwise. name guessed
// FUNCTION: GRACHTEN 0x004660e0
void ReadParamULong(CGameInfoParams& p_params, unsigned long* p_out) // name guessed
{
    if (p_params.m_unk0x0c == 0) {
        fscanf((FILE*) p_params.m_unk0x04, "%lu", p_out);
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// One value of a parameter: the four raw bytes when the byte at 0xc says the
// file is binary, and the text form read with "%g" otherwise. name guessed
// FUNCTION: GRACHTEN 0x00466120
void ReadParamValue(CGameInfoParams& p_params, float* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        fscanf((FILE*) p_params.m_unk0x04, "%g", p_out);
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// A backslash escapes a quote in a quoted text string.
// Binary strings start with a two-byte length. VC6 uses
// different registers for the length and the stream. names guessed
// FUNCTION: GRACHTEN 0x00466160
void ReadParamToken(CGameInfoParams& p_params, CString& p_out)
{
    if (!p_params.m_unk0x0c) {
        while (CanRead(p_params)) {
            char c = p_params.GetChar(); // name guessed
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t') {
                continue;
            }
#pragma inline_depth(0) // The whitespace loop calls UngetChar out of line.
            p_params.UngetChar(c);
#pragma inline_depth()
            break;
        }
        char c = p_params.GetChar(); // name guessed
        p_out = g_unk0x520028;
        while (CanRead(p_params)) {
            char previous = c; // name guessed
            c = p_params.GetChar();
            if (c == '"') {
                if (previous != '\\') {
                    break;
                }
                p_out.Delete(p_out.GetLength() - 1, 1);
            }
            p_out += c;
        }
    }
    else {
        unsigned short length; // name guessed
        ReadParamShort(p_params, &length);
        CString text(' ', length); // name guessed
        ReadParamBytes(p_params, text.LockBuffer(), length);
        text.UnlockBuffer();
        p_out = text;
    }
}

// name guessed
static inline void ClampInPlace(float& p_value, float p_min, float p_max)
{
    if (p_value < p_min) {
        p_value = p_min;
    }
    else if (p_value > p_max) {
        p_value = p_max;
    }
}

// Reports the progress first. In a text file the ID is up to four characters
// after any whitespace, padded with spaces; whitespace or '{' ends it early and
// is put back. names guessed
// FUNCTION: GRACHTEN 0x00466360
void ReadParamId(CGameInfoParams& p_params, unsigned long* p_out)
{
    int i = 0; // name guessed
    if (p_params.m_progressFunc != NULL) {
        float progress = (float) (int) ftell((FILE*) p_params.m_unk0x04) / (int) p_params.m_unk0x08; // name guessed
        if (progress > p_params.m_progressStep + p_params.m_progress) {
            p_params.m_progress = progress;
            ClampInPlace(p_params.m_progress, 0.0f, 1.0f);
            p_params.m_progressFunc(p_params.m_progress);
        }
    }

    if (p_params.m_unk0x0c == 0) {
        // The whitespace loop calls GetChar and UngetChar out of line.
        // Both inline in the ID loop below.
        while (CanRead(p_params)) {
#pragma inline_depth(0)
            char c = p_params.GetChar(); // name guessed
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t') {
                continue;
            }
            p_params.UngetChar(c);
#pragma inline_depth()
            break;
        }

        char id[4]; // name guessed
        id[0] = ' ';
        id[1] = ' ';
        id[2] = ' ';
        id[3] = ' ';
        for (; i < 4; i++) {
            char c = p_params.GetChar(); // name guessed
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t' || c == '{') {
                p_params.UngetChar(c);
                break;
            }
            id[i] = c;
        }
        *p_out = (((unsigned char) id[3] * 256 + (unsigned char) id[2]) * 256 + (unsigned char) id[1]) * 256 +
                 (unsigned char) id[0];
    }
    else {
        fread(p_out, 4, 1, (FILE*) p_params.m_unk0x04);
    }
}

// GLOBAL: GRACHTEN 0x0050e978
static const char* g_guidFormat = "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X"; // name guessed

// A GUID: its 16 raw bytes for a binary file, otherwise a token in the usual
// text form. name guessed
// FUNCTION: GRACHTEN 0x00466540
void ReadParamGuid(CGameInfoParams& p_params, GUID* p_out)
{
    if (p_params.m_unk0x0c == 0) {
        CString text; // name guessed
        ReadParamToken(p_params, text);
        unsigned int data1 = -1; // name guessed
        unsigned int data2 = -1; // name guessed
        unsigned int data3 = -1; // name guessed
        unsigned int data4[8];   // name guessed
        data4[0] = -1;
        data4[1] = -1;
        data4[2] = -1;
        data4[3] = -1;
        data4[4] = -1;
        data4[5] = -1;
        data4[6] = -1;
        data4[7] = -1;
        sscanf(
            text,
            g_guidFormat,
            &data1,
            &data2,
            &data3,
            &data4[0],
            &data4[1],
            &data4[2],
            &data4[3],
            &data4[4],
            &data4[5],
            &data4[6],
            &data4[7]
        );
        p_out->Data1 = data1;
        p_out->Data2 = data2;
        p_out->Data3 = data3;
        p_out->Data4[0] = data4[0];
        p_out->Data4[1] = data4[1];
        p_out->Data4[2] = data4[2];
        p_out->Data4[3] = data4[3];
        p_out->Data4[4] = data4[4];
        p_out->Data4[5] = data4[5];
        p_out->Data4[6] = data4[6];
        p_out->Data4[7] = data4[7];
    }
    else {
        fread(p_out, 16, 1, (FILE*) p_params.m_unk0x04);
    }
}

// FUNCTION: GRACHTEN 0x004666a0
void ReadParamBytes(CGameInfoParams& p_params, void* p_out, int p_size)
{
    if (p_params.m_unk0x0c) {
        fread(p_out, p_size, 1, (FILE*) p_params.m_unk0x04);
    }
}

// The writers test a byte at 0x58 that the class does not declare yet: set
// for a binary file, as m_unk0x0c is on the reading side. name guessed
// FUNCTION: GRACHTEN 0x004666d0
void WriteParamByte(CGameInfoParams& p_params, bool p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << p_value << " ";
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 1);
    }
}

// FUNCTION: GRACHTEN 0x00466710
void WriteParamUByte(CGameInfoParams& p_params, unsigned char p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << (unsigned int) p_value << " ";
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 1);
    }
}

// FUNCTION: GRACHTEN 0x00466750
void WriteParamLong(CGameInfoParams& p_params, long p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << (int) p_value << " "; // the int inserter
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 4);
    }
}

// FUNCTION: GRACHTEN 0x00466790
void WriteParamInt(CGameInfoParams& p_params, unsigned long p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << p_value << " ";
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 4);
    }
}

// FUNCTION: GRACHTEN 0x004667d0
void WriteParamValue(CGameInfoParams& p_params, float p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << p_value << " ";
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 4);
    }
}

// As text the string goes in quotes, with its own quotes escaped; as bytes a
// 2-byte length comes first.
// FUNCTION: GRACHTEN 0x00466810
void WriteParamString(CGameInfoParams& p_params, const CString& p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        CString text(p_value); // name guessed
        text.Replace("\"", "\\\"");
        *(CGameInfoStream*) &p_params << "\"" << (LPCTSTR) text << "\" ";
    }
    else {
        short length = p_value.GetLength(); // name guessed
        ((CGameInfoStream*) &p_params)->write((const char*) &length, 2);
        ((CGameInfoStream*) &p_params)->write(p_value, p_value.GetLength());
    }
}

// FUNCTION: GRACHTEN 0x004668f0
void WriteParamId(CGameInfoParams& p_params, MEIffID& p_id)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        *(CGameInfoStream*) &p_params << (LPCTSTR) p_id.GetIdString() << " ";
    }
    else {
        unsigned long id = p_id.m_id; // name guessed
        ((CGameInfoStream*) &p_params)->write((const char*) &id, 4);
    }
}

// The GUID's text is written the way WriteParamString writes a string; the
// original has that code here too, not a call.
// FUNCTION: GRACHTEN 0x00466990
void WriteParamGuid(CGameInfoParams& p_params, const GUID& p_value)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
        CString text; // name guessed
        text.Format(
            g_guidFormat,
            p_value.Data1,
            p_value.Data2,
            p_value.Data3,
            p_value.Data4[0],
            p_value.Data4[1],
            p_value.Data4[2],
            p_value.Data4[3],
            p_value.Data4[4],
            p_value.Data4[5],
            p_value.Data4[6],
            p_value.Data4[7]
        );
        if (*(unsigned char*) ((undefined*) &p_params + 0x58) == 0) {
            CString quoted(text); // name guessed
            quoted.Replace("\"", "\\\"");
            *(CGameInfoStream*) &p_params << "\"" << (LPCTSTR) quoted << "\" ";
        }
        else {
            short length = text.GetLength(); // name guessed
            ((CGameInfoStream*) &p_params)->write((const char*) &length, 2);
            ((CGameInfoStream*) &p_params)->write(text, text.GetLength());
        }
    }
    else {
        ((CGameInfoStream*) &p_params)->write((const char*) &p_value, 16);
    }
}

// Raw bytes go only into a binary file; a text file gets nothing.
// name guessed
// FUNCTION: GRACHTEN 0x00466af0
void WriteParamBytes(CGameInfoParams& p_params, const void* p_data, int p_size)
{
    if (*(unsigned char*) ((undefined*) &p_params + 0x58) != 0) {
        ((CGameInfoStream*) &p_params)->write((const char*) p_data, p_size);
    }
}

// Keeps the ostream's put (0x00467650, claimed above) in the build. name guessed
#pragma inline_depth(0)
void FUN_game_info_put_holder(CGameInfoStream& p_stream, char p_char) // name guessed
{
    p_stream.put(p_char);
}
#pragma inline_depth()
