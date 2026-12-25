// SENSOR B14 (08/12, ocean-64): shadow cho 0x8048A0 BSP_Recon_EvaluateSensors (luat cam bien: tam, mat na loai,
// cung huong, tran). Ban goc chay (game dung ket qua); sau do bsr_evaluate (MOD\migrate\sensor, khop bit PC24 voi
// byte exe trong Unicorn, 12/12 dot bien bi bat) chay tren cung dau vao va so found + best tung bit.
//   bsp_ultra.ini [sensor] enabled=1
//                          replace=0       ; 1: C++ lam thay exe (duoi day). Mac dinh 0 = shadow nhu cu
//                          check_every=64  ; replace=1: moi lan thu n chay exe va so; lech -> exe den het tien trinh
// Log moi 10 s: so lan goi, so lech; 20 lan lech dau co chi tiet.
//
// REPLACE (09/12 claude2 MOD\agents\claude2\replace_act_sensor, CHUA THU in game; native selftest act_sensor_selftest.cpp maps
// the vanilla exe and compares the whole object region, the callee sequence, the registers and the x87 stack with the exe):
//  - 0x8048A0 jumps to EvalThunk (naked). The C++ path leaves EAX / ECX / EDX exactly as the exe does: no table -> EAX 0,
//    ECX obs, EDX tgt; else EAX = (out & FFFFFF00h) | found, ECX = 7 * count, EDX = entry list begin (the caller 0x8068E7 reads
//    AL, MOD\migrate\logic64\tools\callsite_regs.py). Exe paths jump to / call the original with the caller's registers.
//  - x87 control word of the calling thread (MXCSR at its default 1F80h): PC24 (CW & 0F3Fh = 003Fh) -> bsr_evaluate_ex, or
//    bsr_evaluate_x87(.., 24) when bsr_plain_exact says the float core would differ (NaN / inf input, denormal product,
//    register overflow: rare, counted "x87 path"); PC53 (023Fh) -> bsr_evaluate_pc53; any other -> exe (counted).
//  - callees in the exe's order and conditions: target vt[5Ch](5), 0x8E6430(mods, 0Ch, obs) when [E0C978h] and
//    [[F88C30h]+118h], target vt[5Ch](8), 0x922DC0(target) when kind 8, 0x414DB0 on target then observer when +C8h is 0,
//    [target+1E4h] vt[1], [obs+1E4h] vt[1]; then per entry that reaches the arc test observer vt[50h]() and CRT atan2
//    0xBF701A (0x438B10 is pure arithmetic, done by the core).
//  - write set = the exe's: *out (4 bytes, also when nothing was found) when out != 0, on the table path only.
//  - our rules ([realism] sensor_env .. sonar_arc, [night]; own/ships/detection.h) change the entries that go into the core, never the core:
//    a pair that no rule touches gets the game's own list. The exe knows none of them, so with one on there is no exe check (check_every).
//  - exe fallback before any call (counted): an object or global pointer the exe dereferences is not readable (SEH), or the
//    function was switched off after a checked difference.
//
// The 64-bit helper process (bsp_logic64.exe, replace64) is gone: the 64-bit player runs this C++ in place, one path.
#include "ultra.h"
#include "bsp_sensor.h"
#include "own/mission/day_clock.h"
#include "own/ships/detection.h"                      // our rules for who sees whom: night, weather, lookouts, radar size, sonar, lights
#include "own/ships/radar_date.h"                     // the radar of that day
#include "own/weapons/director/state/settings.h"
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <xmmintrin.h>

namespace ultra::sensor {
namespace {
static_assert(sizeof(void*) == 4, "32-bit DLL only");
constexpr uintptr_t kEval = ::game::exe::fn::planes::Recon_EvaluateSensors;            // fastcall ECX obs, EDX tgt; mask, scale, float* out; RET 0Ch
const uint8_t kOrig[8] = {0x83, 0xEC, 0x2C, 0x53, 0x56, 0x57, 0x8B, 0xF9};   // sub esp,2Ch ; push ebx/esi/edi ; mov edi,ecx
constexpr uintptr_t kEnvFn = ::game::exe::fn::sea::modifierProduct, kFlag922 = ::game::exe::fn::entity::isSurfaceTargetThunk, kAtan2Crt = ::game::exe::fn::libcrt::atan2, kRefresh = ::game::exe::fn::entity::refreshWorld;
constexpr uintptr_t kFireSeconds = ::game::exe::fn::shared::fn_939F70;
constexpr size_t kRepairAt = 0xA20;                       // of a ship: exe_fields.h Ship repair

using EvalFn = char(__fastcall*)(uint8_t*, uint8_t*, uint32_t, float, float*);
using KindFn = bool(__thiscall*)(void*, int);
using CatFn = int(__thiscall*)(void*);
using HeadFn = float(__thiscall*)(void*);
using NameFn = const char*(__thiscall*)(void*);          // the name in the scene file, as FindEntity compares it
using EnvFn = float(__thiscall*)(void*, int, void*);
using BoolFn = bool(__thiscall*)(void*);
using RefreshFn = void(__thiscall*)(void*);
using DirectorFn = uint32_t(__thiscall*)(void*);
using FireFn = float(__thiscall*)(void*);                 // the seconds of fire of a ship's Repair
EvalFn g_tramp;
volatile long g_calls, g_diff, g_skip;
LARGE_INTEGER g_freq, g_last;

// ---- replace mode state (see the header)
bool g_replace;
int g_checkEvery = 64;
volatile long g_off;                    // 1 = a checked call differed: the exe for the rest of the process
volatile long g_seq, g_rep, g_fallback, g_otherPc, g_check, g_checkDiff, g_x87, g_pc53, g_badList;
volatile LONG64 g_sumQpc;               // QPC of the last replace summary ([ultra] report_s)

float __cdecl Atan2Cb(void*, float y, float x) {   // CRT _CIatan2: ST1 = y, ST0 = x
    float r;
    __asm {
        fld y
        fld x
        mov eax, kAtan2Crt
        call eax
        fstp r
    }
    return r;
}

bool Same(float a, float b) { return memcmp(&a, &b, 4) == 0; }

void Summary() {
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    const bool flush = Flushing();   // process exit (FlushReports): print once more, no exe code is called here
    // integer test: this also runs on the exe fallback path, under whatever x87 CW / MXCSR the caller has
    if (flush || now.QuadPart - g_last.QuadPart > 10 * g_freq.QuadPart) {
        g_last = now;
        Log("sensor: %ld calls, %ld differences, %ld skipped", g_calls, g_diff, g_skip);
    }
    // every [ultra] report_s (ReportMs(): 0 while FlushReports runs); QPC as the 10 s line; one thread logs each period
    const LONG64 period = LONG64(ReportMs()) * g_freq.QuadPart / 1000;
    const LONG64 last = InterlockedCompareExchange64(&g_sumQpc, 0, 0);   // atomic 64-bit read on x86
    if (g_replace && now.QuadPart - last >= period && InterlockedCompareExchange64(&g_sumQpc, now.QuadPart, last) == last) {
        Log("sensor: replace %ld by C++, exe fallback %ld, check %ld differ %ld (other x87 CW %ld; back to exe %ld) [PC53 %ld, PC24 x87 path %ld, bad list %ld]",
            g_rep, g_fallback, g_check, g_checkDiff, g_otherPc, g_off, g_pc53, g_x87, g_badList);
    }
}

char __fastcall EvalHook(uint8_t* obs, uint8_t* tgt, uint32_t mask, float scale, float* out) {
    float best0 = 0.0f;
    const char found0 = g_tramp(obs, tgt, mask, scale, out);   // ban goc (cung lam moi pose neu can)
    if (out) best0 = *out;
    InterlockedIncrement(&g_calls);
    uint8_t* ocls = Field<uint8_t*>(obs, 0x538);
    uint8_t* table = Ptr(ocls) ? Field<uint8_t*>(ocls, 0xB4) : nullptr;
    BsrIn in{};
    in.hasTable = Ptr(table) ? 1 : 0;
    const BsrEntry* ents = nullptr;
    int n = 0;
    if (in.hasTable) {
        void** vt = *reinterpret_cast<void***>(tgt);
        in.tgtKind5 = reinterpret_cast<KindFn>(vt[0x5C / 4])(tgt, 5) ? 1 : 0;
        if (in.tgtKind5) in.tgtSig = Field<float>(Field<uint8_t*>(tgt, 0x538), 0xB8);
        uint8_t* mods = At<uint8_t*>(::game::exe::var::modifiers);
        in.envOn = (At<uint8_t>(::game::exe::var::modifiersOn) && Ptr(mods) && Field<uint32_t>(mods, 0x118)) ? 1 : 0;
        if (in.envOn) in.env = reinterpret_cast<EnvFn>(kEnvFn)(mods, 0xC, obs);
        uint8_t* g = Field<uint8_t*>(At<uint8_t*>(::game::exe::var::theGame), 0x21C4);
        in.w74 = Field<float>(g, 0x74);
        in.w78 = Field<float>(g, 0x78);
        in.tgtKind8 = reinterpret_cast<KindFn>(vt[0x5C / 4])(tgt, 8) ? 1 : 0;
        if (in.tgtKind8) in.tgtFlag922 = reinterpret_cast<BoolFn>(kFlag922)(tgt) ? 1 : 0;
        in.tx = Field<float>(tgt, 0xFC); in.tz = Field<float>(tgt, 0x104);
        in.ox = Field<float>(obs, 0xFC); in.oz = Field<float>(obs, 0x104);
        void** ovt = *reinterpret_cast<void***>(obs);
        in.obsHeading = reinterpret_cast<HeadFn>(ovt[0x50 / 4])(obs);
        in.tgtSlot = Field<float>(tgt, 0x1F4 + 0x34 * Field<int>(obs, 0x54));
        in.mask = mask;
        in.scale = scale;
        void* tc = tgt + 0x1E4;
        void* oc = obs + 0x1E4;
        const int catT = reinterpret_cast<CatFn>((*reinterpret_cast<void***>(tc))[1])(tc);
        const int catO = reinterpret_cast<CatFn>((*reinterpret_cast<void***>(oc))[1])(oc);
        uint8_t* lst = table + 8 + (catO * 8 + catT) * 0xC;
        ents = Field<const BsrEntry*>(lst, 0);
        n = Field<int>(lst, 4);
        if (!Ptr(ents) || n < 0 || n > 4096) { InterlockedIncrement(&g_skip); return found0; }
    }
    float best1 = 0.0f;
    const int found1 = bsr_evaluate(&in, ents, n, Atan2Cb, nullptr, &best1);
    if ((found1 != 0) != (found0 != 0) || (out && in.hasTable && !Same(best0, best1))) {
        if (InterlockedIncrement(&g_diff) <= 20)
            Log("sensor: DIFF found orig %d lib %d, best orig %g lib %g (n %d, mask %08X)", found0, found1, best0, best1, n, mask);
    }
    Summary();
    return found0;
}

// ---------------------------------------------------------------- replace
int CwPc() {   // 24 / 53, 0 = other (x87 rounding / precision / masks, or MXCSR not 1F80h: the C++ cores run on SSE)
    uint16_t cw = 0;
    __asm { fnstcw cw }
    if ((_mm_getcsr() & 0xFFC0u) != 0x1F80u) return 0;
    switch (cw & 0x0F3Fu) {
    case 0x003Fu: return 24;
    case 0x023Fu: return 53;
    default: return 0;
    }
}
float __cdecl HeadCb(void* obs) { return reinterpret_cast<HeadFn>((*reinterpret_cast<void***>(obs))[0x50 / 4])(obs); }   // 0x804AE4

// every pointer the exe dereferences before its first call, and the ones after it that do not depend on a callee's answer
bool Pre(uint8_t* obs, uint8_t* tgt, uint8_t*& ocls, bool& table) {
    __try {
        ocls = Field<uint8_t*>(obs, 0x538);
        if (!Ptr(ocls)) return false;
        uint8_t* t = Field<uint8_t*>(ocls, 0xB4);
        table = t != nullptr;                                    // 0x8048B4 neg ; sbb: any non-zero value
        if (!table) return true;
        if (!Ptr(t)) return false;
        void** vt = *reinterpret_cast<void***>(tgt);
        if (!Ptr(vt) || !Ptr(vt[0x5C / 4]) || !Ptr(*reinterpret_cast<void* const*>(obs))) return false;
        if (!Ptr(*reinterpret_cast<void* const*>(tgt + 0x1E4)) || !Ptr(*reinterpret_cast<void* const*>(obs + 0x1E4))) return false;
        if (At<uint8_t>(::game::exe::var::modifiersOn)) {
            uint8_t* mods = At<uint8_t*>(::game::exe::var::modifiers);
            if (!Ptr(mods)) return false;
            (void)Field<uint32_t>(mods, 0x118);
        }
        uint8_t* w = At<uint8_t*>(::game::exe::var::theGame);
        if (!Ptr(w) || !Ptr(Field<uint8_t*>(w, 0x21C4))) return false;
        (void)Field<float>(Field<uint8_t*>(w, 0x21C4), 0x78);
        (void)tgt[0xC8]; (void)obs[0xC8]; (void)Field<float>(tgt, 0x104); (void)Field<float>(obs, 0x104); (void)Field<int>(obs, 0x54);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool SlotRead(const uint8_t* obs, const uint8_t* tgt, float& v) {
    __try { v = Field<float>(tgt, 0x1F4 + 0x34 * Field<int>(obs, 0x54)); return true; }   // 0x804B45 (only when an entry passes)
    __except (EXCEPTION_EXECUTE_HANDLER) { v = 0.0f; return false; }
}

// the exe's reads and calls of 0x8048A0 up to the entry loop, in its order (table != 0, Pre passed)
void Gather(uint8_t* obs, uint8_t* tgt, uint32_t mask, float scale, uint8_t* ocls, BsrIn& in, const BsrEntry*& ents, int& n, uint32_t& lstBegin, uint32_t& catT) {
    in = BsrIn{};
    in.hasTable = 1;
    in.tgtKind5 = reinterpret_cast<KindFn>((*reinterpret_cast<void***>(tgt))[0x5C / 4])(tgt, 5) ? 1 : 0;   // 0x8048D5
    if (in.tgtKind5) in.tgtSig = Field<float>(Field<uint8_t*>(tgt, 0x538), 0xB8);                        // 0x8048E7
    if (At<uint8_t>(::game::exe::var::modifiersOn)) {
        uint8_t* mods = At<uint8_t*>(::game::exe::var::modifiers);
        if (Field<uint32_t>(mods, 0x118)) {
            in.envOn = 1;
            in.env = reinterpret_cast<EnvFn>(kEnvFn)(mods, 0xC, obs);                                     // 0x80491E
        }
    }
    in.w74 = Field<float>(Field<uint8_t*>(At<uint8_t*>(::game::exe::var::theGame), 0x21C4), 0x74);                       // 0x80493B
    in.tgtKind8 = reinterpret_cast<KindFn>((*reinterpret_cast<void***>(tgt))[0x5C / 4])(tgt, 8) ? 1 : 0;   // 0x80497F
    if (in.tgtKind8) {
        in.tgtFlag922 = reinterpret_cast<BoolFn>(kFlag922)(tgt) ? 1 : 0;                                  // 0x804987
        if (!in.tgtFlag922) in.w78 = Field<float>(Field<uint8_t*>(At<uint8_t*>(::game::exe::var::theGame), 0x21C4), 0x78);
    }
    if (!tgt[0xC8]) reinterpret_cast<RefreshFn>(kRefresh)(tgt);                                         // 0x8049C4
    in.tx = Field<float>(tgt, 0xFC); in.tz = Field<float>(tgt, 0x104);
    if (!obs[0xC8]) reinterpret_cast<RefreshFn>(kRefresh)(obs);                                         // 0x8049F0
    in.ox = Field<float>(obs, 0xFC); in.oz = Field<float>(obs, 0x104);
    uint8_t* table = Field<uint8_t*>(ocls, 0xB4);                                                        // 0x804A0E (again)
    void* tc = tgt + 0x1E4;
    void* oc = obs + 0x1E4;
    catT = static_cast<uint32_t>(reinterpret_cast<CatFn>((*reinterpret_cast<void***>(tc))[1])(tc));   // 0x804A67
    const uint32_t catO = static_cast<uint32_t>(reinterpret_cast<CatFn>((*reinterpret_cast<void***>(oc))[1])(oc));   // 0x804A76
    const uint8_t* lst = table + 8 + (catO * 8 + catT) * 0xC;
    lstBegin = Field<uint32_t>(lst, 0);
    ents = reinterpret_cast<const BsrEntry*>(static_cast<uintptr_t>(lstBegin));
    n = Field<int>(lst, 4);
    in.mask = mask;
    in.scale = scale;
    if (!SlotRead(obs, tgt, in.tgtSlot)) InterlockedIncrement(&g_badList);
    if (n < 0) {   // the exe would walk memory until it faults; nothing sane to copy
        if (InterlockedIncrement(&g_badList) <= 5) Log("sensor: replace: entry count %d < 0 (obs %p) - no entry evaluated", n, static_cast<void*>(obs));
        n = 0;
    }
}

int Compute(int pc, const BsrIn& in, const BsrEntry* e, int n, uint8_t* obs, float* best, uint32_t* held) {
    if (pc == 53) { InterlockedIncrement(&g_pc53); return bsr_evaluate_pc53(&in, e, n, Atan2Cb, HeadCb, obs, best, held); }
    if (bsr_plain_exact(&in, e, n)) return bsr_evaluate_ex(&in, e, n, Atan2Cb, HeadCb, obs, best, held);
    InterlockedIncrement(&g_x87);
    return bsr_evaluate_x87(&in, e, n, Atan2Cb, HeadCb, obs, best, 24, held);
}

// what our rules must know of this call (Gather has read most of it)
detection::Pair PairOf(const BsrIn& in, uint8_t* obs, uint8_t* tgt, uint8_t* ocls, uint32_t catT) {
    detection::Pair p;
    p.observer = obs; p.target = tgt;
    p.observerSide = Field<int>(obs, 0x54); p.targetSide = Field<int>(tgt, 0x54);
    p.observerClass = Field<int>(ocls, 0x70);
    if (in.tgtKind5) { p.targetClass = Field<int>(Field<uint8_t*>(tgt, 0x538), 0x70); p.signature = in.tgtSig; }
    p.ox = in.ox; p.oy = Field<float>(obs, 0x100); p.oz = in.oz;
    p.tx = in.tx; p.ty = Field<float>(tgt, 0x100); p.tz = in.tz;
    const float env = in.envOn ? in.env : 1.0f;
    p.factors = env * env * p.signature * (in.w74 * in.w74);                // as the core: 0x80494D..0x8049B5
    if (in.tgtKind8 && !in.tgtFlag922) p.factors *= in.w78 * in.w78;
    p.isBoat = in.tgtKind8 != 0;
    p.targetState = static_cast<int>(catT);
    day_clock::now(p.day);
    p.now = At<float>(::game::exe::var::gameTime);
    p.isShip = in.tgtKind5 && reinterpret_cast<KindFn>((*reinterpret_cast<void***>(tgt))[0x5C / 4])(tgt, 6);
    if (detection::needsFlash(p)) {
        const uint32_t director = reinterpret_cast<DirectorFn>((*reinterpret_cast<void***>(tgt))[0x114 / 4])(tgt);
        if (director) p.lastMainShot = ::weapons::director::settingsOf(director).lastMainShot;
    }
    if (detection::needsFire(p)) p.fireSeconds = reinterpret_cast<FireFn>(kFireSeconds)(tgt + kRepairAt);
    p.radarMost = radar_date::mostNow(p.observerClass, radar_date::asksName(p.observerClass) ? reinterpret_cast<NameFn>((*reinterpret_cast<void***>(obs))[0x10 / 4])(obs) : nullptr);
    if (detection::needsHeading(p)) p.heading = HeadCb(obs);
    return p;
}
static_assert(sizeof(detection::Entry) == sizeof(BsrEntry) && offsetof(detection::Entry, distSq) == offsetof(BsrEntry, rangeSq) &&
              offsetof(detection::Entry, raw) == offsetof(BsrEntry, kindBit) && offsetof(detection::Entry, hasArc) == offsetof(BsrEntry, hasArc), "one entry of a recon table");

// the game's rule on the entries that hold now. isPass: the recon pass asks (then the crew acts on what it sees), else somebody who only wants to know
int Evaluate(int pc, const BsrIn& in, const BsrEntry* e, int n, uint8_t* obs, uint8_t* tgt, uint8_t* ocls, uint32_t catT, float* best, bool isPass) {
    if (!detection::active()) return Compute(pc, in, e, n, obs, best, nullptr);
    const detection::Pair pair = PairOf(in, obs, tgt, ocls, catT);
    const detection::Factors factors = detection::factorsOf(pair);
    const detection::Entries given{reinterpret_cast<const detection::Entry*>(e), n};
    const detection::Entries now = detection::entriesNow(pair, factors, given.first, n, in.mask);
    uint32_t held = 0;
    const int found = Compute(pc, in, reinterpret_cast<const BsrEntry*>(now.first), now.count, obs, best, &held);
    if (isPass) detection::seen(pair, factors, given, now, held);
    return found;
}

struct SensCtx {          // on EvalThunk's stack
    uint32_t eax, ecx, edx;   // +0 / +4 / +8: registers to leave (C++ path)
    uint8_t* obs;
    uint8_t* tgt;
    uint32_t mask;
    float scale;
    float* out;
    uint8_t* ocls;
    int pc;
    bool table;
};
static_assert(sizeof(SensCtx) <= 64 && offsetof(SensCtx, eax) == 0 && offsetof(SensCtx, ecx) == 4 && offsetof(SensCtx, edx) == 8, "EvalThunk frame");

void CheckDone(bool differ) {
    InterlockedIncrement(&g_check);
    if (!differ) return;
    InterlockedIncrement(&g_checkDiff);
    if (InterlockedExchange(&g_off, 1) == 0)
        Log("sensor: replace: a checked call differs from the exe, 0x8048A0 runs the exe for the rest of the process");
}

int ToExe() {   // counted fallback; the 60 s line must also come when every call goes to the exe (switched off, other CW)
    InterlockedIncrement(&g_fallback);
    Summary();
    return 1;
}

// 0 = done by C++ (registers in c), 1 = run the exe, 2 = run the exe and then SensCheck (sampled check)
int __fastcall SensDecide(uint8_t* obs, uint8_t* tgt, uint32_t mask, float scale, float* out, SensCtx* c) {
    c->obs = obs; c->tgt = tgt; c->mask = mask; c->scale = scale; c->out = out;
    if (g_off) return ToExe();
    const int pc = CwPc();
    if (!pc) { InterlockedIncrement(&g_otherPc); return ToExe(); }
    c->pc = pc;
    if (!Pre(obs, tgt, c->ocls, c->table)) return ToExe();
    if (g_checkEvery > 0 && !detection::active() && InterlockedIncrement(&g_seq) % g_checkEvery == 0) return 2;
    InterlockedIncrement(&g_rep);
    if (!c->table) {                                             // 0x8048C1: AL = 0 (EAX 0), nothing called or written
        c->eax = 0;
        c->ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obs));
        c->edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tgt));
        Summary();
        return 0;
    }
    BsrIn in;
    const BsrEntry* ents;
    int n;
    uint32_t begin, catT;
    Gather(obs, tgt, mask, scale, c->ocls, in, ents, n, begin, catT);
    float best = 0.0f;
    const int found = Evaluate(pc, in, ents, n, obs, tgt, c->ocls, catT, &best, true);
    if (out) memcpy(out, &best, 4);                              // 0x804BC3
    c->eax = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)) & 0xFFFFFF00u) | (found ? 1u : 0u);   // 0x804BB4 / 0x804BC7
    c->ecx = static_cast<uint32_t>(n) * 7u;                      // 0x804B9D lea ; sub (count re-read: unchanged)
    c->edx = begin;                                              // 0x804B9A / 0x804A95
    Summary();
    return 0;
}
// after the exe ran (check path): same reads and queries again, the core for the thread's precision, compare everything
void __fastcall SensCheck(SensCtx* c, const uint32_t* regs) {   // regs: EDX, ECX, EAX the exe left
    InterlockedIncrement(&g_calls);
    uint32_t eax, ecx, edx;
    float best = 0.0f;
    bool differ = false;
    if (!c->table) {
        eax = 0;
        ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c->obs));
        edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c->tgt));
    } else {
        BsrIn in;
        const BsrEntry* ents;
        int n;
        uint32_t begin, catT;
        Gather(c->obs, c->tgt, c->mask, c->scale, c->ocls, in, ents, n, begin, catT);
        const int found = Compute(c->pc, in, ents, n, c->obs, &best, nullptr);
        eax = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c->out)) & 0xFFFFFF00u) | (found ? 1u : 0u);
        ecx = static_cast<uint32_t>(n) * 7u;
        edx = begin;
        if (c->out && !Same(*c->out, best)) differ = true;
    }
    if (regs[2] != eax || regs[1] != ecx || regs[0] != edx) differ = true;
    if (differ && InterlockedIncrement(&g_diff) <= 20)
        Log("sensor: DIFF (replace check, PC%d): exe EAX %08X ECX %08X EDX %08X best %g, C++ %08X %08X %08X best %g", c->pc, regs[2], regs[1],
            regs[0], c->out ? double(*c->out) : 0.0, eax, ecx, edx, double(best));
    CheckDone(differ);
    Summary();
}

// detection.h holds(): the same question outside the recon pass
int Holds(uint8_t* obs, uint8_t* tgt, uint32_t senses) {
    const int pc = CwPc();
    uint8_t* ocls;
    bool table;
    if (!pc || !Pre(obs, tgt, ocls, table)) return -1;
    if (!table) return 0;
    BsrIn in;
    const BsrEntry* ents;
    int n;
    uint32_t begin, catT;
    Gather(obs, tgt, senses, 1.0f, ocls, in, ents, n, begin, catT);
    float best;
    return Evaluate(pc, in, ents, n, obs, tgt, ocls, catT, &best, false) ? 1 : 0;
}
// detection.h sightMetres(): how far the eyes of this observer reach against this target
float SightMetres(uint8_t* obs, uint8_t* tgt, bool inTheDark) {
    uint8_t* ocls;
    bool table;
    if (!CwPc() || !Pre(obs, tgt, ocls, table)) return -1.0f;
    if (!table) return 0.0f;
    BsrIn in;
    const BsrEntry* ents;
    int n;
    uint32_t begin, catT;
    Gather(obs, tgt, 1u << realism::kVision, 1.0f, ocls, in, ents, n, begin, catT);
    detection::Pair pair = PairOf(in, obs, tgt, ocls, catT);
    pair.inTheDark = inTheDark;
    const detection::Entries now = detection::entriesNow(pair, detection::factorsOf(pair), reinterpret_cast<const detection::Entry*>(ents), n, in.mask);
    return detection::reachOf(pair, now, realism::kVision);
}

void* g_decideFn = reinterpret_cast<void*>(&SensDecide);
void* g_checkFn = reinterpret_cast<void*>(&SensCheck);

// fastcall ECX obs, EDX tgt; stack mask, scale, out; ret 0Ch (as 0x8048A0)
__declspec(naked) void EvalThunk() {
    __asm {
        push ebp
        mov ebp, esp                    ; [ebp+8] mask, [ebp+12] scale, [ebp+16] out
        sub esp, 64                     ; SensCtx at [ebp-64]
        push eax
        push ecx
        push edx
        lea eax, [ebp-64]
        push eax                        ; ctx
        push dword ptr [ebp+16]         ; out
        push dword ptr [ebp+12]         ; scale
        push dword ptr [ebp+8]          ; mask
        call dword ptr [g_decideFn]     ; __fastcall(ecx = obs, edx = tgt, mask, scale, out, ctx)
        test eax, eax
        jnz exe
        mov eax, [ebp-64]
        mov ecx, [ebp-60]
        mov edx, [ebp-56]
        mov esp, ebp
        pop ebp
        ret 12
    exe:
        cmp eax, 1
        pop edx
        pop ecx
        pop eax
        jne check
        mov esp, ebp
        pop ebp
        jmp dword ptr [g_tramp]         ; the exe, as if called by the caller
    check:
        push dword ptr [ebp+16]
        push dword ptr [ebp+12]
        push dword ptr [ebp+8]
        call dword ptr [g_tramp]
        push eax
        push ecx
        push edx
        lea ecx, [ebp-64]
        mov edx, esp                    ; EDX, ECX, EAX of the exe
        call dword ptr [g_checkFn]
        pop edx
        pop ecx
        pop eax
        mov esp, ebp
        pop ebp
        ret 12
    }
}

// COMP line (MOD/native/COMP_LINE.md, 09/12): chi doc bo dem (luong reporter / luc thoat).
//   replace: calls = C++ (ke ca cau tra loi worker 64-bit) + lan kiem; fallback = ToExe (CW khac, con tro hong, sau khi tat);
//            bad = lan kiem lech (ca worker) + bad list (entry count < 0 / slot khong doc duoc)
//   shadow : calls = lan so, bad = lech; skipped (bang hong) khong so
void Comp(CompStats& s) {
    if (g_replace) {
        s.calls = g_rep + g_check;
        s.fallback = g_fallback;
        s.bad = g_checkDiff + g_badList;
        s.mode = g_off ? "off" : "replace";
    } else {
        s.calls = g_calls; s.bad = g_diff; s.mode = "shadow";
    }
}

}  // namespace

void Install() {
    g_replace = IniInt("sensor", "replace", 0) != 0;
    g_checkEvery = IniInt("sensor", "check_every", 64);
    QueryPerformanceFrequency(&g_freq);
    QueryPerformanceCounter(&g_last);
    g_sumQpc = g_last.QuadPart;
    AddFlush(&Summary);   // one more summary at exit (FlushReports); also when every call went to the exe
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!t) { Log("sensor: trampoline alloc failed - NOT installed"); return; }
    memcpy(t, kOrig, sizeof kOrig);
    t[8] = 0xE9;
    const int32_t rel = int32_t((kEval + 8) - (uintptr_t(t) + 13));
    memcpy(t + 9, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    g_tramp = reinterpret_cast<EvalFn>(t);
    if (g_replace) {
        if (HookJmp("sensor", kEval, kOrig, sizeof kOrig, reinterpret_cast<const void*>(&EvalThunk))) {
            RegisterCalls(nullptr, kEval, "sensor", nullptr, [](unsigned long long& n) {
                n = static_cast<unsigned long long>(static_cast<unsigned long>(g_rep))
                    + static_cast<unsigned long>(g_check) + static_cast<unsigned long>(g_fallback);
                return true;
            });
            Log("sensor: 0x8048A0 -> EvalThunk (replace: C++ core bsr_evaluate / _pc53, exe checked every %d calls, PC24/PC53 only)", g_checkEvery);
            CompRegister("sensor", "replace", &Comp);
        }
    } else if (HookJmpCounted("sensor", kEval, kOrig, sizeof kOrig, reinterpret_cast<const void*>(&EvalHook), &g_calls)) {
        Log("sensor: 0x8048A0 -> EvalHook (shadow, B14)");
        CompRegister("sensor", "shadow", &Comp);
    }
}
}  // namespace ultra::sensor

namespace detection {
int holds(const void* observer, const void* target, std::uint32_t senses) {
    return ultra::sensor::Holds(static_cast<uint8_t*>(const_cast<void*>(observer)), static_cast<uint8_t*>(const_cast<void*>(target)), senses);
}
float sightMetres(const void* observer, const void* target, bool inTheDark) {
    return ultra::sensor::SightMetres(static_cast<uint8_t*>(const_cast<void*>(observer)), static_cast<uint8_t*>(const_cast<void*>(target)), inTheDark);
}
}  // namespace detection
