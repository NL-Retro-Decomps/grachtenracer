#include "library/newfstream.h"
#include "library/newxstringerase.h"
#include "engine/metextureinfo.h"
#include "engine/meutil.h" // MENormalizeName
#include "game/gameinfo.h"
#include "game/appfile.h"

// The texture file's own chunk IDs from iffids/ids_0046e5c0.cpp. Names guessed.
extern MEIffID g_idLIST_tex;
extern MEIffID g_idTDBE_tex;
extern char g_unk0x520028[]; // the empty string in game/module.cpp

void ReadTdbeChunk(CGameInfoParams& p_params, CGameInfoFile& p_file, METextureInfo* p_info); // name guessed

// Read the entries up to the first unexpected chunk. Names guessed.
static inline bool ReadTextureList(const char* p_path, std::vector<METextureInfo>& p_list)
{
    p_list.clear();
    CGameInfoParams params(p_path);
    if (!params.m_unk0x00) {
        return false;
    }
    params.SetRange(NULL, 0.1f);
    CGameInfoFile list(params);
    if (list.m_unk0x04.m_id != g_idLIST_tex.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected a list.\n", p_path, list.m_unk0x04.GetIdString());
        return false;
    }
    while (list.NextChunk()) {
        CGameInfoFile chunk(params);
        METextureInfo info;
        ReadTdbeChunk(params, chunk, &info);
        if (chunk.m_unk0x04.m_id != g_idTDBE_tex.m_id) {
            MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                         chunk.m_unk0x04.GetIdString(), g_idTDBE_tex.GetIdString());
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
    m_unk0x04 = MENormalizeName(p_indexPath);
    m_unk0x08 = MENormalizeName(p_dataPath);
    m_textures.clear();
    std::vector<METextureInfo> infos;
    ReadTextureList(m_unk0x04, infos);
    for (std::vector<METextureInfo>::iterator it = infos.begin(); it != infos.end(); ++it) {
        m_textures.insert(std::pair<CString, METextureInfo>(it->m_name, *it));
    }
    return true;
}

// The same fields as ReadTdbeChunk, one chunk per texture. Names guessed.
static inline void WriteTdbeChunk(CGameInfoParams& p_params, const METextureInfo& p_info)
{
    CGameInfoChunk entry(p_params, g_idTDBE_tex, false);
    WriteParamString(p_params, p_info.m_name);
    WriteParamInt(p_params, p_info.m_unk0x04);
    WriteParamLong(p_params, p_info.m_width);
    WriteParamLong(p_params, p_info.m_height);
    WriteParamInt(p_params, p_info.m_time.dwLowDateTime);
    WriteParamInt(p_params, p_info.m_time.dwHighDateTime);
    WriteParamInt(p_params, p_info.m_unk0x18);
    entry.End();
}

// Names guessed.
static inline bool SaveTextureList(const char* p_path, bool p_binary, const std::vector<METextureInfo>& p_list)
{
    CAppFile file(p_path, p_binary);
    if (!file.good()) {
        return false;
    }
    CGameInfoParams& params = (CGameInfoParams&) file;
    CGameInfoChunk list(params, g_idLIST_tex, true);
    for (std::vector<METextureInfo>::const_iterator it = p_list.begin(); it != p_list.end(); ++it) {
        WriteTdbeChunk(params, *it);
    }
    list.End();
    return true;
}

// On entering the editor, rescan the folders and save the index in name order.
// Names guessed.
// FUNCTION: GRACHTEN 0x0046f1a0
void METextureCache::FUN_0046f1a0()
{
    AddFolder(g_unk0x520028);
    std::vector<METextureInfo> infos;
    for (std::map<CString, METextureInfo>::iterator it = m_textures.begin(); it != m_textures.end(); it++) {
        infos.push_back((*it).second);
    }
    SaveTextureList(m_unk0x04, false, infos);
}

// Puts the bitmaps of every subfolder in the cache. Compiling this apart
// from the bitmap scan keeps the exception state around FindFirstFile
// in both scans (see docs/COMPILER.md). Names guessed.
// FUNCTION: GRACHTEN 0x0046f680
void METextureCache::FUN_0046f680(const CString& p_folder)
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
