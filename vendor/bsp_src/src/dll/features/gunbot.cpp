// GUNBOT (08/12, session L, B8 sprint S1, decompile repo docs/BOT_FIRE_TARGET.md): shadow of the AI auto-target selector and the
// bot trigger against the C++ core (src\shared\gunbot_core.*, bit-exact with the exe bytes at PC24 in Unicorn:
// MOD\migrate\ai\b8_gunbot\harness_gunbot.py, 20000 + 4000 + 10000 cases, 11/11 mutations caught). Game unchanged.
//  - candidate score 0x9F5B70 (only call 0x9F5D8E): inputs read before (IsKindOf per priority entry, positions, range, best);
//    the answers of 0x71C4F0 / 0x811F50 / 0x9F59F0 / 0x9F5860 recorded at their calls inside; state+18h/+1Ch/+20h compared.
//  - keep-or-switch 0x9F52F0 (call 0x9F5EA7) and the bot trigger debounce 0x8FEF40 (call 0x8FFF12) compared after the original.
// GunBot_InterceptSolution 0x901C20 / LeadAimTick 0x902920 are guns-cpp's (MOD\migrate\guns).
//   [gunbot]
//   enabled=1
//   replace=0       ; 1: the C++ core does the work, the exe function is not called (below). Default 0 = shadow as before.
//   check_every=64  ; replace=1: every n-th call per function runs the shadow (exe + compare); a difference -> exe for good
//
// REPLACE (08/12 claude2 MOD\agents\claude2\ai_replace, CHUA THU in game; native selftest ai_replace_selftest.cpp maps the
// vanilla exe and compares every written byte, the stub call sequence and the registers with the exe):
//  - x87 precision of the calling thread: PC24 -> gb_*, PC53 (CW 027F) -> gb_*_pc53, any other -> exe (counted).
//  - score 0x9F5B70 writes state+18h (cand), +1Ch (score), +20h (flag byte) when it accepts. The C++ path calls the exe's
//    queries in the exe's order and conditions: cand vtable[5Ch](6), 0x71C4F0(world [E188A8h], cand+FCh), 0x811F50(cand, 0)
//    when in zone, vtable[5Ch](kind) per priority entry until one matches (none when cand+5Dh dead), 0x9F59F0(state,
//    owner, cand) when the core's score beats state+1Ch, then writes +18h/+1Ch and reads the flag through 0x9F5860 on the
//    iterator {state, entry}, like the exe. Pose not clean (0x414DB0) or a bad priority vector -> exe.
//  - better 0x9F52F0 returns EAX = 0 / 1 (the caller at 0x9F5EA7 tests AL), writes nothing. A product r*0.8 in the float
//    denormal range (x87 keeps the exponent, SSE would not) -> exe.
//  - trigger 0x8FEF40 writes bot+59h, +5Ch, +58h, then calls bot vtable[44h](), on its result vtable[5Ch](2), and gun
//    [bot+68h] vtable[1E8h](bot+58h): the C++ path writes the core's values and makes the same three calls.
//  - callers read no register after score / trigger (MOD\migrate\logic64\tools\callsite_regs.py + XMM), only AL after better.
// The distance owner - candidate comes from BSP.exe's world (ai64.cpp); a pair without an answer is computed here, same formula, counted.
#include <cstring>
#include "ultra.h"
#include "gunbot_core.h"
#include "ai64_api.h"

namespace ultra::gunbot {
namespace {
using ScoreFn = void(__thiscall*)(uint8_t* state, uint8_t* cand);
using BetterFn = bool(__stdcall*)(float score, float retained);
using TriggerFn = void(__thiscall*)(uint8_t* bot, int want, float dt);
using ZoneFn = bool(__thiscall*)(void* world, const float* pos);
using Zone2Fn = bool(__thiscall*)(void* cand, int a);
using WeaponFn = bool(__thiscall*)(void* state, void* owner, void* cand);
using FlagFn = uint8_t* (__thiscall*)(void* it);
using KindFn = bool(__thiscall*)(void* obj, int kind);
using ObjFn = void*(__thiscall*)(void* obj);
using SetFireFn = void(__thiscall*)(void* gun, uint32_t on);
const auto ScoreOrig = reinterpret_cast<ScoreFn>(0x9F5B70);
const auto BetterOrig = reinterpret_cast<BetterFn>(0x9F52F0);
const auto TriggerOrig = reinterpret_cast<TriggerFn>(0x8FEF40);
const auto ZoneOrig = reinterpret_cast<ZoneFn>(0x71C4F0);
const auto Zone2Orig = reinterpret_cast<Zone2Fn>(0x811F50);
const auto WeaponOrig = reinterpret_cast<WeaponFn>(0x9F59F0);
const auto FlagOrig = reinterpret_cast<FlagFn>(0x9F5860);

volatile long g_score, g_scoreDiff, g_scoreSkip, g_acc, g_better, g_betterDiff, g_trig, g_trigDiff, g_trigSkip;
DWORD g_sumAt;
struct { bool on; uint8_t zone, zone2, weapon, flag; int nZone2, nWeapon; } g_rec;   // game thread only

// ---- replace mode state (see the header)
enum Fn { kFnScore, kFnBetter, kFnTrigger };
enum Route { kShadow, kReplace, kCheck, kExe };
const char* const kFnName[3] = {"score", "better", "trigger"};
bool g_replace;
int g_checkEvery = 64;
volatile long g_off[3];                 // 1 = a checked call differed: this function runs the exe for the rest of the process
volatile long g_seq[3];
volatile long g_rep[3], g_fallback, g_otherPc, g_check, g_checkDiff;

void Summary() {
    const DWORD now = GetTickCount();
    if (now - g_sumAt < ultra::ReportMs()) return;   // 09/12: [ultra] report_s, 0 at exit flush
    g_sumAt = now;
    Log("gunbot: score calls %ld DIFF %ld skipped %ld accepted %ld; better calls %ld DIFF %ld; trigger calls %ld DIFF %ld skipped %ld",
        g_score, g_scoreDiff, g_scoreSkip, g_acc, g_better, g_betterDiff, g_trig, g_trigDiff, g_trigSkip);
    if (g_replace)
        Log("gunbot: replace score %ld better %ld trigger %ld by C++, exe fallback %ld, check %ld differ %ld (other x87 CW %ld; back to exe: score %ld better %ld trigger %ld)",
            g_rep[kFnScore], g_rep[kFnBetter], g_rep[kFnTrigger], g_fallback, g_check, g_checkDiff, g_otherPc, g_off[kFnScore],
            g_off[kFnBetter], g_off[kFnTrigger]);
}
void Comp(ultra::CompStats& s) {   // 09/12 COMP line
    if (g_replace) { s.calls = g_rep[kFnScore] + g_rep[kFnBetter] + g_rep[kFnTrigger]; s.fallback = g_fallback; s.bad = g_checkDiff; s.mode = "replace"; }
    else { s.calls = g_score + g_better + g_trig; s.bad = g_scoreDiff + g_betterDiff + g_trigDiff; s.mode = "shadow"; }
}

int PcMode() {
    uint16_t cw = 0;
    __asm { fnstcw cw }
    return (cw >> 8) & 3;
}
Route RouteFor(Fn fn, int& pc) {
    pc = PcMode();
    if (!g_replace) return kShadow;
    if (g_off[fn]) { InterlockedIncrement(&g_fallback); return kExe; }
    if (pc != 0 && pc != 2) { InterlockedIncrement(&g_otherPc); InterlockedIncrement(&g_fallback); return kExe; }
    if (g_checkEvery > 0 && InterlockedIncrement(&g_seq[fn]) % g_checkEvery == 0) return kCheck;
    return kReplace;
}
void CheckDone(Fn fn, bool differ) {
    InterlockedIncrement(&g_check);
    if (!differ) return;
    InterlockedIncrement(&g_checkDiff);
    if (InterlockedExchange(&g_off[fn], 1) == 0)
        Log("gunbot: replace %s: a checked call differs from the exe, %s runs the exe for the rest of the process", kFnName[fn], kFnName[fn]);
}

bool __fastcall ZoneHook(void* w, void*, const float* p) { const bool r = ZoneOrig(w, p); if (g_rec.on) g_rec.zone = r; return r; }
bool __fastcall Zone2Hook(void* c, void*, int a) { const bool r = Zone2Orig(c, a); if (g_rec.on) { g_rec.zone2 = r; ++g_rec.nZone2; } return r; }
bool __fastcall WeaponHook(void* s, void*, void* o, void* c) {
    const bool r = WeaponOrig(s, o, c);
    if (g_rec.on) { g_rec.weapon = r; ++g_rec.nWeapon; }
    return r;
}
uint8_t* __fastcall FlagHook(void* it) {
    uint8_t* r = FlagOrig(it);
    if (g_rec.on) { __try { g_rec.flag = *r; } __except (EXCEPTION_EXECUTE_HANDLER) {} }
    return r;
}

bool ReadScore(uint8_t* st, uint8_t* cand, GbScoreIo& io) {
    __try {
        io = GbScoreIo{};
        const uint8_t* owner = Field<uint8_t*>(st, 0x14);
        if (!Ptr(owner) || !Ptr(cand) || !owner[0xC8] || !cand[0xC8]) return false;   // the original refreshes poses first
        if (Field<uint8_t*>(st, 0x18) == cand) return false;
        memcpy(io.ownerPos, owner + 0xFC, 12);
        memcpy(io.candPos, cand + 0xFC, 12);
        io.range = Field<float>(st, 0x10);
        io.best = Field<float>(st, 0x1C);
        const uint8_t* b = Field<uint8_t*>(st, 4);
        const uint8_t* e = Field<uint8_t*>(st, 8);
        const int n = b ? static_cast<int>((e - b) / 8) : 0;
        if (n < 0 || n > 32) return false;
        io.count = n;
        auto kind = reinterpret_cast<KindFn>((*reinterpret_cast<void***>(cand))[0x5C / 4]);
        io.kind6 = kind(cand, 6) ? 1 : 0;
        io.dead = cand[0x5D];
        for (int i = 0; i < n; ++i)
            if (kind(cand, Field<int>(b, 8 * i + 4))) io.matchMask |= 1u << i;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void ScoreShadow(uint8_t* st, uint8_t* cand, bool check, bool pc53) {
    GbScoreIo io{};
    const bool ok = ReadScore(st, cand, io);
    g_rec = {};
    g_rec.on = true;
    ScoreOrig(st, cand);
    g_rec.on = false;
    InterlockedIncrement(&g_score);
    if (!ok) { InterlockedIncrement(&g_scoreSkip); return; }
    io.zone = g_rec.zone; io.zone2 = g_rec.zone2; io.weaponOk = g_rec.weapon; io.attackFlag = g_rec.flag;
    if (pc53) gb_score_pc53(&io); else gb_score(&io);
    __try {
        const bool acc = Field<uint8_t*>(st, 0x18) == cand;
        if (acc) InterlockedIncrement(&g_acc);
        const float best = Field<float>(st, 0x1C);
        const bool same = acc == (io.accepted != 0) && memcmp(&best, &io.best, 4) == 0 && (!acc || st[0x20] == io.flag) &&
                          io.askedZone2 == (g_rec.nZone2 > 0) && io.askedWeapon == (g_rec.nWeapon > 0);
        if (!same) {
            const long k = InterlockedIncrement(&g_scoreDiff);
            if (k <= 20)
                Log("gunbot: score DIFF #%ld cand %p: game acc %d best %.7g flag %u zone2 %d weapon %d; core acc %u best %.7g flag %u zone2 %u weapon %u (n %d mask %X dead %u)",
                    k, static_cast<void*>(cand), acc, static_cast<double>(best), st[0x20], g_rec.nZone2, g_rec.nWeapon, io.accepted,
                    static_cast<double>(io.best), io.flag, io.askedZone2, io.askedWeapon, io.count, io.matchMask, io.dead);
        }
        if (check) CheckDone(kFnScore, !same);
    } __except (EXCEPTION_EXECUTE_HANDLER) { InterlockedIncrement(&g_scoreSkip); }
}

// replace: true = done by C++ (exe queries called as the exe calls them); false = nothing called or written, run the exe.
struct Precheck { uint8_t* owner; uint8_t* b; int n; KindFn kind; bool dead; GbScoreIo io; };
uint32_t Key(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
bool ScorePre(uint8_t* st, uint8_t* cand, Precheck& p) {
    __try {
        p.owner = Field<uint8_t*>(st, 0x14);
        if (!Ptr(p.owner) || !Ptr(cand) || !p.owner[0xC8] || !cand[0xC8]) return false;   // 0x414DB0 refreshes: exe
        void** vt = *reinterpret_cast<void***>(cand);
        if (!Ptr(vt) || !Ptr(*reinterpret_cast<void* const*>(0xE188A8))) return false;
        p.kind = reinterpret_cast<KindFn>(vt[0x5C / 4]);
        uint8_t* b = Field<uint8_t*>(st, 4);
        uint8_t* e = Field<uint8_t*>(st, 8);
        if (b > e || (!b && e) || ((e - b) & 7) != 0 || (e - b) / 8 > 32) return false;  // 0xBF6713 paths / mask width
        p.b = b;
        p.n = static_cast<int>((e - b) / 8);
        for (int i = 0; i < p.n; ++i) (void)Field<int>(b, 8 * i + 4);
        p.io = GbScoreIo{};
        p.io.range = Field<float>(st, 0x10);
        p.io.best = Field<float>(st, 0x1C);
        p.io.count = p.n;
        p.dead = cand[0x5D] != 0;
        p.io.dead = cand[0x5D];
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool ScoreReplace(uint8_t* st, uint8_t* cand, int pc) {
    Precheck p;
    if (!ScorePre(st, cand, p)) return false;
    if (!p.kind(cand, 6)) return true;                                           // 0x9F5B85
    p.io.kind6 = 1;
    p.io.zone = ZoneOrig(*reinterpret_cast<void* const*>(0xE188A8), reinterpret_cast<const float*>(cand + 0xFC)) ? 1 : 0;   // 0x9F5BB4
    if (p.io.zone && Zone2Orig(cand, 0)) return true;                           // 0x9F5BC1
    int hit = -1;
    if (!p.dead)
        for (int i = 0; i < p.n && hit < 0; ++i)                                 // 0x9F5C16
            if (p.kind(cand, Field<int>(p.b, 8 * i + 4))) hit = i;
    if (hit < 0) return true;                                                    // 0x9F5BF4: not a class this gun shoots at (only ships pass kind 6)
    p.io.matchMask = 1u << hit;
    GbScoreIo io = p.io;
    io.weaponOk = 1;                                                             // provisional: tells whether 0x9F59F0 is asked
    float dist;
    if (!ultra::ai64::MirrorDist(Key(p.owner), Key(cand), pc, dist))
        dist = gb_dist(reinterpret_cast<const float*>(p.owner + 0xFC), reinterpret_cast<const float*>(cand + 0xFC), pc == 2);
    gb_score_dist(&io, dist);
    if (!io.askedWeapon) return true;
    if (!WeaponOrig(st, p.owner, cand)) return true;                             // 0x9F5CDE
    Field<uint8_t*>(st, 0x18) = cand;                                            // 0x9F5CF1
    if (memcmp(st + 0x1C, &io.best, 4) != 0) memcpy(st + 0x1C, &io.best, 4);     // 0x9F5CF4
    struct { uint8_t* st; uint8_t* entry; } it{st, p.b + 8 * hit};
    st[0x20] = *FlagOrig(&it);                                                   // 0x9F5CF9 / 0x9F5D02
    return true;
}

void __fastcall ScoreHook(uint8_t* st, void*, uint8_t* cand) {
    int pc = 0;
    const Route r = RouteFor(kFnScore, pc);
    if (r == kReplace) {
        if (ScoreReplace(st, cand, pc)) InterlockedIncrement(&g_rep[kFnScore]);
        else { InterlockedIncrement(&g_fallback); ScoreOrig(st, cand); }
    } else if (r == kExe) {
        ScoreOrig(st, cand);
    } else {
        ScoreShadow(st, cand, r == kCheck, r == kCheck && pc == 2);   // shadow (replace=0) keeps gb_score as before
    }
    Summary();
}

// better: true + *out = EAX of the exe; false = run the exe
bool BetterReplace(float s, float r, int pc, uint32_t* out) {
    const double p = static_cast<double>(r) * static_cast<double>(0.8f);   // exact
    if (pc == 0 && p != 0.0 && p > -1.1754943508222875e-38 && p < 1.1754943508222875e-38) return false;   // denormal at PC24
    *out = pc == 2 ? gb_better_pc53(s, r) : gb_better(s, r);
    return true;
}
uint32_t __stdcall BetterHook(float s, float r) {
    int pc = 0;
    const Route rt = RouteFor(kFnBetter, pc);
    uint32_t res = 0;
    if (rt == kReplace) {
        if (BetterReplace(s, r, pc, &res)) { InterlockedIncrement(&g_rep[kFnBetter]); return res; }
        InterlockedIncrement(&g_fallback);
        return BetterOrig(s, r) ? 1u : 0u;
    }
    const bool g = BetterOrig(s, r);
    if (rt == kExe) return g ? 1u : 0u;
    InterlockedIncrement(&g_better);
    const uint8_t core = (rt == kCheck && pc == 2) ? gb_better_pc53(s, r) : gb_better(s, r);
    const bool differ = core != (g ? 1 : 0);
    if (differ) {
        const long k = InterlockedIncrement(&g_betterDiff);
        if (k <= 10) Log("gunbot: better DIFF #%ld: score %.7g retained %.7g game %d", k, static_cast<double>(s), static_cast<double>(r), g);
    }
    if (rt == kCheck) CheckDone(kFnBetter, differ);
    return g ? 1u : 0u;
}

void TriggerShadow(uint8_t* bot, int want, float dt, bool check) {
    GbTriggerIo io{};
    bool ok = true;
    __try { io.timer = Field<float>(bot, 0x5C); io.req = bot[0x59]; io.committed = bot[0x58]; } __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    TriggerOrig(bot, want, dt);
    InterlockedIncrement(&g_trig);
    if (!ok) { InterlockedIncrement(&g_trigSkip); return; }
    gb_trigger(&io, static_cast<uint8_t>(want), dt);
    __try {
        const bool differ = memcmp(bot + 0x5C, &io.timer, 4) != 0 || bot[0x59] != io.req || bot[0x58] != io.committed;
        if (differ) {
            const long k = InterlockedIncrement(&g_trigDiff);
            if (k <= 20)
                Log("gunbot: trigger DIFF #%ld bot %p want %d dt %.7g: game %u/%u %.7g core %u/%u %.7g", k, static_cast<void*>(bot), want & 0xFF,
                    static_cast<double>(dt), bot[0x59], bot[0x58], static_cast<double>(Field<float>(bot, 0x5C)), io.req, io.committed,
                    static_cast<double>(io.timer));
        }
        if (check) CheckDone(kFnTrigger, differ);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}
bool TriggerReplace(uint8_t* bot, int want, float dt, int pc) {
    GbTriggerIo io{};
    __try {
        if (!Ptr(*reinterpret_cast<void* const*>(bot))) return false;
        void* gun = Field<void*>(bot, 0x68);
        if (!Ptr(gun) || !Ptr(*reinterpret_cast<void* const*>(gun))) return false;
        io.timer = Field<float>(bot, 0x5C); io.req = bot[0x59]; io.committed = bot[0x58];
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    const GbTriggerIo in = io;
    if (pc == 2) gb_trigger_pc53(&io, static_cast<uint8_t>(want), dt); else gb_trigger(&io, static_cast<uint8_t>(want), dt);
    if (io.req != in.req) bot[0x59] = io.req;                                    // 0x8FEF50
    if (memcmp(&io.timer, &in.timer, 4) != 0) memcpy(bot + 0x5C, &io.timer, 4);  // 0x8FEF5D / 0x8FEF6C / 0x8FEF8E
    if (io.committed != in.committed) bot[0x58] = io.committed;                  // 0x8FEF97
    void** bvt = *reinterpret_cast<void***>(bot);
    if (void* o = reinterpret_cast<ObjFn>(bvt[0x44 / 4])(bot))                   // 0x8FEFA1
        reinterpret_cast<KindFn>((*reinterpret_cast<void***>(o))[0x5C / 4])(o, 2);  // 0x8FEFB0, result unused
    void* gun = Field<void*>(bot, 0x68);
    reinterpret_cast<SetFireFn>((*reinterpret_cast<void***>(gun))[0x1E8 / 4])(gun, bot[0x58]);   // 0x8FEFC2
    return true;
}
void __fastcall TriggerHook(uint8_t* bot, void*, int want, float dt) {
    int pc = 0;
    const Route r = RouteFor(kFnTrigger, pc);
    if (r == kReplace) {
        if (TriggerReplace(bot, want, dt, pc)) InterlockedIncrement(&g_rep[kFnTrigger]);
        else { InterlockedIncrement(&g_fallback); TriggerOrig(bot, want, dt); }
    } else if (r == kExe) {
        TriggerOrig(bot, want, dt);
    } else {
        TriggerShadow(bot, want, dt, r == kCheck);
    }
    Summary();
}

bool Retarget(uintptr_t site, uintptr_t expect, const void* hook) {
    auto* c = reinterpret_cast<uint8_t*>(site);
    int32_t rel;
    memcpy(&rel, c + 1, 4);
    if (c[0] != 0xE8 || site + 5 + rel != expect) { Log("gunbot: %08X is not call %08X - not hooked", site, expect); return false; }
    DWORD old;
    if (!VirtualProtect(c, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    const int32_t nrel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(hook) - (site + 5));
    memcpy(c + 1, &nrel, 4);
    VirtualProtect(c, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), c, 5);
    return true;
}
}  // namespace

void Install() {
    g_replace = IniInt("gunbot", "replace", 0) != 0;
    g_checkEvery = IniInt("gunbot", "check_every", 64);
    int n = 0;
    n += Retarget(0x9F5BB4, 0x71C4F0, reinterpret_cast<const void*>(&ZoneHook));
    n += Retarget(0x9F5BC1, 0x811F50, reinterpret_cast<const void*>(&Zone2Hook));
    n += Retarget(0x9F5CDE, 0x9F59F0, reinterpret_cast<const void*>(&WeaponHook));
    n += Retarget(0x9F5CF9, 0x9F5860, reinterpret_cast<const void*>(&FlagHook));
    n += Retarget(0x9F5D8E, int(::game::exe::fn::autoTarget::scoreCandidate), reinterpret_cast<const void*>(&ScoreHook));
    n += Retarget(0x9F5EA7, int(::game::exe::fn::ai::BSP_AutoTarget_SwitchAllowed), reinterpret_cast<const void*>(&BetterHook));
    n += Retarget(0x8FFF12, int(::game::exe::fn::crew::holdTrigger), reinterpret_cast<const void*>(&TriggerHook));
    g_sumAt = GetTickCount();
    ultra::AddFlush(&Summary);
    ultra::CompRegister("gunbot", g_replace ? "replace" : "shadow", &Comp);
    if (g_replace)
        Log("gunbot: selector / trigger replace (C++ core, exe checked every %d calls, PC24/PC53 only): %d/7 call sites hooked (core gunbot_core)",
            g_checkEvery, n);
    else
        Log("gunbot: selector / trigger shadow: %d/7 call sites hooked (core gunbot_core)", n);
}
}  // namespace ultra::gunbot
