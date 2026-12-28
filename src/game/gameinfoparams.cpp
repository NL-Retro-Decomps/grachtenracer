/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "library/newfstream.h"
#include "library/newxstringerase.h"
#include "gameinfo.h"
#include "appfile.h"
#include "grachtenapp.h"

#include "../engine/memath.h"
#include "../engine/meutil.h"

#include <ostream>

namespace std {
// MEIFFOStream's constructor builds the link map inline with the game's newer
// <xtree>, which clears the size after setting both sentinels.
template<>
inline void _Tree<void*, pair<void* const, unsigned long>, map<void*, unsigned long, less<void*>, allocator<unsigned long> >::_Kfn,
    less<void*>, allocator<unsigned long> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}

// Defined below, after their first use.
void ReadIffId(MEIFFReader& p_reader, unsigned long* p_out); // 0x00466360, a chunk ID of four characters
void WriteIffId(MEIFFOStream& p_writer, MEIffID& p_id); // 0x004668f0, as text and a space, or 4 bytes

// The readers and writers of the IFF files, a separate block of the exe
// (0x00464f20 to about 0x00469550) from CGameInfo's (0x00401870 to 0x00403040).

// The writers' stream is a std::ostream underneath: their text goes through the
// iostream inserter std::operator<<(ostream&, const char*), 0x00467fd0.

// FUNCTION: GRACHTEN 0x00465250
char MEIFFReader::GetChar()
{
    char c = fgetc(m_file);
    if (m_inQuotes != 0) {
        if (c == '"') {
            m_inQuotes = 0;
        }
    }
    else if (c == '{') {
        m_depth++;
    }
    else if (c == '}') {
        m_depth--;
    }
    else if (c == '"') {
        m_inQuotes = 1;
    }
    return c;
}

// FUNCTION: GRACHTEN 0x004652a0
void MEIFFReader::UngetChar(char p_c)
{
    ungetc(p_c, m_file);
    if (m_inQuotes != 0) {
        if (p_c == '"') {
            m_inQuotes = 0;
        }
    }
    else if (p_c == '{') {
        m_depth--;
    }
    else if (p_c == '}') {
        m_depth++;
    }
    else if (p_c == '"') {
        m_inQuotes = 1;
    }
}

// FUNCTION: GRACHTEN 0x00465300
void MEIFFReader::AddLink(long p_id, void* p_object)
{
    m_links.insert(std::make_pair(p_id, p_object));
}

// FUNCTION: GRACHTEN 0x004653d0
void* MEIFFReader::FindLink(long p_id)
{
    if (p_id == 0) {
        return NULL;
    }
    std::map<long, void*>::iterator it = m_links.find(p_id);
    if (it == m_links.end()) {
        return NULL;
    }
    return (*it).second;
}

DECOMP_SIZE_ASSERT(MEIFFOStream, 0xac)

// The path goes to MEDebugPrint as a CString: with a cast to const char* VC6
// has one inline call more to plan for and no longer inlines basic_ostream's
// constructor.
// FUNCTION: GRACHTEN 0x00465440
MEIFFOStream::MEIFFOStream(const char* p_path, bool p_binary)
    : std::basic_ofstream<char, std::char_traits<char> >(MENormalizeName(p_path), (p_binary ? std::ios::binary : 0) | std::ios::out),
      m_binary(p_binary), m_depth(0), m_nextLinkId(1)
{
    if (!good()) {
        MEDebugPrint("IFF: %s, unable to open stream.\n", MENormalizeName(p_path));
    }
}

// The exe shares _Lbound (0x00467fa0) and erase (called at 0x0040aa72)
// with the dialog map. Use that specialization only to compare pointer
// keys. The values are link IDs and IsLinked never reads them.
class MEDialog;
typedef std::map<HWND, MEDialog*> PointerMap;
DECOMP_SIZE_ASSERT(PointerMap, 0x14)

static inline const PointerMap& GetLinks(const MEIFFOStream& p_writer)
{
    return *(const PointerMap*) &p_writer.m_links;
}

// FUNCTION: GRACHTEN 0x00465700
bool MEIFFOStream::IsLinked(void* p_object)
{
    return GetLinks(*this).find((const HWND&) p_object) != GetLinks(*this).end();
}

// FUNCTION: GRACHTEN 0x00465760
unsigned long MEIFFOStream::GetLinkId(void* p_object)
{
    if (p_object == NULL) {
        return 0;
    }
    PointerMap& links = *(PointerMap*) &m_links;
    std::pair<PointerMap::iterator, bool> result =
        links.insert(std::make_pair((const HWND&) p_object, (MEDialog*) m_nextLinkId));
    if (result.second) {
        unsigned long id = m_nextLinkId;
        m_nextLinkId = id + 1;
        return id;
    }
    return (unsigned long) result.first->second;
}

// Keep the two checks together so VC6 tests the parser at the top of
// each whitespace loop.
static inline bool CanRead(const MEIFFReader& p_reader)
{
    return p_reader.m_ok && !feof(p_reader.m_file);
}

extern MEIffID g_idFORM;

// A chunk length and its four bytes. With an array in place of the named bytes
// VC6 stores them in another order in MEIFFReadChunk's constructor.
union ChunkLength {
    unsigned long value;
    struct {
        unsigned char b0;
        unsigned char b1;
        unsigned char b2;
        unsigned char b3;
    } bytes;
};

// Binary IFF chunks store their four-byte length in big-endian order.
static inline unsigned long SwapChunkLength(unsigned long p_length)
{
    ChunkLength from;
    ChunkLength to;
    from.value = p_length;
    to.bytes.b0 = from.bytes.b3;
    to.bytes.b1 = from.bytes.b2;
    to.bytes.b2 = from.bytes.b1;
    to.bytes.b3 = from.bytes.b0;
    return to.value;
}

// FORM is followed by the group ID.
// FUNCTION: GRACHTEN 0x004658a0
MEIFFReadChunk::MEIFFReadChunk(MEIFFReader& p_reader)
    : m_reader(&p_reader), m_id(0x20202020), // four spaces
      m_size(0), m_isGroup(0), m_outerDepth(p_reader.m_depth)
{
    if (!GetReader()->m_binary) {
        ReadIffId(*GetReader(), &m_id.m_id);
        if (m_id.m_id == g_idFORM.m_id) {
            m_isGroup = 1;
            ReadIffId(*GetReader(), &m_id.m_id);
        }
        MEIFFReader* reader = GetReader();
        while (CanRead(*reader)) {
            char c = reader->GetChar();
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t') {
                continue;
            }
#pragma inline_depth(0) // The whitespace loop calls UngetChar out of line.
            reader->UngetChar(c);
#pragma inline_depth()
            break;
        }
        GetReader()->GetChar();
    }
    else {
        ReadIffId(*GetReader(), &m_id.m_id);
        m_sizePosition = ftell(GetReader()->m_file);
        ReadIffLong(*GetReader(), &m_size);
        m_size = SwapChunkLength(m_size);
        if (m_id.m_id == g_idFORM.m_id) {
            m_isGroup = 1;
            ReadIffId(*GetReader(), &m_id.m_id);
        }
    }
}

// FUNCTION: GRACHTEN 0x00465a50
bool MEIFFReadChunk::NextChunk()
{
    if (!GetReader()->m_binary) {
        MEIFFReader* reader = GetReader();
        while (CanRead(*reader)) {
            char c = reader->GetChar();
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t') {
                continue;
            }
#pragma inline_depth(0) // The whitespace loop calls UngetChar out of line.
            reader->UngetChar(c);
#pragma inline_depth()
            break;
        }
        char c = GetReader()->GetChar();
        if (c != '}') {
            GetReader()->UngetChar(c);
        }
        return GetReader()->m_depth > m_outerDepth;
    }
    long position = ftell(GetReader()->m_file);
    return position >= m_sizePosition + 4 && position < m_sizePosition + m_size + 4;
}

// The end of a chunk: while the file has more to read and is not at its end,
// it reads characters until the braces are back to the depth in m_unk0x14,
// skipping text between quotes. For a binary file it only seeks past the
// chunk.
// FUNCTION: GRACHTEN 0x00465b90
void MEIFFReadChunk::Close()
{
    if (GetReader()->m_binary == 0) {
        while (CanRead(*GetReader()) && GetReader()->m_depth > m_outerDepth) {
            GetReader()->GetChar();
        }
    }
    else {
        fseek(GetReader()->m_file, m_sizePosition + m_size + 4, SEEK_SET);
    }
}

DECOMP_SIZE_ASSERT(MEIFFWriteChunk, 0x28)

// The existing writer interface takes a mutable ID but only reads it.
// FUNCTION: GRACHTEN 0x00465c10
MEIFFWriteChunk::MEIFFWriteChunk(MEIFFOStream& p_writer, const MEIffID& p_id, bool p_group)
    : m_writer(&p_writer), m_id(p_id), m_sizePosition(0), m_isGroup(p_group)
{
    MEIffID& id = const_cast<MEIffID&>(p_id);
    if (!m_writer->m_binary) {
        MEIFFOStream* writer = m_writer;
        for (int i = 0; i < writer->m_depth; i++) {
            writer->put('\t');
        }
        if (m_isGroup) {
            WriteIffId(*m_writer, g_idFORM);
        }
        WriteIffId(*m_writer, id);
        *m_writer << "{\n";
        ++m_writer->m_depth;
        if (!m_isGroup) {
            writer = m_writer;
            for (int j = 0; j < writer->m_depth; j++) {
                writer->put('\t');
            }
        }
    }
    else {
        if (m_isGroup) {
            WriteIffId(*m_writer, g_idFORM);
        }
        else {
            WriteIffId(*m_writer, id);
        }
        m_sizePosition = m_writer->tellp();
        WriteIffULong(*m_writer, (unsigned long) -1);
        if (m_isGroup) {
            WriteIffId(*m_writer, id);
        }
    }
}

// FUNCTION: GRACHTEN 0x00465d80
void MEIFFWriteChunk::End()
{
    if (!m_writer->m_binary) {
        --m_writer->m_depth;
        *m_writer << "\n";
        MEIFFOStream* writer = m_writer;
        for (int i = 0; i < writer->m_depth; i++) {
            writer->put('\t');
        }
        *m_writer << "}\n";
    }
    else {
        std::streampos end = m_writer->tellp();
        unsigned long length = end - m_sizePosition - 4;
        if (length & 1) {
            WriteIffByte(*m_writer, 0);
            ++length;
            end = m_writer->tellp();
        }
        m_writer->seekp(m_sizePosition);

        length = SwapChunkLength(length);
        WriteIffULong(*m_writer, length);
        m_writer->seekp(end);
    }
}

// A flag: one raw byte for a binary file, otherwise a number read with "%d"
// that is set when it is not 0.
// FUNCTION: GRACHTEN 0x00465f70
void ReadIffBool(MEIFFReader& p_reader, bool* p_out)
{
    if (p_reader.m_binary == 0) {
        int value;
        fscanf(p_reader.m_file, "%d", &value);
        *p_out = value != 0;
    }
    else {
        fread(p_out, 1, 1, p_reader.m_file);
    }
}

// A byte: the raw byte for a binary file, "%u" otherwise.
// FUNCTION: GRACHTEN 0x00465fc0
void ReadIffByte(MEIFFReader& p_reader, unsigned char* p_out)
{
    if (p_reader.m_binary == 0) {
        unsigned int value;
        fscanf(p_reader.m_file, "%u", &value);
        *p_out = value;
    }
    else {
        fread(p_out, 1, 1, p_reader.m_file);
    }
}

// A short: the two raw bytes for a binary file, "%u" otherwise.
// FUNCTION: GRACHTEN 0x00466010
void ReadIffShort(MEIFFReader& p_reader, unsigned short* p_out)
{
    if (p_reader.m_binary == 0) {
        unsigned int value;
        fscanf(p_reader.m_file, "%u", &value);
        *p_out = value;
    }
    else {
        FILE* file = p_reader.m_file;
        fread(p_out, 2, 1, file);
    }
}

// A whole number, the same way: the raw four bytes for a binary file, "%d"
// otherwise.
// FUNCTION: GRACHTEN 0x00466060
void ReadIffInt(MEIFFReader& p_reader, long* p_out)
{
    if (p_reader.m_binary == 0) {
        fscanf(p_reader.m_file, "%d", p_out);
    }
    else {
        fread(p_out, 4, 1, p_reader.m_file);
    }
}

// A signed long, the same way: the raw four bytes for a binary file, "%ld"
// otherwise.
// FUNCTION: GRACHTEN 0x004660a0
void ReadIffLong(MEIFFReader& p_reader, long* p_out)
{
    if (p_reader.m_binary == 0) {
        fscanf(p_reader.m_file, "%ld", p_out);
    }
    else {
        fread(p_out, 4, 1, p_reader.m_file);
    }
}

// An unsigned long, the same way: the raw four bytes for a binary file, "%lu"
// otherwise.
// FUNCTION: GRACHTEN 0x004660e0
void ReadIffULong(MEIFFReader& p_reader, unsigned long* p_out)
{
    if (p_reader.m_binary == 0) {
        fscanf(p_reader.m_file, "%lu", p_out);
    }
    else {
        fread(p_out, 4, 1, p_reader.m_file);
    }
}

// One value of a parameter: the four raw bytes when the byte at 0xc says the
// file is binary, and the text form read with "%g" otherwise.
// FUNCTION: GRACHTEN 0x00466120
void ReadIffFloat(MEIFFReader& p_reader, float* p_out)
{
    if (p_reader.m_binary == 0) {
        fscanf(p_reader.m_file, "%g", p_out);
    }
    else {
        fread(p_out, 4, 1, p_reader.m_file);
    }
}

// A backslash escapes a quote in a quoted text string.
// Binary strings start with a two-byte length.
// FUNCTION: GRACHTEN 0x00466160
void ReadIffString(MEIFFReader& p_reader, CString& p_out)
{
    if (!p_reader.m_binary) {
        while (CanRead(p_reader)) {
            char c = p_reader.GetChar();
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t') {
                continue;
            }
#pragma inline_depth(0) // The whitespace loop calls UngetChar out of line.
            p_reader.UngetChar(c);
#pragma inline_depth()
            break;
        }
        char c = p_reader.GetChar();
        p_out = "";
        while (CanRead(p_reader)) {
            char previous = c;
            c = p_reader.GetChar();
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
        unsigned short length;
        ReadIffShort(p_reader, &length);
        CString text(' ', length);
        ReadIffBytes(p_reader, text.LockBuffer(), length);
        text.UnlockBuffer();
        p_out = text;
    }
}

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
// is put back.
// FUNCTION: GRACHTEN 0x00466360
void ReadIffId(MEIFFReader& p_reader, unsigned long* p_out)
{
    int i = 0;
    if (p_reader.m_progressFunc != NULL) {
        float progress = (float) (int) ftell(p_reader.m_file) / (int) p_reader.m_size;
        if (progress > p_reader.m_progressStep + p_reader.m_progress) {
            p_reader.m_progress = progress;
            ClampInPlace(p_reader.m_progress, 0.0f, 1.0f);
            p_reader.m_progressFunc(p_reader.m_progress);
        }
    }

    if (p_reader.m_binary == 0) {
        // The whitespace loop calls GetChar and UngetChar out of line.
        // Both inline in the ID loop below.
        while (CanRead(p_reader)) {
#pragma inline_depth(0)
            char c = p_reader.GetChar();
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t') {
                continue;
            }
            p_reader.UngetChar(c);
#pragma inline_depth()
            break;
        }

        char id[4];
        id[0] = ' ';
        id[1] = ' ';
        id[2] = ' ';
        id[3] = ' ';
        for (; i < 4; i++) {
            char c = p_reader.GetChar();
            if (c == ' ' || c == '\r' || c == '\n' || c == '\t' || c == '{') {
                p_reader.UngetChar(c);
                break;
            }
            id[i] = c;
        }
        *p_out = (((unsigned char) id[3] * 256 + (unsigned char) id[2]) * 256 + (unsigned char) id[1]) * 256 +
                 (unsigned char) id[0];
    }
    else {
        fread(p_out, 4, 1, p_reader.m_file);
    }
}

// GLOBAL: GRACHTEN 0x0050e978
static const char* g_guidFormat = "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X";

// A GUID: its 16 raw bytes for a binary file, otherwise a token in the usual
// text form.
// FUNCTION: GRACHTEN 0x00466540
void ReadIffGuid(MEIFFReader& p_reader, GUID* p_out)
{
    if (p_reader.m_binary == 0) {
        CString text;
        ReadIffString(p_reader, text);
        unsigned int data1 = -1;
        unsigned int data2 = -1;
        unsigned int data3 = -1;
        unsigned int data4[8];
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
        fread(p_out, 16, 1, p_reader.m_file);
    }
}

// FUNCTION: GRACHTEN 0x004666a0
void ReadIffBytes(MEIFFReader& p_reader, void* p_out, int p_size)
{
    if (p_reader.m_binary) {
        FILE* file = p_reader.m_file;
        fread(p_out, p_size, 1, file);
    }
}

// FUNCTION: GRACHTEN 0x004666d0
void WriteIffBool(MEIFFOStream& p_writer, bool p_value)
{
    if (!p_writer.m_binary) {
        p_writer << p_value << " ";
    }
    else {
        p_writer.write((const char*) &p_value, 1);
    }
}

// FUNCTION: GRACHTEN 0x00466710
void WriteIffByte(MEIFFOStream& p_writer, unsigned char p_value)
{
    if (!p_writer.m_binary) {
        p_writer << (unsigned int) p_value << " ";
    }
    else {
        p_writer.write((const char*) &p_value, 1);
    }
}

// FUNCTION: GRACHTEN 0x00466750
void WriteIffInt(MEIFFOStream& p_writer, long p_value)
{
    if (!p_writer.m_binary) {
        p_writer << (int) p_value << " "; // the int inserter
    }
    else {
        p_writer.write((const char*) &p_value, 4);
    }
}

// FUNCTION: GRACHTEN 0x00466790
void WriteIffULong(MEIFFOStream& p_writer, unsigned long p_value)
{
    if (!p_writer.m_binary) {
        p_writer << p_value << " ";
    }
    else {
        p_writer.write((const char*) &p_value, 4);
    }
}

// FUNCTION: GRACHTEN 0x004667d0
void WriteIffFloat(MEIFFOStream& p_writer, float p_value)
{
    if (!p_writer.m_binary) {
        p_writer << p_value << " ";
    }
    else {
        p_writer.write((const char*) &p_value, 4);
    }
}

// As text the string goes in quotes, with its own quotes escaped; as bytes a
// 2-byte length comes first.
// FUNCTION: GRACHTEN 0x00466810
void WriteIffString(MEIFFOStream& p_writer, const CString& p_value)
{
    if (!p_writer.m_binary) {
        CString text(p_value);
        text.Replace("\"", "\\\"");
        p_writer << "\"" << (LPCTSTR) text << "\" ";
    }
    else {
        short length = p_value.GetLength();
        p_writer.write((const char*) &length, 2);
        p_writer.write(p_value, p_value.GetLength());
    }
}

// FUNCTION: GRACHTEN 0x004668f0
void WriteIffId(MEIFFOStream& p_writer, MEIffID& p_id)
{
    if (!p_writer.m_binary) {
        p_writer << (LPCTSTR) p_id.GetText() << " ";
    }
    else {
        unsigned long id = p_id.m_id;
        p_writer.write((const char*) &id, 4);
    }
}

// The GUID's text is written the way WriteIffString writes a string; the
// original has that code here too, not a call.
// FUNCTION: GRACHTEN 0x00466990
void WriteIffGuid(MEIFFOStream& p_writer, const GUID& p_value)
{
    if (!p_writer.m_binary) {
        CString text;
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
        if (!p_writer.m_binary) {
            CString quoted(text);
            quoted.Replace("\"", "\\\"");
            p_writer << "\"" << (LPCTSTR) quoted << "\" ";
        }
        else {
            short length = text.GetLength();
            p_writer.write((const char*) &length, 2);
            p_writer.write(text, text.GetLength());
        }
    }
    else {
        p_writer.write((const char*) &p_value, 16);
    }
}

// Raw bytes go only into a binary file; a text file gets nothing.
// FUNCTION: GRACHTEN 0x00466af0
void WriteIffBytes(MEIFFOStream& p_writer, const void* p_data, int p_size)
{
    if (p_writer.m_binary) {
        p_writer.write((const char*) p_data, p_size);
    }
}
