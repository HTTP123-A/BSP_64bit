// dt64_client.cpp - DATA64 shared LOGIC64 client (claude2 b10_b13_bit64, 09/12/2026). CHUA THU trong game.
// See dt64_client.h. Uses MOD\migrate\logic64\adapter32\lg_client.h unchanged.
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "ultra.h"
#include "lg_client.h"
#include "dt64_client.h"

#include <cstring>
#include <string>

namespace ultra::dt64 {
namespace {
SRWLOCK g_lk = SRWLOCK_INIT;
lg::Client* g_cl;          // created on the first call (load time), never destroyed (kill-on-close job ends the worker)
bool g_tried, g_ok;
uint32_t g_tick;
volatile long g_seq, g_calls, g_answered, g_noWorker, g_busy, g_ringFull, g_timeouts;
double g_maxWait;

bool Ensure() {
    if (g_tried) return g_ok;
    g_tried = true;
    char exe[MAX_PATH], buf[MAX_PATH];
    GetModuleFileNameA(nullptr, exe, sizeof exe);
    std::string dir = exe;
    dir = dir.substr(0, dir.find_last_of("\\/"));
    IniString("dt64", "worker", "", buf, sizeof buf);
    std::string w = buf[0] ? std::string(buf) : dir + "\\bsp_logic64.exe";
    if (w.size() > 1 && w[1] != ':' && w[0] != '\\') w = dir + "\\" + w;
    auto pow2 = [](int kb, int def) {
        if (kb < 64) kb = def;
        uint32_t b = 1;
        while (b < uint32_t(kb) * 1024u && b < (256u << 20)) b <<= 1;
        return b;
    };
    const uint32_t req = pow2(IniInt("dt64", "ring_kb", 1024), 1024), resp = pow2(IniInt("dt64", "resp_kb", 8192), 8192);
    g_cl = new lg::Client();
    g_cl->module = "dt64";   // S5: BSP.exe may serve this ring
    g_ok = g_cl->Create(req, resp, w.c_str(), unsigned(IniInt("dt64", "spin_us", 200)), false);
    Log("dt64: worker %s %s (request ring %u KB, answer ring %u KB, pid %u) (CHUA THU)", w.c_str(), g_ok ? "started" : "NOT started",
        req >> 10, resp >> 10, g_ok ? g_cl->WorkerPid() : 0u);
    return g_ok;
}
}  // namespace

uint32_t NextSeq() { return uint32_t(_InterlockedIncrement(&g_seq)); }

bool Call(uint16_t op, const Part* parts, int nparts, uint16_t respOp, uint32_t seq, double budgetUs, std::vector<uint8_t>* resp) {
    _InterlockedIncrement(&g_calls);
    AcquireSRWLockExclusive(&g_lk);
    bool ok = false;
    if (!Ensure() || !g_cl) {
        _InterlockedIncrement(&g_noWorker);
    } else {
        lg::Client& c = *g_cl;
        bool got = false;
        auto take = [&](const lg::LgRec* r) {
            if (r->op != respOp || r->size < sizeof(lg::LgRec) + 4) return;   // stale answers of a timed-out call: dropped
            const uint8_t* p = reinterpret_cast<const uint8_t*>(r + 1);
            uint32_t s;
            std::memcpy(&s, p, 4);
            if (s != seq) return;
            resp->assign(p, p + (r->size - sizeof(lg::LgRec)));
            got = true;
        };
        c.Drain(take);
        uint32_t total = 0;
        for (int i = 0; i < nparts; ++i) total += parts[i].n;
        const uint32_t t = ++g_tick;
        if (!c.BeginTick(t, 0.0)) {
            _InterlockedIncrement(&g_busy);
        } else {
            lg::LgRec* r = c.out.Reserve(op, total, t, 1);
            if (r) {
                uint8_t* p = reinterpret_cast<uint8_t*>(r + 1);
                for (int i = 0; i < nparts; ++i) { if (parts[i].n) std::memcpy(p, parts[i].p, parts[i].n); p += parts[i].n; }
            }
            if (!r || !c.EndTick()) {
                c.out.Abort();   // nothing of this tick was published
                _InterlockedIncrement(&g_ringFull);
            } else {
                const bool done = c.WaitDone(t, budgetUs);
                if (c.maxWaitUs > g_maxWait) g_maxWait = c.maxWaitUs;
                if (done) {
                    c.Drain(take);
                    ok = got && c.TickOk(t);
                } else {
                    _InterlockedIncrement(&g_timeouts);
                }
            }
        }
    }
    ReleaseSRWLockExclusive(&g_lk);
    if (ok) _InterlockedIncrement(&g_answered);
    return ok;
}

Counters Get() {
    return Counters{g_calls, g_answered, g_noWorker, g_busy, g_ringFull, g_timeouts, g_cl ? long(g_cl->launches) : 0L, g_maxWait};
}

}  // namespace ultra::dt64
