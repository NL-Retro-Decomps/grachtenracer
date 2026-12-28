/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "library/newfstream.h"
#include "library/newxstringerase.h"
#include "engine/metextureinfo.h"
#include "engine/meutil.h" // MENormalizeName
#include "game/gameinfo.h"
#include "game/appfile.h"

// The texture file's own chunk IDs from iffids/ids_0046e5c0.cpp. Names guessed.
extern MEIffID g_idLIST_tex;
extern MEIffID g_idTDBE_tex;

void ReadTdbeChunk(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, METextureInfo* p_info); // name guessed

// Read the entries up to the first unexpected chunk. Names guessed.
static inline bool ReadTextureList(const char* p_path, std::vector<METextureInfo>& p_list)
{
    p_list.clear();
    MEIFFReader reader(p_path);
    if (!reader.m_ok) {
        return false;
    }
    reader.SetProgress(NULL, 0.1f);
    MEIFFReadChunk list(reader);
    if (list.m_id.m_id != g_idLIST_tex.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected a list.\n", p_path, list.m_id.GetText());
        return false;
    }
    while (list.NextChunk()) {
        MEIFFReadChunk chunk(reader);
        METextureInfo info;
        ReadTdbeChunk(reader, chunk, &info);
        if (chunk.m_id.m_id != g_idTDBE_tex.m_id) {
            MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                         chunk.m_id.GetText(), g_idTDBE_tex.GetText());
            return false;
        }
        p_list.push_back(info);
        chunk.Close();
    }
    return true;
}

// The cache keeps any entries it could read, even on failure. If a name
// occurs twice, insert keeps the first entry. Names guessed.
// FUNCTION: GRACHTEN 0x0046ed10
bool METextureCache::LoadIndex(const CString& p_indexPath, const CString& p_dataPath)
{
    m_indexPath = MENormalizeName(p_indexPath);
    m_dataPath = MENormalizeName(p_dataPath);
    m_textures.clear();
    std::vector<METextureInfo> infos;
    ReadTextureList(m_indexPath, infos);
    for (std::vector<METextureInfo>::iterator it = infos.begin(); it != infos.end(); ++it) {
        m_textures.insert(std::pair<CString, METextureInfo>(it->m_name, *it));
    }
    return true;
}

// The same fields as ReadTdbeChunk, one chunk per texture. Names guessed.
static inline void WriteTdbeChunk(MEIFFOStream& p_writer, const METextureInfo& p_info)
{
    MEIFFWriteChunk entry(p_writer, g_idTDBE_tex, false);
    WriteIffString(p_writer, p_info.m_name);
    WriteIffULong(p_writer, p_info.m_format);
    WriteIffInt(p_writer, p_info.m_width);
    WriteIffInt(p_writer, p_info.m_height);
    WriteIffULong(p_writer, p_info.m_time.dwLowDateTime);
    WriteIffULong(p_writer, p_info.m_time.dwHighDateTime);
    WriteIffULong(p_writer, p_info.m_offset);
    entry.End();
}

// Names guessed.
static inline bool SaveTextureList(const char* p_path, bool p_binary, const std::vector<METextureInfo>& p_list)
{
    MEIFFOStream writer(p_path, p_binary);
    if (!writer.good()) {
        return false;
    }
    MEIFFWriteChunk list(writer, g_idLIST_tex, true);
    for (std::vector<METextureInfo>::const_iterator it = p_list.begin(); it != p_list.end(); ++it) {
        WriteTdbeChunk(writer, *it);
    }
    list.End();
    return true;
}

// On entering the editor, rescan the folders and save the index in name order.
// Names guessed.
// FUNCTION: GRACHTEN 0x0046f1a0
void METextureCache::Rebuild()
{
    AddFolder("");
    std::vector<METextureInfo> infos;
    for (std::map<CString, METextureInfo>::iterator it = m_textures.begin(); it != m_textures.end(); it++) {
        infos.push_back((*it).second);
    }
    SaveTextureList(m_indexPath, false, infos);
}

// Puts the bitmaps of every subfolder in the cache. Compiling this apart
// from the bitmap scan keeps the exception state around FindFirstFile
// in both scans (see docs/COMPILER.md). Names guessed.
// FUNCTION: GRACHTEN 0x0046f680
void METextureCache::AddSubfolders(const CString& p_folder)
{
    WIN32_FIND_DATA data; // name guessed
    memset(&data, 0, sizeof(data));
    HANDLE find = FindFirstFile(MENormalizeName(p_folder + "*.*"), &data); // name guessed
    if (find != INVALID_HANDLE_VALUE) {
        do {
            if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                CString name(data.cFileName); // name guessed
                name.MakeUpper();
                if (strcmp(name, ".") != 0 && strcmp(name, "..") != 0) {
                    AddFolder(p_folder + name + "\\");
                }
            }
        } while (FindNextFile(find, &data));
        FindClose(find);
    }
}
