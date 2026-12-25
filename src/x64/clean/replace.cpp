#include "clean.h"
#include "rep_rules.h"
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <share.h>
#define NOMINMAX
#include <windows.h>
#include "call_check.h"
#include "frame_parts.h"
#include "../tests/argcount/argcheck.h"
namespace x32 {
void time_calls_install();                                                // time_calls.cpp
void count_calls_install();                                               // count_calls.cpp
void capture_calls_install();                                             // capture_calls.cpp (fault sim capture, off without boot\capture_calls.txt)
void ship_wake_install();                                                 // own/fx/ship_wake.cpp: wraps 0x4C40A0 (ship list for the wake), off unless [ship_wake] enabled=1
void ship_wake_none() {}
#pragma comment(linker, "/alternatename:?ship_wake_install@x32@@YAXXZ=?ship_wake_none@x32@@YAXXZ")   // a clean.lib without the module still links
void island_life_install();                                             // own/fx/birds.cpp: wraps 0x8687C0 / 0x84B6F0 (bursts that scatter the birds), with [island_life] birds=1
void island_life_none() {}
#pragma comment(linker, "/alternatename:?island_life_install@x32@@YAXXZ=?island_life_none@x32@@YAXXZ")   // a clean.lib without the module still links
void splash_foam_install();                                               // own/fx/splash_foam.cpp: wraps 0x4C40A0 (splash foam seeds of the update to the renderer)
void splash_foam_none() {}
#pragma comment(linker, "/alternatename:?splash_foam_install@x32@@YAXXZ=?splash_foam_none@x32@@YAXXZ")   // a clean.lib without the module still links
void hull_decals_install();                                               // own/fx/hull_decals.cpp: wraps 0x4C40A0 (hull damage decals to the renderer), off unless [damage_fx] hull_decals=1
void hull_decals_none() {}
#pragma comment(linker, "/alternatename:?hull_decals_install@x32@@YAXXZ=?hull_decals_none@x32@@YAXXZ")   // a clean.lib without the module still links
void night_light_install();                                               // own/fx/night_light.cpp: wraps 0x4C40A0 (star shells, searchlights, lights to the renderer), off unless [night] star_shells / searchlights
void night_light_none() {}
#pragma comment(linker, "/alternatename:?night_light_install@x32@@YAXXZ=?night_light_none@x32@@YAXXZ")   // a clean.lib without the module still links
void flags_install();                                                     // own/fx/flags.cpp: GPU flags (wraps 0x70AA70 / 0x70A710 / 0x70AC00), [flags] in replace.ini
void flags_none() {}
#pragma comment(linker, "/alternatename:?flags_install@x32@@YAXXZ=?flags_none@x32@@YAXXZ")
void missile_map_install();                                               // own/weapons/missiles/missile_map.cpp: wraps the map screen updates (missile symbols), with missile_flight
void missile_map_none() {}
#pragma comment(linker, "/alternatename:?missile_map_install@x32@@YAXXZ=?missile_map_none@x32@@YAXXZ")   // a clean.lib without the module still links
void aam_lock_install();                                                  // own/weapons/missiles/aam_lock.cpp: wraps the HUD of the plane (AAM lock), with missile_flight
void aam_lock_none() {}
#pragma comment(linker, "/alternatename:?aam_lock_install@x32@@YAXXZ=?aam_lock_none@x32@@YAXXZ")   // a clean.lib without the module still links
void hud_readouts_install();                                              // own/menu/hud_readouts.cpp: wraps the HUD of the submarine, plane and ship ([hud] readouts=1)
void hud_readouts_none() {}
#pragma comment(linker, "/alternatename:?hud_readouts_install@x32@@YAXXZ=?hud_readouts_none@x32@@YAXXZ")   // a clean.lib without the module still links
void bomb_sight_install();                                                // own/weapons/bomb_sight.cpp: the bomb sight of a level bomber ([bomb_sight] enabled=1)
void bomb_sight_none() {}
#pragma comment(linker, "/alternatename:?bomb_sight_install@x32@@YAXXZ=?bomb_sight_none@x32@@YAXXZ")   // a clean.lib without the module still links
void aa_layers_install();                                                 // own/weapons/aa/aa_layers.cpp: heavy AA guns list high planes up to their ceiling ([aa] layers=1)
void aa_layers_none() {}
#pragma comment(linker, "/alternatename:?aa_layers_install@x32@@YAXXZ=?aa_layers_none@x32@@YAXXZ")   // a clean.lib without the module still links
void ceilings_install();                                                  // own/planes/ceilings.cpp: the pilots use the heights of the plane's class
void ceilings_none() {}
#pragma comment(linker, "/alternatename:?ceilings_install@x32@@YAXXZ=?ceilings_none@x32@@YAXXZ")   // a clean.lib without the module still links
void bomb_dodge_install();                                                // own/ai/bomb_dodge.cpp: spread of bombs dropped from a height, ships that dodge them ([bomb_dodge])
void bomb_dodge_none() {}
#pragma comment(linker, "/alternatename:?bomb_dodge_install@x32@@YAXXZ=?bomb_dodge_none@x32@@YAXXZ")   // a clean.lib without the module still links
void aa_aids_install();                                                   // own/menu/aids/aa_aids.cpp: lead mark, labels, far marks and warning for the AA guns ([aa_aids])
void aa_aids_none() {}
#pragma comment(linker, "/alternatename:?aa_aids_install@x32@@YAXXZ=?aa_aids_none@x32@@YAXXZ")   // a clean.lib without the module still links
void airgroup_install();                                                  // own/planes/airgroup.cpp: carrier air group presets, rearm time ([airgroup] on=1)
void airgroup_none() {}
#pragma comment(linker, "/alternatename:?airgroup_install@x32@@YAXXZ=?airgroup_none@x32@@YAXXZ")   // a clean.lib without the module still links
void airgroup_panel_install();                                            // own/menu/airgroup_panel.cpp: the air group lines and keys of the Support Manager
void airgroup_panel_none() {}
#pragma comment(linker, "/alternatename:?airgroup_panel_install@x32@@YAXXZ=?airgroup_panel_none@x32@@YAXXZ")   // a clean.lib without the module still links
void support_double_click_install();                                      // own/menu/support_double_click.cpp: a left double click in the Support Manager = Enter
void support_double_click_none() {}
#pragma comment(linker, "/alternatename:?support_double_click_install@x32@@YAXXZ=?support_double_click_none@x32@@YAXXZ")   // a clean.lib without the module still links
void loadout_line_install();                                              // own/menu/loadout_line.cpp: what is in the weapon set under the cursor, on the Support Manager and the Power-up Manager
void loadout_line_none() {}
#pragma comment(linker, "/alternatename:?loadout_line_install@x32@@YAXXZ=?loadout_line_none@x32@@YAXXZ")   // a clean.lib without the module still links
void screenshot_key_install();                                            // own/menu/screenshot_key.cpp: the screenshot key (Print Screen), wraps Application_RunFrame ([screenshot] on=1)
void screenshot_key_none() {}
#pragma comment(linker, "/alternatename:?screenshot_key_install@x32@@YAXXZ=?screenshot_key_none@x32@@YAXXZ")   // a clean.lib without the module still links
void torpedo_sight_install();                                             // own/weapons/torpedo_sight.cpp: wraps 0x4C40A0 (who detects a torpedo), with [realism] torpedo_detect=1
void torpedo_sight_none() {}
#pragma comment(linker, "/alternatename:?torpedo_sight_install@x32@@YAXXZ=?torpedo_sight_none@x32@@YAXXZ")   // a clean.lib without the module still links
void ai_tactics_install();                                                // own/ai/tactics.cpp: threat-aware targets, stand-off, fleet merge / split ([aitactics], [fleet])
void ai_tactics_none() {}
#pragma comment(linker, "/alternatename:?ai_tactics_install@x32@@YAXXZ=?ai_tactics_none@x32@@YAXXZ")   // a clean.lib without the module still links
void deck_crew_install();                                                 // own/ships/deck_crew.cpp: wraps 0x497B80 / 0x480C60 (deck figures in peace and at battle stations, [crew] deck)
void deck_crew_none() {}
#pragma comment(linker, "/alternatename:?deck_crew_install@x32@@YAXXZ=?deck_crew_none@x32@@YAXXZ")   // a clean.lib without the module still links
void time_compression_install();                                          // own/script/time_compression.cpp: SetTimeCompression of the scripts (wraps 0x4C6E30, the frame time)
void time_compression_none() {}
#pragma comment(linker, "/alternatename:?time_compression_install@x32@@YAXXZ=?time_compression_none@x32@@YAXXZ")   // a clean.lib without the module still links
void lua_scan_install();                                                  // own/script/lua_scan.cpp: a test instrument (modules.json "instrument"), not in a release
void lua_scan_none() {}
#pragma comment(linker, "/alternatename:?lua_scan_install@x32@@YAXXZ=?lua_scan_none@x32@@YAXXZ")   // a clean.lib without the module still links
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
static const rep_rules::Switches& switches() {                         // rep_rules.h: the same rule in the Linux host
    static const auto all = [] { FILE* f = _fsopen("clean\\replace.ini", "r", 0x40); auto sw = rep_rules::read(f); if (f) fclose(f); return sw; }(); return all;
}
// A row that moved from a module of BSP_Source to our own C++ (modules.json "moved", written by port.py into the wrap of the old module) keeps the
// switch of the module it came from: a replace.ini that never heard of the new module runs it as before. Its own lines (ADDRESS:new, new) still win.
static std::map<u32, const char*>& came_from() { static std::map<u32, const char*> m; return m; }
void rep_came_from(u32 va, const char* module) { came_from()[va] = module; }
bool rep_switched_off(const char* module) { auto& sw = switches(); const auto i = sw.find(module); return i != sw.end() && i->second == 0; }   // "module=0" written in replace.ini (16/12: Install() of dll\\features follows it)
bool rep_on(const char* module, u32 va) {
    const auto from = va ? came_from().find(va) : came_from().end();
    return rep_rules::on(switches(), module, va, from != came_from().end() ? from->second : "");
}
// at a STOP: which of our functions are on the host stack, the innermost first. tests/boot/train.py reads this line and switches the first one off
extern void (*g_stop_note)(void** pc, u32 n);
static void stop_note(void** pc, u32 n) {
    std::string s; char b[200];
#if !defined(_WIN32)   // Linux boot: no x64 unwind table to find a function's start; the stop's host lines name the functions (dbghelp.h of the boot)
    (void)pc; (void)n; (void)b;
#else
    for (u32 i = 0; i < n; ++i) {
        DWORD64 base; auto* f = RtlLookupFunctionEntry((DWORD64)pc[i], &base, nullptr);
        while (f) { auto* u = (const BYTE*)(base + f->UnwindData); if (!(u[0] >> 3 & UNW_FLAG_CHAININFO)) break; f = (RUNTIME_FUNCTION*)(u + 4 + 2 * ((u[2] + 1) & ~1)); }   // a part of a split function: its head
        if (f) for (Rep* r = g_rep; r; r = r->next) if ((DWORD64)r->fn == base + f->BeginAddress && rep_on(r->module, r->va)) { snprintf(b, sizeof b, " %08X=%s/%s", r->va, r->module, r->name); s += b; break; }
    }
#endif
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
    // G64_ROWS_LIST=<file>: the address and module of every row that runs, as the Linux host's ROWS_LIST (clean/linux/boot/rows_check.py compares them)
    if (const char* p = getenv("G64_ROWS_LIST")) if (FILE* f = fopen(p, "w")) { for (auto& [va, r] : used) fprintf(f, "%08X %s\n", va, r->module); fclose(f); }
    std::string l; for (auto& [m, k] : per) l += m + " " + std::to_string(k) + "  ";
    if (on) glog("clean C++ on: %s", l.c_str());
    k3_check();                                                           // after every row and hook is in, before time/count wraps
    frame_parts_install();                                                // whose time a long frame was (the "hitch:" line)
    time_calls_install();
    count_calls_install();
    capture_calls_install();
    ship_wake_install();
    island_life_install();
    splash_foam_install();
    hull_decals_install();
    night_light_install();
    flags_install();
    missile_map_install();
    aam_lock_install();
    hud_readouts_install();
    bomb_sight_install();
    aa_layers_install();
    ceilings_install();
    bomb_dodge_install();
    aa_aids_install();
    airgroup_install();
    airgroup_panel_install();
    support_double_click_install();
    loadout_line_install();
    screenshot_key_install();
    torpedo_sight_install();
    deck_crew_install();
    ai_tactics_install();
    time_compression_install();
    lua_scan_install();
    glog("clean C++: %u functions on, %u off, %u refused, %u older versions not used", on, off, failed, older);
}
}
