/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <afx.h>

#include <ctype.h>
#include <stdarg.h>

// The length sits in front of the characters, in a block of its own size.
static int& LengthOf(char* p_data)
{
    return ((int*) p_data)[-1];
}

static char* NewText(int p_length)
{
    int* block = (int*) malloc(sizeof(int) + p_length + 1);
    if (!block) {
        abort();
    }
    *block = p_length;
    char* data = (char*) (block + 1);
    data[p_length] = '\0';
    return data;
}

static void FreeText(char* p_data)
{
    free((int*) p_data - 1);
}

static int LengthOrZero(const char* p_text)
{
    return p_text ? (int) strlen(p_text) : 0;
}

static int Clamp(int p_value, int p_max)
{
    return p_value < 0 ? 0 : p_value > p_max ? p_max : p_value;
}

CString::CString() : m_data(NewText(0)) {}

CString::CString(const CString& p_other) : m_data(NewText(p_other.GetLength()))
{
    memcpy(m_data, p_other.m_data, GetLength());
}

CString::CString(const char* p_text) : m_data(NewText(LengthOrZero(p_text)))
{
    if (p_text) {
        memcpy(m_data, p_text, GetLength());
    }
}

CString::CString(const char* p_text, int p_length) : m_data(NewText(p_length))
{
    memcpy(m_data, p_text, p_length);
}

CString::CString(char p_char, int p_count) : m_data(NewText(p_count > 0 ? p_count : 0))
{
    memset(m_data, p_char, GetLength());
}

CString::~CString()
{
    FreeText(m_data);
}

int CString::GetLength() const
{
    return LengthOf(m_data);
}

// The new text is made before the old one goes: p_text can be part of it.
void CString::Assign(const char* p_text, int p_length)
{
    char* data = NewText(p_length);
    if (p_length) {
        memcpy(data, p_text, p_length);
    }
    FreeText(m_data);
    m_data = data;
}

void CString::Append(const char* p_text, int p_length)
{
    int length = GetLength();
    char* data = NewText(length + p_length);
    memcpy(data, m_data, length);
    if (p_length) {
        memcpy(data + length, p_text, p_length);
    }
    FreeText(m_data);
    m_data = data;
}

CString& CString::operator=(const CString& p_other)
{
    if (this != &p_other) {
        Assign(p_other.m_data, p_other.GetLength());
    }
    return *this;
}

CString& CString::operator=(const char* p_text)
{
    Assign(p_text, LengthOrZero(p_text));
    return *this;
}

CString& CString::operator+=(const CString& p_other)
{
    Append(p_other.m_data, p_other.GetLength());
    return *this;
}

CString& CString::operator+=(const char* p_text)
{
    Append(p_text, LengthOrZero(p_text));
    return *this;
}

CString& CString::operator+=(char p_char)
{
    Append(&p_char, 1);
    return *this;
}

void CString::Empty()
{
    Assign("", 0);
}

CString CString::Left(int p_count) const
{
    return Mid(0, p_count);
}

CString CString::Right(int p_count) const
{
    int count = Clamp(p_count, GetLength());
    return Mid(GetLength() - count, count);
}

CString CString::Mid(int p_first, int p_count) const
{
    int first = Clamp(p_first, GetLength());
    return CString(m_data + first, Clamp(p_count, GetLength() - first));
}

int CString::Find(char p_char) const
{
    for (int i = 0; i < GetLength(); i++) {
        if (m_data[i] == p_char) {
            return i;
        }
    }
    return -1;
}

int CString::Find(const char* p_text, int p_start) const
{
    if (p_start < 0 || p_start > GetLength()) {
        return -1;
    }
    const char* found = strstr(m_data + p_start, p_text);
    return found ? (int) (found - m_data) : -1;
}

int CString::CompareNoCase(const char* p_text) const
{
    const char* text = m_data;
    while (*text && tolower((unsigned char) *text) == tolower((unsigned char) *p_text)) {
        text++;
        p_text++;
    }
    return tolower((unsigned char) *text) - tolower((unsigned char) *p_text);
}

void CString::MakeUpper()
{
    for (char* c = m_data; *c; c++) {
        *c = (char) toupper((unsigned char) *c);
    }
}

void CString::MakeLower()
{
    for (char* c = m_data; *c; c++) {
        *c = (char) tolower((unsigned char) *c);
    }
}

int CString::Replace(char p_old, char p_new)
{
    int count = 0;
    for (char* c = m_data; *c; c++) {
        if (*c == p_old) {
            *c = p_new;
            count++;
        }
    }
    return count;
}

int CString::Replace(const char* p_old, const char* p_new)
{
    int oldLength = LengthOrZero(p_old);
    if (!oldLength) {
        return 0;
    }
    CString result;
    int count = 0;
    int start = 0;
    for (int found; (found = Find(p_old, start)) >= 0; start = found + oldLength) {
        result.Append(m_data + start, found - start);
        result += p_new;
        count++;
    }
    result.Append(m_data + start, GetLength() - start);
    *this = result;
    return count;
}

// The new length, as MFC gives.
int CString::Delete(int p_index, int p_count)
{
    int length = GetLength();
    int first = Clamp(p_index, length);
    int count = Clamp(p_count, length - first);
    if (count) {
        memmove(m_data + first, m_data + first + count, length - first - count + 1);
        LengthOf(m_data) = length - count;
    }
    return GetLength();
}

void CString::FormatText(const char* p_format, ...)
{
    va_list args;
    va_start(args, p_format);
    va_list again;
    va_copy(again, args);
    int length = vsnprintf(NULL, 0, p_format, args);
    va_end(args);
    if (length < 0) {
        length = 0;
    }
    char* data = NewText(length);
    vsnprintf(data, length + 1, p_format, again);
    va_end(again);
    FreeText(m_data);
    m_data = data;
}

char* CString::GetBufferSetLength(int p_length)
{
    char* data = NewText(p_length);
    int kept = Clamp(GetLength(), p_length);
    memcpy(data, m_data, kept);
    memset(data + kept, 0, p_length - kept);
    FreeText(m_data);
    m_data = data;
    return m_data;
}

void CString::ReleaseBuffer(int p_length)
{
    int length = p_length < 0 ? (int) strlen(m_data) : Clamp(p_length, GetLength());
    m_data[length] = '\0';
    LengthOf(m_data) = length;
}

CString operator+(const CString& p_a, const CString& p_b)
{
    CString result(p_a);
    result += p_b;
    return result;
}

CString operator+(const CString& p_a, const char* p_b)
{
    CString result(p_a);
    result += p_b;
    return result;
}

CString operator+(const char* p_a, const CString& p_b)
{
    CString result(p_a);
    result += p_b;
    return result;
}

CString operator+(const CString& p_a, char p_b)
{
    CString result(p_a);
    result += p_b;
    return result;
}
