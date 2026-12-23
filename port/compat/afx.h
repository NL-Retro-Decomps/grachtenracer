#ifndef PORT_AFX_H
#define PORT_AFX_H

// The part of MFC the game's code uses, in place of Microsoft's <afx.h>.

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <windows.h>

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
    int CompareNoCase(const char* p_text) const;

    void MakeUpper();
    void MakeLower();
    int Replace(char p_old, char p_new); // both give the number of changes
    int Replace(const char* p_old, const char* p_new);
    int Delete(int p_index, int p_count = 1);
    void Format(const char* p_format, ...);

    char* GetBufferSetLength(int p_length);
    void ReleaseBuffer(int p_length = -1);
    char* LockBuffer() { return m_data; }
    void UnlockBuffer() {}

private:
    void Assign(const char* p_text, int p_length);
    void Append(const char* p_text, int p_length);

    char* m_data; // the characters; their length is in front of them
};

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

#endif // PORT_AFX_H
