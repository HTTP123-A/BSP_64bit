// engine_log.cpp - the game's own log calls (0x4254B0 is a bare `ret` in the retail exe, 358 call sites; Lua prints through fputs 0xBFE2B6) -> engine.log,
// same text as bsp_debug.log of the 32-bit game, so the two runs can be compared line by line (tests/boot/cmp_log.py)
#include "../runtime/guest.h"
#include "../runtime/async_log.h"
#include "../runtime/frame_scope.h"
#include <cstdio>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <share.h>
#else
#include "../clean/clean.h"
#include <sys/uio.h>
#include <unistd.h>
#include <ctime>
#endif
namespace x32 {
#ifdef _WIN32
static uint32_t g_f;                                                        // engine.log in async_log.h
static bool ok(u32 p) { MEMORY_BASIC_INFORMATION m; return p >= 0x10000 && VirtualQuery(gp(p), &m, sizeof m) && m.State == MEM_COMMIT && !(m.Protect & (PAGE_NOACCESS | PAGE_GUARD)); }
#else
// a text the log may read: every byte up to its end is mapped (a bad pointer in a log call must not stop the frame)
static bool ok(u32 p) {
    if (p < 0x10000) return false;
    char part[256];
    for (u32 at = p; at >= p;) {
        const u32 size = sizeof part - at % sizeof part;                     // never across a page in one read
        iovec local{part, size}, remote{gp(at), size};
        if (process_vm_readv(getpid(), &local, 1, &remote, 1, 0) != static_cast<ssize_t>(size)) return false;
        if (std::memchr(part, 0, size)) return true;
        at += size;
    }
    return false;
}
#endif
static void format(std::string& o, const char* f, u32 ap) {                  // printf with the 32-bit argument list at ap
    for (; *f; ++f) {
        if (*f != '%') { o += *f; continue; }
        std::string s = "%"; ++f; while (*f && strchr("-+ #0123456789.*", *f)) { if (*f == '*') { s += std::to_string((s32)m32(ap)); ap += 4; } else s += *f; ++f; }
        bool w64 = false; while (*f && strchr("hlIL64", *f)) { if (*f == 'I' || (*f == 'l' && f[1] == 'l')) w64 = true; ++f; } if (!*f) break;
        char b[600]; b[0] = 0;
        if (*f == '%') { o += '%'; continue; }
        if (strchr("eEfgG", *f)) { s += *f; snprintf(b, sizeof b, s.c_str(), md(ap)); ap += 8; }
        else if (*f == 's') { s += 's'; const u32 p = m32(ap); ap += 4; snprintf(b, sizeof b, s.c_str(), !p ? "(null)" : ok(p) ? gp<char>(p) : "(bad pointer)"); }
        else if (strchr("diuxXoc", *f)) { if (w64) { s += "ll"; s += *f; snprintf(b, sizeof b, s.c_str(), m64(ap)); ap += 8; } else { s += *f; snprintf(b, sizeof b, s.c_str(), m32(ap)); ap += 4; } }
        else if (*f == 'p') { snprintf(b, sizeof b, "%08X", m32(ap)); ap += 4; }
        o += b;
    }
}
static void line(const char* tag, std::string s) {
    const whose::Scope in(whose::Log);
    while (!s.empty() && (u8)s.back() < ' ') s.pop_back();
#ifdef _WIN32
    SYSTEMTIME t; GetLocalTime(&t);
    alog::print(g_f, "%04d-%02d-%02d %02d:%02d:%02d,%03d INFO [%s] %s", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, tag, s.c_str());
#else
    static const uint32_t file = alog::add_file(std::fopen("engine.log", "w"), "engine.log", alog::Lf);   // opened by the first line (the start of the game)
    timespec now{};
    clock_gettime(CLOCK_REALTIME, &now);
    std::tm t{};
    localtime_r(&now.tv_sec, &t);
        alog::print(file, "%04d-%02d-%02d %02d:%02d:%02d,%03ld INFO [%s] %s", t.tm_year + 1900, t.tm_mon + 1, t.tm_mday,
                     t.tm_hour, t.tm_min, t.tm_sec, now.tv_nsec / 1000000, tag, s.c_str());
#endif
}
// 23/12 (B20.8: a profile saved in bsp_ja crashed at start with "code C0000005 at 00000000"): the game's file open (cFileSystem, BDF310) treats a
// missing file as fatal unless the caller allows a miss: it logs "ERROR: Failed to open %s" (from BDF41E) and then calls the file system's error
// hook ([file system + 0x90]). The port leaves that hook empty, so every missing required file became a jump to address 0. Now the log call
// itself stops the game with the file's name when no hook is there (a readable STOP instead of a crash at 0).
// Plant (a flight of a package with this exe): delete BSP64\user\lockit\englishauthentic.lan if the data put one there, add the empty marker
// BSP64\user\lockit\englishauthentic.lan.g64deleted (runtime/paths.cpp: the game file is then not there) -> the run must end with
// "STOP: missing game file: lockit/englishauthentic.lan", not with "code C0000005 at 00000000".
static constexpr u32 kFailedToOpen = 0xD68504, kFileSystem = 0x109CEEC, kErrorHook = 0x90;
static void failed_open(Cpu& c, u32 name) {
    const u32 fs = ok(kFileSystem) ? m32(kFileSystem) : 0;
    if (fs && ok(fs + kErrorHook) && m32(fs + kErrorHook)) return;                                       // a hook is there: the game goes on as it does
    gstop(&c, "missing game file: %s (the game cannot go on without it; check that the mod's files are all installed)", !name ? "(null)" : ok(name) ? gp<char>(name) : "(bad pointer)");
}
static void log_(Cpu& c) {   // keeps every register, like the bare ret
    std::string s; const u32 f = m32(c.esp + 4); if (ok(f)) format(s, gp<char>(f), c.esp + 8); line("engine", s);
    if (f == kFailedToOpen) failed_open(c, m32(c.esp + 8));
    c.esp += 4;
}
static void puts_(Cpu& c) { const u32 p = m32(c.esp + 4); if (ok(p) && *gp<char>(p) != '\n' && *gp<char>(p) != '\t') line("lua", gp<char>(p)); core_fn(0xBFE2B6)(c); }
#ifdef _WIN32
void engine_log() { g_f = alog::add_file(_fsopen("engine.log", "w", _SH_DENYNO), "engine.log", alog::CrLf); set_fn(0x4254B0, log_, "engine log"); if (core_fn(0xBFE2B6)) set_fn(0xBFE2B6, puts_, "lua log"); }
#else
// The Linux player installs rows from the snapshot host, without Windows boot.
static Rep engineLog(0x4254B0, "engine_log", "engine log", log_);
// Lua's print (fputs) as on Windows. Called by the player's boot only (main_linux.cpp); the row above carries the game's own log calls
void engine_log() { if (core_fn(0xBFE2B6)) set_fn(0xBFE2B6, puts_, "lua log"); }
#endif
}
