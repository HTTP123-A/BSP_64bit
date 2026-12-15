// lg_dyn_adapter.cpp - collide-cpp B7 (08/12): adapter 32-bit cho ring Dyn 64-bit (LOGIC64 module 2, op 0x220..0x223,
// MOD\migrate\logic64\include\lg_dyn.h; worker win\lg_dyn_ops.cpp chay dync). CHE DO SHADOW, CHUA THU trong game.
//   bsp_ultra.ini [dyn64] shadow=1 log_steps=400 stats_every=200 wait_us=0 skip=100 worker=<duong dan> tol_v=0.01 fast=0
//   fast=1 (09/12, mac dinh 0, CHUA THU): dat bit DC_WPAD_FAST trong World.pad cua STEP_IN -> worker dung dynf
//   (MOD\migrate\collide\fast\dyn_fast.h) thay dync; worker cu bo qua bit nay.
//   diag=N (09/12, mac dinh 8): log N cap manifold chi exe / chi C++ (co, im cua body) + N body bi chan dau tien
//   replace=1 (09/12, mac dinh 0, CHUA THU): P0 gui nhu shadow (khong cho); P2 0xC5C491 (sau solver exe, sau khi chup doi
//   chieu) cho tra loi tick N toi replace_wait_us (2000) roi ghi v/w C++ de len motion (body+04h -> M+00h/M+0Ch) cua body
//   dong, thuc, co trong frame P0. Khong co tra loi -> giu exe, dem fallback. |v C++ - v exe| > max_dv (5 m/s) hoac
//   |w| > max_dw (2 rad/s) hoac NaN -> giu exe body do, dem chan. So voi exe moi check_every (50) buoc (lock-step: cung
//   trang thai P0). Van toc gia bias (M+20h/M+2Ch) va xung luc manifold de cua exe.
// Dung chung 3 diem chup cua hook\dyncap.cpp (dyncap_sink.h), khong hook rieng:
//   P0 0xC5BB66 substep N: Drain (tra loi cu) -> BeginTick(N) -> [LIB: ca thu vien neu epoch doi, hoac chunk moi]
//                          -> STEP_IN (than DC_FRAME phase 0) -> EndTick. Khong cho (wait_us=0): ket qua doc o N+1.
//   P2 0xC5C491 substep N (chi khi N da gui): chup exe sau solver = doi chieu cho tick N.
//   Khi co ca hai ben cua tick N: so manifold (theo cap body khong thu tu: ca hai / chi exe / chi C++, so diem, xung luc
//   phap tuyen) va van toc body dong (|dv|, |dw|); dem lech > tol_v + tol_v*|v|.
// Log "DYN64 shadow: ..." moi log_steps buoc duoc so va luc thoat. Khong ghi gi vao game: exe van tu giai.
// Client rieng (khong chung kenh MSL): Create(1<<21, 1<<21, <thu muc exe>\bsp_logic64.exe).
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "ultra.h"
#include "lg_client.h"
#include "lg_dyn.h"
#include "dyncap_sink.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <map>
#include <unordered_map>
#include <vector>

namespace ultra::dyn64 {
namespace {
static_assert(sizeof(void*) == 4, "adapter side");
using namespace lg;

Client g_cl;
bool g_ok;
long g_skip = 100, g_logSteps = 400, g_statsEvery = 200;
double g_waitUs = 0, g_tolV = 0.01;
bool g_fast;                      // [dyn64] fast=1: yeu cau worker chay bien the fast (dynf)
bool g_replace;                   // [dyn64] replace=1: ghi van toc C++ de len exe o P2
long g_checkEvery = 50;
double g_replaceWaitUs = 2000, g_maxDv = 5.0, g_maxDw = 2.0;

// Thu vien hull / dia hinh: moi chunk dyncap phat (lan dau gap key) giu o day; chi gui cho worker nhung key ma frame dang
// dung va worker chua co (IJN01 08/12: 10 414 o dia hinh = 23,7 MB, lon hon ring 2 MB -> khong bao gio gui ca thu vien).
std::vector<uint8_t> g_lib;
std::unordered_map<uint32_t, std::pair<uint32_t, uint32_t>> g_libAt;   // key -> (offset, bytes) trong g_lib
std::unordered_map<uint32_t, bool> g_sent;                            // key da gui trong epoch hien tai
uint32_t g_epochSent = ~0u;
uint64_t g_libSentItems, g_libSentBytes, g_libMissing;
uint32_t g_lastPosted;            // tick (= buoc dyncap) vua gui

struct Vel { float v[3], w[3]; bool dyn; uint32_t flags = 0; float im = 0; uint32_t kinds = 0; };   // kinds: bit = loai shape (0 cau 1 hop 4 convex 5 dia hinh)
struct ManSum { int count; float imp, dep; float n[3]; };
using PairKey = uint64_t;
PairKey Key(uint32_t a, uint32_t b) { return a < b ? (uint64_t(a) << 32 | b) : (uint64_t(b) << 32 | a); }
struct Side { std::unordered_map<uint32_t, Vel> vel; std::unordered_map<PairKey, ManSum> man; std::vector<uint32_t> order; };
struct Pending {
    bool ref = false, ans = false, cmp = false, needRef = true, applied = false;
    Side exe, cpp;
    std::vector<uint32_t> dyn;    // replace: body dong + thuc trong frame P0 (chi ghi cac body nay)
};
std::map<uint32_t, Pending> g_pend;

struct Totals {
    uint64_t steps, posted, skipped, ringFail, answers, compared, expired, statsAns, tooBig;
    uint64_t repSteps, repBodies, repFallback, repClamped, repNotPosted;
    uint64_t fastAns;              // STEP_OUT co bit DC_WPAD_FAST: worker da chay dynf that (khong co = worker cu/build khong LG_DYN_FAST)
    double repWaitUs, repWaitMax;
    uint64_t manBoth, manExeOnly, manCppOnly, manCountDiff;
    double impAbs, impRef;
    uint64_t bodies, bodiesBad;
    double dvSum, dvMax, dwMax;
} g_t;
DynStatsRec g_ws{};
long g_logged;

void AddMan(Side& s, const Legacy32_DynCapManifold* m, uint32_t n) {
    for (uint32_t i = 0; i < n; ++i) {
        ManSum ms{m[i].count, 0.0f, -1e30f, {m[i].pt[0].n[0], m[i].pt[0].n[1], m[i].pt[0].n[2]}};
        for (int k = 0; k < 4 && k < m[i].count; ++k) { ms.imp += m[i].pt[k].impulse; ms.dep = (std::max)(ms.dep, m[i].pt[k].depth); }
        s.man[Key(m[i].a_key, m[i].b_key)] = ms;
    }
}

// [dyn64] diag=N (mac dinh 8): log N cap manifold chi mot ben + N body bi chan dau tien (phan loai lech/chan trong game)
long g_diag = 8, g_diagExe, g_diagCpp, g_diagClamp;
void DiagMan(const char* side, const Pending& p, PairKey k, const ManSum& m) {
    const uint32_t a = uint32_t(k >> 32), b = uint32_t(k);
    auto fa = p.exe.vel.find(a), fb = p.exe.vel.find(b);
    Log("DYN64 diag chi %s: buoc %llu, a %08X (fl %X im %.3g k %X) b %08X (fl %X im %.3g k %X), %d diem, xung %.4g, lun max %.4g, n0 (%.3f %.3f %.3f)",
        side, g_t.steps, a, fa != p.exe.vel.end() ? fa->second.flags : 0xFFu, fa != p.exe.vel.end() ? fa->second.im : -1.0f,
        fa != p.exe.vel.end() ? fa->second.kinds : 0u,
        b, fb != p.exe.vel.end() ? fb->second.flags : 0xFFu, fb != p.exe.vel.end() ? fb->second.im : -1.0f,
        fb != p.exe.vel.end() ? fb->second.kinds : 0u, m.count, m.imp, m.dep, m.n[0], m.n[1], m.n[2]);
}

void Compare(Pending& p) {
    ++g_t.compared;
    for (auto& [k, e] : p.exe.man) {
        auto it = p.cpp.man.find(k);
        if (it == p.cpp.man.end()) { ++g_t.manExeOnly; if (g_diagExe < g_diag) { ++g_diagExe; DiagMan("exe", p, k, e); } continue; }
        ++g_t.manBoth;
        if (it->second.count != e.count) ++g_t.manCountDiff;
        g_t.impAbs += std::fabs(double(it->second.imp) - e.imp); g_t.impRef += std::fabs(double(e.imp));
    }
    for (auto& [k, c] : p.cpp.man)
        if (!p.exe.man.count(k)) { ++g_t.manCppOnly; if (g_diagCpp < g_diag) { ++g_diagCpp; DiagMan("C++", p, k, c); } }
    for (uint32_t key : p.cpp.order) {
        auto e = p.exe.vel.find(key);
        auto c = p.cpp.vel.find(key);
        if (e == p.exe.vel.end() || c == p.cpp.vel.end() || !e->second.dyn) continue;
        double dv = 0, dw = 0, vv = 0;
        for (int i = 0; i < 3; ++i) {
            dv += double(c->second.v[i] - e->second.v[i]) * (c->second.v[i] - e->second.v[i]);
            dw += double(c->second.w[i] - e->second.w[i]) * (c->second.w[i] - e->second.w[i]);
            vv += double(e->second.v[i]) * e->second.v[i];
        }
        dv = std::sqrt(dv); dw = std::sqrt(dw);
        ++g_t.bodies; g_t.dvSum += dv;
        if (dv > g_t.dvMax) g_t.dvMax = dv;
        if (dw > g_t.dwMax) g_t.dwMax = dw;
        if (dv > g_tolV + g_tolV * std::sqrt(vv)) ++g_t.bodiesBad;
    }
}

void Summary(const char* why) {
    const double us = g_ws.steps ? 1.0 / g_ws.steps : 0.0;
    Log("DYN64 shadow (%s): buoc %llu, gui %llu (bo %llu, ring %llu, frame qua lon %llu), tra loi %llu, so %llu, het han %llu; manifold ca hai %llu, "
        "chi exe %llu, chi C++ %llu, so diem khac %llu, xung |d|/|exe| %.3g; body %llu, lech %llu, |dv| tb %.4g max %.4g, |dw| max %.4g",
        why, g_t.steps, g_t.posted, g_t.skipped, g_t.ringFail, g_t.tooBig, g_t.answers, g_t.compared, g_t.expired, g_t.manBoth, g_t.manExeOnly,
        g_t.manCppOnly, g_t.manCountDiff, g_t.impRef > 0 ? g_t.impAbs / g_t.impRef : 0.0, g_t.bodies, g_t.bodiesBad,
        g_t.bodies ? g_t.dvSum / double(g_t.bodies) : 0.0, g_t.dvMax, g_t.dwMax);
    Log("DYN64 kenh: epoch %u, launches %u, timeouts %u, busy %u, ring day %u, tick hong %u, cho tb %.1f us max %.1f us; worker %u buoc, "
        "bad %u, lib %u, us/buoc update %.1f broad %.1f narrow %.1f solve %.1f",
        g_cl.epoch, g_cl.launches, g_cl.timeouts, g_cl.busy, g_cl.ringFull, g_cl.badTicks, g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0,
        g_cl.maxWaitUs, g_ws.steps, g_ws.bad, g_ws.libItems, g_ws.usUpdate * us, g_ws.usBroad * us, g_ws.usNarrow * us, g_ws.usSolve * us);
    Log("DYN64 thu vien: biet %u key (%.1f MB), da gui %llu chunk (%.1f MB), thieu %llu", unsigned(g_libAt.size()), g_lib.size() / 1e6,
        g_libSentItems, g_libSentBytes / 1e6, g_libMissing);
    if (g_replace)
        Log("DYN64 replace: ghi %llu buoc, %llu body; fallback %llu (khong tra loi kip), khong gui %llu, chan %llu body (|dv|>%.3g hoac |dw|>%.3g); "
            "cho P2 tb %.1f us max %.1f us",
            g_t.repSteps, g_t.repBodies, g_t.repFallback, g_t.repNotPosted, g_t.repClamped, g_maxDv, g_maxDw,
            g_t.repSteps + g_t.repFallback ? g_t.repWaitUs / double(g_t.repSteps + g_t.repFallback) : 0.0, g_t.repWaitMax);
    if (g_fast) Log("DYN64 fast: worker chay dynf %llu/%llu tra loi%s", g_t.fastAns, g_t.answers,
                    g_t.answers && !g_t.fastAns ? " (worker khong co LG_DYN_FAST -> chay dync)" : "");
}

// xong mot tick: da so (neu can doi chieu) va da ghi/fallback (neu replace)
bool Finished(const Pending& p) { return (!p.needRef || p.cmp) && (!g_replace || p.applied); }

void Drain() {
    g_cl.Drain([](const LgRec* r) {
        if (r->op == OP_DYN_STATS && r->count == 1 && r->size >= sizeof(LgRec) + sizeof(DynStatsRec)) {
            std::memcpy(&g_ws, Payload<DynStatsRec>(r), sizeof g_ws); ++g_t.statsAns; return;
        }
        if (r->op != OP_DYN_STEP_OUT || r->count != 1) return;
        const uint64_t have = r->size - sizeof(LgRec);
        if (have < sizeof(Legacy32_DynCapWorld)) return;
        const auto* w = Payload<Legacy32_DynCapWorld>(r);
        if (sizeof *w + uint64_t(w->n_manifold) * sizeof(Legacy32_DynCapManifold) + uint64_t(w->n_body) * sizeof(DynVel) > have) return;
        auto it = g_pend.find(r->tick);
        if (it == g_pend.end()) return;      // da het han
        ++g_t.answers;
        if (w->pad & DC_WPAD_FAST) ++g_t.fastAns;
        Pending& p = it->second;
        const auto* m = reinterpret_cast<const Legacy32_DynCapManifold*>(w + 1);
        AddMan(p.cpp, m, w->n_manifold);
        const auto* v = reinterpret_cast<const DynVel*>(m + w->n_manifold);
        p.cpp.order.reserve(w->n_body);
        for (uint32_t i = 0; i < w->n_body; ++i) {
            DynVel d; std::memcpy(&d, v + i, sizeof d);
            Vel x; std::memcpy(x.v, d.v, sizeof x.v); std::memcpy(x.w, d.w, sizeof x.w); x.dyn = true;
            p.cpp.vel[d.key] = x; p.cpp.order.push_back(d.key);
        }
        p.ans = true;
        if (p.ref && !p.cmp) { Compare(p); p.cmp = true; }
        if (Finished(p)) g_pend.erase(it);
    });
}

// ---- sink cua dyncap
void OnLib(const uint8_t* chunk, size_t bytes) {
    if (bytes < sizeof(Legacy32_DynCapChunk) + 4) return;
    uint32_t key; std::memcpy(&key, chunk + sizeof(Legacy32_DynCapChunk), 4);   // Hull.key / Terrain.key la truong dau
    g_libAt[key] = {uint32_t(g_lib.size()), uint32_t(bytes)};
    g_lib.insert(g_lib.end(), chunk, chunk + bytes);
}

// chunk can cho frame nay ma worker chua co -> out (noi tiep), tra so chunk
uint32_t NeededLib(const uint8_t* frame, size_t bytes, std::vector<uint8_t>& out) {
    Legacy32_DynCapWorld w; std::memcpy(&w, frame, sizeof w);
    const size_t off = sizeof w + size_t(w.n_body) * sizeof(Legacy32_DynCapBody);
    if (off + size_t(w.n_shape) * sizeof(Legacy32_DynCapShape) > bytes) return 0;
    uint32_t n = 0;
    for (uint32_t i = 0; i < w.n_shape; ++i) {
        Legacy32_DynCapShape s; std::memcpy(&s, frame + off + size_t(i) * sizeof s, sizeof s);
        if ((s.kind != DC_KIND_CONVEX && s.kind != DC_KIND_TERRAIN) || !s.data_key || g_sent.count(s.data_key)) continue;
        auto it = g_libAt.find(s.data_key);
        if (it == g_libAt.end()) { ++g_libMissing; g_sent[s.data_key] = false; continue; }   // dyncap doc loi: dync tu bo shape
        out.insert(out.end(), g_lib.begin() + it->second.first, g_lib.begin() + it->second.first + it->second.second);
        g_sent[s.data_key] = true;
        ++n;
    }
    return n;
}

void OnPre(const uint8_t* frame, size_t bytes, uint32_t step) {
    ++g_t.steps;
    Drain();
    for (auto it = g_pend.begin(); it != g_pend.end() && it->first + 16 < step;) { ++g_t.expired; it = g_pend.erase(it); }
    if (g_t.compared && g_t.compared % uint64_t(g_logSteps) == 0 && g_logged != long(g_t.compared)) { g_logged = long(g_t.compared); Summary("dinh ky"); }
    if (long(step) <= g_skip || bytes < sizeof(Legacy32_DynCapWorld)) return;
    if (bytes > (3u << 20) / 4 * 2) { ++g_t.tooBig; return; }   // > 1,5 MB: khong vua ring 2 MB cung thu vien -> bo buoc (khong reset vong)
    Legacy32_DynCapWorld w; std::memcpy(&w, frame, sizeof w);
    if (!g_cl.BeginTick(step, double(step) * w.dt)) { ++g_t.skipped; return; }
    bool ok = true;
    const bool fresh = g_epochSent != g_cl.epoch;          // worker moi / reset: worker khong con thu vien
    if (fresh) g_sent.clear();
    static std::vector<uint8_t> need;
    need.clear();
    const uint32_t nNeed = NeededLib(frame, bytes, need);
    if (nNeed || fresh) {
        LgRec* r = g_cl.Post(OP_DYN_LIB, need.data(), uint32_t(need.size()), nNeed);
        if (r) { if (fresh) r->flags = 1; g_libSentItems += nNeed; g_libSentBytes += need.size(); } else ok = false;
    }
    if (ok) {
        LgRec* r = g_cl.Post(OP_DYN_STEP_IN, frame, uint32_t(bytes), 1);
        if (!r) ok = false;
        else if (g_fast) Payload<Legacy32_DynCapWorld>(r)->pad |= DC_WPAD_FAST;   // ban sao trong ring, khong dong frame cua exe
    }
    if (ok && g_statsEvery > 0 && step % uint32_t(g_statsEvery) == 0) ok = g_cl.Post(OP_DYN_STATS, nullptr, 0, 0) != nullptr;
    if (!ok || !g_cl.EndTick()) { ++g_t.ringFail; g_epochSent = ~0u; return; }   // EndTick hong -> reset_ -> epoch moi -> g_sent xoa
    g_epochSent = g_cl.epoch;
    ++g_t.posted;
    g_lastPosted = step;
    Pending& p = g_pend[step];
    if (g_replace) {
        p.needRef = g_checkEvery > 0 && step % uint32_t(g_checkEvery) == 0;
        const uint8_t* q = frame + sizeof w;
        if (sizeof w + uint64_t(w.n_body) * sizeof(Legacy32_DynCapBody) <= bytes)
            for (uint32_t i = 0; i < w.n_body; ++i, q += sizeof(Legacy32_DynCapBody)) {
                Legacy32_DynCapBody b; std::memcpy(&b, q, sizeof b);
                if (!(b.flags & 3) && b.inv_mass > 0.0f) p.dyn.push_back(b.key);   // khong tinh, khong ngu, co khoi luong
            }
        return;                          // replace: cho o P2 (worker giai song song voi collide + solve cua exe)
    }
    if (g_waitUs > 0 && g_cl.WaitDone(step, g_waitUs)) Drain();
}

bool WantSolved(uint32_t step) {
    auto it = g_pend.find(step);
    return it != g_pend.end() && it->second.needRef && (g_replace || step == g_lastPosted);
}

inline bool Finite(const float* a) { return std::isfinite(a[0]) && std::isfinite(a[1]) && std::isfinite(a[2]); }

// P2 sau solver exe (va sau OnSolved): replace -> ghi v/w C++ len motion body dong
void Apply(uint32_t step) {
    if (!g_replace) return;
    auto it = g_pend.find(step);
    if (it == g_pend.end()) { if (long(step) > g_skip) ++g_t.repNotPosted; return; }
    if (!it->second.ans) {
        LARGE_INTEGER f, t0, t1;
        QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t0);
        if (g_cl.WaitDone(step, g_replaceWaitUs)) Drain();
        QueryPerformanceCounter(&t1);
        const double us = double(t1.QuadPart - t0.QuadPart) * 1e6 / double(f.QuadPart);
        g_t.repWaitUs += us; if (us > g_t.repWaitMax) g_t.repWaitMax = us;
        it = g_pend.find(step);
        if (it == g_pend.end()) return;
    }
    Pending& p = it->second;
    if (!p.ans) ++g_t.repFallback;
    else {
        ++g_t.repSteps;
        for (uint32_t key : p.dyn) {
            auto c = p.cpp.vel.find(key);
            if (c == p.cpp.vel.end()) continue;
            uint8_t* m = *reinterpret_cast<uint8_t**>(uintptr_t(key) + 0x04);
            if (uintptr_t(m) < 0x10000) continue;
            float* v = reinterpret_cast<float*>(m + 0x00);
            float* wv = reinterpret_cast<float*>(m + 0x0C);
            const float* cv = c->second.v; const float* cw = c->second.w;
            double dv = 0, dw = 0;
            for (int i = 0; i < 3; ++i) { dv += double(cv[i] - v[i]) * (cv[i] - v[i]); dw += double(cw[i] - wv[i]) * (cw[i] - wv[i]); }
            if (!Finite(cv) || !Finite(cw) || std::sqrt(dv) > g_maxDv || std::sqrt(dw) > g_maxDw) {
                ++g_t.repClamped;
                if (g_diagClamp < g_diag) {
                    ++g_diagClamp;
                    Log("DYN64 diag chan: buoc %u, body %08X fl %X im %.3g, |v| exe %.3f C++ %.3f, |w| exe %.3f C++ %.3f, |dv| %.3f |dw| %.3f",
                        step, key, *reinterpret_cast<uint32_t*>(uintptr_t(key) + 0x50), *reinterpret_cast<float*>(m + 0x50),
                        std::sqrt(double(v[0]) * v[0] + double(v[1]) * v[1] + double(v[2]) * v[2]), std::sqrt(double(cv[0]) * cv[0] + double(cv[1]) * cv[1] + double(cv[2]) * cv[2]),
                        std::sqrt(double(wv[0]) * wv[0] + double(wv[1]) * wv[1] + double(wv[2]) * wv[2]), std::sqrt(double(cw[0]) * cw[0] + double(cw[1]) * cw[1] + double(cw[2]) * cw[2]),
                        std::sqrt(dv), std::sqrt(dw));
                }
                continue;
            }
            std::memcpy(v, cv, 12); std::memcpy(wv, cw, 12);
            ++g_t.repBodies;
        }
    }
    p.applied = true;
    if (Finished(p)) g_pend.erase(it);
}

void OnSolved(const uint8_t* frame, size_t bytes, uint32_t step) {
    auto it = g_pend.find(step);
    if (it == g_pend.end() || bytes < sizeof(Legacy32_DynCapWorld)) return;
    Legacy32_DynCapWorld w; std::memcpy(&w, frame, sizeof w);
    const uint64_t need = sizeof w + uint64_t(w.n_body) * sizeof(Legacy32_DynCapBody) + uint64_t(w.n_shape) * sizeof(Legacy32_DynCapShape) +
                          uint64_t(w.n_manifold) * sizeof(Legacy32_DynCapManifold);
    if (need > bytes) return;
    Pending& p = it->second;
    const uint8_t* q = frame + sizeof w;
    for (uint32_t i = 0; i < w.n_body; ++i, q += sizeof(Legacy32_DynCapBody)) {
        Legacy32_DynCapBody b; std::memcpy(&b, q, sizeof b);
        Vel x; std::memcpy(x.v, b.v, sizeof x.v); std::memcpy(x.w, b.w, sizeof x.w);
        x.dyn = !(b.flags & 1) && b.inv_mass > 0.0f;
        x.flags = b.flags; x.im = b.inv_mass;
        p.exe.vel[b.key] = x;
    }
    for (uint32_t i = 0; i < w.n_shape; ++i, q += sizeof(Legacy32_DynCapShape)) {   // loai shape moi body (cho diag)
        Legacy32_DynCapShape sh; std::memcpy(&sh, q, sizeof sh);
        auto vb = p.exe.vel.find(sh.body_key);
        if (vb != p.exe.vel.end() && sh.kind < 32) vb->second.kinds |= 1u << sh.kind;
    }
    std::vector<Legacy32_DynCapManifold> man(w.n_manifold);
    if (w.n_manifold) std::memcpy(man.data(), q, man.size() * sizeof(Legacy32_DynCapManifold));
    AddMan(p.exe, man.data(), w.n_manifold);
    p.ref = true;
    if (p.ans && !p.cmp) { Compare(p); p.cmp = true; }
    if (Finished(p)) g_pend.erase(it);
}

const ultra::dyncap::Sink kSink = {&OnLib, &OnPre, &WantSolved, &OnSolved, &Apply};

void __cdecl AtExit() { if (g_ok) { Drain(); Summary("thoat"); } g_cl.Stop(); }
}  // namespace

// COMP line (MOD\native\COMP_LINE.md, 09/12): counters only. shadow: calls = steps compared; replace: steps written,
// fallback = no answer in time + not posted. bad = bad ticks (worker fault / channel). Body divergence beyond tol_v is NOT
// counted as bad: the contact solve is chaotic (DF4J: 79 diverging bodies with the fix); it stays in the DYN64 lines.
void Comp(CompStats& s) {
    if (g_replace) { s.calls = LONG64(g_t.repSteps); s.fallback = LONG64(g_t.repFallback + g_t.repNotPosted); s.mode = "replace"; }
    else { s.calls = LONG64(g_t.compared); s.mode = "shadow"; }
    s.bad = LONG64(g_ws.bad) + LONG64(g_cl.badTicks);
}

void Install() {
    g_replace = IniInt("dyn64", "replace", 0) != 0;
    if (!IniInt("dyn64", "shadow", 0) && !g_replace) return;
    char worker[MAX_PATH] = {};
    IniString("dyn64", "worker", "", worker, sizeof worker);
    if (!worker[0]) {
        GetModuleFileNameA(nullptr, worker, sizeof worker);
        if (char* s = strrchr(worker, '\\')) strcpy(s + 1, "bsp_logic64.exe");
    }
    g_skip = IniInt("dyn64", "skip", 100);
    g_logSteps = IniInt("dyn64", "log_steps", 400); if (g_logSteps < 1) g_logSteps = 400;
    g_statsEvery = IniInt("dyn64", "stats_every", 200);
    g_waitUs = IniFloat("dyn64", "wait_us", 0.0f);
    g_tolV = IniFloat("dyn64", "tol_v", 0.01f);
    g_fast = IniInt("dyn64", "fast", 0) != 0;
    g_checkEvery = IniInt("dyn64", "check_every", 50);
    g_replaceWaitUs = IniFloat("dyn64", "replace_wait_us", 2000.0f);
    g_maxDv = IniFloat("dyn64", "max_dv", 5.0f);
    g_maxDw = IniFloat("dyn64", "max_dw", 2.0f);
    g_diag = IniInt("dyn64", "diag", 8);
    const int spin = IniInt("dyn64", "spin_us", 0);
    g_cl.module = "dyn";   // S5: BSP.exe may serve this ring
    g_ok = g_cl.Create(1u << 21, 1u << 21, worker, unsigned(spin));
    if (!g_ok && g_cl.h) g_ok = true;   // mapping co, worker chua len trong 5 s: Recover() thu lai, BeginTick false toi luc do
    if (!g_ok) { Log("DYN64 shadow: khong tao duoc kenh (worker %s) - tat", worker); return; }
    ultra::dyncap::SetSink(&kSink);
    if (!ultra::dyncap::InstallHooks()) { Log("DYN64 shadow: hook dyncap khong dat - tat"); ultra::dyncap::SetSink(nullptr); g_cl.Stop(); g_ok = false; return; }
    atexit(&AtExit);
    CompRegister("dyn64", g_replace ? "replace" : "shadow", &Comp);
    Log("DYN64 shadow: worker %s (v%u, ring 2 x 2 MB, spin %d us), bo %ld buoc dau, cho %.0f us (0 = doc o buoc sau), log moi %ld buoc so",
        worker, kVersion, spin, g_skip, g_waitUs, g_logSteps);
    if (g_replace)
        Log("DYN64 replace: BAT - ghi v/w C++ len body dong o P2, cho toi %.0f us, so moi %ld buoc, chan |dv|>%.3g |dw|>%.3g, fast %d",
            g_replaceWaitUs, g_checkEvery, g_maxDv, g_maxDw, int(g_fast));
}

}  // namespace ultra::dyn64
