// The file name is a guess.
#include <stdlib.h>
#include <string.h>

#include "engine/mescriptreader.h"
#include "engine/meutil.h" // MENormalizeName, MEDebugPrint

extern char g_unk0x520028[]; // an empty text (module.cpp)

DECOMP_SIZE_ASSERT(MEScriptLine, 0x1774)
DECOMP_SIZE_ASSERT(MEScriptReader, 0x1b6c)

// Parses one script line into words. Text between double quotes stays one
// word; a backslash before a quote inside quotes keeps the quote.
// FUNCTION: GRACHTEN 0x004883a0
MEScriptLine::MEScriptLine(const char* p_line)
{
    m_wordCount = 0;
    for (int i = 0; i < 50; i++) {
        m_words[i][0] = 0;
    }

    int len = strlen(p_line);
    if (len > 0 && len < 1000) {
        strcpy(m_text, p_line);

        int i = 0;
        bool inQuote = false;
        char c;
        do {
            // Skip the separators in front of a word.
            for (;;) {
                c = m_text[i];
                if (!(c == ' ' || c == ',' || c == '\t' || c == '\n' || c == '\r'
                      || c == '=' || c == '(' || c == ')')) {
                    break;
                }
                i++;
                if (i >= len) {
                    return;
                }
            }
            if (i >= len) {
                break;
            }

            int j = 0;
            m_wordCount = m_wordCount + 1;
            if (m_wordCount > 50) {
                return;
            }
            if (m_text[i] == '"') {
                inQuote = true;
                i++;
            }

            char prev = 0;
            do {
                prev = c;
                c = m_text[i];
                if (inQuote) {
                    if (c == '"') {
                        if (prev == '\\') {
                            m_words[m_wordCount - 1][j - 1] = c;
                        }
                        else {
                            i++;
                            break;
                        }
                    }
                    else {
                        m_words[m_wordCount - 1][j] = c;
                        j++;
                    }
                }
                else if (c == ' ' || c == ',' || c == '\t' || c == '\n' || c == '\r'
                         || c == '=' || c == '(' || c == ')') {
                    break;
                }
                else {
                    m_words[m_wordCount - 1][j] = c;
                    j++;
                }
                if (j > 100) {
                    break;
                }
                i++;
            } while (i < len);

            inQuote = false;
            if (m_wordCount > 0) {
                m_words[m_wordCount - 1][j] = 0;
            }
        } while (i < len);
    }
}

// Opens the script p_file; p_write of 1 opens it for writing, anything else
// for reading. The third argument is not used. Names guessed.
// FUNCTION: GRACHTEN 0x00488500
MEScriptReader::MEScriptReader(
    const char* p_file,
    int p_write,
    int p_unk
    )
    : m_unk0x00(1),
      m_file(NULL),
      m_line(g_unk0x520028),
      m_unk0x1b64(g_unk0x520028),
      m_unk0x1b68(p_write)
{
    CString name = MENormalizeName(p_file);
    if (m_unk0x1b68 == 1) {
        m_file = fopen(name, "w");
    }
    else {
        m_file = fopen(name, "r");
    }
    if (m_file == NULL) {
        m_unk0x00 = 0;
        CString error("Can't open the file \"");
        error += name;
        error += "\".";
        MEDebugPrint(error);
    }
}

// FUNCTION: GRACHTEN 0x00488630
MEScriptReader::~MEScriptReader()
{
    if (m_file) {
        fclose(m_file);
    }
}

// FUNCTION: GRACHTEN 0x00488690
bool MEScriptReader::NextLine()
{
    if (!m_file) {
        return false;
    }
    if (!fgets(m_buffer, sizeof(m_buffer), m_file)) {
        return false;
    }
    m_line = MEScriptLine(m_buffer);
    return true;
}

// FUNCTION: GRACHTEN 0x00488700
CString MEScriptReader::GetWord(int p_index)
{
    return m_line.m_words[p_index];
}

// FUNCTION: GRACHTEN 0x00488730
int MEScriptReader::GetInt(int p_index)
{
    return atoi(m_line.m_words[p_index]);
}

// FUNCTION: GRACHTEN 0x00488750
float MEScriptReader::GetFloat(int p_index)
{
    return atof(m_line.m_words[p_index]);
}

// FUNCTION: GRACHTEN 0x00488770
bool MEScriptReader::IsOn(int p_index)
{
    if (strcmp(m_line.m_words[p_index], "On") == 0) {
        return true;
    }
    return false;
}
