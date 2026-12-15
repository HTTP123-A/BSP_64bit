// engine_log.cpp - the game's own log calls (0x4254B0 is a bare `ret` in the retail exe, 358 call sites; Lua prints through fputs 0xBFE2B6) -> engine.log,
// same text as bsp_debug.log of the 32-bit game, so the two runs can be compared line by line (tests/boot/cmp_log.py)
#include "../runtime/guest.h"
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <share.h>
namespace x32 {
static FILE* g_f; static SRWLOCK g_l = SRWLOCK_INIT;
static bool ok(u32 p) { MEMORY_BASIC_INFORMATION m; return p >= 0x10000 && VirtualQuery(gp(p), &m, sizeof m) && m.State == MEM_COMMIT && !(m.Protect & (PAGE_NOACCESS | PAGE_GUARD)); }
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
    while (!s.empty() && (u8)s.back() < ' ') s.pop_back(); SYSTEMTIME t; GetLocalTime(&t); AcquireSRWLockExclusive(&g_l);
    if (g_f) { fprintf(g_f, "%04d-%02d-%02d %02d:%02d:%02d,%03d INFO [%s] %s\n", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, tag, s.c_str()); fflush(g_f); } ReleaseSRWLockExclusive(&g_l);
}
static void log_(Cpu& c) { std::string s; const u32 f = m32(c.esp + 4); if (ok(f)) format(s, gp<char>(f), c.esp + 8); line("engine", s); c.esp += 4; }   // keeps every register, like the bare ret
static void puts_(Cpu& c) { const u32 p = m32(c.esp + 4); if (ok(p) && *gp<char>(p) != '\n' && *gp<char>(p) != '\t') line("lua", gp<char>(p)); core_fn(0xBFE2B6)(c); }
void engine_log() { g_f = _fsopen("engine.log", "w", _SH_DENYNO); set_fn(0x4254B0, log_, "engine log"); if (core_fn(0xBFE2B6)) set_fn(0xBFE2B6, puts_, "lua log"); }
}
