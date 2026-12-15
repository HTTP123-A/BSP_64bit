// [flight] shadow=1 (test DLL, logic-64, sprint S0 08/12): PlaneDynamics_IntegrateStep 0x7D8470 runs as before; the
// C++ version (MOD\migrate\flight\harness\ref\bsp_phys_ref.cpp, bsp_integrate_7d8470, Unicorn PC24 0-10/50 000 diff)
// runs on a copy of the same inputs, the 52 fields (0x00..0xCF) are compared bit by bit. The game uses the exe's
// result only. FLIGHT lines in bsp_ultra.log every `log_every` calls (default 20 000) and at exit.
// 08/12 18:xx: laptop TRN3 gave 0/20 000 diffs, then 62 % at exit (max 2M ulp). Diagnosis added: counts per x87
// precision control of the calling thread (PC24/PC53/PC64) and per thread, and the first `dump` (default 512) calls
// with a difference (+ every 64th call without) go to bsp_flight_diff.bin next to the exe (FlightDumpRec, 0x310 B).
// Counters are under a lock (the integrator may run on the job threads too).
// 09/12 FLIGHT64 (logic-64): [flight] replace64=1 (with replace=1): the replace path asks the 64-bit worker
// (bsp_logic64.exe, op 0x263 include\lg_flight64.h, same bit-exact port built x64) in one synchronous round trip; a busy
// channel (another thread in it), a timeout or a worker that is down -> the DLL's own port (same bits), counted. Every
// check_every-th call also sends the state to the worker and compares its answer with the exe's (diff -> fallback).
#define _CRT_SECURE_NO_WARNINGS
#include "ultra.h"
#include "lg_client.h"
#include "lg_flight64.h"
#include <windows.h>
#include <intrin.h>
#include <cmath>
#include <cstdio>
#include <cstring>

extern "C" void bsp_integrate_7d8470(uint8_t* d, float dt, const float* M, const float* Minv);
extern "C" void bsp_integrate_7d8470_pc53(uint8_t* d, float dt, const float* M, const float* Minv);   // claude2 flight_pc53: game worker threads (CW 027F)

namespace ultra::flight {
namespace {
constexpr uintptr_t kIntegrate = 0x7D8470;
const uint8_t kOrig[5] = {0x83, 0xEC, 0x3C, 0x53, 0x55};   // sub esp,3Ch / push ebx / push ebp
using IntegrateFn = void(__thiscall*)(uint8_t*, float, const float*, const float*);
IntegrateFn g_orig;
uint8_t* g_tramp;
uint64_t g_calls, g_diffCalls, g_fieldDiff[52], g_signZero, g_nanIn;
uint32_t g_maxUlp;
int g_logEvery = 20000;
uint64_t g_pcCalls[4], g_pcDiff[4];
SRWLOCK g_lock = SRWLOCK_INIT;
struct ThreadStat { uint32_t tid; uint16_t cw; uint16_t _pad; uint64_t calls, diff; };
ThreadStat g_threads[32];
int g_nThreads;
#pragma pack(push, 4)
struct FlightDumpRec {   // 'FLD1', thread, FPCW, diff flag, MXCSR, call number, dt, M, Minv, state before, exe after, C++ after
    uint32_t magic, tid;
    uint16_t cw, diff;
    uint32_t mxcsr;
    uint64_t call;
    float dt;
    uint32_t _pad;
    float M[16], Minv[16];
    uint8_t pre[0xD0], exe[0xD0], ref[0xD0];
};
#pragma pack(pop)
static_assert(sizeof(FlightDumpRec) == 0x310, "FlightDumpRec");
FILE* g_dump;
int g_dumpLeft = 512;
uint32_t g_dumpOk;
bool g_replace;                  // [flight] replace=1, see IntegrateHook
int g_checkEvery = 64;
bool g_fallback = true;
volatile LONG g_replaceOff;      // set after a checked difference when fallback=1
volatile LONG64 g_seq;           // call counter for the check sampling (lock free)
uint64_t g_repCalls, g_repOtherPc;
// FLIGHT64
bool g_r64;
lg::Client g_cl;
bool g_clOk;
uint32_t g_tick;
double g_budget = 300;
SRWLOCK g_clLock = SRWLOCK_INIT;           // one caller in the channel at a time; others run the DLL port
volatile LONG64 g_r64Busy;
uint64_t g_r64Calls, g_r64Local, g_r64NoAns, g_r64Checked, g_r64Diff, g_r64CheckNoAns;
// one round trip: q -> worker -> out (false = no usable answer; nothing written)
bool Remote(const lg::FlightExactIn& q, lg::FlightExactOut& out) {
    if (!g_clOk) return false;
    if (!TryAcquireSRWLockExclusive(&g_clLock)) { InterlockedIncrement64(&g_r64Busy); return false; }
    g_cl.Drain([](const lg::LgRec*) {});   // late answers of timed-out calls: dropped
    ++g_tick;
    bool ok = g_cl.BeginTick(g_tick, 0.0) && g_cl.Post(lg::OP_FLIGHT_EXACT_IN, &q, sizeof q, 1) && g_cl.EndTick() &&
              g_cl.WaitDone(g_tick, g_budget);
    if (ok) {
        bool got = false;
        g_cl.Drain([&](const lg::LgRec* r) {
            if (r->op == lg::OP_FLIGHT_EXACT_OUT && r->tick == g_tick && r->count == 1) { out = *lg::Payload<lg::FlightExactOut>(r); got = true; }
        });
        ok = got && g_cl.TickOk(g_tick) && out.key == q.key && out.pc == q.pc;
    }
    ReleaseSRWLockExclusive(&g_clLock);
    return ok;
}
void MakeReq(lg::FlightExactIn& q, const uint8_t* self, int pc, float dt, const float* M, const float* Minv) {
    q.key = uint32_t(reinterpret_cast<uintptr_t>(self));
    q.pc = uint32_t(pc);
    q.dt = dt;
    std::memcpy(q.M, M, 48);
    std::memcpy(q.Minv, Minv, 48);
    std::memcpy(q.state, self, 0xD0);
}

uint32_t Ulp(uint32_t a, uint32_t b) {
    auto key = [](uint32_t x) -> int64_t { return (x & 0x80000000u) ? -int64_t(x & 0x7FFFFFFFu) : int64_t(x); };
    const int64_t d = key(a) - key(b);
    return uint32_t(d < 0 ? -d : d);
}
void Summary(const char* why) {
    char top[160] = "";
    int n = 0;
    for (int i = 0; i < 52 && n < 8; ++i)
        if (g_fieldDiff[i]) std::snprintf(top + strlen(top), sizeof top - strlen(top), " %02X:%llu", i * 4, g_fieldDiff[i]), ++n;
    Log("FLIGHT integrate shadow %s: %llu calls, %llu with a difference (%.4f %%), signed-zero only %llu, NaN/inf input %llu, max %u ulp; fields%s",
        why, g_calls, g_diffCalls, g_calls ? 100.0 * g_diffCalls / g_calls : 0.0, g_signZero, g_nanIn, g_maxUlp, top[0] ? top : " none");
    if (g_replace)
        Log("FLIGHT replace %s: %llu calls by C++ only, %llu checked (shadow), %llu on other FPCW (exe), %s", why, g_repCalls, g_calls,
            g_repOtherPc, g_replaceOff ? "FELL BACK to exe after a difference" : "no fallback");
    if (g_r64)
        Log("FLIGHT64 %s: %llu calls by the 64-bit worker, %llu by the DLL port (busy %lld, no answer %llu); checked %llu vs exe, "
            "diff %llu, no answer %llu; channel posted %u, timeouts %u, busy %u, unhealthy %u, ring-full %u, launches %u, bad ticks %u, "
            "wait avg %.1f max %.1f us; worker pid %u",
            why, g_r64Calls, g_r64Local, g_r64Busy, g_r64NoAns, g_r64Checked, g_r64Diff, g_r64CheckNoAns, g_cl.posted, g_cl.timeouts,
            g_cl.busy, g_cl.unhealthy, g_cl.ringFull, g_cl.launches, g_cl.badTicks, g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0,
            g_cl.maxWaitUs, g_cl.WorkerPid());
    static const char* kPc[4] = {"PC24", "PC?1", "PC53", "PC64"};
    for (int i = 0; i < 4; ++i)
        if (g_pcCalls[i]) Log("FLIGHT integrate shadow %s %s: %llu calls, %llu with a difference", why, kPc[i], g_pcCalls[i], g_pcDiff[i]);
    for (int i = 0; i < g_nThreads; ++i)
        Log("FLIGHT integrate shadow %s thread %u (fpcw %04X at first call): %llu calls, %llu with a difference", why, g_threads[i].tid,
            g_threads[i].cw, g_threads[i].calls, g_threads[i].diff);
}
// [flight] replace=1 (needs shadow=1, which gates Install in main.cpp): the C++ integrator writes the result, the exe's
// 0x7D8470 body runs only on every `check_every`-th call (default 64, 0 = never) as the shadow check above. A check with
// a difference, or a thread whose FPCW is not PC24/PC53, sends that call (and, with fallback=1 default, every later
// call) back to the exe. 08/12 22:50, CHUA THU in game. (globals g_replace.. are above Summary)
void ShadowCall(uint8_t* self, float dt, const float* M, const float* Minv);
void __fastcall IntegrateHook(uint8_t* self, void*, float dt, const float* M, const float* Minv) {
    if (g_replace && !g_replaceOff) {
        unsigned short cw;
        __asm fnstcw cw
        const int pc = (cw >> 8) & 3;
        const LONG64 n = InterlockedIncrement64(&g_seq);
        const bool check = g_checkEvery > 0 && (n % g_checkEvery) == 1 % g_checkEvery;
        if ((pc == 0 || pc == 2) && g_r64) {
            lg::FlightExactIn q;
            lg::FlightExactOut w;
            MakeReq(q, self, pc, dt, M, Minv);
            if (check) {   // worker answer vs the exe's result on the same input (the exe's result stays in the game)
                const bool got = Remote(q, w);
                ShadowCall(self, dt, M, Minv);
                AcquireSRWLockExclusive(&g_lock);
                if (!got) ++g_r64CheckNoAns;
                else {
                    ++g_r64Checked;
                    if (std::memcmp(w.state, self, 0xD0) != 0) {
                        ++g_r64Diff;
                        if (g_fallback && !g_replaceOff) {
                            InterlockedExchange(&g_replaceOff, 1);
                            Log("FLIGHT64: checked call %llu (pc %d): worker answer differs from the exe, back to the exe for the rest of the run",
                                g_r64Checked, pc);
                        }
                    }
                }
                ReleaseSRWLockExclusive(&g_lock);
                return;
            }
            const bool got = Remote(q, w);
            if (got) std::memcpy(self, w.state, 0xD0);
            else {
                lg::FlightExactOut l;
                lg::FlightExactStep(q, l);
                std::memcpy(self, l.state, 0xD0);
            }
            AcquireSRWLockExclusive(&g_lock);
            ++g_repCalls;
            ++g_pcCalls[pc];
            if (got) ++g_r64Calls; else { ++g_r64Local; if (g_clOk) ++g_r64NoAns; }
            ReleaseSRWLockExclusive(&g_lock);
            return;
        }
        if ((pc == 0 || pc == 2) && !check) {
            alignas(16) uint8_t buf[0x100];
            float m[16], mi[16];
            std::memcpy(buf, self, 0xD0);
            std::memcpy(m, M, sizeof m);
            std::memcpy(mi, Minv, sizeof mi);
            if (pc == 2) bsp_integrate_7d8470_pc53(buf, dt, m, mi); else bsp_integrate_7d8470(buf, dt, m, mi);
            std::memcpy(self, buf, 0xD0);
            AcquireSRWLockExclusive(&g_lock);
            ++g_repCalls;
            ++g_pcCalls[pc];
            ReleaseSRWLockExclusive(&g_lock);
            return;
        }
        if (pc != 0 && pc != 2) { AcquireSRWLockExclusive(&g_lock); ++g_repOtherPc; ReleaseSRWLockExclusive(&g_lock); }
    }
    ShadowCall(self, dt, M, Minv);
}
void ShadowCall(uint8_t* self, float dt, const float* M, const float* Minv) {
    alignas(16) uint8_t copy[0x100];
    uint8_t pre[0xD0];
    float m[16], mi[16];
    std::memcpy(copy, self, 0xD0);
    std::memcpy(pre, self, 0xD0);
    std::memcpy(m, M, sizeof m);
    std::memcpy(mi, Minv, sizeof mi);
    unsigned short cw;
    __asm fnstcw cw
    const uint32_t mxcsr = _mm_getcsr();
    g_orig(self, dt, M, Minv);
    bool nan = !std::isfinite(dt);
    for (int i = 0; i < 16 && !nan; ++i) nan = !std::isfinite(m[i]) || !std::isfinite(mi[i]);
    for (int off = 0; off < 0xD0 && !nan; off += 4)
        if (off != 0xA4 && off != 0xC4) { float f; std::memcpy(&f, copy + off, 4); nan = !std::isfinite(f); }
    if (((cw >> 8) & 3) == 2) bsp_integrate_7d8470_pc53(copy, dt, m, mi); else bsp_integrate_7d8470(copy, dt, m, mi);
    AcquireSRWLockExclusive(&g_lock);
    ++g_calls;
    bool diff = false, onlyZero = true;
    for (int i = 0; i < 52; ++i) {
        uint32_t a, b;
        std::memcpy(&a, self + 4 * i, 4);
        std::memcpy(&b, copy + 4 * i, 4);
        if (a == b) continue;
        diff = true;
        ++g_fieldDiff[i];
        if (((a | b) & 0x7FFFFFFFu) != 0) onlyZero = false;
        const uint32_t u = Ulp(a, b);
        if (u > g_maxUlp && u < 0x7F800000u) g_maxUlp = u;
    }
    if (diff) { ++g_diffCalls; if (onlyZero) ++g_signZero; if (nan) ++g_nanIn; }
    if (diff && g_replace && g_fallback && !g_replaceOff) {
        InterlockedExchange(&g_replaceOff, 1);
        Log("FLIGHT replace: checked call %llu (fpcw %04X) differs, back to the exe for the rest of the run", g_calls, cw);
    }
    const int pc = (cw >> 8) & 3;
    ++g_pcCalls[pc];
    g_pcDiff[pc] += diff;
    const uint32_t tid = GetCurrentThreadId();
    int t = 0;
    while (t < g_nThreads && g_threads[t].tid != tid) ++t;
    if (t == g_nThreads && t < 32) { g_threads[t] = ThreadStat{tid, cw, 0, 0, 0}; ++g_nThreads; }
    if (t < g_nThreads) { ++g_threads[t].calls; g_threads[t].diff += diff; }
    if (g_dump && g_dumpLeft > 0 && (diff || (g_dumpOk < 64 * 512 && (g_dumpOk++ & 63) == 0))) {
        static FlightDumpRec r;
        r.magic = 0x31444C46; r.tid = tid; r.cw = cw; r.diff = uint16_t(diff); r.mxcsr = mxcsr; r.call = g_calls; r.dt = dt; r._pad = 0;
        std::memcpy(r.M, m, sizeof m);
        std::memcpy(r.Minv, mi, sizeof mi);
        std::memcpy(r.pre, pre, 0xD0);
        std::memcpy(r.exe, self, 0xD0);
        std::memcpy(r.ref, copy, 0xD0);
        std::fwrite(&r, sizeof r, 1, g_dump);
        if (diff && --g_dumpLeft == 0) { std::fclose(g_dump); g_dump = nullptr; }
    }
    if (g_logEvery > 0 && g_calls % uint64_t(g_logEvery) == 0) Summary("summary");
    ReleaseSRWLockExclusive(&g_lock);
}
void __cdecl AtExit() {
    AcquireSRWLockExclusive(&g_lock);
    Summary("exit");
    if (g_dump) { std::fclose(g_dump); g_dump = nullptr; }
    ReleaseSRWLockExclusive(&g_lock);
    if (g_r64 && g_clOk) { AcquireSRWLockExclusive(&g_clLock); g_cl.Stop(); g_clOk = false; ReleaseSRWLockExclusive(&g_clLock); }
}
}  // namespace

// COMP line (MOD\native\COMP_LINE.md, 09/12): counters only. shadow: compared / differences. replace: C++ calls (+ checked),
// fallback = other FPCW to the exe. replace64: worker calls, fallback = DLL port (busy / no answer), bad = checked diffs.
void Comp(CompStats& s) {
    if (g_r64) { s.calls = LONG64(g_r64Calls); s.fallback = LONG64(g_r64Local); s.bad = LONG64(g_r64Diff); s.mode = g_replaceOff ? "off" : "remote64"; }
    else if (g_replace) { s.calls = LONG64(g_repCalls + g_calls); s.fallback = LONG64(g_repOtherPc); s.bad = LONG64(g_diffCalls); s.mode = g_replaceOff ? "off" : "replace"; }
    else { s.calls = LONG64(g_calls); s.bad = LONG64(g_diffCalls); s.mode = "shadow"; }
}
void Install() {
    g_logEvery = IniInt("flight", "log_every", 20000);
    g_dumpLeft = IniInt("flight", "dump", 512);
    g_replace = IniInt("flight", "replace", 0) != 0;
    g_checkEvery = IniInt("flight", "check_every", 64);
    g_fallback = IniInt("flight", "fallback", 1) != 0;
    g_r64 = g_replace && IniInt("flight", "replace64", 0) != 0;
    if (g_r64) {
        g_budget = double(IniInt("flight", "budget_us", 300));
        const int spin = IniInt("flight", "spin_us", 200);
        char worker[MAX_PATH] = {};
        IniString("flight", "worker", "", worker, sizeof worker);
        if (!worker[0]) {
            GetModuleFileNameA(nullptr, worker, sizeof worker);
            if (char* s = strrchr(worker, '\\')) strcpy(s + 1, "bsp_logic64.exe");
        }
        g_cl.module = "flightexact";   // S5: BSP.exe may serve this ring
        g_clOk = g_cl.Create(1u << 16, 1u << 16, worker, unsigned(spin < 0 ? 0 : spin));
        if (!g_clOk && g_cl.h) g_clOk = true;   // mapping is there, worker late: Recover() retries, DLL port until then
        Log("FLIGHT64: worker %s %s (rings 2 x 64 KB, spin %d us, budget %.0f us), op 0x263: 0x7D8470 replace runs on the 64-bit worker",
            worker, g_clOk ? "started" : "NOT started (DLL port only)", spin, g_budget);
    }
    if (g_dumpLeft > 0) g_dump = std::fopen("bsp_flight_diff.bin", "wb");
    g_tramp = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!g_tramp) return;
    std::memcpy(g_tramp, kOrig, 5);
    g_tramp[5] = 0xE9;
    *reinterpret_cast<int32_t*>(g_tramp + 6) = int32_t(kIntegrate + 5 - uintptr_t(g_tramp + 10));
    g_orig = reinterpret_cast<IntegrateFn>(g_tramp);
    if (!HookJmp("FLIGHT integrate shadow", kIntegrate, kOrig, 5, reinterpret_cast<const void*>(&IntegrateHook))) return;
    RegisterCalls(nullptr, kIntegrate, "FLIGHT integrate shadow", nullptr, [](unsigned long long& n) -> bool {
        if (!TryAcquireSRWLockShared(&g_lock)) return false;
        n = g_repCalls + g_calls;
        ReleaseSRWLockShared(&g_lock);
        return true;
    });
    atexit(&AtExit);
    CompRegister("flight", g_r64 ? "remote64" : g_replace ? "replace" : "shadow", &Comp);
    if (g_replace)
        Log("FLIGHT: PlaneDynamics_IntegrateStep 0x7D8470 REPLACE on (C++ result used, exe checked every %d calls, fallback %d); dump %d",
            g_checkEvery, int(g_fallback), g_dump ? g_dumpLeft : 0);
    else
        Log("FLIGHT: PlaneDynamics_IntegrateStep 0x7D8470 shadow on (C++ bsp_integrate_7d8470 on a copy, exe result used); dump %d",
            g_dump ? g_dumpLeft : 0);
}
}  // namespace ultra::flight
