// mmodload_r64.cpp - B11 [mmodload] remote64=1 (logic-64, 09/12/2026): mmodlib parse + BuildExpect of a .mmod run on the
// 64-bit worker (include\lg_mmod64.h, ops 0x360/0x361). CHUA THU trong game.
// mmodload.cpp Ensure() calls Remote() with the bytes it read from its source (VFS / loose file); 0 = build locally as
// before (off, busy channel, no answer, file larger than half the request ring, x87 RC not nearest, NaN sphere).
// ini [mmodload]: remote64=0|1, remote64_budget_us=2000000 (wait for one file), remote64_req_mb=8, worker= (default
// bsp_logic64.exe next to the game exe).
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <windows.h>
#include "ultra.h"
#include "lg_client.h"
#include "lg_mmod64.h"
#include "mmodload_r64.h"
#include <cstring>
#include <vector>

namespace ultra::mmodload64 {
namespace {
lg::Client g_cl;
bool g_on, g_clOk;
SRWLOCK g_lock = SRWLOCK_INIT;
double g_budget = 2000000;
uint32_t g_tick, g_seq, g_maxBytes, g_ansMb = 4;
volatile LONG64 g_lastSum = -1;   // remote + local at the last printed report line (09/12: print only on change, force at exit)
int g_reportS = 30;
void Print(bool force);
DWORD WINAPI ReportLoop(void*) { for (;;) { Sleep(DWORD(g_reportS) * 1000); Print(false); } }
void Flush() { Print(true); }
volatile LONG64 g_remote, g_local, g_busy, g_noAns, g_tooBig, g_needLocal, g_malformed, g_cwSkip, g_usWorker;
}  // namespace

void Init() {
    g_on = IniInt("mmodload", "remote64", 0) != 0;
    if (!g_on) return;
    g_budget = double(IniInt("mmodload", "remote64_budget_us", 2000000));
    int reqMb = IniInt("mmodload", "remote64_req_mb", 8);
    if (reqMb < 1) reqMb = 1;
    if (reqMb > 32) reqMb = 32;
    g_maxBytes = (uint32_t(reqMb) << 20) / 2;
    char worker[MAX_PATH] = {};
    IniString("mmodload", "worker", "", worker, sizeof worker);
    if (!worker[0]) {
        GetModuleFileNameA(nullptr, worker, sizeof worker);
        if (char* s = strrchr(worker, '\\')) strcpy(s + 1, "bsp_logic64.exe");
    }
    // 09/12 (L): answer ring grows with the request ring (half of it, at least 4 MB): the worker answers MM_TOOBIG past half of
    // the answer ring, so remote64_req_mb=32 now really keeps files up to 16 MB remote.
    g_ansMb = uint32_t(reqMb / 2 > 4 ? reqMb / 2 : 4);
    g_cl.module = "mmod";   // S5: BSP.exe may serve this ring
    g_clOk = g_cl.Create(uint32_t(reqMb) << 20, g_ansMb << 20, worker, 0, true);
    if (!g_clOk && g_cl.h) g_clOk = true;   // mapping is there, worker late: Recover() retries, local until then
    Log("mmodload remote64: worker %s %s (request ring %d MB, files up to %u bytes, answer %u MB, budget %.0f us), ops 0x360/0x361",
        worker, g_clOk ? "started" : "NOT started (local parse only)", reqMb, g_maxBytes, g_ansMb, g_budget);
    g_reportS = IniInt("mmodload", "report_s", 30);
    if (g_reportS < 5) g_reportS = 5;
    if (HANDLE th = CreateThread(nullptr, 0, &ReportLoop, nullptr, 0, nullptr)) CloseHandle(th);   // every report_s, on change
    ultra::AddFlush(&Flush);   // and once at exit, with the per-reason counts
}

bool On() { return g_on && g_clOk; }

int Remote(const uint8_t* b, size_t n, uint16_t cw, const ::mmodload::Consts& c, ::mmodload::Expect& e) {
    if (!g_on) return 0;
    auto local = [](volatile LONG64* why) { if (why) InterlockedIncrement64(why); InterlockedIncrement64(&g_local); return 0; };
    if (!g_clOk) return local(&g_noAns);
    if ((cw >> 10) & 3) return local(&g_cwSkip);           // RC not nearest: the SSE port of SphereToBox would differ
    if (n > g_maxBytes) return local(&g_tooBig);
    if (!TryAcquireSRWLockExclusive(&g_lock)) return local(&g_busy);
    int ret = 0;
    std::vector<uint8_t> req(sizeof(lg::MmodReq) + n);
    lg::MmodReq q{};
    q.seq = ++g_seq; q.cw = cw; q.lo = c.lo; q.hi = c.hi; q.bytes = uint32_t(n);
    std::memcpy(req.data(), &q, sizeof q);
    if (n) std::memcpy(req.data() + sizeof q, b, n);
    g_cl.Drain([](const lg::LgRec*) {});   // late answers of timed-out calls: dropped
    ++g_tick;
    bool ok = g_cl.BeginTick(g_tick, 0.0) && g_cl.Post(lg::OP_MMOD_REQ, req.data(), uint32_t(req.size()), 1) && g_cl.EndTick() &&
              g_cl.WaitDone(g_tick, g_budget);
    lg::MmodExpHdr h{};
    bool got = false, parsed = false;
    if (ok) {
        g_cl.Drain([&](const lg::LgRec* r) {
            if (r->op != lg::OP_MMOD_EXP || r->tick != g_tick || got) return;
            got = true;
            parsed = lg::MmodParse(lg::Payload<uint8_t>(r), r->size - sizeof(lg::LgRec), h, e);
        });
        ok = got && g_cl.TickOk(g_tick) && h.seq == q.seq;
    }
    ReleaseSRWLockExclusive(&g_lock);
    if (!ok) return local(&g_noAns);
    if (!parsed) return local(&g_malformed);
    if (h.status == lg::MM_TOOBIG || h.status == lg::MM_BADREQ) return local(&g_tooBig);
    if (h.needLocal) return local(&g_needLocal);
    InterlockedIncrement64(&g_remote);
    InterlockedExchangeAdd64(&g_usWorker, LONG64(h.usParse));
    switch (h.status) {
        case lg::MM_OK: ret = 1; break;
        case lg::MM_NOTMMOD: ret = 2; break;
        case lg::MM_BUILD: ret = 3; break;
        default: ret = 4; break;
    }
    ultra::heapcheck::Check("mmodload");
    return ret;
}

void Counters(long long& remote, long long& local) { remote = g_remote; local = g_local; }

void Report() { Print(false); }

namespace {
void Print(bool force) {
    if (!g_on) return;
    const LONG64 sum = g_remote + g_local;
    const LONG64 last = g_lastSum;
    if (!force && sum == last) return;
    if (!force && InterlockedCompareExchange64(&g_lastSum, sum, last) != last) return;
    g_lastSum = sum;
    Log("mmodload remote64: %lld files by the 64-bit worker (parse %.1f ms), %lld locally (busy %lld, no answer %lld, too big %lld, "
        "NaN sphere %lld, RC not nearest %lld, malformed answer %lld); channel posted %u timeouts %u unhealthy %u ring-full %u launches %u "
        "bad ticks %u wait avg %.1f max %.1f us, worker pid %u",
        g_remote, g_usWorker / 1000.0, g_local, g_busy, g_noAns, g_tooBig, g_needLocal, g_cwSkip, g_malformed, g_cl.posted, g_cl.timeouts,
        g_cl.unhealthy, g_cl.ringFull, g_cl.launches, g_cl.badTicks, g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0, g_cl.maxWaitUs,
        g_cl.WorkerPid());
}
}  // namespace
}  // namespace ultra::mmodload64
