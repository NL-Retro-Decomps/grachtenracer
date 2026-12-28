/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <afx.h>

#include "files.h"

CFile::CFile(const char* p_path, UINT p_flags) : m_file(PortOpenFile(p_path, p_flags & modeWrite ? "wb" : "rb"))
{
    if (!m_file) {
        throw new CFileException;
    }
}

CFile::~CFile()
{
    fclose(m_file);
}

UINT CFile::Read(void* p_buffer, UINT p_count)
{
    return (UINT) fread(p_buffer, 1, p_count, m_file);
}

void CFile::Write(const void* p_buffer, UINT p_count)
{
    if (fwrite(p_buffer, 1, p_count, m_file) != p_count) {
        throw new CFileException;
    }
}

LONG CFile::Seek(LONG p_offset, UINT p_from)
{
    if (fseek(m_file, p_offset, p_from) != 0) {
        throw new CFileException;
    }
    return ftell(m_file);
}

DWORD CFile::GetLength() const
{
    long position = ftell(m_file);
    fseek(m_file, 0, SEEK_END);
    long length = ftell(m_file);
    fseek(m_file, position, SEEK_SET);
    return length;
}
