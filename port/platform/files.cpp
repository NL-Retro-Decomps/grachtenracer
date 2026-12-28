/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "files.h"

#include <chrono>
#include <ctype.h>
#include <filesystem>
#include <fstream>
#include <vector>

#if defined(_WIN32)
#define NOMINMAX
#include <windows.h>
#elif defined(__linux__)
#include <mntent.h>
#endif

namespace fs = std::filesystem;

static fs::path g_gameFolder;
static fs::path g_saveFolder; // empty when there is none

void PortSetGameFolder(const std::string& p_folder)
{
    g_gameFolder = fs::u8path(p_folder);
}

void PortSetSaveFolder(const std::string& p_folder)
{
    g_saveFolder = fs::u8path(p_folder);
}

bool PortHasSaveFolder()
{
    return !g_saveFolder.empty();
}

static bool SameName(const std::string& p_a, const std::string& p_b)
{
    if (p_a.size() != p_b.size()) {
        return false;
    }
    for (size_t i = 0; i < p_a.size(); i++) {
        if (tolower((unsigned char) p_a[i]) != tolower((unsigned char) p_b[i])) {
            return false;
        }
    }
    return true;
}

// The entry of a folder with this name: spelled the same, or else in another case.
static bool FindEntry(fs::path& p_folder, const std::string& p_name)
{
    std::error_code error;
    if (fs::exists(p_folder / p_name, error)) {
        p_folder /= p_name;
        return true;
    }
    for (fs::directory_iterator it(p_folder, error), end; !error && it != end; it.increment(error)) {
        if (SameName(it->path().filename().string(), p_name)) {
            p_folder = it->path();
            return true;
        }
    }
    return false;
}

static std::vector<std::string> SplitPath(const char* p_path)
{
    if (toupper((unsigned char) p_path[0]) == 'C' && p_path[1] == ':') {
        p_path += 2;
    }
    std::vector<std::string> names(1);
    for (; *p_path; p_path++) {
        if (*p_path == '/' || *p_path == '\\') {
            names.push_back("");
        }
        else {
            names.back() += *p_path;
        }
    }
    return names;
}

// Follows the names from a folder. False when a part of it isn't there; p_newFile lets
// that be the last part.
static bool Follow(const fs::path& p_folder, const std::vector<std::string>& names, bool p_newFile, fs::path& p_result)
{
    p_result = p_folder;
    for (size_t i = 0; i < names.size(); i++) {
        if (names[i].empty() || names[i] == ".") {
            continue;
        }
        // No name in the game's data leaves its folder.
        if (names[i] == "..") {
            return false;
        }
        if (!FindEntry(p_result, names[i])) {
            if (!p_newFile || i + 1 != names.size()) {
                return false;
            }
            p_result /= names[i];
        }
    }
    return true;
}

static bool Resolve(const char* p_path, bool p_newFile, fs::path& p_result)
{
    std::vector<std::string> names = SplitPath(p_path);
    size_t folders = 0;
    for (size_t i = 0; i + 1 < names.size(); i++) {
        folders += !names[i].empty() && names[i] != ".";
    }
    if (PortHasSaveFolder() && folders == 0 && !names.back().empty()) {
        if (Follow(g_saveFolder, names, p_newFile, p_result)) {
            return true;
        }
    }
    return Follow(g_gameFolder, names, p_newFile, p_result);
}

std::string PortFindFile(const char* p_path)
{
    fs::path path;
    return Resolve(p_path, false, path) ? path.string() : "";
}

static std::vector<fs::path> GetCDs()
{
    std::vector<fs::path> folders;
#if defined(_WIN32)
    DWORD drives = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        char root[] = "A:\\";
        root[0] += i;
        if ((drives >> i & 1) && GetDriveTypeA(root) == DRIVE_CDROM) {
            folders.push_back(root);
        }
    }
#elif defined(__linux__)
    if (FILE* mounts = setmntent("/proc/self/mounts", "r")) {
        while (mntent* mount = getmntent(mounts)) {
            std::string type = mount->mnt_type;
            if (type == "iso9660" || type == "udf" || type == "fuse.fuseiso") {
                folders.push_back(mount->mnt_dir);
            }
        }
        endmntent(mounts);
    }
#endif
    return folders;
}

std::string PortFindFileOnCD(const char* p_path)
{
    std::vector<std::string> names = SplitPath(p_path);
    for (const fs::path& folder : GetCDs()) {
        fs::path path;
        if (Follow(folder, names, false, path)) {
            return path.string();
        }
    }
    return "";
}

std::string PortPathToWrite(const char* p_path)
{
    fs::path path;
    return Resolve(p_path, true, path) ? path.string() : "";
}

bool PortReplaceFile(const char* p_from, const char* p_to)
{
    fs::path from;
    fs::path to;
    std::error_code error;
    if (!Resolve(p_from, false, from) || !Resolve(p_to, true, to)) {
        return false;
    }
    fs::rename(from, to, error);
    return !error;
}

unsigned long long PortGetFileTime(const char* p_path)
{
    fs::path path;
    std::error_code error;
    if (!Resolve(p_path, false, path)) {
        return 0;
    }
    fs::file_time_type time = fs::last_write_time(path, error);
    if (error) {
        return 0;
    }
    // Counted from the oldest time there can be, so it is never below 0.
    return std::chrono::duration_cast<std::chrono::seconds>(time - fs::file_time_type::min()).count();
}

FILE* PortOpenFile(const char* p_path, const char* p_mode)
{
    std::string path = p_mode[0] == 'r' ? PortFindFile(p_path) : PortPathToWrite(p_path);
    return path.empty() ? NULL : fopen(path.c_str(), p_mode);
}

bool PortHasGame(const std::string& p_folder)
{
    fs::path path = fs::u8path(p_folder);
    std::error_code error;
    return FindEntry(path, "Media") && FindEntry(path, "GameInfo.iff") && fs::is_regular_file(path, error);
}

struct FileToCopy {
    fs::path m_from;
    fs::path m_to;
};

static bool CopyOneFile(const FileToCopy& p_file, unsigned long long& p_done, unsigned long long p_total,
                        PortCopyProgress p_progress, void* p_data, std::string& p_error)
{
    std::ifstream in(p_file.m_from, std::ios::binary);
    if (!in) {
        p_error = "Can't read " + p_file.m_from.u8string();
        return false;
    }
    std::ofstream out(p_file.m_to, std::ios::binary);
    std::vector<char> buffer(256 * 1024);
    while (out && in) {
        in.read(buffer.data(), buffer.size());
        out.write(buffer.data(), in.gcount());
        p_done += in.gcount();
        if (!p_progress(p_done, p_total, p_data)) {
            return false;
        }
    }
    out.close();
    if (in.bad()) {
        p_error = "Can't read " + p_file.m_from.u8string();
        return false;
    }
    if (!out) {
        p_error = "Can't write " + p_file.m_to.u8string();
        return false;
    }
    // The game compares the times of some files.
    std::error_code error;
    fs::file_time_type time = fs::last_write_time(p_file.m_from, error);
    if (!error) {
        fs::last_write_time(p_file.m_to, time, error);
    }
    return true;
}

static bool CopyGame(const fs::path& p_from, const fs::path& p_to, PortCopyProgress p_progress, void* p_data,
                     std::string& p_error)
{
    static const char* const folders[] = {"Media", "Music"};
    static const char* const saved[] = {"profile.iff", "highscore.iff", "GrachtenRacer.cfg"};
    std::vector<FileToCopy> files;
    unsigned long long total = 0;
    fs::create_directories(p_to);
    for (const char* name : folders) {
        fs::path folder = p_from;
        if (!FindEntry(folder, name)) {
            if (files.empty()) {
                folder = p_from; // it is Media itself
            }
            else {
                continue;
            }
        }
        if (!fs::is_directory(folder)) {
            continue;
        }
        fs::create_directories(p_to / name);
        // A player may have linked the videos of the CD.
        for (const fs::directory_entry& entry :
             fs::recursive_directory_iterator(folder, fs::directory_options::follow_directory_symlink)) {
            fs::path to = p_to / name / entry.path().lexically_relative(folder);
            if (entry.is_directory()) {
                fs::create_directories(to);
            }
            else if (entry.is_regular_file()) {
                files.push_back({entry.path(), to});
                total += entry.file_size();
            }
        }
    }
    for (const char* name : saved) {
        fs::path file = p_from;
        if (FindEntry(file, name) && fs::is_regular_file(file)) {
            files.push_back({file, p_to / name});
            total += fs::file_size(file);
        }
    }
    if (fs::space(p_to).available < total) {
        p_error = "Not enough free space: the game needs " + std::to_string(total / 1000000 + 1) + " MB.";
        return false;
    }
    unsigned long long done = 0;
    for (const FileToCopy& file : files) {
        if (!CopyOneFile(file, done, total, p_progress, p_data, p_error)) {
            return false;
        }
    }
    return true;
}

bool PortCopyGame(const std::string& p_from, const std::string& p_to, PortCopyProgress p_progress, void* p_data,
                  std::string& p_error)
{
    p_error.clear();
    fs::path from = fs::u8path(p_from);
    fs::path to = fs::u8path(p_to);
    fs::path part = fs::u8path(p_to + ".part"); // a copy that was cut off may still be here
    fs::path info = from;
    std::error_code error;
    if (!PortHasGame(p_from) && !FindEntry(info, "GameInfo.iff")) {
        p_error = "The game is not in that folder.";
        return false;
    }
    if (fs::exists(to, error)) {
        p_error = p_to + " is already there, without a game in it. Remove it first.";
        return false;
    }
    bool ok = false;
    fs::remove_all(part, error);
    try {
        ok = CopyGame(from, part, p_progress, p_data, p_error);
        if (ok) {
            fs::rename(part, to);
        }
    }
    catch (const fs::filesystem_error& failure) {
        p_error = failure.what();
        ok = false;
    }
    if (!ok) {
        fs::remove_all(part, error);
    }
    return ok;
}
