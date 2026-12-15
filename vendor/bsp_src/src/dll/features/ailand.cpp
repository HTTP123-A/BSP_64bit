// AILAND (08/12, session L, A3 step 1, MOD\migrate\ai\A3_LAND_SPEC.md): shadow of the AI plane `land` task's state rule.
// The task tick 0x9B3EB0 calls the rule 0x9B3CF0 (thiscall(task), float dt, RET 4) with `call rel32` at 0x9B3F21. That call is
// pointed at RuleHook: it reads the rule's inputs, runs the original, and compares the new state with land_rule (Codex core,
// src\shared\ai_land_core.*, truth table 27648/27648). Nothing the game does changes.
// Inputs (disassembly 08/12): state = [task+310h] compared with task+4C4h..+64Ch (8 states, A3 spec 1); done = [state+18h];
// mode = [task+448h] (approach+50h); plane = [task+3FCh]; squadron = [task+404h]; leader = [sq+3D0h] == plane (read by the rule
// at 0x9B3D05); flight900 = [plane+900h]; airborne = (plane+72Ch)->vtable[38h]() (the call 0x9AFA50 makes); +66Ch / +66Dh bytes.
// The two predicates 0x9B3C00 (begin -> final) and 0x9B3370 (final -> park) are not called here: both answers are accepted.
//   [ailand]
//   enabled=1
// arrestor_hybrid_p1 (10/12, CHUA THU): the same call site also serves [arrestor] (src\arrestor). AddPreRule(fn) puts the
// patch in (when [ailand] did not) and RuleHook calls fn(task) BEFORE the inputs are read and the rule runs, so a done
// byte the arrestor sets (wave-off / bolter -> land/abort) is part of this rule call. Without [ailand] enabled=1 the
// shadow part is skipped (RuleHook = fn + original rule). One hook at 0x9B3F21, never two.
#include <cstring>
#include "ultra.h"
#include "ai_land_core.h"

namespace ultra::ailand {
namespace {
constexpr uintptr_t kSiteRuleCall = 0x9B3F21, kRule = 0x9B3CF0;
constexpr uint32_t kStateOff[8] = {0x4C4, 0x500, 0x598, 0x5B8, 0x5D8, 0x5F8, 0x620, 0x64C};
const char* const kName[9] = {"moveto", "follow", "line", "standby", "begin", "final", "park", "abort", "?"};
using RuleFn = void(__thiscall*)(uint8_t* task, float dt);
const auto RuleOrig = reinterpret_cast<RuleFn>(kRule);
using BoolFn = bool(__thiscall*)(void* self);

volatile long g_calls, g_same, g_changed, g_diff, g_unread;
long g_trans[8][8];
DWORD g_sumAt;
PreRuleFn g_pre;          // [arrestor] callback, nullptr = none
bool g_shadow, g_patched;

uint8_t StateIdx(const uint8_t* task) {
    const uintptr_t st = Field<uintptr_t>(task, 0x310);
    for (uint8_t i = 0; i < 8; ++i) if (st == reinterpret_cast<uintptr_t>(task) + kStateOff[i]) return i;
    return 0xFF;
}

bool ReadIn(uint8_t* task, LandRuleIn& in) {
    __try {
        in.state = StateIdx(task);
        if (in.state == 0xFF) return false;
        const uint8_t* st = Field<uint8_t*>(task, 0x310);
        uint8_t* plane = Field<uint8_t*>(task, 0x3FC);
        const uint8_t* sq = Field<uint8_t*>(task, 0x404);
        if (!Ptr(plane) || !Ptr(sq)) return false;
        in.done = st[0x18];
        in.mode = Field<int32_t>(task, 0x448);
        in.flight900 = Field<int32_t>(plane, 0x900);
        in.abort66C = task[0x66C];
        in.abort66D = task[0x66D];
        in.isLeader = Field<uint8_t*>(sq, 0x3D0) == plane ? 1 : 0;
        void* comp = plane + 0x72C;
        const BoolFn airborne = reinterpret_cast<BoolFn>((*reinterpret_cast<void***>(comp))[0x38 / 4]);
        in.airborne = airborne(comp) ? 1 : 0;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void __fastcall RuleHook(uint8_t* task, void*, float dt) {
    if (g_pre) g_pre(task);
    if (!g_shadow) { RuleOrig(task, dt); return; }
    LandRuleIn in{};
    const bool ok = ReadIn(task, in);
    RuleOrig(task, dt);
    InterlockedIncrement(&g_calls);
    if (!ok) { InterlockedIncrement(&g_unread); return; }
    uint8_t after = 0xFF;
    __try { after = StateIdx(task); } __except (EXCEPTION_EXECUTE_HANDLER) { return; }
    LandRuleIn a = in, b = in;
    a.beginReady = a.finalReady = 0;
    b.beginReady = b.finalReady = 1;
    const uint8_t e0 = land_rule(&a), e1 = land_rule(&b);
    if (after == in.state) InterlockedIncrement(&g_same); else InterlockedIncrement(&g_changed);
    if (in.state < 8 && after < 8) ++g_trans[in.state][after];
    if (after != e0 && after != e1) {
        const long k = InterlockedIncrement(&g_diff);
        if (k <= 30)
            Log("ailand: DIFF #%ld task %p: %s -> game %s, core %s/%s (done %u mode %d flight900 %d 66C %u 66D %u leader %u airborne %u)", k,
                static_cast<void*>(task), kName[in.state], kName[after < 8 ? after : 8], kName[e0 < 8 ? e0 : 8], kName[e1 < 8 ? e1 : 8], in.done,
                in.mode, in.flight900, in.abort66C, in.abort66D, in.isLeader, in.airborne);
    }
    const DWORD now = GetTickCount();
    if (now - g_sumAt >= ultra::ReportMs()) {   // 09/12: [ultra] report_s
        g_sumAt = now;
        char tr[512] = "";
        size_t o = 0;
        for (int i = 0; i < 8; ++i)
            for (int j = 0; j < 8; ++j)
                if (i != j && g_trans[i][j] && o < sizeof tr - 40) o += static_cast<size_t>(wsprintfA(tr + o, " %s>%s:%ld", kName[i], kName[j], g_trans[i][j]));
        Log("ailand: rule calls %ld, same %ld, changed %ld, DIFF %ld, unread %ld;%s", g_calls, g_same, g_changed, g_diff, g_unread, tr);
    }
}
}  // namespace

namespace {
bool Patch() {
    if (g_patched) return true;
    auto* c = reinterpret_cast<uint8_t*>(kSiteRuleCall);
    int32_t rel;
    memcpy(&rel, c + 1, 4);
    if (c[0] != 0xE8 || kSiteRuleCall + 5 + rel != kRule) {
        Log("ailand: %08X is not call %08X - not installed", kSiteRuleCall, kRule);
        return false;
    }
    DWORD old;
    if (!VirtualProtect(c, 5, PAGE_EXECUTE_READWRITE, &old)) { Log("ailand: VirtualProtect failed %lu", GetLastError()); return false; }
    const int32_t nrel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&RuleHook) - (kSiteRuleCall + 5));
    memcpy(c + 1, &nrel, 4);
    VirtualProtect(c, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), c, 5);
    g_patched = true;
    return true;
}
}  // namespace

void Install() {
    g_shadow = true;
    if (!Patch()) { g_shadow = false; return; }
    g_sumAt = GetTickCount();
    Log("ailand: land task rule shadow at %08X (rule %08X, core land_rule)", kSiteRuleCall, kRule);
}
bool CanAddPreRule() {   // the call at 0x9B3F21 is the stock one or already ours
    if (g_patched) return true;
    const auto* c = reinterpret_cast<const uint8_t*>(kSiteRuleCall);
    int32_t rel;
    memcpy(&rel, c + 1, 4);
    return c[0] == 0xE8 && kSiteRuleCall + 5 + rel == kRule;
}
bool AddPreRule(PreRuleFn fn) {
    if (g_pre && g_pre != fn) { Log("ailand: a pre-rule callback is already set - second one refused"); return false; }
    if (!Patch()) return false;
    g_pre = fn;
    Log("ailand: pre-rule callback %08X at %08X (shadow %s)", reinterpret_cast<uintptr_t>(fn), kSiteRuleCall, g_shadow ? "on" : "off");
    return true;
}
long Diffs() { return g_diff; }
}  // namespace ultra::ailand
