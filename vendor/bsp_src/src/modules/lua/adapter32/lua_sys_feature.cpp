// B4 lua-cpp (08/12): Ultra.SmokeV2Think / ReloadCueThink / LibertyBreakThink / CIWSControl / SmartAutoControl (+ the luaSmartTick
// systems TubeDoorTick / SubControl / StandardControl / MslObserveTick / JetAiTick) = the C++ ports of the
// commandhelpers.lua / smartweapons.lua per-tick systems, on the game's own Lua state (ExeAdapt, x87 PC24 arithmetic).
// Offline proof: test\sys_diff.cpp (real Lua 5.1.5 x87 PC24 vs C++, 0 mismatches, mutations caught).
// CHƯA THỬ in game. For native-logic to merge (session L): add this file to the DLL, call
//   if (ultra::IniInt("luasys", "enabled", 0)) ultra::luasys_exe::Install();   before luab::Install()
// The Lua side switches per function with a stage shim (scripts stay untouched otherwise), e.g.
//   if Ultra and Ultra.CIWSControl then luaCIWSControl = function(now) local e = Ultra.CIWSControl(now) if e then error(e, 0) end end end
// [luasys] funcs=SmokeV2Think,ReloadCueThink,LibertyBreakThink,CIWSControl,SmartAutoControl,TubeDoorTick,SubControl,StandardControl,MslObserveTick,JetAiTick (which ones get registered), report_s=20.
// LUASYS64 (09/12, CHƯA THỬ in game): [luasys] remote64=1 -> the registered ports run in the 64-bit worker
// (bsp_logic64.exe, ops 0x380..0x383 of migrate\lua\sys64\luasys64_ring.h, worker side sys64\win\luasys64_ops.cpp): the
// game thread answers the worker's reads / Lua calls on this lua_State (luasys64::Server). Busy channel, nested entry or
// no answer to START (worker without the ops, not started) -> the same C++ here (counted "local"). A session broken after
// its first answer cannot be redone (Lua calls already happened): counted "broken", that tick of that system is lost.
//   remote64_funcs=<list, default = funcs> bfs_bytes=0 spin_us=200 budget_first_us=2000 budget_us=50000 worker=<path>
// Offline: sys64\build_sys64.ps1 -Test (x86 Lua x87 PC24 vs the x64 worker over the real ring, the 8 replace suites).
// Build (native-logic): include dirs migrate\lua\sys64 + migrate\logic64\include + migrate\logic64\adapter32.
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
#include "lua_sys_tick.h"   // TubeDoorTick/SubControl/StandardControl/MslObserveTick/JetAiTick (claude2 lua_smarttick, 08/12)
#include "lg_client.h"      // LUASYS64 (09/12)
#include "luasys64_ring.h"
// LsRun picks the late wait / breaker hold with requires-expressions: make sure they hold for the real client
static_assert(lg::LsHasWaitLate<lg::Client>::value && lg::LsHasBreaker<lg::Client>::value, "lg::Client: WaitLate / breaker");

namespace ultra::luasys_exe {
namespace {
struct Stat { const char* name; long long calls, errs, ticks; };
Stat g_stat[10] = {{"SmokeV2Think"}, {"ReloadCueThink"}, {"LibertyBreakThink"}, {"CIWSControl"}, {"SmartAutoControl"},
                   {"TubeDoorTick"}, {"SubControl"}, {"StandardControl"}, {"MslObserveTick"}, {"JetAiTick"}};
LARGE_INTEGER g_freq, g_last;
int g_reportS = 20;

// ---- LUASYS64: the ports in the 64-bit worker
struct RStat { volatile LONG64 remote, local, busy, nested, notStarted, broken; };
RStat g_rs[10];
bool g_remoteOn[10];
lg::Client g_cl;
bool g_clOk, g_compOn64;
uint32_t g_tick;
lg::LsStats g_lst;
luasys64::Learn g_learn[10];
size_t g_bfs = 0;
double g_budget1 = 2000, g_budget = 50000;
SRWLOCK g_chan = SRWLOCK_INIT;
volatile DWORD g_holder;

int Remote(int i, int (*f)(ExeAdapt::S*), lua::State* L) {
    RStat& r = g_rs[i];
    if (!g_clOk || !TryAcquireSRWLockExclusive(&g_chan)) {
        InterlockedIncrement64(g_holder == GetCurrentThreadId() ? &r.nested : &r.busy);
        InterlockedIncrement64(&r.local);
        return f(L);
    }
    g_holder = GetCurrentThreadId();
    int n = 0;
    const int rc = lg::LsRun<ExeAdapt>(g_cl, g_tick, g_lst, static_cast<uint32_t>(i), L, &g_learn[i], g_bfs, &n, g_budget1, g_budget);
    g_holder = 0;
    static uint64_t s_slowSeen = 0;   // under g_chan: one line per WaitLate over 100 ms (DX11 review 11/12)
    if (g_lst.lateSlow != s_slowSeen) {
        s_slowSeen = g_lst.lateSlow;
        Log("LUASYS64 slow late answer: tick %u sys %u (%s) %.0f us (%s), total %llu", g_lst.lastSlowTick, g_lst.lastSlowSys,
            g_lst.lastSlowSys < 10 ? g_stat[g_lst.lastSlowSys].name : "?", g_lst.lastSlowUs, rc == 2 ? "session broken" : "kept",
            static_cast<unsigned long long>(g_lst.lateSlow));
    }
    ReleaseSRWLockExclusive(&g_chan);
    if (rc == 0) { InterlockedIncrement64(&r.remote); return n; }
    if (rc == 2) { InterlockedIncrement64(&r.broken); return 0; }
    InterlockedIncrement64(&r.notStarted);
    InterlockedIncrement64(&r.local);
    return f(L);
}
void Report64() {
    LONG64 rem = 0, loc = 0, busy = 0, nested = 0, ns = 0, br = 0;
    for (const RStat& r : g_rs) { rem += r.remote; loc += r.local; busy += r.busy; nested += r.nested; ns += r.notStarted; br += r.broken; }
    Log("LUASYS64 %lld sessions run by the 64-bit worker, %lld in the DLL (busy %lld, nested %lld, no answer %lld), broken %lld; "
        "round trips %llu (%.1f per session), %.1f KB out / %.1f KB in per session, server errors %llu; channel timeouts %u, "
        "unhealthy %u, launches %u, bad ticks %u, wait avg %.1f max %.1f us; late answers %llu (waits %u, max %.0f us); worker pid %u",
        rem, loc, busy, nested, ns, br, g_lst.trips, rem ? double(g_lst.trips) / double(rem) : 0.0,
        rem ? g_lst.bytesOut / 1024.0 / double(rem) : 0.0, rem ? g_lst.bytesIn / 1024.0 / double(rem) : 0.0, g_lst.serverErrors,
        g_cl.timeouts, g_cl.unhealthy, g_cl.launches, g_cl.badTicks, g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0, g_cl.maxWaitUs, g_lst.lateAnswers, g_cl.lateWaits, g_cl.lateMaxUs,
        g_cl.WorkerPid());
}
// COMP luasys64: calls = sessions the worker ran, fallback = run here (busy / nested / no answer), bad = broken + server errors
void Comp64(CompStats& s) {
    for (const RStat& r : g_rs) { s.calls += r.remote; s.fallback += r.local; s.bad += r.broken; }
    s.bad += static_cast<long long>(g_lst.serverErrors);
    s.mode = g_compOn64 ? "remote64" : "off";
}
void __cdecl AtExit64() {
    bool own = false;
    for (int i = 0; i < 100 && !(own = TryAcquireSRWLockExclusive(&g_chan)); ++i) Sleep(1);
    Report64();
    if (own) {
        if (g_clOk) { g_cl.Stop(); g_clOk = false; }
        ReleaseSRWLockExclusive(&g_chan);
    }
}

void Report() {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    if (g_reportS <= 0 || now.QuadPart - g_last.QuadPart < g_freq.QuadPart * g_reportS) return;
    g_last = now;
    for (const Stat& s : g_stat)
        if (s.calls)
            Log("LUASYS %-18s calls=%lld errs=%lld cpp=%.2f us/call", s.name, s.calls, s.errs,
                1e6 * static_cast<double>(s.ticks) / static_cast<double>(g_freq.QuadPart) / static_cast<double>(s.calls));
    if (g_compOn64) Report64();
}

template <int I, int (*F)(ExeAdapt::S*)> int __fastcall Thunk(lua::State* L) {
    LARGE_INTEGER t0, t1;
    QueryPerformanceCounter(&t0);
    const int n = g_remoteOn[I] ? Remote(I, F, L) : F(L);   // 1 result (the error text) when the port hit a Lua error; the shim re-raises it
    QueryPerformanceCounter(&t1);
    Stat& s = g_stat[I];
    ++s.calls;
    s.ticks += t1.QuadPart - t0.QuadPart;
    if (n) ++s.errs;
    Report();
    return n;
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
    if (k) CompRegister("luasys", "replace", &Comp);
    if (k && IniInt("luasys", "remote64", 0)) {
        char rf[512] = {};
        IniString("luasys", "remote64_funcs", funcs, rf, sizeof rf);
        const std::string rwant = std::string(",") + rf + ",";
        static const char* const kN[10] = {"SmokeV2Think", "ReloadCueThink", "LibertyBreakThink", "CIWSControl", "SmartAutoControl",
                                           "TubeDoorTick", "SubControl", "StandardControl", "MslObserveTick", "JetAiTick"};
        int nr = 0;
        for (int i = 0; i < 10; ++i) {
            g_remoteOn[i] = on(kN[i]) && rwant.find(std::string(",") + kN[i] + ",") != std::string::npos;
            nr += g_remoteOn[i] ? 1 : 0;
        }
        g_bfs = static_cast<size_t>(IniInt("luasys", "bfs_bytes", 0));
        g_budget1 = double(IniInt("luasys", "budget_first_us", 2000));
        g_budget = double(IniInt("luasys", "budget_us", 50000));
        g_lst.testLateEvery = static_cast<uint32_t>(IniInt("luasys", "test_late_every", 0));   // TEST ONLY, default 0
        if (g_lst.testLateEvery) Log("LUASYS64 TEST: test_late_every=%u (every Nth RESUME waits with a 1 us budget)", g_lst.testLateEvery);
        const int spin = IniInt("luasys", "spin_us", 200);
        char worker[MAX_PATH] = {};
        IniString("luasys", "worker", "", worker, sizeof worker);
        if (!worker[0]) {
            GetModuleFileNameA(nullptr, worker, sizeof worker);
            if (char* sl = strrchr(worker, '\\')) strcpy(sl + 1, "bsp_logic64.exe");
        }
        g_cl.module = "luasys";   // S5: BSP.exe may serve this ring
        g_clOk = g_cl.Create(1u << 22, 1u << 22, worker, unsigned(spin < 0 ? 0 : spin));
        if (!g_clOk && g_cl.h) g_clOk = true;   // mapping is there, worker late: Recover() retries, DLL C++ until then
        g_compOn64 = g_clOk;
        atexit(&AtExit64);
        Log("LUASYS64: %d system(s) run by the 64-bit worker %s %s (rings 2 x 4 MB, spin %d us, budget first %.0f / %.0f us, bfs %u B), ops 0x380..0x383",
            nr, worker, g_clOk ? "started" : "NOT started (DLL C++ only)", spin, g_budget1, g_budget, unsigned(g_bfs));
        CompRegister("luasys64", "remote64", &Comp64);
    }
}
}  // namespace ultra::luasys_exe
