// dcall_install.cpp - [direct_calls] (claude2 direct_calls_1312, 13/12/2026). CHUA THU trong game.
// Converted function -> converted function without the detour over the exe (modules/x32common/include/dcall.h).
// Runs AFTER every installer (main.cpp): each module adds its rows, dcall_build keeps only the VAs whose entry bytes are our
// E9 to that row's stub / C entry (hooked, not excluded / refused / inner_patch / owned by another module / keep thunk).
//   [direct_calls]
//   enabled=0        1 = build the table (default 0: nothing changes, every env takes the old way)
//   modules=all      callee modules registered: all, or a list of names (below), e.g. modules=rest_lift2,render_rest
//   callers=all      env families that may call directly: all, or a list of the same names
//   body=1           0 = no DC_BODY rows (machine-lifted callees go through their lh_ helper: DC_LIFT, no gain)
//   <name>=0         drop one module from both lists (e.g. effect=0)
// Log: "dcall: <n> direct targets" + one line per module; at exit nothing (statistics: dcall_hits[] per caller family).
#include "../ultra.h"
#include "../../modules/x32common/include/dcall.h"
#include "../../modules/x32common/include/dcall_body.h"   // dcall_esp_bad, dcall_body_calls
#include <cstring>
#include <cctype>
#include <cstdio>

extern "C" {
void __cdecl rr32_dcall_register();  void __cdecl rl32_dcall_register();   void __cdecl r232_dcall_register();
void __cdecl rl332_dcall_register(); void __cdecl fx32_dcall_register();   void __cdecl ma32_dcall_register();
void __cdecl ac32_dcall_register();  void __cdecl fu32_dcall_register();   void __cdecl ll32_dcall_register();
void __cdecl ba32_dcall_register();  void __cdecl dp32_dcall_register();   void __cdecl nl32_dcall_register();
void __cdecl camport_dcall_register(); void __cdecl mg32_dcall_register(); void __cdecl appc32_dcall_register();
void __cdecl slod32_dcall_register(); void __cdecl gw32_dcall_register();  void __cdecl wgeo32_dcall_register();
void __cdecl ue32_dcall_register();  void __cdecl vfsa32_dcall_register(); void __cdecl scd32_dcall_register();
void __cdecl weapon32_dcall_register(); void __cdecl guns32_dcall_register(); void __cdecl aup32_dcall_register();
void __cdecl pcore32_dcall_register(); void __cdecl phy32_dcall_register(); void __cdecl rc32_dcall_register();
}

namespace ultra::dcallinst {
namespace {
const char* const kNames[dcall::M_COUNT] = {
    "render_rest", "rest_lift", "rest_lift2", "rest_lift3", "effect", "model_anim", "camera_input", "physics_port",
    "math_geom", "app_core", "scene_lod", "fxcam64", "render_core", "world_geo", "game_world", "weapon", "ui_menu",
    "vfs_asset", "unit_entity", "app_core_lift", "frontend_ui_lift", "lua_lift", "bot_ai_lift", "dyn_physics_lift",
    "scene_data", "guns", "mission_rules", "platform_core", "audio_port", "net_lift", "hard_lift"};
static_assert(sizeof(kNames) / sizeof(kNames[0]) == dcall::M_COUNT, "one ini name per module id");

unsigned long ParseList(const char* key) {
    char buf[512];
    IniString("direct_calls", key, "all", buf, sizeof buf);
    if (!_stricmp(buf, "all") || !buf[0]) return (1ul << dcall::M_COUNT) - 1ul;
    unsigned long m = 0;
    for (char* p = buf; *p;) {
        while (*p == ',' || *p == ' ' || *p == '\t') ++p;
        char* q = p;
        while (*q && *q != ',' && *q != ' ' && *q != '\t') ++q;
        const char c = *q; *q = 0;
        for (int i = 0; i < dcall::M_COUNT; ++i) if (*p && !_stricmp(p, kNames[i])) m |= 1ul << i;
        *q = c; p = q;
    }
    return m;
}

// DX11 13/12: one line with every component report (exit, crash, summary). esp_bad must be 0; refused = took the old way (unhooked since, argument count, deep stack).
void Report(CompStats& c) {
    long long hits = 0;
    char by[900]; int n = 0; by[0] = 0;
    for (int i = 0; i < dcall::M_COUNT; ++i) {
        const unsigned long h = (unsigned long)dcall_hits[i];   // 32 bits: wraps after about 30 min of a big battle (statistics)
        hits += h;
        if (h && n < (int)sizeof by - 48) n += snprintf(by + n, sizeof by - n, " %s=%lu", kNames[i], h);
    }
    c.calls = hits; c.fallback = dcall_refused; c.bad = dcall_esp_bad;
    Log("BSPCHECK dcall_on=%ld dcall_hits=%lld dcall_body_calls=%lu dcall_refused=%ld dcall_esp_bad=%ld", dcall_on, hits, (unsigned long)dcall_body_calls, dcall_refused, dcall_esp_bad);
    if (n) Log("dcall hits by caller:%s", by);
}
}  // namespace

void Install() {
    if (!IniInt("direct_calls", "enabled", 0)) return;
    unsigned long mods = ParseList("modules"), callers = ParseList("callers");
    for (int i = 0; i < dcall::M_COUNT; ++i)
        if (!IniInt("direct_calls", kNames[i], 1)) { mods &= ~(1ul << i); callers &= ~(1ul << i); }
    // lift modules (machine-lifted: DC_LIFT rows), then hand ports (DC_ENTRY rows)
    rr32_dcall_register(); rl32_dcall_register(); r232_dcall_register(); rl332_dcall_register(); fx32_dcall_register();
    ma32_dcall_register(); ac32_dcall_register(); fu32_dcall_register(); ll32_dcall_register(); ba32_dcall_register();
    dp32_dcall_register(); nl32_dcall_register();
    camport_dcall_register(); mg32_dcall_register(); appc32_dcall_register(); slod32_dcall_register(); gw32_dcall_register();
    wgeo32_dcall_register(); ue32_dcall_register(); vfsa32_dcall_register(); scd32_dcall_register(); weapon32_dcall_register();
    guns32_dcall_register(); aup32_dcall_register(); pcore32_dcall_register(); phy32_dcall_register(); rc32_dcall_register();
    dcall_use_body = IniInt("direct_calls", "body", 1) ? 1 : 0;
    const int n = dcall_build(mods, callers);
    CompRegister("direct_calls", "replace", &Report);
    Log("dcall: %d direct targets, %d of them DC_BODY (modules %08lX, callers %08lX) - [direct_calls] enabled=1, CHUA THU", n,
        dcall_count_body(), mods, callers);
    for (int i = 0; i < dcall::M_COUNT; ++i) {
        const int k = dcall_count(i);
        if (k) Log("dcall:   %-16s %4d", kNames[i], k);
    }
}
}  // namespace ultra::dcallinst
