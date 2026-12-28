/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_AFX_H
#define PORT_AFX_H

// The part of MFC the game's code uses, in place of Microsoft's <afx.h>.

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <windows.h>
#include <mbstring.h>

class CString;

// The game passes a CString to functions like printf as it is. Only Microsoft's
// compilers pass its text then, so these functions go through a template that
// takes the text out first.
template <class T>
inline T PortArgument(const T& p_value) { return p_value; }
template <size_t N>
inline const char* PortArgument(const char (&p_text)[N]) { return p_text; }
inline const char* PortArgument(const CString& p_text);

// MFC's text class, as far as the game uses it. Like MFC's, an object is one
// pointer to its characters: the game checks class sizes that count on it.
// Copies are real copies; MFC shares them until one changes.
class CString {
public:
    CString();
    CString(const CString& p_other);
    CString(const char* p_text);
    CString(const char* p_text, int p_length);
    CString(char p_char, int p_count = 1);
    ~CString();

    CString& operator=(const CString& p_other);
    CString& operator=(const char* p_text);
    CString& operator+=(const CString& p_other);
    CString& operator+=(const char* p_text);
    CString& operator+=(char p_char);

    operator const char*() const { return m_data; }
    char operator[](int p_index) const { return m_data[p_index]; }
    int GetLength() const;
    bool IsEmpty() const { return GetLength() == 0; }
    void Empty();

    CString Left(int p_count) const;
    CString Right(int p_count) const;
    CString Mid(int p_first, int p_count) const;
    int Find(const char* p_text, int p_start = 0) const; // -1 when it isn't there
    int Find(char p_char) const;
    int CompareNoCase(const char* p_text) const;

    void MakeUpper();
    void MakeLower();
    int Replace(char p_old, char p_new); // both give the number of changes
    int Replace(const char* p_old, const char* p_new);
    int Delete(int p_index, int p_count = 1);
    template <class... A>
    void Format(const char* p_format, const A&... p_args)
    {
        FormatText(p_format, PortArgument(p_args)...);
    }

    char* GetBufferSetLength(int p_length);
    void ReleaseBuffer(int p_length = -1);
    char* LockBuffer() { return m_data; }
    void UnlockBuffer() {}

private:
    void FormatText(const char* p_format, ...);
    void Assign(const char* p_text, int p_length);
    void Append(const char* p_text, int p_length);

    char* m_data; // the characters; their length is in front of them
};

inline const char* PortArgument(const CString& p_text) { return p_text; }

CString operator+(const CString& p_a, const CString& p_b);
CString operator+(const CString& p_a, const char* p_b);
CString operator+(const char* p_a, const CString& p_b);
CString operator+(const CString& p_a, char p_b);

inline bool operator==(const CString& p_a, const CString& p_b) { return strcmp(p_a, p_b) == 0; }
inline bool operator==(const CString& p_a, const char* p_b) { return strcmp(p_a, p_b) == 0; }
inline bool operator==(const char* p_a, const CString& p_b) { return strcmp(p_a, p_b) == 0; }
inline bool operator!=(const CString& p_a, const CString& p_b) { return strcmp(p_a, p_b) != 0; }
inline bool operator!=(const CString& p_a, const char* p_b) { return strcmp(p_a, p_b) != 0; }
inline bool operator!=(const char* p_a, const CString& p_b) { return strcmp(p_a, p_b) != 0; }
inline bool operator<(const CString& p_a, const CString& p_b) { return strcmp(p_a, p_b) < 0; }

// The game's own log function (engine/meutil.h), for the same reason.
void MEDebugPrint(const char* p_format, ...);
template <class First, class... A>
void MEDebugPrint(const char* p_format, const First& p_first, const A&... p_args)
{
    void (*print)(const char*, ...) = MEDebugPrint;
    print(p_format, PortArgument(p_first), PortArgument(p_args)...);
}

// Prints only in a debug build of MFC.
#define TRACE(...) ((void) 0)

// MFC's file and the exception it throws.
class CFileException {
public:
    void Delete() { delete this; }
};

class CFile {
public:
    enum { modeRead = 0x0000, modeWrite = 0x0001, modeCreate = 0x1000 };
    enum { begin = 0, current = 1, end = 2 };

    CFile(const char* p_path, UINT p_flags); // throws a CFileException
    ~CFile();
    UINT Read(void* p_buffer, UINT p_count);
    void Write(const void* p_buffer, UINT p_count);
    LONG Seek(LONG p_offset, UINT p_from);
    DWORD GetLength() const;

private:
    CFile(const CFile&);
    CFile& operator=(const CFile&);

    FILE* m_file;
};

// As in MFC the exception is deleted at the end of the block that caught it.
struct PortExceptionHolder {
    PortExceptionHolder(CFileException* p_exception) : m_exception(p_exception) {}
    ~PortExceptionHolder() { m_exception->Delete(); }
    CFileException* m_exception;
};

#define TRY try {
#define CATCH(p_class, p_name) } catch (p_class* p_name) { PortExceptionHolder holder(p_name);
#define END_CATCH }

#endif // PORT_AFX_H
