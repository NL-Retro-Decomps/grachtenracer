/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mefile.h"
#include "engine/meutil.h"

DECOMP_SIZE_ASSERT(MEFile, 0x0c)

// Opens the file for writing when p_mode is 1, else for reading. When it
// can't be opened, MFC's CFile throws: the file is then not ok and the log
// gets a line. p_unused is not used.
// FUNCTION: GRACHTEN 0x004887d0
MEFile::MEFile(const char* p_name, int p_mode, int p_unused) : m_ok(true), m_file(NULL), m_mode(p_mode)
{
    CString name = MENormalizeName(p_name);
    TRY
    {
        if (m_mode == 1) {
            m_file = new CFile(name, CFile::modeCreate | CFile::modeWrite);
        }
        else {
            m_file = new CFile(name, CFile::modeRead);
        }
    }
    CATCH(CFileException, e)
    {
        m_ok = false;
        CString message = "Can't open the file \"";
        message += name;
        message += "\".";
        MEDebugPrint(message);
    }
    END_CATCH
}

// FUNCTION: GRACHTEN 0x00488930
MEFile::~MEFile()
{
    delete m_file;
}

// FUNCTION: GRACHTEN 0x00488940
bool MEFile::Read(void* p_buffer, UINT p_count)
{
    if (!m_ok) {
        return false;
    }
    m_file->Read(p_buffer, p_count);
    return true;
}
