// slots.cpp - the save slots and their marker file `valid` (exe: 0xBEB630 newest, 0xBEB040 there, 0xBEAF00 clear, 0xBEAF70 stamp).
#include "save_files.h"
#include "save_common.h"
#include <windows.h>

namespace save {

namespace fs = std::filesystem;

namespace {
bool Failed(std::string& err, const char* what) { return Fail(err, (std::string(what) + " (error " + std::to_string(GetLastError()) + ")").c_str()); }
}  // namespace

bool FileThere(const fs::path& p) {
    const DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

bool StampMarker(const fs::path& marker, std::string& err) {
    err.clear();
    const HANDLE h = CreateFileW(marker.c_str(), FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_ALWAYS,
                                 FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return Failed(err, "marker not made");
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    const bool ok = SetFileTime(h, nullptr, nullptr, &now) || Failed(err, "marker keeps its old time");
    CloseHandle(h);
    return ok;
}

bool ClearMarker(const fs::path& marker, std::string& err) {
    err.clear();
    if (DeleteFileW(marker.c_str()) || !FileThere(marker)) return true;
    return Failed(err, "marker not deleted");
}

bool NewestSlot(const fs::path& saveFolder, std::wstring& name) {
    name.clear();
    try {
        WIN32_FIND_DATAW found;
        const HANDLE search = FindFirstFileW((saveFolder / L"*").c_str(), &found);
        if (search == INVALID_HANDLE_VALUE) return false;
        uint64_t newest = 0;
        do {
            const std::wstring slot = found.cFileName;
            if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || slot == L"." || slot == L"..") continue;
            WIN32_FILE_ATTRIBUTE_DATA marker;
            if (!GetFileAttributesExW((saveFolder / slot / kMarkerName).c_str(), GetFileExInfoStandard, &marker) ||
                (marker.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
            const uint64_t time = uint64_t(marker.ftLastWriteTime.dwHighDateTime) << 32 | marker.ftLastWriteTime.dwLowDateTime;
            if (time > newest) {                          // of two equally new ones the first wins, as in the exe
                newest = time;
                name = slot;
            }
        } while (FindNextFileW(search, &found));
        FindClose(search);
    } catch (...) {
        name.clear();
    }
    return !name.empty();
}

}  // namespace save
