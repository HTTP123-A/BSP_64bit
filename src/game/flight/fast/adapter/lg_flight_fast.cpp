// [flight] fast=1 / fast_batch64=1 (claude2 fast_flight 09/12/2026, for native-logic to merge; CHUA THU trong game).
// Hooks PlaneDynamics_IntegrateStep 0x7D8470 (same 5 bytes as lg_flight.cpp: the two are exclusive, this one stays off
// while [flight] shadow=1).
//   fast=1         the game uses the fast C++ step (ff_integrate_1, flight_fast.h: float kernel, PC24 bits on every
//                  thread, no FPCW test). Every `fast_check_every`-th call (default 64, 0 = never) the exe's body runs
//                  too and the two results are judged by lg::FlightCompareState (FAST_MODE_TOLERANCE.md). A discrete
//                  difference (flags 0xA4 / 0xC4), or with fast_strict=1 also a value outside the rule, sends every
//                  later call back to the exe (fast_fallback=1, default).
//   fast_batch64=1 every call of a tick (state before, dt, M, Minv, the result the game kept) is gathered; when a plane
//                  comes back (new tick) the batch goes to the LOGIC64 worker as OP_FLIGHT_STEP_IN records
//                  (lg_flight_batch.h, ops 0x260..), the worker runs all planes in one AoSoA AVX2 pass, its answers
//                  are drained on later ticks and judged against what the game kept. Shadow only: the game never
//                  waits for or uses the worker. The worker must register the module (fast\BUILD.md).
//   fast_log_every=2000 batches between FLIGHTFAST log lines; worker=<path> (default bsp_logic64.exe next to the exe).
// Needs: flight_fast.cpp + ff_avx2.cpp (/arch:AVX2) + include paths fast\include, fast\lg, logic64\include,
// logic64\adapter32. See fast\BUILD.md.
#define _CRT_SECURE_NO_WARNINGS
#include "ultra.h"
#include "lg_client.h"
#include "lg_flight_batch.h"
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <map>
#include <vector>

namespace ultra::flightfast {
namespace {
constexpr uintptr_t kIntegrate = 0x7D8470;
const uint8_t kOrig[5] = {0x83, 0xEC, 0x3C, 0x53, 0x55};   // sub esp,3Ch / push ebx / push ebp (as lg_flight.cpp)
using IntegrateFn = void(__thiscall*)(uint8_t*, float, const float*, const float*);
IntegrateFn g_orig;
uint8_t* g_tramp;
bool g_fast, g_batch, g_strict, g_fallback = true;
int g_checkEvery = 64, g_logEvery = 2000;
volatile LONG g_off;
volatile LONG64 g_seq;
SRWLOCK g_lock = SRWLOCK_INIT;
volatile LONG64 g_fastCalls, g_exeCalls;   // hot path: interlocked, no lock
uint64_t g_checked, g_check[4];
// batch64
lg::Client g_cl;
bool g_clOk;
uint32_t g_tick;
lg::FlightBatchCollector g_col;
struct Pending { std::vector<lg::FlightBatchCollector::Mine> mine; size_t next = 0; };
std::map<uint32_t, Pending> g_pending;
uint64_t g_bTicks, g_bPlanes, g_bAnswered, g_bCmp[4], g_bLost, g_bNotPosted;

void Summary(const char* why) {
    if (g_fast)
        Log("FLIGHTFAST %s: fast %llu calls, exe %llu; checked %llu: same bits %llu, within rule %llu, outside %llu, discrete %llu; %s", why,
            (unsigned long long)g_fastCalls, (unsigned long long)g_exeCalls, g_checked, g_check[0], g_check[1], g_check[2], g_check[3], g_off ? "FELL BACK to the exe" : "no fallback");
    if (g_batch)
        Log("FLIGHTFAST batch64 %s: %llu ticks, %llu planes posted, %llu answered: same bits %llu, within rule %llu, outside %llu, discrete %llu; "
            "ticks not posted %llu, answers lost %llu; worker pid %u launches %u timeouts %u busy %u ring-full %u bad ticks %u", why, g_bTicks,
            g_bPlanes, g_bAnswered, g_bCmp[0], g_bCmp[1], g_bCmp[2], g_bCmp[3], g_bNotPosted, g_bLost, g_cl.WorkerPid(), g_cl.launches,
            g_cl.timeouts, g_cl.busy, g_cl.ringFull, g_cl.badTicks);
}
void Drain() {   // under g_lock
    g_cl.Drain([](const lg::LgRec* r) {
        if (r->op != lg::OP_FLIGHT_STEP_OUT) return;
        auto it = g_pending.find(r->tick);
        if (it == g_pending.end()) return;
        Pending& p = it->second;
        const lg::FlightPlaneOut* o = lg::Payload<lg::FlightPlaneOut>(r);
        for (uint32_t i = 0; i < r->count && p.next < p.mine.size(); ++i, ++p.next) {
            const auto& m = p.mine[p.next];
            float M[16] = {}, Mi[16] = {};
            std::memcpy(M, m.M, 48); std::memcpy(Mi, m.Minv, 48);
            ++g_bAnswered;
            ++g_bCmp[o[i].key == m.key ? lg::FlightCompareState(m.pre, m.dt, M, Mi, o[i].state, m.post) : 3];
        }
        if (p.next >= p.mine.size()) g_pending.erase(it);
    });
    while (!g_pending.empty() && g_pending.begin()->first + 16 < g_tick) {   // no answer within 16 ticks: lost
        g_bLost += g_pending.begin()->second.mine.size() - g_pending.begin()->second.next;
        g_pending.erase(g_pending.begin());
    }
}
void Flush() {   // under g_lock: the gathered calls = one tick
    if (!g_clOk) { g_col.Clear(); return; }
    Drain();
    if (g_col.in.empty()) return;
    ++g_tick;
    ++g_bTicks;
    bool ok = g_cl.BeginTick(g_tick, 0.0);
    ok = ok && g_col.PostAll([](uint16_t op, const void* d, uint32_t b, uint32_t c) { return g_cl.Post(op, d, b, c) != nullptr; });
    ok = ok && g_cl.EndTick();
    if (ok) { g_bPlanes += g_col.in.size(); g_pending[g_tick].mine = std::move(g_col.mine); }
    else g_bNotPosted += 1;
    g_col.Clear();
    if (g_logEvery > 0 && g_bTicks % uint64_t(g_logEvery) == 0) Summary("summary");
}

__declspec(thread) bool t_exeBody;   // ExeBody: this thread wants the exe's own step (its precision follows the thread; ff_integrate_1 is always PC24)
void __fastcall IntegrateHook(uint8_t* self, void*, float dt, const float* M, const float* Minv) {
    if (t_exeBody) { g_orig(self, dt, M, Minv); return; }
    alignas(16) uint8_t pre[0x100];
    std::memcpy(pre, self, 0xD0);
    bool done = false;
    if (g_fast && !g_off) {
        const LONG64 n = InterlockedIncrement64(&g_seq);
        if (g_checkEvery > 0 && n % g_checkEvery == 0) {
            alignas(16) uint8_t mine[0x100];
            std::memcpy(mine, pre, 0xD0);
            ff_integrate_1(mine, dt, M, Minv);
            g_orig(self, dt, M, Minv);   // the exe's result stays in the game on a checked call
            const int v = lg::FlightCompareState(pre, dt, M, Minv, mine, self);
            AcquireSRWLockExclusive(&g_lock);
            ++g_checked; ++g_check[v]; InterlockedIncrement64(&g_exeCalls);
            if ((v == 3 || (v == 2 && g_strict)) && g_fallback && !g_off) {
                InterlockedExchange(&g_off, 1);
                Log("FLIGHTFAST: checked call %llu: fast %s the exe, back to the exe for the rest of the run", g_checked,
                    v == 3 ? "has a discrete difference (flags) from" : "is outside the tolerance rule of");
            }
            ReleaseSRWLockExclusive(&g_lock);
        } else {
            ff_integrate_1(self, dt, M, Minv);
            InterlockedIncrement64(&g_fastCalls);
        }
        done = true;
    }
    if (!done) {
        g_orig(self, dt, M, Minv);
        if (g_fast) InterlockedIncrement64(&g_exeCalls);
    }
    if (g_batch) {
        const uint32_t key = uint32_t(reinterpret_cast<uintptr_t>(self));
        AcquireSRWLockExclusive(&g_lock);
        if (g_col.Has(key) || g_col.in.size() >= 2048) Flush();
        g_col.Add(key, pre, dt, M, Minv, self);
        ReleaseSRWLockExclusive(&g_lock);
    }
}
void __cdecl AtExit() {
    AcquireSRWLockExclusive(&g_lock);
    if (g_batch && g_clOk) {
        Flush();
        g_cl.WaitDone(g_tick, 200000);
        Drain();
    }
    Summary("exit");
    ReleaseSRWLockExclusive(&g_lock);
    if (g_batch) g_cl.Stop();
}
}  // namespace

// COMP line (MOD\native\COMP_LINE.md, 09/12): counters only. calls = fast + checked (or batch64 answers), fallback = exe
// calls that were not checks, bad = outside the tolerance rule or a discrete difference (fast checks + batch64).
void Comp(CompStats& s) {
    s.calls = LONG64(g_fastCalls) + LONG64(g_checked) + LONG64(g_bAnswered);
    s.fallback = LONG64(g_exeCalls) - LONG64(g_checked);
    s.bad = LONG64(g_check[2] + g_check[3] + g_bCmp[2] + g_bCmp[3]);
    s.mode = g_off ? "off" : "fast";
}

void ExeBody(bool on) { t_exeBody = on; }

void Install() {
    static_assert(sizeof(void*) == 4, "game side");
    g_fast = IniInt("flight", "fast", 0) != 0;
    g_batch = IniInt("flight", "fast_batch64", 0) != 0;
    if (!g_fast && !g_batch) return;
    if (IniInt("flight", "shadow", 0)) {
        Log("FLIGHTFAST: NOT installed: [flight] shadow=1 holds the 0x7D8470 hook (lg_flight.cpp); turn one of them off");
        return;
    }
    g_checkEvery = IniInt("flight", "fast_check_every", 64);
    g_fallback = IniInt("flight", "fast_fallback", 1) != 0;
    g_strict = IniInt("flight", "fast_strict", 0) != 0;
    g_logEvery = IniInt("flight", "fast_log_every", 2000);
    if (g_batch) {
        char worker[MAX_PATH] = {};
        IniString("flight", "worker", "", worker, sizeof worker);
        if (!worker[0]) {
            GetModuleFileNameA(nullptr, worker, sizeof worker);
            if (char* s = strrchr(worker, '\\')) strcpy(s + 1, "bsp_logic64.exe");
        }
        g_cl.module = "flightbatch";   // S5: BSP.exe may serve this ring
        g_clOk = g_cl.Create(1u << 20, 1u << 20, worker, 0, true);
        if (!g_clOk && g_cl.h) g_clOk = true;   // mapping is there, worker late: Recover() retries
        Log("FLIGHTFAST batch64: worker %s %s (rings 2 x 1 MB)", worker, g_clOk ? "started" : "NOT started (batch off)");
    }
    g_tramp = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!g_tramp) return;
    std::memcpy(g_tramp, kOrig, 5);
    g_tramp[5] = 0xE9;
    *reinterpret_cast<int32_t*>(g_tramp + 6) = int32_t(kIntegrate + 5 - uintptr_t(g_tramp + 10));
    g_orig = reinterpret_cast<IntegrateFn>(g_tramp);
    if (!HookJmp("FLIGHTFAST integrate", kIntegrate, kOrig, 5, reinterpret_cast<const void*>(&IntegrateHook))) return;
    RegisterCalls(nullptr, kIntegrate, "FLIGHTFAST integrate", nullptr, [](unsigned long long& n) -> bool {
        if (!g_fast) return false;
        n = InterlockedCompareExchange64(&g_fastCalls, 0, 0) + InterlockedCompareExchange64(&g_exeCalls, 0, 0);
        return true;
    });
    atexit(&AtExit);
    CompRegister("flight", "fast", &Comp);
    Log("FLIGHTFAST: 0x7D8470 hooked: fast %d (check every %d, fallback %d, strict %d), batch64 %d; ISA %s", int(g_fast), g_checkEvery,
        int(g_fallback), int(g_strict), int(g_batch), ff_best_isa() == FF_ISA_AVX2 ? "AVX2" : "SSE2");
}
}  // namespace ultra::flightfast
