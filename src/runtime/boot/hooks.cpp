// hooks.cpp - boot markers: a log line the first time the guest enters a function (and when it comes back). Behaviour unchanged.
#include "../eh/eh.h"
#include <cstdio>
namespace x32 {
template <u32 VA> struct Mark { static const char* text; static bool in, out; static void fn(Cpu& c) { const bool f = !in; if (f) { in = true; glog("MARK %06X %s: entered", VA, text); } core_fn(VA)(c); if (!out) { out = true; glog("MARK %06X %s: done, eax %08X", VA, text, c.eax); } } };
template <u32 VA> const char* Mark<VA>::text; template <u32 VA> bool Mark<VA>::in; template <u32 VA> bool Mark<VA>::out;
#define ON(va, t) Mark<va>::text = t; set_fn(va, Mark<va>::fn, "mark");
void boot_hooks() {
    ON(0xC053DC, "CRT per-thread data") ON(0xC0D36C, "CRT file handles") ON(0xBFBC47, "CRT + C++ constructors") ON(0x8F81F0, "WinMain") ON(0x73CE20, "command line") ON(0x73D410, "Application_Initialize") ON(0x738360, "resource search paths")
    ON(0x73CB10, "mount packages") ON(0xBECEE0, "window and device") ON(0xBEC1A0, "message loop") ON(0xBECE70, "platform frame") ON(0x584AE0, "main menu: top page") ON(0x588460, "main menu: file store")
    ON(0x5884A0, "main menu: title music")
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
