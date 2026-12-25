// paths.cpp - where the files of the guest are. The guest believes it runs in the game folder. Reads: first our overlay folder, then the game folder (never written).
// Deleted by the guest: empty file overlay\<path>.g64deleted; the file or folder of the game folder with that name (and all below it) is then not there for the guest. A marker is never
// removed: a new file of that name lies in the overlay, which wins.
// Writes: always the overlay (an existing file is copied there first). So neither the Steam folder nor the owner's out\game can change. boot/paths.txt: base=, overlay=
#ifdef _WIN32
#include "guest.h"
#define NOMINMAX
#include <windows.h>
#include <shared_mutex>
#include <string>
#include <memory>
#include <unordered_map>
#include <unordered_set>
namespace x32 {
static std::wstring g_base, g_over;
// The current folder of the guest is a variable: the process itself stays in its run folder and never enters the game folder, so no relative path of our own code or of a library can end there.
static std::wstring g_cwd; static std::shared_mutex g_cwd_mx;
static std::wstring full(const std::wstring& p0) {
    std::wstring p = p0; { std::shared_lock l(g_cwd_mx); const bool drive = p.size() > 1 && p[1] == L':';
        if (!g_cwd.empty() && !p.empty()) { if (!drive && p[0] != L'\\' && p[0] != L'/') p = g_cwd + L"\\" + p; else if (!drive && p[1] != L'\\' && p[1] != L'/') p = g_cwd.substr(0, 2) + p; else if (drive && p.size() > 2 && p[2] != L'\\' && p[2] != L'/' && towupper(p[0]) == towupper(g_cwd[0])) p = g_cwd + L"\\" + p.substr(2); } }
    wchar_t b[1024]; const DWORD n = GetFullPathNameW(p.c_str(), 1024, b, nullptr); return std::wstring(b, n < 1024 ? n : 0);
}
std::wstring path_full(const std::wstring& guest) { return guest.empty() ? guest : full(guest); }
std::wstring guest_cwd() { std::shared_lock l(g_cwd_mx); return g_cwd.size() == 2 ? g_cwd + L"\\" : g_cwd; }
void guest_chdir(const std::wstring& d) { std::wstring f = full(d); while (!f.empty() && f.back() == L'\\') f.pop_back(); std::unique_lock l(g_cwd_mx); g_cwd = f; }
// every real call that creates, writes, renames or deletes passes its path through here: below the game folder nothing is ever changed
const wchar_t* writable(const std::wstring& p) {
    wchar_t b[1024] = L""; GetFullPathNameW(p.c_str(), 1024, b, nullptr); auto in = [&](const std::wstring& d) { return !d.empty() && !_wcsnicmp(b, d.c_str(), d.size()) && (!b[d.size()] || b[d.size()] == L'\\'); };
    if (in(g_base) && !in(g_over)) gstop(cur(), "WRITE INTO THE GAME FOLDER refused: %ls", b); return p.c_str();
}
static bool there(const std::wstring& p) { return GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES; }
// Names that may be in the overlay (inside path, small letters). Filled once at the start and by every write; only this process writes there. A name that is not here needs no
// question to the disk: the game asks for many thousand files while it loads and each question took about 50 us. A name that is here is still checked on the disk.
static std::unordered_set<std::wstring> g_may; static std::shared_mutex g_mx; static bool g_marks;   // g_marks: something was deleted once
static std::wstring low(std::wstring p) { while (!p.empty() && p.back() == L'\\') p.pop_back(); CharLowerBuffW(p.data(), (DWORD)p.size()); return p; }
static void note(const std::wstring& abs) {                  // this file or folder of the overlay and the folders above it
    if (abs.size() <= g_over.size()) return; std::wstring r = low(abs.substr(g_over.size() + 1)); std::unique_lock l(g_mx); if (r.ends_with(L".g64deleted")) g_marks = true;
    for (;;) { if (!g_may.insert(r).second) return; const size_t k = r.rfind(L'\\'); if (k == r.npos) return; r.resize(k); }
}
static void scan(const std::wstring& d) {
    WIN32_FIND_DATAW w; const HANDLE h = FindFirstFileExW((d + L"\\*").c_str(), FindExInfoBasic, &w, FindExSearchNameMatch, nullptr, 0); if (h == INVALID_HANDLE_VALUE) return;
    do { if (!wcscmp(w.cFileName, L".") || !wcscmp(w.cFileName, L"..")) continue; const std::wstring p = d + L"\\" + w.cFileName; note(p); if (w.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) scan(p); } while (FindNextFileW(h, &w)); FindClose(h);
}
void paths_rescan() { scan(g_over); }                        // after a folder of the overlay was moved
static bool over_there(const std::wstring& rel) {            // rel: inside path, as path_rel gives it
    if (!rel.empty() && rel.find(L'~') == rel.npos) { const std::wstring r = low(rel); std::shared_lock l(g_mx); if (!g_may.count(r)) return false; }   // ~: perhaps a short name, ask the disk
    return there(g_over + L"\\" + rel);
}
// The game folder itself is never written, so a folder of it is listed once, when the game first asks for a file there; a name outside the list is not there. The game
// looks for most files in up to 78 places, a miss cost 37 us. 0: there or not known (ask the disk), else the error that Windows gives
static std::unordered_map<std::wstring, std::unique_ptr<std::unordered_set<std::wstring>>> g_dirs;                                                                          // null: no such folder
static DWORD base_miss(const std::wstring& rel) {
    if (rel.empty() || !rel.compare(0, 5, L"_out\\") || rel.find_first_of(L"~*?\"<>|:/") != rel.npos) return 0;
    const std::wstring r = low(rel); const size_t k = r.rfind(L'\\'); const std::wstring d = k == r.npos ? std::wstring() : r.substr(0, k), n = k == r.npos ? r : r.substr(k + 1);
    auto miss = [&](auto i) -> DWORD { return !i->second ? ERROR_PATH_NOT_FOUND : i->second->count(n) ? 0 : ERROR_FILE_NOT_FOUND; };
    { std::shared_lock l(g_mx); if (auto i = g_dirs.find(d); i != g_dirs.end()) return miss(i); }
    std::unique_ptr<std::unordered_set<std::wstring>> v; WIN32_FIND_DATAW w; const HANDLE h = FindFirstFileExW((g_base + L"\\" + d + (d.empty() ? L"*" : L"\\*")).c_str(), FindExInfoBasic, &w, FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
    if (h == INVALID_HANDLE_VALUE) { const DWORD e = GetLastError(); if (e != ERROR_PATH_NOT_FOUND) return 0; }                                                              // a file in place of the folder, no rights: ask each time
    else { v.reset(new std::unordered_set<std::wstring>); do v->insert(low(w.cFileName)); while (FindNextFileW(h, &w)); FindClose(h); }
    std::unique_lock l(g_mx); return miss(g_dirs.try_emplace(d, std::move(v)).first);
}
uint32_t path_miss(const std::wstring& guest) {   // uint32_t: as declared in imp_kernel32_file.cpp (LP64; DWORD is unsigned long on MSVC, another mangled name)              // neither in the overlay nor in the game folder: the error, without a question to the disk. 0: ask the disk
    const std::wstring rel = path_rel(guest); const DWORD e = base_miss(rel); if (!e) return 0; const std::wstring r = low(rel); std::shared_lock l(g_mx); if (g_may.count(r)) return 0;
    if (g_marks) return 0; const size_t k = r.rfind(L'\\'); return e == ERROR_PATH_NOT_FOUND && k != r.npos && g_may.count(r.substr(0, k)) ? 0 : e;
}
// the folders ABOVE f (never f itself: "x\\" names the folder x, and CreateDirectory("x\\") of the guest must still make it and return 1, not 183)
static void mkdirs(std::wstring f) { while (f.size() > g_over.size() && f.back() == L'\\') f.pop_back(); for (size_t k = g_over.size(); (k = f.find(L'\\', k + 1)) != f.npos;) CreateDirectoryW(f.substr(0, k).c_str(), nullptr); }
void paths_init(const wchar_t* base, const wchar_t* overlay) { g_base = full(base); g_over = full(overlay); CreateDirectoryW(g_over.c_str(), nullptr); paths_rescan(); guest_chdir(g_base); glog("files: read %ls, write %ls", g_base.c_str(), g_over.c_str()); }
const std::wstring& game_dir() { return g_base; } const std::wstring& overlay_dir() { return g_over; }
std::wstring path_rel(const std::wstring& guest) {          // path inside the game folder ("" = the folder itself); other places: "_out\C\..." so that they stay apart
    const std::wstring f = full(guest); if (f.size() >= g_base.size() && !_wcsnicmp(f.c_str(), g_base.c_str(), g_base.size()) && (f.size() == g_base.size() || f[g_base.size()] == L'\\')) return f.substr(f.size() == g_base.size() ? f.size() : g_base.size() + 1);
    std::wstring r = L"_out\\"; for (wchar_t ch : f) if (ch != L':') r += ch; return r;
}
bool path_deleted(const std::wstring& guest) {
    std::wstring r = path_rel(guest); while (!r.empty() && r.back() == L'\\') r.pop_back(); if (r.empty() || r.size() > 900) return false;
    for (size_t k = 0; k != r.npos;) { k = r.find(L'\\', k + 1); if (over_there(r.substr(0, k) + L".g64deleted")) return true; } return false;
}
void path_delete(const std::wstring& guest) {
    std::wstring r = path_rel(guest); while (!r.empty() && r.back() == L'\\') r.pop_back(); if (r.empty()) return;
    const std::wstring m = g_over + L"\\" + r + L".g64deleted"; mkdirs(m); note(m); const HANDLE h = CreateFileW(writable(m), GENERIC_WRITE, 7, nullptr, CREATE_ALWAYS, 0x80, nullptr);
    if (h == INVALID_HANDLE_VALUE) glog("cannot write %ls (%u)", m.c_str(), GetLastError()); else CloseHandle(h);
}
// is this real path the overlay folder or below it? With a whole name at the end: the overlay may be <game>\user, and <game>\user_folders is not in it
bool path_ours(const std::wstring& f) { return !g_over.empty() && !_wcsnicmp(f.c_str(), g_over.c_str(), g_over.size()) && (f.size() == g_over.size() || f[g_over.size()] == L'\\'); }
std::wstring path_map(const std::wstring& guest, bool write) {
    const std::wstring f = full(guest); if (path_ours(f)) return f;
    const std::wstring rel = path_rel(guest), o = g_over + L"\\" + rel; if (over_there(rel)) return o; const bool gone = path_deleted(guest); if (!write) return gone || (over_there(rel.substr(0, rel.find_last_of(L'\\') == rel.npos ? 0 : rel.rfind(L'\\'))) && (base_miss(rel) || !there(f))) ? o : f;   // in neither: where the folder is, so that the error is "file", not "path not found"
    mkdirs(o); note(o); const DWORD a = gone ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(f.c_str()); if (a != INVALID_FILE_ATTRIBUTES) { if (a & FILE_ATTRIBUTE_DIRECTORY) CreateDirectoryW(writable(o), nullptr); else { CopyFileW(f.c_str(), writable(o), TRUE); SetFileAttributesW(o.c_str(), FILE_ATTRIBUTE_NORMAL); } }
    return o;
}
std::wstring path_map(const char* guest, bool write) { wchar_t b[1024]; MultiByteToWideChar(CP_ACP, 0, guest, -1, b, 1024); return path_map(std::wstring(b), write); }
}
#else
// Linux (plan L3): the same rules on an ext4 game folder, through imports/linux/file_posix. The guest keeps seeing Windows paths: its game folder
// is kGuestBase. paths_init gets the host folders (their bytes, one per wide character); path_map and overlay_dir answer host paths, which the guest never sees.
// Each folder of the game folder is listed once and looked up case-blind; the overlay's folder lists are dropped when this process changes them.
// So path_miss is exact here: it never needs to ask the disk.
#include "guest.h"
#include "../imports/linux/file_posix.h"
#include <filesystem>
#include <memory>
#include <shared_mutex>
#include <string>
#include <unistd.h>
#include <vector>
namespace x32 {
static const std::wstring kGuestBase = L"C:\\Battlestations Pacific";     // the folder the guest believes it runs in
static std::unique_ptr<fposix::Tree> g_game, g_overT;
static std::wstring g_base = kGuestBase, g_over;                           // g_base: guest form; g_over: the host overlay folder
static std::wstring g_cwd; static std::shared_mutex g_cwd_mx;
static std::wstring full(const std::wstring& p) { std::shared_lock l(g_cwd_mx); return fposix::guestFull(p, g_cwd); }
static std::string H(const std::wstring& w) { return fposix::utf8(w); }
static std::wstring W(const std::string& h) { return fposix::wide(h); }
static std::string slashes(std::wstring rel) { for (auto& ch : rel) if (ch == L'\\') ch = L'/'; return fposix::utf8(rel); }   // a guest name as a host path below a folder
static bool inside(const std::string& p, const std::string& d) { return !d.empty() && p.size() >= d.size() && !p.compare(0, d.size(), d) && (p.size() == d.size() || p[d.size()] == '/'); }
std::wstring path_full(const std::wstring& guest) { return guest.empty() ? guest : full(guest); }
std::wstring guest_cwd() { std::shared_lock l(g_cwd_mx); return g_cwd.size() == 2 ? g_cwd + L"\\" : g_cwd; }
void guest_chdir(const std::wstring& d) { std::wstring f = full(d); while (f.size() > 3 && f.back() == L'\\') f.pop_back(); std::unique_lock l(g_cwd_mx); g_cwd = f; }
const wchar_t* writable(const std::wstring& p) {                           // p: a host path
    const std::string h = H(p); if (g_game && inside(h, g_game->root()) && !(g_overT && inside(h, g_overT->root()))) gstop(cur(), "WRITE INTO THE GAME FOLDER refused: %s", h.c_str()); return p.c_str();
}
void paths_rescan() { if (g_overT) g_overT->forgetAll(); }
void paths_changed(const std::wstring& host) { if (!g_overT) return; std::string h = H(host); const size_t k = h.rfind('/'); if (k != h.npos) g_overT->forget(h.substr(0, k)); }   // a file or folder made / removed there
// the start gives the bytes of the host path one by one as wide characters (its UTF-8, not decoded); encoded once more, a folder with an accent in its name was not found
static std::string hostBytes(const wchar_t* w) { std::string s; for (; w && *w; ++w) s += static_cast<char>(*w); return s; }
void paths_init(const wchar_t* base, const wchar_t* overlay) {
    const std::string b = hostBytes(base), o = overlay && *overlay ? hostBytes(overlay) : fposix::defaultOverlay();
    std::error_code ec; std::filesystem::create_directories(std::filesystem::path(std::u8string(o.begin(), o.end())), ec);
    g_game = std::make_unique<fposix::Tree>(b, true); g_overT = std::make_unique<fposix::Tree>(o, false); g_over = W(g_overT->root());
    guest_chdir(g_base); glog("files: read %s, write %s (guest folder %ls, case-blind)", b.c_str(), o.c_str(), g_base.c_str());
}
const std::wstring& game_dir() { return g_base; } const std::wstring& overlay_dir() { return g_over; }
static bool outside(const std::wstring& rel) { return !rel.compare(0, 5, L"_out\\"); }
std::wstring path_rel(const std::wstring& guest) {
    const std::wstring f = full(guest), fb = fposix::fold(f), bb = fposix::fold(g_base);
    if (fb.size() >= bb.size() && !fb.compare(0, bb.size(), bb) && (f.size() == g_base.size() || f[g_base.size()] == L'\\')) return f.substr(f.size() == g_base.size() ? f.size() : g_base.size() + 1);
    std::wstring r = L"_out\\"; for (wchar_t ch : f) if (ch != L':') r += ch; return r;
}
static bool over_there(const std::wstring& rel) { return g_overT && !g_overT->find(rel).err; }
static fposix::Hit base_find(const std::wstring& rel) { fposix::Hit h; if (g_game && !outside(rel)) h = g_game->find(rel); return h; }
bool path_deleted(const std::wstring& guest) {
    std::wstring r = path_rel(guest); while (!r.empty() && r.back() == L'\\') r.pop_back(); if (r.empty() || r.size() > 900) return false;
    for (size_t k = 0; k != r.npos;) { k = r.find(L'\\', k + 1); if (over_there(r.substr(0, k) + L".g64deleted")) return true; } return false;
}
void path_delete(const std::wstring& guest) {
    std::wstring r = path_rel(guest); while (!r.empty() && r.back() == L'\\') r.pop_back(); if (r.empty()) return;
    uint32_t e = 0; const std::string m = g_overT->place(r + L".g64deleted", true, &e); fposix::Open o; if (!e) { writable(W(m)); o = fposix::openFile(m, 0x40000000u, 2, 0); }
    if (o.fd < 0) glog("cannot write %s (%u)", m.c_str(), e ? e : o.err); else ::close(o.fd);
    paths_changed(W(m));
}
bool path_ours(const std::wstring& f) { return g_overT && inside(H(f), g_overT->root()); }
static std::wstring parent_rel(const std::wstring& rel) { const size_t k = rel.rfind(L'\\'); return k == rel.npos ? std::wstring() : rel.substr(0, k); }
uint32_t path_miss(const std::wstring& guest) {   // a Windows error code (DWORD)                 // 0: there (overlay or game folder); else the error Windows gives
    const std::wstring rel = path_rel(guest); if (over_there(rel)) return 0;
    const bool gone = path_deleted(guest); const fposix::Hit b = base_find(rel); if (!gone && !b.err) return 0;
    std::wstring r = rel; while (!r.empty() && r.back() == L'\\') r.pop_back(); const std::wstring up = parent_rel(r); const fposix::Hit o = g_overT ? g_overT->find(up) : fposix::Hit{}, pb = base_find(up);
    const bool folder = (!o.err && o.dir) || (!pb.err && pb.dir && !path_deleted(g_base + L"\\" + up));
    return folder ? fposix::kFileNotFound : fposix::kPathNotFound;
}
std::wstring path_map(const std::wstring& guest, bool write) {
    const std::wstring rel = path_rel(guest);
    if (const fposix::Hit o = g_overT->find(rel); !o.err) return W(o.host);
    const bool gone = path_deleted(guest); const fposix::Hit b = gone ? fposix::Hit{} : base_find(rel);
    if (!write) { if (!b.err) return W(b.host); uint32_t e; const std::string p = g_overT->place(rel, false, &e); return W(p.empty() ? g_overT->root() + "/" + slashes(rel) : p); }   // missing: where it would be
    uint32_t e = 0; const std::string p = g_overT->place(rel, true, &e); if (e || p.empty()) { glog("cannot make the folders of %ls in the overlay (%u)", rel.c_str(), e); return W(g_overT->root() + "/" + slashes(rel)); }   // its folder is missing: opening it fails
    if (!b.err) {                                            // an existing file or folder of the game folder: copied into the overlay first
        uint32_t k = 0; writable(W(p)); const bool ok = b.dir ? fposix::makeDir(p, &k) : fposix::copyFile(b.host, p, true, &k);
        if (!ok && k != fposix::kAlreadyExists && k != fposix::kFileExists) glog("cannot copy %s to the overlay (%u)", b.host.c_str(), k);
        paths_changed(W(p));
    }
    return W(p);
}
std::wstring path_map(const char* guest, bool write) { return path_map(fposix::fromAnsi(guest), write); }
// for imports/imp_kernel32_file.cpp (Linux): the two trees one by one
std::wstring game_base_host(const std::wstring& rel) { const fposix::Hit b = base_find(rel); return b.err ? std::wstring() : W(b.host); }
bool game_tree_list(const std::wstring& rel, const std::wstring& pattern, std::vector<fposix::Entry>& out) { return g_game && !outside(rel) && g_game->list(rel, pattern, out); }
bool overlay_tree_list(const std::wstring& rel, const std::wstring& pattern, std::vector<fposix::Entry>& out) { return g_overT && g_overT->list(rel, pattern, out); }
}
#endif
