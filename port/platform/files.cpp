#include "files.h"

#include <chrono>
#include <ctype.h>
#include <filesystem>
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
