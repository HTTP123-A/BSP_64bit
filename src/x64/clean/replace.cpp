#include "clean.h"
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <share.h>
#define NOMINMAX
#include <windows.h>
#include "call_check.h"
#include "../tests/argcount/argcheck.h"
namespace x32 {
void time_calls_install();                                                // time_calls.cpp
void count_calls_install();                                               // count_calls.cpp
void capture_calls_install();                                             // capture_calls.cpp (fault sim capture, off without boot\capture_calls.txt)
void ship_wake_install();                                                 // own/fx/ship_wake.cpp: wraps 0x4C40A0 (ship list for the wake), off unless [ship_wake] enabled=1
void ship_wake_none() {}
#pragma comment(linker, "/alternatename:?ship_wake_install@x32@@YAXXZ=?ship_wake_none@x32@@YAXXZ")   // a clean.lib without the module still links
void missile_map_install();                                               // own/weapons/missiles/missile_map.cpp: wraps the map screen updates (missile symbols), with missile_flight
void missile_map_none() {}
#pragma comment(linker, "/alternatename:?missile_map_install@x32@@YAXXZ=?missile_map_none@x32@@YAXXZ")   // a clean.lib without the module still links
void aam_lock_install();                                                  // own/weapons/missiles/aam_lock.cpp: wraps the HUD of the plane (AAM lock), with missile_flight
void aam_lock_none() {}
#pragma comment(linker, "/alternatename:?aam_lock_install@x32@@YAXXZ=?aam_lock_none@x32@@YAXXZ")   // a clean.lib without the module still links
void k3_check();                                                         // own/shared/k3_direct.cpp (k3/k3gen.py): K3_BYPASS lines for direct C++ -> C++ calls
void k3_none() {}
#pragma comment(linker, "/alternatename:?k3_check@x32@@YAXXZ=?k3_none@x32@@YAXXZ")   // a clean.lib without the module still links
void hooks_to_table();                                                    // ultra_x64.cpp: runs the Install() functions of dll\features and registers what they hook
static Rep* g_rep;                                                        // newest first
Rep::Rep(u32 v, const char* m, const char* n, Fn f) : va(v), module(m), name(n), fn(f), next(g_rep) { g_rep = this; }
static std::vector<Rep*>& own() { static std::vector<Rep*> v; return v; }
bool rep_own(Rep* r) { own().push_back(r); return true; }
Rep* rep_list() { return g_rep; }
bool rep_has(u32 va) { for (Rep* r = g_rep; r; r = r->next) if (r->va == va) return true; return false; }
static const std::map<std::string, int>& switches() {
    static const auto all = [] { std::map<std::string, int> sw; if (FILE* f = _fsopen("clean\\replace.ini", "r", 0x40)) { char l[200], k[100]; int v; while (fgets(l, sizeof l, f)) if (l[0] != ';' && sscanf_s(l, " %99[^= ] = %d", k, 100u, &v) == 2) sw[k] = v; fclose(f); } return sw; }(); return all;
}
// A row that moved from a module of BSP_Source to our own C++ (modules.json "moved", written by port.py into the wrap of the old module) keeps the
// switch of the module it came from: a replace.ini that never heard of the new module runs it as before. Its own lines (ADDRESS:new, new) still win.
static std::map<u32, const char*>& came_from() { static std::map<u32, const char*> m; return m; }
void rep_came_from(u32 va, const char* module) { came_from()[va] = module; }
bool rep_switched_off(const char* module) { auto& sw = switches(); const auto i = sw.find(module); return i != sw.end() && i->second == 0; }   // "module=0" written in replace.ini (16/12: Install() of dll\\features follows it)
bool rep_on(const char* module, u32 va) {
    char h[16], one[100], old[100]; snprintf(h, sizeof h, "%08X", va); snprintf(one, sizeof one, "%s:%s", h, module); auto& sw = switches();
    const auto from = va ? came_from().find(va) : came_from().end();
    const char* before = from != came_from().end() ? from->second : "";
    snprintf(old, sizeof old, "%s:%s", h, before);
    // "00B156C0:render_scene=0": two texts for one address, only the one of this module is meant
    for (const char* k : {va ? (const char*)one : "", va ? (const char*)h : "", module, *before ? (const char*)old : "", before, "all"}) if (*k) if (auto i = sw.find(k); i != sw.end()) return i->second != 0;
    return false;                                                         // no line, or no replace.ini at all: the translated function
}
// at a STOP: which of our functions are on the host stack, the innermost first. tests/boot/train.py reads this line and switches the first one off
extern void (*g_stop_note)(void** pc, u32 n);
static void stop_note(void** pc, u32 n) {
    std::string s; char b[200];
    for (u32 i = 0; i < n; ++i) {
        DWORD64 base; auto* f = RtlLookupFunctionEntry((DWORD64)pc[i], &base, nullptr);
        while (f) { auto* u = (const BYTE*)(base + f->UnwindData); if (!(u[0] >> 3 & UNW_FLAG_CHAININFO)) break; f = (RUNTIME_FUNCTION*)(u + 4 + 2 * ((u[2] + 1) & ~1)); }   // a part of a split function: its head
        if (f) for (Rep* r = g_rep; r; r = r->next) if ((DWORD64)r->fn == base + f->BeginAddress && rep_on(r->module, r->va)) { snprintf(b, sizeof b, " %08X=%s/%s", r->va, r->module, r->name); s += b; break; }
    }
    glog("  clean:%s", s.empty() ? " none" : s.c_str());
}
void replace_install() {
    g_stop_note = stop_note;
    if (const auto i = switches().find("argcheck"); i != switches().end() && i->second) {      // its own line only, not all=1
        argcheck::line = [](const char* s) { glog("%.*s", (int)strcspn(s, "\n"), s); };
        call_check = [](unsigned target, unsigned ecx, int words) { if (!spare_word_is_known(target, words)) argcheck::test(target, ecx, words); };
        glog("argcheck on");
    }
    hooks_to_table();
    std::map<std::string, u32> per;                                       // module -> functions on
    u32 on = 0, off = 0, older = 0, failed = 0; std::map<u32, int> seen;   // address -> 1 rows are off, 2 one is set
    const auto take = [&](Rep* r) {
        int& s = seen[r->va];
        if (s == 2) { ++older; return; }
        if (!rep_on(r->module, r->va)) { s = 1; return; }
        if (!core_fn(r->va)) { s = 1; ++failed; glog("clean C++: %08X %s (%s): the translation has no function there", r->va, r->name, r->module); return; }
        s = 2; set_fn(r->va, r->fn, r->name) ? ++on : ++failed; ++per[r->module];
    };
    std::set<Rep*> first(own().begin(), own().end());
    std::map<u32, Rep*> used;                                             // B10.11: which row runs where two or more are on (pinned in replace.ini by ADDR:module=0)
    const auto pick = [&](Rep* r) { const bool was = seen[r->va] == 2; take(r); if (!was && seen[r->va] == 2) used[r->va] = r; };
    for (Rep* r : own()) pick(r);
    for (Rep* r = g_rep; r; r = r->next) if (!first.count(r)) pick(r);     // newest first
    {   std::map<u32, std::vector<Rep*>> lost;
        for (Rep* r = g_rep; r; r = r->next) if (auto u = used.find(r->va); u != used.end() && u->second != r && rep_on(r->module, r->va)) lost[r->va].push_back(r);
        u32 twice_own = 0;
        for (auto& [va, v] : lost) { const Rep* u = used[va]; std::string t; int own_on = first.count(const_cast<Rep*>(u)) ? 1 : 0;
            for (Rep* r : v) { t += std::string(" | not used ") + r->module + "/" + r->name + (first.count(r) ? " (own)" : ""); own_on += first.count(r) ? 1 : 0; }
            if (own_on > 1) ++twice_own;
            glog("clean C++ twice: %08X used %s/%s%s%s", va, u->module, u->name, first.count(const_cast<Rep*>(u)) ? " (own)" : "", t.c_str()); }
        glog("clean C++: %u addresses with more than one row on, %u of them with two own rows on", (u32)lost.size(), twice_own);
    }
    for (auto& [va, s] : seen) off += s == 1;
    std::string l; for (auto& [m, k] : per) l += m + " " + std::to_string(k) + "  ";
    if (on) glog("clean C++ on: %s", l.c_str());
    k3_check();                                                           // after every row and hook is in, before time/count wraps
    time_calls_install();
    count_calls_install();
    capture_calls_install();
    ship_wake_install();
    missile_map_install();
    aam_lock_install();
    glog("clean C++: %u functions on, %u off, %u refused, %u older versions not used", on, off, failed, older);
}
}
