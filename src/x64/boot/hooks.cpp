// hooks.cpp - boot markers: a log line the first time the guest enters a function (and when it comes back). Behaviour unchanged.
#include "../eh/eh.h"
#include <cstdio>
namespace x32 {
// A marker goes round whatever runs (wrap_fn, after the rows are in) and takes no place. Until 24/12 five of them (the start of the program) took the place of the C++ row, which was
// then refused; that had kept MULTIPLAYER, LIVE and DOWNLOADABLE CONTENT in the menu although the row had dropped them (skirmish flight of B10.104b, 20/12).
// None of the five needs the exe's unwind states: only WinMain is above them, neither it nor the program entry catches, so an exception ends the program before a state runs.
template <u32 VA> struct Round { static const char* text; static Fn next; static bool in, out; static void fn(Cpu& c) { const bool f = !in; if (f) { in = true; glog("MARK %06X %s: entered", VA, text); } next(c); if (!out) { out = true; glog("MARK %06X %s: done, eax %08X", VA, text, c.eax); } } };
template <u32 VA> const char* Round<VA>::text; template <u32 VA> Fn Round<VA>::next; template <u32 VA> bool Round<VA>::in; template <u32 VA> bool Round<VA>::out;
#define ROUND(va, t) Round<va>::text = t; Round<va>::next = find(va); if (Round<va>::next) wrap_fn(va, Round<va>::fn);
void boot_marks() {
    ROUND(0xC053DC, "CRT per-thread data") ROUND(0xC0D36C, "CRT file handles") ROUND(0xBFBC47, "CRT + C++ constructors")
    ROUND(0x8F81F0, "WinMain") ROUND(0x73D410, "Application_Initialize") ROUND(0x73CE20, "command line")
    ROUND(0x73CB10, "mount packages") ROUND(0x738360, "resource search paths") ROUND(0xBECEE0, "window and device")
    ROUND(0xBEC1A0, "message loop")
    ROUND(0xBECE70, "platform frame")
    ROUND(0x584AE0, "main menu: top page") ROUND(0x588460, "main menu: file store") ROUND(0x5884A0, "main menu: title music")
}
// where every guest thread is: return addresses on its stack, newest first (the threads keep running while this looks)
void boot_report(const char* why) {
    glog("REPORT: %s", why);
    each_thread([](GThread* t, void*) { std::string s; char n[16]; u32 k = 0; const u32 top = t->stack + t->size, p0 = t->c->esp & ~3u;
        if (p0 >= t->stack + GUARD) for (u32 p = p0; p < top && p - p0 < 0x3000 && k < 26; p += 4) { const u32 v = m32(p); if (v - 0x401005u < 0x8E1000u && (m8(v - 5) == 0xE8 || m8(v - 2) == 0xFF || m8(v - 3) == 0xFF || m8(v - 6) == 0xFF)) { snprintf(n, sizeof n, " %06X", v); s += n; ++k; } }
        glog("  %s (tid %u) esp %08X:%s", t->name, t->tid, t->c->esp, s.c_str()); }, nullptr);
}
static void stop_(Cpu& c) { gstop(&c, "stop= reached"); }
void boot_stop(u32 va) { set_fn(va, stop_, "stop"); }
}
