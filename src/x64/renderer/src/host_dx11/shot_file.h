// shot_file.h - where the player's screenshots go and how the file is written (the screenshot key, branch shotkey 23.12). No Direct3D in here, so
// tools/checks/shotkey_check.py compiles it alone and plants a failing write.
//   folder: BSP_SHOT_DIR (tests, tools), else Windows: <Documents>\My Games\BSP\Screenshots, Linux: <overlay>/screenshots where <overlay> is
//           G64_OVERLAY, else $XDG_DATA_HOME/bsp, else ~/.local/share/bsp (the folder every other write of the Linux player goes to)
//   name:   BSP_YYYY-MM-DD_HH-MM-SS.png (BSP_..._2.png, _3 ... when the second is taken)
//   write:  folder made if missing, encoded to <name>.part, renamed to <name> when whole: a file that exists is a finished picture
// Nothing here throws; a failure comes back as text (one log line by the caller).
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#include <shlobj.h>
#endif
namespace shotfile {
namespace fs = std::filesystem;
inline std::string u8(const fs::path& p) { const auto s = p.u8string(); return std::string(s.begin(), s.end()); }   // C++17: std::string, C++20: char8_t
inline std::string env(const char* n) { const char* v = std::getenv(n); return v && *v ? v : std::string(); }
inline std::string dir() {
    if (const std::string d = env("BSP_SHOT_DIR"); !d.empty()) return d;
#ifdef _WIN32
    PWSTR w = nullptr; std::wstring docs;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Documents, 0, nullptr, &w)) && w) docs = w;
    if (w) CoTaskMemFree(w);
    if (docs.empty()) { const char* up = std::getenv("USERPROFILE"); if (!up) return std::string(); docs = (fs::path(up) / "Documents").wstring(); }
    return u8(fs::path(docs) / "My Games" / "BSP" / "Screenshots");
#else
    std::string base = env("G64_OVERLAY");
    if (base.empty()) { const std::string x = env("XDG_DATA_HOME"), h = env("HOME"); base = !x.empty() ? x + "/bsp" : (h.empty() ? std::string(".") : h) + "/.local/share/bsp"; }
    return base + "/screenshots";
#endif
}
inline std::string name(const std::string& folder, std::time_t t) {
    std::tm lt{};
#ifdef _WIN32
    localtime_s(&lt, &t);
#else
    localtime_r(&t, &lt);
#endif
    char s[64]; std::snprintf(s, sizeof s, "BSP_%04d-%02d-%02d_%02d-%02d-%02d", lt.tm_year + 1900, lt.tm_mon + 1, lt.tm_mday, lt.tm_hour, lt.tm_min, lt.tm_sec);
    std::error_code ec; fs::path p = fs::u8path(folder) / (std::string(s) + ".png");
    for (int n = 2; n < 1000 && fs::exists(p, ec); ++n) p = fs::u8path(folder) / (std::string(s) + "_" + std::to_string(n) + ".png");
    return u8(p);
}
// encode(path, w, h, bgra) writes one PNG file (the host: WIC on Windows, bsppng on Linux). false = no file.
using Encoder = bool (*)(const std::string& path, uint32_t w, uint32_t h, const uint8_t* bgra);
inline bool write(const std::string& path, uint32_t w, uint32_t h, const uint8_t* bgra, Encoder encode, std::string& why) {
    std::error_code ec; const fs::path p = fs::u8path(path), part = fs::u8path(path + ".part");
    fs::create_directories(p.parent_path(), ec);
    if (ec) { why = "cannot make the folder " + u8(p.parent_path()) + ": " + ec.message(); return false; }
    if (!encode || !encode(u8(part), w, h, bgra)) { why = "cannot write " + u8(part); fs::remove(part, ec); return false; }
    fs::rename(part, p, ec);
    if (ec) { why = "cannot rename " + u8(part) + ": " + ec.message(); fs::remove(part, ec); return false; }
    return true;
}
}  // namespace shotfile
