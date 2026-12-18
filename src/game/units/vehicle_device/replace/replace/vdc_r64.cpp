// vdc_r64.cpp - B10 [vdclass] replace=1 remote64=1 (logic-64, 09/12/2026): vdr::BuildPlan on the 64-bit worker
// (MOD\migrate\logic64\include\lg_vdc64.h, ops 0x364/0x365). CHUA THU trong game.
// vdclass_replace.cpp asks Plan() first; false = plan locally as before (off, busy, no answer, malformed answer).
// ini [vdclass]: remote64=0|1, remote64_budget_us=20000, worker= (default bsp_logic64.exe next to the game exe).
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <windows.h>
#include "ultra.h"
#include "lg_client.h"
#include "lg_vdc64.h"
#include "vdc_r64.h"
#include <cstring>
#include <vector>

namespace ultra::vdc64 {
namespace {
lg::Client g_cl;
bool g_on, g_clOk;
SRWLOCK g_lock = SRWLOCK_INIT;
double g_budget = 20000;
uint32_t g_tick, g_seq;
volatile LONG64 g_remote, g_local, g_busy, g_noAns, g_malformed, g_usWorker;
}  // namespace

void Init() {
    g_on = IniInt("vdclass", "remote64", 0) != 0;
    if (!g_on) return;
    g_budget = double(IniInt("vdclass", "remote64_budget_us", 20000));
    char worker[MAX_PATH] = {};
    IniString("vdclass", "worker", "", worker, sizeof worker);
    if (!worker[0]) {
        GetModuleFileNameA(nullptr, worker, sizeof worker);
        if (char* s = strrchr(worker, '\\')) strcpy(s + 1, "bsp_logic64.exe");
    }
    g_cl.module = "vdc";   // S5: BSP.exe may serve this ring
    g_clOk = g_cl.Create(1u << 20, 1u << 20, worker, 0, false);
    if (!g_clOk && g_cl.h) g_clOk = true;   // mapping is there, worker late: Recover() retries, local until then
    Log("vdclass remote64: worker %s %s (rings 2 x 1 MB, budget %.0f us), ops 0x364/0x365: vdr::BuildPlan on the 64-bit worker",
        worker, g_clOk ? "started" : "NOT started (local planner only)", g_budget);
}

bool On() { return g_on && g_clOk; }

bool Plan(const std::vector<uint8_t>& row, int32_t id, bool retain, bool pc24, int& verdict, std::string& why, std::vector<uint8_t>& plan) {
    if (!g_on) return false;
    auto local = [](volatile LONG64* c) { InterlockedIncrement64(c); InterlockedIncrement64(&g_local); return false; };
    if (!g_clOk) return local(&g_noAns);
    if (row.size() > (512u << 10)) return local(&g_malformed);
    if (!TryAcquireSRWLockExclusive(&g_lock)) return local(&g_busy);
    std::vector<uint8_t> req(sizeof(lg::VdcReq) + row.size());
    lg::VdcReq q{};
    q.seq = ++g_seq; q.id = id; q.retain = retain ? 1 : 0; q.pc24 = pc24 ? 1 : 0; q.rowLen = uint32_t(row.size());
    std::memcpy(req.data(), &q, sizeof q);
    if (!row.empty()) std::memcpy(req.data() + sizeof q, row.data(), row.size());
    g_cl.Drain([](const lg::LgRec*) {});
    ++g_tick;
    bool ok = g_cl.BeginTick(g_tick, 0.0) && g_cl.Post(lg::OP_VDC_REQ, req.data(), uint32_t(req.size()), 1) && g_cl.EndTick() &&
              g_cl.WaitDone(g_tick, g_budget);
    bool got = false, good = false;
    lg::VdcPlanHdr h{};
    if (ok) {
        g_cl.Drain([&](const lg::LgRec* r) {
            if (r->op != lg::OP_VDC_PLAN || r->tick != g_tick || got) return;
            got = true;
            const size_t n = r->size - sizeof(lg::LgRec);
            const uint8_t* d = lg::Payload<uint8_t>(r);
            if (n < sizeof h) return;
            std::memcpy(&h, d, sizeof h);
            if (uint64_t(sizeof h) + h.whyLen + h.planLen > n) return;
            why.assign(reinterpret_cast<const char*>(d + sizeof h), h.whyLen);
            plan.assign(d + sizeof h + h.whyLen, d + sizeof h + h.whyLen + h.planLen);
            good = true;
        });
        ok = got && g_cl.TickOk(g_tick) && h.seq == q.seq;
    }
    ReleaseSRWLockExclusive(&g_lock);
    if (!ok) return local(&g_noAns);
    if (!good || h.verdict > lg::VDC_FALLBACK) return local(&g_malformed);   // exception / bad request: plan locally
    verdict = int(h.verdict);
    InterlockedIncrement64(&g_remote);
    InterlockedExchangeAdd64(&g_usWorker, LONG64(h.us));
    return true;
}

void Counters(long long& remote, long long& local) { remote = g_remote; local = g_local; }

void Report() {
    if (!g_on) return;
    Log("vdclass remote64: %lld plans by the 64-bit worker (planner %.1f ms), %lld locally (busy %lld, no answer %lld, malformed %lld); "
        "channel posted %u timeouts %u unhealthy %u ring-full %u launches %u bad ticks %u wait avg %.1f max %.1f us, worker pid %u",
        g_remote, g_usWorker / 1000.0, g_local, g_busy, g_noAns, g_malformed, g_cl.posted, g_cl.timeouts, g_cl.unhealthy, g_cl.ringFull,
        g_cl.launches, g_cl.badTicks, g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0, g_cl.maxWaitUs, g_cl.WorkerPid());
}
}  // namespace ultra::vdc64
