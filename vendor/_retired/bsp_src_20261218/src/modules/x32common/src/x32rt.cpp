// x32rt.cpp - runtime of the lifted UI/menu functions (port_ui_menu_1211): address -> function table, guest space.
#include "x32lift.h"
#include <cstdlib>
#if !defined(_M_IX86)
#include <windows.h>
#endif
namespace x32 {
struct Table { const char* mod; const Entry* t; u32 n; };
static Table g_tables[32];
static volatile long g_ntables = 0;
bool register_table(const char* mod, const Entry* table, u32 n) {   // called from installers (loader thread, before any hook)
    for (long i = 0; i < g_ntables; i++) if (g_tables[i].t == table) return false;
    if (g_ntables >= 32) return false;
    g_tables[g_ntables] = Table{mod, table, n};
    g_ntables = g_ntables + 1;   // published after the slot is filled
    return true;
}
#if !defined(_M_IX86)
u8* g_base = nullptr;
u32 g_fs = 0x7FFD0000u;
#endif
void (*g_ext)(Cpu& c, u32 target) = nullptr;
Fn find(u32 target) {
    for (long i = 0; i < g_ntables; i++) {
        const Entry* t = g_tables[i].t; const u32 n = g_tables[i].n;
        u32 lo = 0, hi = n;
        while (lo < hi) {
            u32 m = (lo + hi) / 2;
            if (t[m].va < target) lo = m + 1; else hi = m;
        }
        if (lo < n && t[lo].va == target) return t[lo].fn;
    }
    return nullptr;
}
#if !defined(X32_TEST)
int g_pres_chk = 0;
void (*g_pres_log)(u32, u32, const u32*, const Cpu&) = nullptr;   // set by the host with the flag
void (*g_slot_arm)(u32) = nullptr;                                 // [x32] slot_watch (slot_watch.cpp)
void pres_pre(u32 target, const Cpu& c) {   // the two functions that store into the ShipAi list; ecx = the ShipAi object
    if (g_slot_arm && (target == 0x009F0D20u || target == 0x009F0EA0u)) g_slot_arm(c.ecx);
}
void pres_chk(u32 site, u32 target, u32 b0, u32 p0, u32 s0, u32 d0, const Cpu& c) {
    if (c.ebx == b0 && c.ebp == p0 && c.esi == s0 && c.edi == d0) return;
    const u32 was[4] = { b0, p0, s0, d0 };
    if (g_pres_log) g_pres_log(site, target, was, c);
}
void call(Cpu& c, u32 target) {
    // return address already pushed by the caller (CALLD/CALLI); lifted functions pop it in RET
    if (g_pres_chk) {   // L 12/12 diagnosis: callee-saved registers across every CALLD / CALLI / TAILD
        pres_pre(target, c);
        const u32 site = m32(c.esp), b0 = c.ebx, p0 = c.ebp, s0 = c.esi, d0 = c.edi;   // read the site first: x32_ext reuses its slot
        if (Fn f = find(target)) f(c); else if (g_ext) g_ext(c, target); else std::abort();
        pres_chk(site, target, b0, p0, s0, d0, c);
        return;
    }
    if (Fn f = find(target)) { f(c); return; }
    if (g_ext) { g_ext(c, target); return; }
    std::abort();   // exe function without lift and no host handler
}
#endif
bool reserve() {
#if defined(_M_IX86)
    return true;
#else
    if (g_base) return true;
    g_base = (u8*)VirtualAlloc(nullptr, 0x100010000ull, MEM_RESERVE, PAGE_NOACCESS);
    return g_base != nullptr;
#endif
}
}
