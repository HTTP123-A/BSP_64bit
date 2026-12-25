// lua_sys_feature.cpp - ten per-tick functions of commandhelpers.lua / smartweapons.lua in C++, offered to the scripts as Ultra.<name>. [luasys] funcs= names the ones in use.
// A port that hits a Lua error returns its text; the script then runs its own version.
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <string>
#include "ultra.h"
#include "luabridge.h"
#include "lua_exe_adapter.h"
#include "lua_sys_ch.h"
#include "lua_sys_sw.h"
#include "lua_sys_auto.h"
#include "own/ships/radar_date.h"
#include "lua_sys_tick.h"   // TubeDoorTick/SubControl/StandardControl/MslObserveTick/JetAiTick (claude2 lua_smarttick, 08/12)
namespace ultra::luasys_exe {
namespace {
struct Stat { const char* name; long long calls, errs, ticks; };
Stat g_stat[10] = {{"SmokeV2Think"}, {"ReloadCueThink"}, {"LibertyBreakThink"}, {"CIWSControl"}, {"SmartAutoControl"},
                   {"TubeDoorTick"}, {"SubControl"}, {"StandardControl"}, {"MslObserveTick"}, {"JetAiTick"}};
LARGE_INTEGER g_freq, g_last;
int g_reportS = 20;

void Report() {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    if (g_reportS <= 0 || now.QuadPart - g_last.QuadPart < g_freq.QuadPart * g_reportS) return;
    g_last = now;
    for (const Stat& s : g_stat)
        if (s.calls)
            Log("LUASYS %-18s calls=%lld errs=%lld cpp=%.2f us/call", s.name, s.calls, s.errs,
                1e6 * static_cast<double>(s.ticks) / static_cast<double>(g_freq.QuadPart) / static_cast<double>(s.calls));
}

template <int I, int (*F)(ExeAdapt::S*)> int __fastcall Thunk(lua::State* L) {
    LARGE_INTEGER t0, t1;
    QueryPerformanceCounter(&t0);
    const int n = F(L);   // 1 result (the error text) when the port hit a Lua error; the shim re-raises it
    QueryPerformanceCounter(&t1);
    Stat& s = g_stat[I];
    ++s.calls;
    s.ticks += t1.QuadPart - t0.QuadPart;
    if (n) ++s.errs;
    Report();
    return n;
}

// Ultra.SurfaceRadarMost(Class.ID, unit name) -> the metres that this ship's surface radar reached at most on the day of the battle, 0 = it had none;
// nil = no limit, the range of its class holds ([realism] radar_date). For scripts that reckon with the radar of a class (smoke: lua_sys_ch.h SmokeV2RadarQ)
int __fastcall SurfaceRadarMost(lua::State* L) {
    const float most = radar_date::mostNow(static_cast<int>(lua::tonumber(L, 1)), lua::tolstring(L, 2, nullptr));
    if (most < radar_date::kNoLimit) lua::pushnumber(L, most);
    else lua::pushnil(L);
    return 1;
}

// COMP line (MOD\native\COMP_LINE.md, 09/12): reads the counters only (reporter thread / exit). calls = C++ calls;
// an error of a port hands that system to the Lua (stage shim luaUltraSysFallback) -> fallback = bad = errs.
// Lua-side fallbacks (no Ultra.<name>, UltraSysNative[name] = false) never reach the DLL: see "LUASYS fallback" in smartlog.
void Comp(CompStats& s) {
    long long calls = 0, errs = 0;
    for (const Stat& st : g_stat) { calls += st.calls; errs += st.errs; }
    s.calls = calls; s.fallback = errs; s.bad = errs; s.mode = "replace";
}
}  // namespace

void Install() {
    QueryPerformanceFrequency(&g_freq);
    QueryPerformanceCounter(&g_last);
    g_reportS = IniInt("luasys", "report_s", 20);
    char funcs[512] = {};
    IniString("luasys", "funcs", "SmokeV2Think,ReloadCueThink,LibertyBreakThink,CIWSControl,SmartAutoControl,TubeDoorTick,SubControl,StandardControl,MslObserveTick,JetAiTick", funcs, sizeof funcs);
    const std::string want = std::string(",") + funcs + ",";
    auto on = [&](const char* n) { return want.find(std::string(",") + n + ",") != std::string::npos; };
    int k = 0;
    if (on("SmokeV2Think")) { luab::Add("SmokeV2Think", &Thunk<0, &::luasys::SmokeV2Think<ExeAdapt>>); ++k; }
    if (on("ReloadCueThink")) { luab::Add("ReloadCueThink", &Thunk<1, &::luasys::ReloadCueThink<ExeAdapt>>); ++k; }
    if (on("LibertyBreakThink")) { luab::Add("LibertyBreakThink", &Thunk<2, &::luasys::LibertyBreakThink<ExeAdapt>>); ++k; }
    if (on("CIWSControl")) { luab::Add("CIWSControl", &Thunk<3, &::luasys::CIWSControl<ExeAdapt>>); ++k; }
    if (on("SmartAutoControl")) { luab::Add("SmartAutoControl", &Thunk<4, &::luasys::SmartAutoControl<ExeAdapt>>); ++k; }
    if (on("TubeDoorTick")) { luab::Add("TubeDoorTick", &Thunk<5, &::luasys::TubeDoorTick<ExeAdapt>>); ++k; }
    if (on("SubControl")) { luab::Add("SubControl", &Thunk<6, &::luasys::SubControl<ExeAdapt>>); ++k; }
    if (on("StandardControl")) { luab::Add("StandardControl", &Thunk<7, &::luasys::StandardControl<ExeAdapt>>); ++k; }
    if (on("MslObserveTick")) { luab::Add("MslObserveTick", &Thunk<8, &::luasys::MslObserveTick<ExeAdapt>>); ++k; }
    if (on("JetAiTick")) { luab::Add("JetAiTick", &Thunk<9, &::luasys::JetAiTick<ExeAdapt>>); ++k; }   // JETAI2: never tested in game; stage shim keeps Lua unless UltraSysNative.JetAiTick = true
    Log("luasys: %d C++ system function(s) registered as Ultra.* (%s)", k, funcs);
    luab::Add("SurfaceRadarMost", &SurfaceRadarMost);
    if (k) CompRegister("luasys", "replace", &Comp);
}
}  // namespace ultra::luasys_exe
