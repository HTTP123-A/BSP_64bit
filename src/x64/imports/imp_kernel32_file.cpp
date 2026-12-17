// imp_kernel32_file.cpp - files, pipes, events, waits, time. OVERLAPPED of the guest = 20 bytes {Internal, InternalHigh, Offset, OffsetHigh, hEvent}.
#include "imp.h"
#include "../runtime/quit.h"
#include <tlhelp32.h>
#include <algorithm>
#include <map>
#include <memory>
#include <mutex>
#include <vector>
using namespace x32;
namespace x32 {
unsigned long path_miss(const std::wstring& guest); void paths_rescan();
bool (*g_read_watch)() = nullptr; void (*g_read_note)(u32 handle, u64 offset, const void* bytes, u32 asked, u32 got) = nullptr;   // 17.12 fault sim: set by clean/capture_calls.cpp (reads of a captured call)
std::wstring wide(const char* s) { const int n = MultiByteToWideChar(CP_ACP, 0, s, -1, nullptr, 0); std::wstring w(n > 0 ? n : 1, 0); MultiByteToWideChar(CP_ACP, 0, s, -1, w.data(), n); w.resize(wcslen(w.c_str())); return w; }
bool is_device(const std::wstring& p) { return !p.compare(0, 4, L"\\\\.\\") || !_wcsicmp(p.c_str(), L"CONOUT$") || !_wcsicmp(p.c_str(), L"CONIN$") || !_wcsicmp(p.c_str(), L"NUL"); }
bool dir_ok(const std::wstring& g) {
    std::wstring d = path_full(g); if (d.empty()) return false; while (!d.empty() && d.back() == L'\\') d.pop_back();
    const size_t q = d.rfind(L'\\'); if (q == d.npos) return true; d.resize(q); if (d.size() == 2) d += L'\\';
    const DWORD a = GetFileAttributesW(path_map(d, false).c_str()); return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}
}
namespace {
struct G_OV { volatile u32 status; volatile u32 bytes; u32 off, off_hi, event; };
static_assert(sizeof(G_OV) == 20);
// Files: an overlapped call is finished before it returns (Windows does the same for cached data); status / bytes / event are then set.
// Pipes: really asynchronous; the host structure waits in g_ops until GetOverlappedResult asks for it.
struct Op { OVERLAPPED o; HANDLE h; };
std::mutex g_mx; std::map<u32, Op*> g_ops;
struct { u32 nt; DWORD win; } const CODES[] = {{0, 0}, {0xC0000011, ERROR_HANDLE_EOF}, {0x103, ERROR_IO_PENDING}, {0xC000014B, ERROR_BROKEN_PIPE}, {0xC0000120, ERROR_OPERATION_ABORTED},
    {0xC0000008, ERROR_INVALID_HANDLE}, {0xC0000022, ERROR_ACCESS_DENIED}, {0xC000000D, ERROR_INVALID_PARAMETER}, {0xC0000001, ERROR_GEN_FAILURE}};
u32 nt_status(DWORD e) { for (auto& x : CODES) if (x.win == e) return x.nt; return 0xC0000001; }
DWORD win_error(u32 s) { if (s == 0x103) return ERROR_IO_INCOMPLETE; for (auto& x : CODES) if (x.nt == s) return x.win; return ERROR_GEN_FAILURE; }
template <class F> BOOL overlapped(HANDLE h, u32 gov, DWORD* out, F call) {   // call(OVERLAPPED*) -> BOOL; leaves the host's last error for RETW
    G_OV& g = *gp<G_OV>(gov); const HANDLE ev = h64(g.event & ~1u); g.status = 0x103; g.bytes = 0;
    if (GetFileType(h) == FILE_TYPE_PIPE) {
        auto* op = new Op{}; op->h = h; op->o.hEvent = ev;
        { std::lock_guard l(g_mx); Op*& old = g_ops[gov]; if (old) glog("OVERLAPPED %08X used again before its result was read", gov); old = op; }
        ::SetLastError(0); const BOOL r = call(&op->o); const DWORD e = r ? 0 : ::GetLastError(); if (!r && e == ERROR_IO_PENDING) return r;
        g.bytes = (u32)op->o.InternalHigh; g.status = nt_status(e); if (out) *out = g.bytes;
        { std::lock_guard l(g_mx); g_ops.erase(gov); } delete op; ::SetLastError(e); return r;
    }
    static __declspec(thread) HANDLE mine; if (!mine) mine = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    OVERLAPPED o{}; o.Offset = g.off; o.OffsetHigh = g.off_hi; o.hEvent = (HANDLE)((ULONG_PTR)mine | 1); if (ev) ResetEvent(ev);
    DWORD n = 0; BOOL r = call(&o); DWORD e = r ? 0 : ::GetLastError();
    if (r || e == ERROR_IO_PENDING) { r = GetOverlappedResult(h, &o, &n, TRUE); e = r ? 0 : ::GetLastError(); }
    g.bytes = n; if (out) *out = n; g.status = nt_status(e); if (ev) SetEvent(ev);
    ::SetLastError(e); return r;
}
std::string own(u32 name) { return "guest64." + std::to_string(GetCurrentProcessId()) + "." + gp<char>(name); }   // named objects belong to this process: neither a running 32-bit game nor a second test run is found
struct G_PE32W { u32 size, usage, pid, heap, module, threads, parent; s32 pri; u32 flags; wchar_t exe[260]; };
static_assert(sizeof(G_PE32W) == 556);
u32 process32(Cpu& c, BOOL (WINAPI* f)(HANDLE, PROCESSENTRY32W*)) {
    G_PE32W& g = *AP(G_PE32W, 1); if (g.size < 556) { set_err(ERROR_BAD_LENGTH); return 0; }
    PROCESSENTRY32W p{sizeof p}; if (!w32([&] { return f(h64(A(0)), &p); })) return 0;
    g.usage = p.cntUsage; g.pid = p.th32ProcessID; g.heap = g.module = 0; g.threads = p.cntThreads; g.parent = p.th32ParentProcessID; g.pri = p.pcPriClassBase; g.flags = 0; memcpy(g.exe, p.szExeFile, sizeof g.exe); return 1;
}
}
// ---- files
static DWORD miss(const std::wstring& g) { return g.empty() || is_device(g) ? 0 : path_miss(g); }   // known to be absent: the error code, no question to the disk (runtime/paths.cpp)
// 16/12 (lane C's quit crash): a profile / save is written to NAME.g64new and renamed over NAME when the guest closes it, and not at all once a
// guest fault or a STOP happened (g_saves_off): a crash during the write, or a heap broken before it, can no longer leave a profile that hangs the next start.
static bool save_file(const std::wstring& real) { std::wstring l = real; for (auto& ch : l) ch = towlower(ch); return l.find(L"\\battlestations-pacific\\") != l.npos; }
static std::mutex g_newmx; static std::map<HANDLE, std::pair<std::wstring, std::wstring>> g_new;   // open handle -> (NAME.g64new, NAME)
static u32 create_save(Cpu& c, const std::wstring& p) {
    const u32 acc = A(1), disp = A(4);
    if (g_saves_off) { glog("saves: %ls NOT written (guest fault / STOP before)", p.c_str()); set_err(ERROR_ACCESS_DENIED); return 0xFFFFFFFFu; }
    const bool there = GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES;
    if (disp == CREATE_NEW && there) { set_err(ERROR_FILE_EXISTS); return 0xFFFFFFFFu; }
    if ((disp == OPEN_EXISTING || disp == TRUNCATE_EXISTING) && !there) { set_err(ERROR_FILE_NOT_FOUND); return 0xFFFFFFFFu; }
    const std::wstring t = p + L".g64new"; const bool keep = disp == OPEN_EXISTING || disp == OPEN_ALWAYS;
    if (keep && there && !CopyFileW(p.c_str(), t.c_str(), FALSE)) { set_err(GetLastError()); return 0xFFFFFFFFu; }
    SECURITY_ATTRIBUTES s; const HANDLE h = CreateFileW(writable(t), acc, A(2), sec(A(3), s), keep ? OPEN_ALWAYS : CREATE_ALWAYS, A(5), h64(A(6)));
    if (h == INVALID_HANDLE_VALUE) { set_err(GetLastError()); return 0xFFFFFFFFu; }
    set_err(there && (disp == CREATE_ALWAYS || disp == OPEN_ALWAYS) ? ERROR_ALREADY_EXISTS : 0);
    std::lock_guard<std::mutex> l(g_newmx); g_new[h] = {t, p}; return h32(h);
}
static BOOL close_save(HANDLE h) {
    std::pair<std::wstring, std::wstring> f; { std::lock_guard<std::mutex> l(g_newmx); const auto i = g_new.find(h); if (i == g_new.end()) return w32([&] { return CloseHandle(h); }); f = i->second; g_new.erase(i); }
    const BOOL r = w32([&] { return CloseHandle(h); });
    if (g_saves_off) glog("saves: %ls kept as it was (guest fault / STOP during the write; the new one stays in .g64new)", f.second.c_str());
    else if (!MoveFileExW(f.first.c_str(), f.second.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) glog("saves: rename to %ls failed (%lu)", f.second.c_str(), GetLastError());
    return r;
}
static u32 create_file(Cpu& c, const std::wstring& g) {
    const u32 acc = A(1), disp = A(4); const bool wr = (acc & (GENERIC_WRITE | GENERIC_ALL | DELETE | FILE_WRITE_DATA | FILE_APPEND_DATA | FILE_WRITE_ATTRIBUTES)) || disp != OPEN_EXISTING;
    if (wr && !is_device(g) && !dir_ok(g)) { set_err(ERROR_PATH_NOT_FOUND); return 0xFFFFFFFFu; }
    if (!wr) if (const DWORD e = miss(g)) { set_err(e); return 0xFFFFFFFFu; }
    const std::wstring p = mapped(g, wr); if (wr && !is_device(g) && save_file(p)) return create_save(c, p);
    SECURITY_ATTRIBUTES s; return w32([&] { return h32(CreateFileW(wr && !is_device(g) ? writable(p) : p.c_str(), acc, A(2), sec(A(3), s), disp, A(5), h64(A(6)))); });
}
IMP(kernel32, CreateFileA, 7) { RET32(create_file(c, file_in(A(0)))); }
IMP(kernel32, CreateFileW, 7) { const std::wstring g = A(0) ? AP(wchar_t, 0) : L""; RET32(create_file(c, is_device(g) ? g : path_full(g))); }
IMP(kernel32, ReadFile, 5) {
    if (!A(4) && g_read_watch && g_read_watch()) {   // 17.12 fault sim: a captured call reads a file -> its bytes go with the record (replayed in the judge)
        LARGE_INTEGER pos{}; const LARGE_INTEGER zero{}; SetFilePointerEx(h64(A(0)), zero, &pos, FILE_CURRENT); DWORD got = 0;
        const BOOL ok = x32::w32([&] { return ReadFile(h64(A(0)), AP(void, 1), A(2), &got, nullptr); }); if (A(3)) *AP(DWORD, 3) = got;
        if (ok) g_read_note(A(0), (u64)pos.QuadPart, AP(void, 1), A(2), got); c.eax = ok ? 1u : 0u; return;
    }
    if (!A(4)) RETW(ReadFile(h64(A(0)), AP(void, 1), A(2), AP(DWORD, 3), nullptr));
    RETW(overlapped(h64(A(0)), A(4), AP(DWORD, 3), [&](OVERLAPPED* o) { return ReadFile(h64(A(0)), AP(void, 1), A(2), nullptr, o); }));
}
IMP(kernel32, WriteFile, 5) {
    if (!A(4)) RETW(WriteFile(h64(A(0)), AP(void, 1), A(2), AP(DWORD, 3), nullptr));
    RETW(overlapped(h64(A(0)), A(4), AP(DWORD, 3), [&](OVERLAPPED* o) { return WriteFile(h64(A(0)), AP(void, 1), A(2), nullptr, o); }));
}
IMP(kernel32, GetOverlappedResult, 4) {
    G_OV& g = *AP(G_OV, 1); Op* op = nullptr; { std::lock_guard l(g_mx); if (auto i = g_ops.find(A(1)); i != g_ops.end()) op = i->second; }
    if (!op) { *AP(DWORD, 2) = g.bytes; const DWORD e = win_error(g.status); FAIL(e, !e); }
    DWORD n = 0; const BOOL r = GetOverlappedResult(op->h, &op->o, &n, (BOOL)A(3)); const DWORD e = r ? 0 : ::GetLastError(); if (!r && e == ERROR_IO_INCOMPLETE) FAIL(e, 0);
    g.bytes = n; g.status = nt_status(e); *AP(DWORD, 2) = n; { std::lock_guard l(g_mx); g_ops.erase(A(1)); } delete op; FAIL(e, !e);
}
IMP(kernel32, CancelIo, 1) { RETW(CancelIo(h64(A(0)))); }
IMP(kernel32, CloseHandle, 1) { c.eax = (u32)close_save(h64(A(0))); }
IMP(kernel32, DuplicateHandle, 7) { HANDLE o = nullptr; const BOOL r = w32([&] { return DuplicateHandle(h64(A(0)), h64(A(1)), h64(A(2)), A(3) ? &o : nullptr, A(4), (BOOL)A(5), A(6)); }); if (A(3)) *AP(u32, 3) = h32(o); RET32(r); }
IMP(kernel32, FlushFileBuffers, 1) { RETW(FlushFileBuffers(h64(A(0)))); }
IMP(kernel32, SetFilePointer, 4) { RETW(SetFilePointer(h64(A(0)), (LONG)A(1), AP(LONG, 2), A(3))); }
IMP(kernel32, SetFilePointerEx, 5) { LARGE_INTEGER d; d.LowPart = A(1); d.HighPart = (LONG)A(2); RETW(SetFilePointerEx(h64(A(0)), d, AP(LARGE_INTEGER, 3), A(4))); }
IMP(kernel32, SetEndOfFile, 1) { RETW(SetEndOfFile(h64(A(0)))); }
IMP(kernel32, GetFileSize, 2) { RETW(GetFileSize(h64(A(0)), AP(DWORD, 1))); }
IMP(kernel32, GetFileSizeEx, 2) { RETW(GetFileSizeEx(h64(A(0)), AP(LARGE_INTEGER, 1))); }
IMP(kernel32, GetFileTime, 4) { RETW(GetFileTime(h64(A(0)), AP(FILETIME, 1), AP(FILETIME, 2), AP(FILETIME, 3))); }
IMP(kernel32, SetFileTime, 4) { RETW(SetFileTime(h64(A(0)), AP(FILETIME, 1), AP(FILETIME, 2), AP(FILETIME, 3))); }
IMP(kernel32, GetFileAttributesA, 1) { const auto g = file_in(A(0)); if (const DWORD e = miss(g)) FAIL(e, INVALID_FILE_ATTRIBUTES); const auto p = mapped(g, false); RETW(GetFileAttributesW(p.c_str())); }
IMP(kernel32, GetFileAttributesExA, 3) { const auto g = file_in(A(0)); if (const DWORD e = miss(g)) FAIL(e, 0); const auto p = mapped(g, false); RETW(GetFileAttributesExW(p.c_str(), (GET_FILEEX_INFO_LEVELS)A(1), AP(void, 2))); }
// The folder is asked where it really is: a folder the game made (its save folder) exists only in the overlay. Unmapped, a fresh install's
// <game>\user_folders\csidl_5\Battlestations-Pacific\save\ is "path not found", PcStorage_HasFreeSpace (0xBEB810) says no room,
// PcStorage_CanCreateSlot (0xBEB190) says no, PressStartScreen_ApplySignIn (0x67CC60) neither reads nor writes a profile, no prompt
// screen ever opens, and the press-start screen waits for it forever (16.12, new PC without a save).
IMP(kernel32, GetDiskFreeSpaceExA, 4) {
    if (!A(0)) RETW(GetDiskFreeSpaceExW(nullptr, AP(ULARGE_INTEGER, 1), AP(ULARGE_INTEGER, 2), AP(ULARGE_INTEGER, 3)));
    std::wstring g = file_in(A(0)); while (g.size() > 3 && g.back() == L'\\') g.pop_back();   // "D:\" stays a root
    std::wstring p = g.size() <= 3 ? g : mapped(g, false); if (p.back() != L'\\') p += L'\\';
    RETW(GetDiskFreeSpaceExW(p.c_str(), AP(ULARGE_INTEGER, 1), AP(ULARGE_INTEGER, 2), AP(ULARGE_INTEGER, 3)));
}
// changes happen in the overlay only. Delete: the overlay's copy really, the original by a marker (path_delete), so it is gone for the guest and untouched on disk
static DWORD attrs(const std::wstring& p) { return GetFileAttributesW(p.c_str()); }
static bool in_base(const std::wstring& g) { return g.size() && !is_device(g) && !path_deleted(g) && attrs(g) != INVALID_FILE_ATTRIBUTES; }
namespace x32 { bool path_ours(const std::wstring& real); }    // runtime/paths.cpp
static BOOL del_file(const std::wstring& g) {   // last error as DeleteFileW
    const bool b = in_base(g); const std::wstring p = mapped(g, false);
    if (path_ours(p)) { if (!DeleteFileW(writable(p))) return 0; if (b) path_delete(g); return 1; }
    if (!b) { SetLastError(dir_ok(g) ? ERROR_FILE_NOT_FOUND : ERROR_PATH_NOT_FOUND); return 0; }                                                              // not there: Windows says which error
    const DWORD a = attrs(g); if (a & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_READONLY)) { SetLastError(ERROR_ACCESS_DENIED); return 0; } path_delete(g); return 1;
}
static BOOL move_file(const std::wstring& g, const std::wstring& h) {
    const bool b = in_base(g); const DWORD a = attrs(mapped(g, false)); if (a == INVALID_FILE_ATTRIBUTES) { SetLastError(dir_ok(g) ? ERROR_FILE_NOT_FOUND : ERROR_PATH_NOT_FOUND); return 0; }
    if (b && (a & FILE_ATTRIBUTE_DIRECTORY)) { glog("MoveFile %ls: a folder of the game folder, not written", g.c_str()); SetLastError(ERROR_ACCESS_DENIED); return 0; }
    if (attrs(mapped(h, false)) != INVALID_FILE_ATTRIBUTES && _wcsicmp(mapped(g, false).c_str(), mapped(h, false).c_str())) { SetLastError(ERROR_ALREADY_EXISTS); return 0; }
    const auto p = mapped(g, true), q = mapped(h, true); if (!MoveFileW(writable(p), writable(q))) return 0; if (a & FILE_ATTRIBUTE_DIRECTORY) paths_rescan(); if (b) path_delete(g); return 1;
}
#define RETK(...) do { const u32 e_ = get_err(); const BOOL r_ = w32([&] { return __VA_ARGS__; }); if (r_) set_err(e_); RET32((u32)r_); } while (0)   // several host calls inside: success leaves the last error alone, as on Windows
IMP(kernel32, DeleteFileA, 1) { const auto g = file_in(A(0)); RETK(del_file(g)); }
IMP(kernel32, MoveFileA, 2) { const auto g = file_in(A(0)), h = file_in(A(1)); if (!dir_ok(h)) FAIL(ERROR_PATH_NOT_FOUND, 0); RETK(move_file(g, h)); }
IMP(kernel32, CreateDirectoryA, 2) { const auto g = file_in(A(0)); if (!dir_ok(g)) FAIL(ERROR_PATH_NOT_FOUND, 0); const auto p = mapped(g, true); RETW(CreateDirectoryW(writable(p), nullptr)); }
IMP(kernel32, GetCurrentDirectoryA, 2) { char b[2048] = ""; const int n = WideCharToMultiByte(CP_ACP, 0, guest_cwd().c_str(), -1, b, sizeof b, nullptr, nullptr); if (A(0) < (u32)n) RET32(n); memcpy(AP(char, 1), b, n); RET32(n - 1); }
IMP(kernel32, SetCurrentDirectoryA, 1) {
    const auto g = file_in(A(0)); const DWORD a = g.empty() ? INVALID_FILE_ATTRIBUTES : attrs(mapped(g, false)); if (a == INVALID_FILE_ATTRIBUTES) FAIL(ERROR_FILE_NOT_FOUND, 0); if (!(a & FILE_ATTRIBUTE_DIRECTORY)) FAIL(ERROR_DIRECTORY, 0); guest_chdir(g); RET32(1);
}
// directory list = game folder and overlay merged, overlay wins; read completely by FindFirstFile. WIN32_FIND_DATAA is the same 320 bytes in both worlds
static_assert(sizeof(WIN32_FIND_DATAA) == 320);
namespace {
struct Find { std::vector<WIN32_FIND_DATAW> v; size_t at = 0; };
DWORD list(const std::wstring& pat, std::vector<WIN32_FIND_DATAW>& v) { WIN32_FIND_DATAW d; const HANDLE h = FindFirstFileW(pat.c_str(), &d); if (h == INVALID_HANDLE_VALUE) return ::GetLastError(); do v.push_back(d); while (FindNextFileW(h, &d)); ::FindClose(h); return 0; }
void find_out(const WIN32_FIND_DATAW& w, WIN32_FIND_DATAA& a) {
    memcpy(&a, &w, offsetof(WIN32_FIND_DATAW, cFileName)); WideCharToMultiByte(CP_ACP, 0, w.cFileName, -1, a.cFileName, sizeof a.cFileName, nullptr, nullptr); WideCharToMultiByte(CP_ACP, 0, w.cAlternateFileName, -1, a.cAlternateFileName, sizeof a.cAlternateFileName, nullptr, nullptr);
}// what the guest sees. 0 or the error of an empty result
const std::wstring MARK = L".g64deleted"; bool is_mark(const std::wstring& n) { return n.size() > MARK.size() && !_wcsicmp(n.c_str() + n.size() - MARK.size(), MARK.c_str()); }
DWORD merged(const std::wstring& g, std::vector<WIN32_FIND_DATAW>& v) {
    const std::wstring full = path_full(g); if (full.empty()) return ERROR_PATH_NOT_FOUND; const std::wstring dir = full.substr(0, full.rfind(L'\\') + 1);
    DWORD e = ERROR_FILE_NOT_FOUND; const bool gone = path_deleted(dir); if (!gone) e = list(full, v); if (overlay_dir().empty()) return v.empty() ? e : 0;
    std::erase_if(v, [&](auto& d) { return wcscmp(d.cFileName, L".") && wcscmp(d.cFileName, L"..") && path_deleted(dir + d.cFileName); });
    std::vector<WIN32_FIND_DATAW> o; const DWORD e2 = list(overlay_dir() + L"\\" + path_rel(full), o); if (gone) e = e2; else if (!e) e = ERROR_FILE_NOT_FOUND;   // path_rel keeps the wildcard as it is
    for (auto& d : o) {
        if (is_mark(d.cFileName)) continue; auto i = std::find_if(v.begin(), v.end(), [&](auto& x) { return !_wcsicmp(x.cFileName, d.cFileName); });
        if (i != v.end()) *i = d; else v.insert(std::upper_bound(v.begin(), v.end(), d, [](auto& x, auto& y) { return _wcsicmp(x.cFileName, y.cFileName) < 0; }), d);
    }
    return v.empty() ? e : 0;
}
BOOL remove_dir(const std::wstring& g) {
    const std::wstring p = mapped(g, false); const DWORD a = attrs(p); if (a == INVALID_FILE_ATTRIBUTES || !(a & FILE_ATTRIBUTE_DIRECTORY)) { SetLastError(a != INVALID_FILE_ATTRIBUTES ? ERROR_DIRECTORY : dir_ok(g) ? ERROR_FILE_NOT_FOUND : ERROR_PATH_NOT_FOUND); return 0; }
    std::vector<WIN32_FIND_DATAW> v; merged(g + L"\\*", v); for (auto& d : v) if (wcscmp(d.cFileName, L".") && wcscmp(d.cFileName, L"..")) { SetLastError(ERROR_DIR_NOT_EMPTY); return 0; }
    if (in_base(g)) path_delete(g);                                                                     // also covers everything below, so its markers can go
    if (path_ours(p)) { v.clear(); list(p + L"\\*" + MARK, v); for (auto& d : v) DeleteFileW(writable(p + L"\\" + d.cFileName)); return RemoveDirectoryW(writable(p)); } return 1;
}
}
IMP(kernel32, RemoveDirectoryA, 1) { const auto g = file_in(A(0)); RETK(remove_dir(g)); }
IMP(kernel32, FindFirstFileA, 2) {
    auto f = std::make_unique<Find>(); if (const DWORD e = merged(file_in(A(0)), f->v)) FAIL(e, 0xFFFFFFFFu);
    find_out(f->v[0], *AP(WIN32_FIND_DATAA, 1)); f->at = 1; RET32(obj_new("find", f.release()));
}
IMP(kernel32, FindNextFileA, 2) { auto* f = (Find*)obj_get(A(0), "find"); if (!f) FAIL(ERROR_INVALID_HANDLE, 0); if (f->at >= f->v.size()) FAIL(ERROR_NO_MORE_FILES, 0); find_out(f->v[f->at++], *AP(WIN32_FIND_DATAA, 1)); RET32(1); }
IMP(kernel32, FindClose, 1) { auto* f = (Find*)obj_get(A(0), "find"); if (!f) FAIL(ERROR_INVALID_HANDLE, 0); obj_del(A(0)); delete f; RET32(1); }
// ---- pipes (the game's XLive helper pipe, CRT _popen)
IMP(kernel32, CreatePipe, 4) { SECURITY_ATTRIBUTES s; HANDLE r = nullptr, w = nullptr; const BOOL k = w32([&] { return CreatePipe(&r, &w, sec(A(2), s), A(3)); }); if (k) { *AP(u32, 0) = h32(r); *AP(u32, 1) = h32(w); } RET32(k); }
IMP(kernel32, CreateNamedPipeW, 8) { SECURITY_ATTRIBUTES s; RETW(h32(CreateNamedPipeW(AP(wchar_t, 0), A(1), A(2), A(3), A(4), A(5), A(6), sec(A(7), s)))); }
IMP(kernel32, ConnectNamedPipe, 2) {
    if (!A(1)) RETW(ConnectNamedPipe(h64(A(0)), nullptr));
    RETW(overlapped(h64(A(0)), A(1), nullptr, [&](OVERLAPPED* o) { return ConnectNamedPipe(h64(A(0)), o); }));
}
IMP(kernel32, SetNamedPipeHandleState, 4) { RETW(SetNamedPipeHandleState(h64(A(0)), AP(DWORD, 1), AP(DWORD, 2), AP(DWORD, 3))); }
// ---- process list
IMP(kernel32, CreateToolhelp32Snapshot, 2) { RETW(h32(CreateToolhelp32Snapshot(A(0), A(1)))); }
IMP(kernel32, Process32FirstW, 2) { RET32(process32(c, Process32FirstW)); }
IMP(kernel32, Process32NextW, 2) { RET32(process32(c, Process32NextW)); }
// ---- events, semaphores, waits
IMP(kernel32, CreateEventA, 4) { SECURITY_ATTRIBUTES s; const std::string n = A(3) ? own(A(3)) : ""; RETW(h32(CreateEventA(sec(A(0), s), (BOOL)A(1), (BOOL)A(2), A(3) ? n.c_str() : nullptr))); }
IMP(kernel32, CreateEventW, 4) { SECURITY_ATTRIBUTES s; const std::wstring n = A(3) ? L"guest64." + std::to_wstring(GetCurrentProcessId()) + L"." + AP(wchar_t, 3) : L""; RETW(h32(CreateEventW(sec(A(0), s), (BOOL)A(1), (BOOL)A(2), A(3) ? n.c_str() : nullptr))); }
IMP(kernel32, SetEvent, 1) { RETW(SetEvent(h64(A(0)))); }
IMP(kernel32, ResetEvent, 1) { RETW(ResetEvent(h64(A(0)))); }
IMP(kernel32, CreateSemaphoreA, 4) { SECURITY_ATTRIBUTES s; const std::string n = A(3) ? own(A(3)) : ""; RETW(h32(CreateSemaphoreA(sec(A(0), s), (LONG)A(1), (LONG)A(2), A(3) ? n.c_str() : nullptr))); }
IMP(kernel32, ReleaseSemaphore, 3) { RETW(ReleaseSemaphore(h64(A(0)), (LONG)A(1), AP(LONG, 2))); }
IMP(kernel32, CreateMutexA, 3) { SECURITY_ATTRIBUTES s; const std::string n = A(2) ? own(A(2)) : ""; RETW(h32(CreateMutexA(sec(A(0), s), (BOOL)A(1), A(2) ? n.c_str() : nullptr))); }
IMP(kernel32, WaitForSingleObject, 2) { const HANDLE h = h64(A(0)); RETW(quit_wait(1, &h, false, A(1))); }
IMP(kernel32, WaitForMultipleObjects, 4) {
    const u32 n = A(0); if (!n || n > MAXIMUM_WAIT_OBJECTS) FAIL(ERROR_INVALID_PARAMETER, 0xFFFFFFFFu);
    HANDLE h[MAXIMUM_WAIT_OBJECTS]; for (u32 i = 0; i < n; ++i) h[i] = h64(AP(u32, 1)[i]);
    RETW(quit_wait(n, h, A(2) != 0, A(3)));
}
IMP(kernel32, Sleep, 1) { quit_sleep(A(0)); }
IMP(kernel32, SwitchToThread, 0) { quit_point(); RET32(SwitchToThread()); }
// ---- time
IMP(kernel32, GetTickCount, 0) { quit_point(); RET32(g_vtime ? (u32)(g_vtime / 10000) : GetTickCount()); }
IMP(kernel32, QueryPerformanceCounter, 1) { quit_point(); if (g_vtime) { LARGE_INTEGER f; ::QueryPerformanceFrequency(&f); AP(LARGE_INTEGER, 0)->QuadPart = (s64)(g_vtime * (double)f.QuadPart / 1e7); RET32(1); } RETW(QueryPerformanceCounter(AP(LARGE_INTEGER, 0))); }
IMP(kernel32, QueryPerformanceFrequency, 1) { RETW(QueryPerformanceFrequency(AP(LARGE_INTEGER, 0))); }
IMP(kernel32, GetSystemTimeAsFileTime, 1) { if (g_vtime) { *AP(u64, 0) = 134000000000000000ull + g_vtime; return; } GetSystemTimeAsFileTime(AP(FILETIME, 0)); }
IMP(kernel32, GetSystemTime, 1) { if (g_vtime) { const u64 t = 134000000000000000ull + g_vtime; FileTimeToSystemTime((const FILETIME*)&t, AP(SYSTEMTIME, 0)); return; } GetSystemTime(AP(SYSTEMTIME, 0)); }
IMP(kernel32, FileTimeToSystemTime, 2) { RETW(FileTimeToSystemTime(AP(FILETIME, 0), AP(SYSTEMTIME, 1))); }
IMP(kernel32, SystemTimeToFileTime, 2) { RETW(SystemTimeToFileTime(AP(SYSTEMTIME, 0), AP(FILETIME, 1))); }
IMP(kernel32, CompareFileTime, 2) { RET32(CompareFileTime(AP(FILETIME, 0), AP(FILETIME, 1))); }
IMP(kernel32, GetTimeZoneInformation, 1) { RETW(GetTimeZoneInformation(AP(TIME_ZONE_INFORMATION, 0))); }
