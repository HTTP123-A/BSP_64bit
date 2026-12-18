// ai64.cpp - the bots' target scores on BSP.exe's 64-bit world. Always on (world_readers, 14/12/2026; flown as mode 2 in A108).
// gunbot.cpp replaces the candidate score 0x9F5B70; its only input that needs positions is the distance owner - candidate. After wave 1
// of every fixed step (poses exact, the bots run in wave 2) the world mirror gets a frame (world_reader.cpp), this file asks the 64-bit
// side for the distances of the pairs the bots are about to score, and MirrorDist hands them out during the step.
// A pair without an answer is computed by gunbot from the exe's positions with the same C++ formula and counted by reason
// ("ai64: FALLBACK", first 40; BSPCHECK ai64_mirror2): a pair's first score (nobody could know it), a timeout, no BSP.exe.
//   [ai64] mirror_wait_us=1500   longest wait for the answers of a step
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <unordered_map>
#include <vector>
#include "ultra.h"
#include "lg_client.h"
#include "lg_ai64.h"
#include "lg_choice.h"
#include "ai64_api.h"
#include "../../../dll/features/world_reader.h"   // the mirror frame after wave 1 of the fixed step

namespace ultra::ai64 {
namespace {
constexpr uintptr_t kStepCounter = 0xF876B0;    // +1 per fixed step in 0x875BB0
lg::Client* g_cl;                               // nullptr = nobody to ask
uint32_t g_tick;
bool g_choice;                                  // [ai_clean] target

enum Why : int { W_NONE, W_NO_HOST, W_OUTSIDE, W_NO_FRAME, W_NO_ANSWER, W_NO_MIRROR, W_LATE, W_NEW_PAIR, W_NOT_DUE, W_FULL, W_OWNER_MISSING, W_CAND_MISSING,
                 W_OWNER_STALE, W_CAND_STALE, W_COUNT };
const char* const kWhy[W_COUNT] = {"-", "no BSP.exe / no 64-bit side", "score called outside the fixed step (poses newer than the mirror frame)",
    "no mirror frame was written after wave 1 of this step (see the world reader: lines)", "no answer in time (mirror_wait_us) or busy",
    "no world mirror in the worker's process (bsp_entry.ini logic=worker)", "the mirror thread had not applied this step's frame in time",
    "first score of this pair: nobody was asked for it (it is from the next time on)", "pair scored earlier than its usual interval",
    "pair table full", "owner has no row in the mirror", "candidate has no row in the mirror",
    "owner's pose was stale when the mirror frame was written", "candidate's pose was stale when the mirror frame was written"};

// the (owner, candidate) pairs gunbot scored lately
struct PairEnt { uint32_t owner, cand, last, period, ansStep, state; float d24, d53; };   // last: step of the last score; state: lg::PD_*
constexpr uint32_t kPairTtl = 400;              // steps (20 s) a pair stays in the table without a score
SRWLOCK g_pairLock = SRWLOCK_INIT;
std::vector<PairEnt>* g_pairs;
std::unordered_map<uint64_t, uint32_t>* g_pairIdx;
std::vector<uint8_t>* g_pairMsg;
std::vector<uint32_t>* g_pairAsked;             // table index of each pair in the message
uint32_t g_frameStep = 0xFFFFFFFFu, g_waitPairUs = 1500;   // step whose mirror frame was written
Why g_stepWhy = W_NO_FRAME;                     // why this step has no answers (W_NONE = it has)
volatile long g_whyN[W_COUNT], g_whyLogged;
volatile long long g_used, g_fallback;
long long g_pairsAskedN, g_pairSteps;           // game thread only, like the waits
double g_pairWaitSum, g_pairWaitMax;

bool Fallback(Why w, uint32_t owner, uint32_t cand, uint32_t step) {
    InterlockedIncrement64(&g_fallback);
    // first 40 lines, at most 8 of one reason, so that a common reason does not hide the others
    if (_InterlockedIncrement(&g_whyN[w]) <= 8 && _InterlockedIncrement(&g_whyLogged) <= 40)
        Log("ai64: FALLBACK step %u owner %08X candidate %08X: %s", step, owner, cand, kWhy[w]);
    return false;
}

// after wave 1 of fixed step `step` (main thread, no job runs): the mirror frame was just written -> ask the worker for the pairs that are due
void StepFrame(uint32_t step, bool ok, uint32_t frameNo) {
    g_frameStep = step;
    g_stepWhy = ok ? W_NO_ANSWER : W_NO_FRAME;
    if (!ok) { if (g_choice) ChoiceNoFrame(step); return; }
    std::vector<PairEnt>& t = *g_pairs;
    std::vector<uint32_t>& asked = *g_pairAsked;
    std::vector<uint8_t>& msg = *g_pairMsg;
    asked.clear();
    for (uint32_t i = 0; i < t.size();) {       // no lock: jobs of the previous step are done, the next ones have not started
        PairEnt& e = t[i];
        if (step - e.last > kPairTtl) {
            g_pairIdx->erase((uint64_t(e.owner) << 32) | e.cand);
            if (i + 1 < t.size()) { e = t.back(); (*g_pairIdx)[(uint64_t(e.owner) << 32) | e.cand] = i; }
            t.pop_back();
            continue;
        }
        if (step >= e.last + (e.period > 2 ? e.period - 2 : 1) && asked.size() < lg::kAi64MaxPairs) asked.push_back(i);
        ++i;
    }
    const uint32_t n = uint32_t(asked.size());
    const void* choice = nullptr;               // [ai_clean] target: whole choices, in the same message
    uint32_t choiceSize = 0, guns = 0;
    if (g_choice && !ChoiceQuestion(step, frameNo, g_waitPairUs, choice, choiceSize, guns)) guns = 0;
    if (!n) g_stepWhy = W_NONE;
    if (!n && !guns) return;
    msg.resize(sizeof(lg::Ai64PairsHdr) + n * sizeof(lg::Ai64Pair));
    const lg::Ai64PairsHdr h{lg::kAi64PairsMagic, n, frameNo, step, g_waitPairUs, 0};
    std::memcpy(msg.data(), &h, sizeof h);
    auto* q = reinterpret_cast<lg::Ai64Pair*>(msg.data() + sizeof h);
    for (uint32_t i = 0; i < n; ++i) q[i] = lg::Ai64Pair{t[asked[i]].owner, t[asked[i]].cand};
    if (n) ++g_pairSteps;
    g_pairsAskedN += n;
    lg::Client& c = *g_cl;
    const uint32_t tick = ++g_tick;
    if (c.BeginTick(tick, 0.0) && (!n || c.Post(lg::OP_AI64_PAIRS_IN, msg.data(), uint32_t(msg.size()), n)) &&
        (!guns || c.Post(lg::OP_AI64_CHOICE_IN, choice, choiceSize, guns)) && c.EndTick()) {
        LARGE_INTEGER a, b, f;
        QueryPerformanceFrequency(&f); QueryPerformanceCounter(&a);
        c.WaitDone(tick, double(g_waitPairUs) + 300.0);
        c.Drain([&](const lg::LgRec* r) {
            if (guns && r->op == lg::OP_AI64_CHOICE_OUT && r->tick == tick && r->count == guns && r->size >= sizeof(lg::LgRec)) { ChoiceAnswered(step, r + 1, r->size - uint32_t(sizeof(lg::LgRec))); return; }
            if (r->op != lg::OP_AI64_PAIRS_OUT || r->tick != tick || r->count != n || r->size < sizeof(lg::LgRec) + sizeof(lg::Ai64PairsOutHdr) + uint64_t(n) * sizeof(lg::Ai64PairDist)) return;
            const auto* o = lg::Payload<lg::Ai64PairsOutHdr>(r);
            if (o->magic != lg::kAi64PairsMagic || o->step != step) return;
            if (o->result) { g_stepWhy = o->result == 1 ? W_NO_MIRROR : W_LATE; return; }   // wacc::kFrameNoMirror / kFrameLate, kFrameNewer
            const auto* d = reinterpret_cast<const lg::Ai64PairDist*>(o + 1);
            for (uint32_t i = 0; i < n; ++i) {
                PairEnt& e = t[asked[i]];
                e.ansStep = step; e.state = d[i].state; e.d24 = d[i].d24; e.d53 = d[i].d53;
            }
            g_stepWhy = W_NONE;
        });
        QueryPerformanceCounter(&b);
        const double us = double(b.QuadPart - a.QuadPart) * 1e6 / double(f.QuadPart);
        g_pairWaitSum += us; if (us > g_pairWaitMax) g_pairWaitMax = us;
    }
}

void Flush() {
    char line[512]; int n = 0;
    for (int i = 1; i < W_COUNT; ++i) if (g_whyN[i] && n < 400) n += sprintf_s(line + n, sizeof line - size_t(n), " [%ld] %.60s;", g_whyN[i], kWhy[i]);
    Log("ai64: fallbacks by reason:%s", n ? line : " none");
    Log("BSPCHECK ai64_mirror2 used=%lld fallback=%lld new_pair=%ld no_host=%ld outside=%ld no_frame=%ld no_answer=%ld late=%ld owner_missing=%ld "
        "cand_missing=%ld stale=%ld steps=%lld pairs=%lld wait_avg_us=%.1f wait_max_us=%.1f", g_used, g_fallback, g_whyN[W_NEW_PAIR] + g_whyN[W_NOT_DUE],
        g_whyN[W_NO_HOST], g_whyN[W_OUTSIDE], g_whyN[W_NO_FRAME], g_whyN[W_NO_ANSWER] + g_whyN[W_NO_MIRROR], g_whyN[W_LATE], g_whyN[W_OWNER_MISSING],
        g_whyN[W_CAND_MISSING], g_whyN[W_OWNER_STALE] + g_whyN[W_CAND_STALE], g_pairSteps, g_pairsAskedN,
        g_pairSteps ? g_pairWaitSum / double(g_pairSteps) : 0.0, g_pairWaitMax);
}
void Comp(ultra::CompStats& c) { c.calls = g_used; c.fallback = g_fallback; c.bad = 0; c.mode = g_cl ? "remote64" : "off"; }
}  // namespace

bool MirrorDist(uint32_t owner, uint32_t cand, int pc, float& dist) {
    const uint32_t step = *reinterpret_cast<const volatile uint32_t*>(kStepCounter);
    if (!g_cl) return Fallback(W_NO_HOST, owner, cand, step);
    if (!ultra::world::reader::InFixedStep() || step != g_frameStep) return Fallback(W_OUTSIDE, owner, cand, step);
    Why w = W_NONE;
    AcquireSRWLockExclusive(&g_pairLock);       // ~17 calls per step: no contention worth a finer lock
    auto it = g_pairIdx->find((uint64_t(owner) << 32) | cand);
    if (it == g_pairIdx->end()) {
        if (g_pairs->size() < lg::kAi64MaxPairs) {
            (*g_pairIdx)[(uint64_t(owner) << 32) | cand] = uint32_t(g_pairs->size());
            g_pairs->push_back(PairEnt{owner, cand, step, 0, step - 1, 0, 0.0f, 0.0f});
            w = W_NEW_PAIR;
        } else w = W_FULL;
    } else {
        PairEnt& e = (*g_pairs)[it->second];
        if (g_stepWhy != W_NONE) w = g_stepWhy;
        else if (e.ansStep != step) w = W_NOT_DUE;
        else if (e.state) w = Why(W_OWNER_MISSING + (e.state == lg::PD_OWNER_MISSING ? 0 : e.state == lg::PD_CAND_MISSING ? 1 : e.state == lg::PD_OWNER_STALE ? 2 : 3));
        else dist = pc == 2 ? e.d53 : e.d24;    // 2 = PC53
        const uint32_t gap = step - e.last;     // learn how often this pair is scored (smallest gap seen), ask only around then
        if (gap) { e.period = e.period && e.period < gap ? e.period : gap; e.last = step; }
    }
    ReleaseSRWLockExclusive(&g_pairLock);
    if (w != W_NONE) return Fallback(w, owner, cand, step);
    InterlockedIncrement64(&g_used);
    return true;
}

void Install() {
    const int u = IniInt("ai64", "mirror_wait_us", 1500);     // read every start (IniAudit)
    g_waitPairUs = uint32_t(u < 0 ? 0 : u > 20000 ? 20000 : u);
    ultra::AddFlush(&Flush);
    ultra::CompRegister("ai64", "remote64", &Comp);
    g_choice = IniInt("ai_clean", "target", 0) != 0;
    struct AtEnd { ~AtEnd() { if (g_choice) InstallChoice(g_cl != nullptr); } } installChoice;   // whatever happens below: without BSP.exe the choice is made in the DLL
    const char* why = nullptr;
    if (!ultra::world::reader::Ready(why)) { Log("ai64: the bots' distances are computed here: %s", why); return; }
    char worker[MAX_PATH] = {};                 // bsp_entry.ini logic=worker only; with logic=host BSP.exe serves the ring
    GetModuleFileNameA(nullptr, worker, MAX_PATH);
    if (char* s = std::strrchr(worker, '\\')) s[1] = 0;
    strcat_s(worker, "bsp_logic64.exe");
    auto* c = new lg::Client();
    c->module = "ai64";
    if (!c->Create(1u << 20, 1u << 20, worker, 200, false)) { Log("ERROR ai64: no 64-bit side (%s not started): the bots' distances are computed here", worker); delete c; return; }
    g_pairs = new std::vector<PairEnt>; g_pairs->reserve(lg::kAi64MaxPairs);
    g_pairIdx = new std::unordered_map<uint64_t, uint32_t>; g_pairMsg = new std::vector<uint8_t>; g_pairAsked = new std::vector<uint32_t>;
    g_cl = c;
    ultra::world::reader::ArmEveryStep(&StepFrame);
    Log("ai64: the bots' distances come from BSP.exe's world (wait %u us); \"ai64: FALLBACK\" says when they are computed here", g_waitPairUs);
}
}  // namespace ultra::ai64
