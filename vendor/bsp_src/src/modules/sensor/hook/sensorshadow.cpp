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
//  - exe fallback before any call (counted): an object or global pointer the exe dereferences is not readable (SEH), or the
//    function was switched off after a checked difference.
//
// SENSOR64 (09/12 claude2 b14_sensor_bit64, CHUA THU trong game / NOT YET TESTED in game): [sensor] replace=1 replace64=1.
// The rule runs in the 64-bit worker bsp_logic64.exe (op 0x2D0 / 0x2D1, include\lg_sensor.h), one round trip per recon
// rebuild 0x8073C0 of one side (= every 0x8048A0 call of its 194 passes 0x806840):
//  - 0x806840 BSP_Recon_RunSensorPass is hooked (PassHook). Its first pass of a rebuild (a1 = this+4C0h, a2 = this+DD8h)
//    walks the 194 lists this+4C0h+0Ch*k exactly as 0x806840 will (skip [[E188A8h]+1FE4h] == 2 and slot+10h != 0, observer
//    filter vt[5Ch](5)) and gathers every (observer, target) call with Gather() (the exe's callees in its order), the entry
//    list, and once per call observer vt[50h]() + CRT atan2 when the list has an arc entry. One OP_SENSOR_PLAN, wait
//    budget_us, one OP_SENSOR_RES. The worker replays the slot accumulation of 0x805AF0 / 0x805BE0 between the targets.
//  - each 0x8048A0 call of those passes takes the next planned call if obs / tgt / mask / scale / pass / x87 PC match, and
//    re-reads every memory input it would use (table, +C8h refresh flags, positions, sig, weather, mod switch, list begin /
//    count, the entry bytes, and the slot = the worker's slotIn bits). All equal -> the worker's found / best, registers as
//    above. Otherwise the local replace path below (Gather again, C++ core) - counted ("stale", "local", "mismatch").
//  - [sensor] recheck_calls=1 (default, exact): the call also asks the exe's callees again in the exe's order and conditions
//    (Gather: target vt[5Ch](5)/(8), 0x8E6430, 0x922DC0, 0x414DB0, the two category getters) and compares with the plan, then
//    asks observer vt[50h]() + CRT atan2 exactly as many times as the worker's replay reached an arc test (SensorRes flags
//    >> 8), with the plan's arguments; a different heading / atan2 answer -> local replay of the arc tests (C++ core).
//    So the exe's call sequence and the bits are those of the exe even when a listener changes a getter mid-rebuild.
//    recheck_calls=0 (fast): memory inputs only, the getters are trusted from plan time (a getter changed by a listener
//    between plan and call is NOT seen: offline 36 / 300 cases differ in that test, 0 without such a change).
//    The sampled check (check_every) runs the exe on the same call and compares; a difference sends 0x8048A0 back to
//    the exe for the rest of the process (as replace=1).
//  - worker down / busy / timeout / plan too big / other x87 CW: no plan, every call takes the local path (same bits).
//  - [sensor] capture=N: the first N plans + the worker's answers -> bsp_sensor64_cap.bin (test\sensor64_test.exe run).
// REPORT FIX (claude2 as1_fix 09/12, CHUA THU trong game): BIT64_AS1 (laptop 13:16) printed "sensor64 pass: hooked 00806840"
// and the 10 s "sensor: N calls" lines, but no "sensor: replace" / "sensor64:" line in 4 minutes and none at exit: that
// summary was gated on GetTickCount >= 60 s since Install, checked only inside 0x8048A0 calls, and had no exit flush.
// Now: the replace + sensor64 summary every [ultra] report_s (ReportMs(), default 20 s; QPC like the 10 s line), also
// checked at every recon rebuild (PassHook), and once more at exit (AddFlush; Flushing() -> ReportMs() = 0). The sensor64
// line also counts the 0x806840 entries (passes, rebuilds = first passes, other callers), and the first 5 rebuilds without
// a plan log why (sizes included). Disassembly check (as1_fix, bsp_vanilla.exe MD5 06154A80 and the game exe F619B431):
// the only caller of 0x8048A0 is 0x8068E7 inside 0x806840; 0x806840 is called only from 0x807556 / 0x807574 inside the
// rebuild 0x8073C0 (2 x 61h lists from this+4C0h, ECX = this, a2 = this+DD8h); no feature of bsp_ultra.dll hooks either.
// So every "sensor: N calls" counted in that run went through 0x806840: the hook address is right.
// MIRROR (C1 readers, claude_sub world_readers 14/12/2026; compared in flight A101: 932,124 of 932,124 positions and bearings equal): this DLL
// sends no positions and no atan2 bearings. MakePlan builds the plan (the exe's callees, which also refresh dirty poses, 0x414DB0), then
// writes a mirror frame (world_reader.cpp FrameNow), then asks: the worker takes both from that frame. Needs BSP.exe with
// logic=host. Without a mirror (BSP.exe absent) there is no plan and every call runs in the DLL's C++ core; a single call the mirror
// cannot answer does the same. Both are counted by reason, first 40 logged ("sensor64: mirror FALLBACK", BSPCHECK sensor_mirror).
#define _CRT_SECURE_NO_WARNINGS
#include "ultra.h"
#include "../../../dll/features/world_reader.h"
#include "bsp_sensor.h"
#include "lg_client.h"
#include "lg_sensor.h"
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <unordered_map>
#include <vector>
#include <xmmintrin.h>

namespace ultra::sensor {
namespace {
static_assert(sizeof(void*) == 4, "32-bit DLL only");
constexpr uintptr_t kEval = ::game::exe::fn::planes::Recon_EvaluateSensors;            // fastcall ECX obs, EDX tgt; mask, scale, float* out; RET 0Ch
const uint8_t kOrig[8] = {0x83, 0xEC, 0x2C, 0x53, 0x56, 0x57, 0x8B, 0xF9};   // sub esp,2Ch ; push ebx/esi/edi ; mov edi,ecx
constexpr uintptr_t kEnvFn = ::game::exe::fn::sea::modifierProduct, kFlag922 = ::game::exe::fn::entity::isSurfaceTargetThunk, kAtan2Crt = ::game::exe::fn::libcrt::atan2, kRefresh = ::game::exe::fn::entity::refreshWorld;

using EvalFn = char(__fastcall*)(uint8_t*, uint8_t*, uint32_t, float, float*);
using KindFn = bool(__thiscall*)(void*, int);
using CatFn = int(__thiscall*)(void*);
using HeadFn = float(__thiscall*)(void*);
using EnvFn = float(__thiscall*)(void*, int, void*);
using BoolFn = bool(__thiscall*)(void*);
using RefreshFn = void(__thiscall*)(void*);
EvalFn g_tramp;
volatile long g_calls, g_diff, g_skip;
LARGE_INTEGER g_freq, g_last;

// ---- replace mode state (see the header)
bool g_replace;
int g_checkEvery = 64;
volatile long g_off;                    // 1 = a checked call differed: the exe for the rest of the process
volatile long g_seq, g_rep, g_fallback, g_otherPc, g_check, g_checkDiff, g_x87, g_pc53, g_badList;
volatile LONG64 g_sumQpc;               // QPC of the last replace / sensor64 summary ([ultra] report_s)

// ---- SENSOR64 state (see the header)
bool g_r64;
bool g_r64Hooked;                       // COMP label: R64AtExit clears g_r64 before the exit COMP line is printed
lg::Client g_cl;
bool g_clOk;
SRWLOCK g_clLock = SRWLOCK_INIT;        // one plan in the channel at a time; other threads take the local path
uint32_t g_tick, g_planSeq;
double g_budget = 3000;
uint32_t g_maxItems = 65536;
bool g_recheckCalls = true;             // [sensor] recheck_calls=1 (default): the callees again at the call, in the exe's order
volatile long g_p64Plans, g_p64NoPlan, g_p64Busy, g_p64NoAns, g_p64TooBig, g_p64Fault, g_p64Items, g_p64Down;   // plans
volatile long g_r64Ans, g_r64Local, g_r64Stale, g_r64Mismatch, g_r64Unused, g_r64Check, g_r64CheckDiff, g_r64ArcDiff;   // calls
volatile long g_passCalls, g_passFirst, g_passOther, g_failLogs, g_firstPlanLogged;   // 0x806840 entries; plan diagnostics
FILE* g_cap;
long g_capLeft;
// ---- C1 readers: mirror (see the header)
volatile long g_mPlans2, g_mPlansOld, g_mAsked, g_mNoPos, g_mWhy[lg::SN_COUNT], g_mLogged;
volatile long g_mWaitUs, g_mWaitMax;
const char* const kMirWhy[lg::SN_COUNT] = {"-", "no world mirror in the worker's process (logic=worker)", "the mirror thread had not applied the frame in time",
    "target has no row in the mirror (gather filter)", "observer has no row in the mirror (gather filter)", "target's pose was stale when the frame was written",
    "observer's pose was stale when the frame was written", "atan2 next to a float rounding boundary"};
#ifdef SENSOR64_TEST_HOOKS
volatile long g_testCorrupt;            // offline test only (negative control): flip bit 0 of every best the worker answered
#endif
SRWLOCK g_capLock = SRWLOCK_INIT;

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
        if (g_r64)
            Log("sensor64%s: 0x806840 entries %ld (rebuilds %ld, other callers %ld); plans %ld (items %ld), no plan %ld (worker down %ld, busy %ld, no answer %ld, "
                "too big %ld, walk fault %ld); calls by 64-bit %ld, planned but local %ld, stale input %ld, arc getter changed %ld, sequence mismatch %ld, "
                "unused %ld; check %ld differ %ld; channel posted %u timeouts %u busy %u unhealthy %u ring-full %u launches %u bad ticks %u wait avg %.1f "
                "max %.1f us",
                flush ? " exit" : "", g_passCalls, g_passFirst, g_passOther, g_p64Plans, g_p64Items, g_p64NoPlan, g_p64Down, g_p64Busy, g_p64NoAns, g_p64TooBig,
                g_p64Fault, g_r64Ans, g_r64Local, g_r64Stale, g_r64ArcDiff,
                g_r64Mismatch, g_r64Unused, g_r64Check, g_r64CheckDiff, g_cl.posted, g_cl.timeouts, g_cl.busy, g_cl.unhealthy,
                g_cl.ringFull, g_cl.launches, g_cl.badTicks, g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0, g_cl.maxWaitUs);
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
void Gather(uint8_t* obs, uint8_t* tgt, uint32_t mask, float scale, uint8_t* ocls, BsrIn& in, const BsrEntry*& ents, int& n, uint32_t& lstBegin,
            const uint8_t** lstOut = nullptr, bool* refreshed = nullptr) {   // refreshed given (C1 readers): positions are not read; true = a pose was dirty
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
    bool fresh = false;
    if (!tgt[0xC8]) { reinterpret_cast<RefreshFn>(kRefresh)(tgt); fresh = true; }                       // 0x8049C4
    if (!refreshed) { in.tx = Field<float>(tgt, 0xFC); in.tz = Field<float>(tgt, 0x104); }
    if (!obs[0xC8]) { reinterpret_cast<RefreshFn>(kRefresh)(obs); fresh = true; }                       // 0x8049F0
    if (!refreshed) { in.ox = Field<float>(obs, 0xFC); in.oz = Field<float>(obs, 0x104); }
    else *refreshed = fresh;
    uint8_t* table = Field<uint8_t*>(ocls, 0xB4);                                                        // 0x804A0E (again)
    void* tc = tgt + 0x1E4;
    void* oc = obs + 0x1E4;
    const uint32_t catT = static_cast<uint32_t>(reinterpret_cast<CatFn>((*reinterpret_cast<void***>(tc))[1])(tc));   // 0x804A67
    const uint32_t catO = static_cast<uint32_t>(reinterpret_cast<CatFn>((*reinterpret_cast<void***>(oc))[1])(oc));   // 0x804A76
    const uint8_t* lst = table + 8 + (catO * 8 + catT) * 0xC;
    if (lstOut) *lstOut = lst;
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

int Compute(int pc, const BsrIn& in, const BsrEntry* e, int n, uint8_t* obs, float* best) {
    if (pc == 53) { InterlockedIncrement(&g_pc53); return bsr_evaluate_pc53(&in, e, n, Atan2Cb, HeadCb, obs, best); }
    if (bsr_plain_exact(&in, e, n)) return bsr_evaluate_ex(&in, e, n, Atan2Cb, HeadCb, obs, best);
    InterlockedIncrement(&g_x87);
    return bsr_evaluate_x87(&in, e, n, Atan2Cb, HeadCb, obs, best, 24);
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
    bool has64;               // SENSOR64 check: compare the exe with the worker's answer of planned call idx64
    uint32_t idx64;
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

// ================================================================ SENSOR64 (lg_sensor.h)
constexpr uintptr_t kPass = ::game::exe::fn::other::BSP_Recon_RunSensorPass;            // thiscall ECX this, a1 = target list, a2 = observer list; RET 8
const uint8_t kPassOrig[7] = {0x83, 0xEC, 0x10, 0x8B, 0x44, 0x24, 0x14};   // sub esp,10h ; mov eax,[esp+14h]
constexpr uint32_t kPasses = 194;                // 0x807547 / 0x807563: 2 x 61h lists of 0Ch from this+4C0h, a2 = this+DD8h
constexpr uint32_t kMaxObs = 4096, kMaxGroups = 65536, kMaxEnt = 4096;
using PassFn = void(__thiscall*)(uint8_t*, uint8_t*, uint8_t*);
PassFn g_passTramp;

struct PlanX {                 // adapter-private per planned call: what the call must match / re-read
    uint8_t* obs;
    uint8_t* tgt;
    uint32_t pass;
    uint32_t scaleBits;
    uint8_t* table;            // [[obs+538h]+B4h] at plan time (0: no table)
    const uint8_t* lst;        // table + 8 + (catO*8 + catT)*0Ch
    uint32_t begin;
    int32_t count;
    int32_t side;              // [obs+54h]
};
struct Plan {
    bool active = false, inPass = false;
    uint32_t pc = 0, pass = 0, cursor = 0, seq = 0;
    uint8_t* self = nullptr;
    std::vector<lg::SensorSlot> slots;
    std::vector<lg::SensorGroup> groups;
    std::vector<lg::SensorItem> items;
    std::vector<lg::Legacy32_SensorEntry> ents;
    std::vector<PlanX> x;
    std::vector<lg::SensorRes> res;
    std::vector<uint8_t> buf;
    std::unordered_map<uint64_t, uint32_t> slotIdx, entIdx;
    // walk scratch (plain arrays for the SEH walker)
    std::vector<uint8_t*> wTgt, wObs, kept;
    std::vector<uint32_t> wPass;
};
thread_local Plan* t_plan;   // pointer only: no TLS constructor in the DLL
Plan* T() { if (!t_plan) t_plan = new Plan(); return t_plan; }

uint32_t Bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
float QuietF(float f) { return f != f ? float(double(f)) : f; }   // 0x8068CD fld / 0x8068DD fstp: a signaling NaN arrives quiet

// the lists 0x806840 will walk (no calls; SEH): groups (pass, target) in its order, the observer list once
int WalkLists(uint8_t* self, uint8_t** tgtOut, uint32_t* passOut, uint32_t cap, uint8_t** obsOut, uint32_t obsCap, uint32_t* nObs) {
    __try {
        const int side = Field<int>(self, 0x28);
        uint32_t no = 0;
        for (uint8_t* on = Field<uint8_t*>(self + 0xDD8, 4); on; on = Field<uint8_t*>(on, 4)) {   // 0x806899 head, 0x806910 next
            if (no >= obsCap) return -2;
            obsOut[no++] = Field<uint8_t*>(Field<uint8_t*>(on, 8), 4);                            // 0x8068B7 [[node+8]+4]
        }
        *nObs = no;
        if (Field<int>(At<uint8_t*>(::game::exe::var::theGame), 0x1FE4) == 2) return 0;                          // 0x80686A: every group skipped
        uint32_t ng = 0;
        for (uint32_t k = 0; k < kPasses; ++k) {
            for (uint8_t* n = Field<uint8_t*>(self + 0x4C0 + 0xC * k, 4); n; n = Field<uint8_t*>(n, 4)) {   // 0x806849 / 0x806984
                uint8_t* tgt = Field<uint8_t*>(Field<uint8_t*>(n, 8), 4);                         // 0x80687A
                if (Field<uint8_t>(tgt, 0x1F8 + 0x34 * side)) continue;                            // 0x806883 slot+10h
                if (ng >= cap) return -2;
                tgtOut[ng] = tgt; passOut[ng] = k; ++ng;
            }
        }
        return int(ng);
    } __except (EXCEPTION_EXECUTE_HANDLER) { return -1; }
}
bool ReadF(const uint8_t* p, float& v) { __try { memcpy(&v, p, 4); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; } }
bool ReadI(const uint8_t* p, int& v) { __try { memcpy(&v, p, 4); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; } }
bool ReadVt5(uint8_t* o) {   // observer vt[5Ch] readable
    __try { void** vt = *reinterpret_cast<void***>(o); return Ptr(vt) && Ptr(vt[0x5C / 4]); } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool CopyEnt(void* dst, const void* src, uint32_t bytes) { __try { memcpy(dst, src, bytes); return true; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; } }

uint32_t SlotOf(Plan& p, uint8_t* tgt, int side, float value) {
    const uint64_t key = (uint64_t(reinterpret_cast<uintptr_t>(tgt)) << 8) | uint8_t(side);
    auto it = p.slotIdx.find(key);
    if (it != p.slotIdx.end()) return it->second;
    const uint32_t i = uint32_t(p.slots.size());
    p.slots.push_back(lg::SensorSlot{uint32_t(reinterpret_cast<uintptr_t>(tgt)), uint32_t(side), value, 0});
    p.slotIdx.emplace(key, i);
    return i;
}

// the first 5 rebuilds without a plan: why (one line each)
void PlanFail(const char* why, uint8_t* self, long a, long b) {
    if (InterlockedIncrement(&g_failLogs) <= 5)
        Log("sensor64: rebuild %p: no plan: %s (%ld, %ld)", static_cast<void*>(self), why, a, b);
}

// builds the plan of the rebuild `self` (true = items and payload ready). Runs the callees the exe would run in the passes.
bool Build(Plan& p, uint8_t* self, int pc) {
    p.slots.clear(); p.groups.clear(); p.items.clear(); p.ents.clear(); p.x.clear(); p.slotIdx.clear(); p.entIdx.clear();
    p.wTgt.resize(kMaxGroups); p.wPass.resize(kMaxGroups); p.wObs.resize(kMaxObs);
    uint32_t nObs = 0;
    const int ng = WalkLists(self, p.wTgt.data(), p.wPass.data(), kMaxGroups, p.wObs.data(), kMaxObs, &nObs);
    if (ng < 0) {
        InterlockedIncrement(ng == -1 ? &g_p64Fault : &g_p64TooBig);
        PlanFail(ng == -1 ? "list walk fault" : "more than 65536 targets or 4096 observers", self, ng, long(nObs));
        return false;
    }
    int side = 0;
    float scale = 0.0f, clampMax = 1.0f;
    if (!ReadI(self + 0x28, side) || !ReadF(self + 0x30, scale) || !ReadF(reinterpret_cast<const uint8_t*>(0xD7A24C), clampMax)) {
        InterlockedIncrement(&g_p64Fault); PlanFail("side / scale / clamp unreadable", self, 0, 0); return false;
    }
    scale = QuietF(scale);
    if (uint64_t(ng) * nObs > g_maxItems) { InterlockedIncrement(&g_p64TooBig); PlanFail("targets x observers > max_items", self, ng, long(nObs)); return false; }
    // observer filter 0x8068B7: vt[5Ch](5) - once per observer (the exe asks again in every group)
    p.kept.clear();
    if (ng > 0)
        for (uint32_t i = 0; i < nObs; ++i) {
            uint8_t* o = p.wObs[i];
            if (!ReadVt5(o)) { InterlockedIncrement(&g_p64Fault); PlanFail("observer vtable unreadable", self, long(i), long(nObs)); return false; }
            if (reinterpret_cast<KindFn>((*reinterpret_cast<void***>(o))[0x5C / 4])(o, 5)) p.kept.push_back(o);
        }
    uint32_t lastPass = 0xFFFFFFFFu;
    for (int g = 0; g < ng; ++g) {
        uint8_t* tgt = p.wTgt[g];
        const uint32_t k = p.wPass[g];
        float accV = 0.0f;
        if (!ReadF(tgt + 0x1F4 + 0x34 * side, accV)) { InterlockedIncrement(&g_p64Fault); PlanFail("target slot unreadable", self, g, 0); return false; }
        lg::SensorGroup G{uint32_t(p.items.size()), 0, SlotOf(p, tgt, side, accV), k != lastPass ? lg::SG_PASS_START : 0u};
        lastPass = k;
        for (uint8_t* obs : p.kept) {
            lg::SensorItem it{};
            PlanX x{};
            it.obsKey = uint32_t(reinterpret_cast<uintptr_t>(obs));
            it.tgtKey = uint32_t(reinterpret_cast<uintptr_t>(tgt));
            x.obs = obs; x.tgt = tgt; x.pass = k; x.scaleBits = Bits(scale);
            uint8_t* ocls = nullptr;
            bool table = false;
            if (!Pre(obs, tgt, ocls, table)) it.flags = lg::SI_LOCAL;
            else if (table) {
                const BsrEntry* ents;
                int n;
                uint32_t begin;
                const uint8_t* lst = nullptr;
                bool refreshed;   // a dirty pose is clean now; the mirror frame is written after Build
                Gather(obs, tgt, 0xFFu, scale, ocls, it.in, ents, n, begin, &lst, &refreshed);   // the exe's callees, its order
                x.table = Field<uint8_t*>(ocls, 0xB4);
                x.lst = lst; x.begin = begin; x.count = n; x.side = Field<int>(obs, 0x54);
                it.flags = lg::SI_TABLE;
                const uint64_t ek = (uint64_t(begin) << 32) | uint32_t(n);
                auto e = p.entIdx.find(ek);
                if (e != p.entIdx.end()) it.entryFirst = e->second;
                else if (n >= 0 && n <= int(kMaxEnt)) {
                    it.entryFirst = uint32_t(p.ents.size());
                    p.ents.resize(p.ents.size() + uint32_t(n));
                    if (n && !CopyEnt(p.ents.data() + it.entryFirst, ents, uint32_t(n) * 0x1C)) { p.ents.resize(it.entryFirst); it.flags = lg::SI_LOCAL; }
                    else p.entIdx.emplace(ek, it.entryFirst);
                } else it.flags = lg::SI_LOCAL;
                it.nEntries = it.flags == lg::SI_LOCAL ? 0u : uint32_t(n);
                if (it.flags == lg::SI_TABLE) {
                    bool arc = false;
                    for (uint32_t j = 0; j < it.nEntries && !arc; ++j) arc = p.ents[it.entryFirst + j].hasArc != 0;
                    if (arc) {                                         // 0x804AE4 + 0xBF701A, once (the exe: per arc entry)
                        it.flags |= lg::SI_ARC;
                        it.heading = HeadCb(obs);                      // the bearing is the worker's
                    }
                    it.slot = SlotOf(p, tgt, x.side, it.in.tgtSlot);
                }
            }
            if (!(it.flags & lg::SI_TABLE)) it.slot = G.accSlot;   // not read by the worker
            p.items.push_back(it);
            p.x.push_back(x);
        }
        G.nItems = uint32_t(p.items.size()) - G.firstItem;
        p.groups.push_back(G);
    }
    lg::SensorPlanHdr h{};
    h.magic = lg::kSensorPlanMagic; h.seq = ++g_planSeq; h.pc = uint32_t(pc); h.passKey = uint32_t(reinterpret_cast<uintptr_t>(self));
    h.nSlots = uint32_t(p.slots.size()); h.nGroups = uint32_t(p.groups.size()); h.nItems = uint32_t(p.items.size());
    h.nEntries = uint32_t(p.ents.size()); h.clampMax = clampMax; h.side = uint32_t(side);
    h.mirrorFrame = 0;                                        // MakePlan, when the frame is written
    const size_t bytes = sizeof h + p.slots.size() * sizeof(lg::SensorSlot) + p.groups.size() * sizeof(lg::SensorGroup) +
                         p.items.size() * sizeof(lg::SensorItem) + p.ents.size() * sizeof(lg::Legacy32_SensorEntry);
    p.buf.resize(bytes);
    uint8_t* w = p.buf.data();
    auto put = [&w](const void* s, size_t n) { if (n) memcpy(w, s, n); w += n; };
    put(&h, sizeof h);
    put(p.slots.data(), p.slots.size() * sizeof(lg::SensorSlot));
    put(p.groups.data(), p.groups.size() * sizeof(lg::SensorGroup));
    put(p.items.data(), p.items.size() * sizeof(lg::SensorItem));
    put(p.ents.data(), p.ents.size() * sizeof(lg::Legacy32_SensorEntry));
    p.seq = h.seq;
    p.pc = uint32_t(pc);
    p.self = self;
    return true;
}

// class id [e+C4h] of the units the mirror does not know (names: exe table E0CD80h), first 16 distinct classes
uint32_t KindOf(uint32_t key) { __try { return Field<uint32_t>(reinterpret_cast<const uint8_t*>(uintptr_t(key)), 0xC4); } __except (EXCEPTION_EXECUTE_HANDLER) { return 0xFFFFFFFFu; } }
void LogMissing(const Plan& p, const lg::SensorMirrorSum& s) {   // under g_clLock
    static uint32_t seen[16], n;
    for (uint32_t key : s.missKey) {
        if (!key || n >= 16) return;
        const uint32_t kind = KindOf(key);
        bool known = false;
        for (uint32_t i = 0; i < n; ++i) known = known || seen[i] == kind;
        if (known) continue;
        seen[n++] = kind;
        Log("sensor64: mirror MISSING class id %X (unit %08X, plan %u): no row in the world mirror (world_exe.h UnitKind)", kind, key, p.seq);
    }
}
// C1 readers: the calls the mirror had no positions for (SR_NOPOS) run in the DLL; count them by reason
void CountNoPos(const Plan& p, const lg::SensorMirrorSum& s) {
    InterlockedExchangeAdd(&g_mWaitUs, long(s.waitedUs));
    if (long(s.waitedUs) > g_mWaitMax) g_mWaitMax = long(s.waitedUs);
    InterlockedExchangeAdd(&g_mAsked, long(s.items));
    if (!s.noPos) return;
    LogMissing(p, s);
    InterlockedExchangeAdd(&g_mNoPos, long(s.noPos));
    for (size_t i = 0; i < p.items.size(); ++i) {
        if (!(p.res[i].flags & lg::SR_NOPOS)) continue;
        const uint32_t why = p.res[i].found < lg::SN_COUNT ? p.res[i].found : 0;
        // first 40 lines, at most 10 of one reason
        if (InterlockedIncrement(&g_mWhy[why]) <= 10 && InterlockedIncrement(&g_mLogged) <= 40)
            Log("sensor64: mirror FALLBACK plan %u observer %08X target %08X: %s", p.seq, p.items[i].obsKey, p.items[i].tgtKey, kMirWhy[why]);
    }
}

void Capture(const Plan& p) {
    if (!g_cap) return;
    AcquireSRWLockExclusive(&g_capLock);
    if (g_cap && g_capLeft > 0) {
        const uint32_t hdr[4] = {0x31474E53u /* 'SNG1' */, uint32_t(p.buf.size()), uint32_t(sizeof(lg::SensorResHdr) + p.res.size() * sizeof(lg::SensorRes)), 1u};
        const lg::SensorResHdr rh{lg::kSensorResMagic, p.seq, uint32_t(p.res.size()), 0};
        fwrite(hdr, sizeof hdr, 1, g_cap);
        fwrite(p.buf.data(), 1, p.buf.size(), g_cap);
        fwrite(&rh, sizeof rh, 1, g_cap);
        if (!p.res.empty()) fwrite(p.res.data(), sizeof(lg::SensorRes), p.res.size(), g_cap);
        if (--g_capLeft == 0) { fclose(g_cap); g_cap = nullptr; }
    }
    ReleaseSRWLockExclusive(&g_capLock);
}

// first pass of a rebuild: build, one round trip, keep the answers for this thread
void MakePlan(Plan& p, uint8_t* self) {
    p.active = false;
    if (!g_r64 || g_off || !g_clOk) return;
    const int pc = CwPc();
    if (!pc) { InterlockedIncrement(&g_p64NoPlan); PlanFail("x87 CW not PC24 / PC53 (or MXCSR not 1F80h)", self, 0, 0); return; }
    if (!TryAcquireSRWLockExclusive(&g_clLock)) { InterlockedIncrement(&g_p64Busy); InterlockedIncrement(&g_p64NoPlan); return; }
    if (!g_cl.Healthy()) {                                       // worker down / starting: no plan, no callee asked twice
        g_cl.Recover();
        ReleaseSRWLockExclusive(&g_clLock);
        InterlockedIncrement(&g_p64Down); InterlockedIncrement(&g_p64NoPlan);
        PlanFail("worker not healthy (starting / down)", self, long(g_cl.launches), long(g_cl.unhealthy));
        return;
    }
    LARGE_INTEGER q0, q1;
    QueryPerformanceCounter(&q0);
    const char* why = "";
    auto noFrame = [&] {                                       // C1 readers: BSP.exe has no mirror -> no plan, every call runs in the DLL
        InterlockedIncrement(&g_mPlansOld);
        if (InterlockedIncrement(&g_mLogged) <= 40) Log("sensor64: mirror FALLBACK rebuild %p, no plan: %s", static_cast<void*>(self), why);
    };
    if (!ultra::world::reader::Ready(why)) {                   // before Build: nothing is asked for a plan that cannot be answered
        ReleaseSRWLockExclusive(&g_clLock);
        InterlockedIncrement(&g_p64NoPlan);
        noFrame();
        return;
    }
    bool ok = Build(p, self, pc);
    if (ok && p.buf.size() > g_cl.out.bytes / 2) {
        InterlockedIncrement(&g_p64TooBig); ok = false;
        PlanFail("plan bytes > half the request ring ([sensor] ring_kb)", self, long(p.buf.size()), long(g_cl.out.bytes / 2));
    }
    if (ok) {                                                  // after Build: every pose it needs is clean, nothing moves before the passes
        uint32_t frame = 0;
        ok = ultra::world::reader::FrameNow(frame, why);
        if (ok) {
            reinterpret_cast<lg::SensorPlanHdr*>(p.buf.data())->mirrorFrame = frame;
            InterlockedIncrement(&g_mPlans2);
        } else noFrame();
    }
    if (ok) {
        g_cl.Drain([](const lg::LgRec*) {});   // late answers of a timed-out plan: dropped
        const uint32_t t = ++g_tick;
        bool got = false;
        ok = g_cl.BeginTick(t, 0.0) && g_cl.Post(lg::OP_SENSOR_PLAN, p.buf.data(), uint32_t(p.buf.size()), 1) && g_cl.EndTick() &&
             g_cl.WaitDone(t, g_budget);
        if (ok) {
            g_cl.Drain([&](const lg::LgRec* r) {
                if (r->op != lg::OP_SENSOR_RES || r->tick != t || r->count != 1) return;
                const uint64_t have = r->size - sizeof(lg::LgRec);
                const auto* rh = lg::Payload<lg::SensorResHdr>(r);
                if (have < sizeof *rh || rh->magic != lg::kSensorResMagic || rh->seq != p.seq || rh->bad || rh->nItems != p.items.size() ||
                    have < sizeof *rh + uint64_t(rh->nItems) * sizeof(lg::SensorRes))
                    return;
                const auto* rs = reinterpret_cast<const lg::SensorRes*>(rh + 1);
                p.res.assign(rs, rs + rh->nItems);
                got = true;
                if (have >= sizeof *rh + uint64_t(rh->nItems) * sizeof(lg::SensorRes) + sizeof(lg::SensorMirrorSum)) {
                    const auto* ms = reinterpret_cast<const lg::SensorMirrorSum*>(rs + rh->nItems);
                    if (ms->magic == lg::kSensorMirrorMagic) CountNoPos(p, *ms);
                }
            });
            ok = got && g_cl.TickOk(t);
        }
        if (!ok) { InterlockedIncrement(&g_p64NoAns); PlanFail("no answer within budget_us (items, bytes)", self, long(p.items.size()), long(p.buf.size())); }
    }
    ReleaseSRWLockExclusive(&g_clLock);
    QueryPerformanceCounter(&q1);
    if (ok && InterlockedExchange(&g_firstPlanLogged, 1) == 0)
        Log("sensor64: first plan: rebuild %p PC%d, %u groups, %u calls, %u entries, %u bytes, build + round trip %.0f us", static_cast<void*>(self), pc,
            unsigned(p.groups.size()), unsigned(p.items.size()), unsigned(p.ents.size()), unsigned(p.buf.size()),
            double(q1.QuadPart - q0.QuadPart) * 1e6 / double(g_freq.QuadPart));
    if (!ok) { InterlockedIncrement(&g_p64NoPlan); return; }
    InterlockedIncrement(&g_p64Plans);
    InterlockedExchangeAdd(&g_p64Items, long(p.items.size()));
    p.cursor = 0;
    p.active = true;
    Capture(p);
}
void DropPlan(Plan& p) {
    if (p.active && p.cursor < p.items.size()) InterlockedExchangeAdd(&g_r64Unused, long(p.items.size() - p.cursor));
    p.active = false;
}

// 0x806840 replacement entry: plan at the first pass, follow the pass number, then the exe's pass
void __fastcall PassHook(uint8_t* self, void*, uint8_t* a1, uint8_t* a2) {
    Plan& p = *T();
    const uintptr_t d = uintptr_t(a1) - uintptr_t(self) - 0x4C0;
    const uint32_t k = (d % 0xC == 0 && d / 0xC < kPasses && a2 == self + 0xDD8) ? uint32_t(d / 0xC) : 0xFFFFFFFFu;
    InterlockedIncrement(&g_passCalls);
    if (k == 0xFFFFFFFFu) InterlockedIncrement(&g_passOther);
    if (k == 0) { InterlockedIncrement(&g_passFirst); Summary(); DropPlan(p); MakePlan(p, self); }
    else if (p.active && (self != p.self || k != p.pass + 1)) { DropPlan(p); InterlockedIncrement(&g_r64Mismatch); }
    p.pass = k;
    const bool outer = p.inPass;
    p.inPass = true;
    g_passTramp(self, a1, a2);
    p.inPass = outer;
    if (p.active && k == kPasses - 1) DropPlan(p);
}

// call time: every memory input the answer depends on, as read now (1 = all equal to the plan)
int Recheck(const lg::SensorItem& it, const PlanX& x, const lg::Legacy32_SensorEntry* ents, float slotIn, uint8_t* obs, uint8_t* tgt) {
    __try {
        uint8_t* ocls = Field<uint8_t*>(obs, 0x538);
        if (Field<uint8_t*>(ocls, 0xB4) != x.table) return 0;
        if (!x.table) return 1;
        if (!tgt[0xC8] || !obs[0xC8]) return 0;                                         // the exe would refresh the pose now
        if (it.in.tgtKind5 && Bits(Field<float>(Field<uint8_t*>(tgt, 0x538), 0xB8)) != Bits(it.in.tgtSig)) return 0;
        uint8_t* mods = At<uint8_t*>(::game::exe::var::modifiers);
        const bool envOn = At<uint8_t>(::game::exe::var::modifiersOn) && Field<uint32_t>(mods, 0x118) != 0;
        if (envOn != (it.in.envOn != 0)) return 0;
        uint8_t* w = Field<uint8_t*>(At<uint8_t*>(::game::exe::var::theGame), 0x21C4);
        if (Bits(Field<float>(w, 0x74)) != Bits(it.in.w74)) return 0;
        if (it.in.tgtKind8 && !it.in.tgtFlag922 && Bits(Field<float>(w, 0x78)) != Bits(it.in.w78)) return 0;
        if (Field<uint32_t>(x.lst, 0) != x.begin || Field<int32_t>(x.lst, 4) != x.count) return 0;
        if (x.count > 0 && memcmp(reinterpret_cast<const void*>(uintptr_t(x.begin)), ents, size_t(x.count) * 0x1C) != 0) return 0;
        if (Field<int>(obs, 0x54) != x.side) return 0;
        if (Bits(Field<float>(tgt, 0x1F4 + 0x34 * x.side)) != Bits(slotIn)) return 0;      // 0x804B45
        return 1;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return 0; }
}

bool SameEnt(const void* a, const void* b, size_t bytes) { __try { return memcmp(a, b, bytes) == 0; } __except (EXCEPTION_EXECUTE_HANDLER) { return false; } }
// the inputs Gather() just read at the call (exe order) = the planned ones, with the slot the worker carried
bool SameAsPlan(const Plan& p, uint32_t i, const BsrIn& in, const BsrEntry* ents, int n, uint32_t begin, uint8_t* ocls) {
    const lg::SensorItem& it = p.items[i];
    const PlanX& x = p.x[i];
    BsrIn want = it.in;
    want.tgtSlot = p.res[i].slotIn;
    BsrIn have = in;
    have.tx = have.tz = have.ox = have.oz = 0.0f;                // the plan has none (C1 readers: they are the worker's)
    return memcmp(&have, &want, sizeof have) == 0 && begin == x.begin && n == x.count && Field<uint8_t*>(ocls, 0xB4) == x.table &&
           (n <= 0 || SameEnt(ents, p.ents.data() + it.entryFirst, size_t(n) * 0x1C));
}
// replay for the local core after an arc callee answered differently: the first `n` (heading, atan2) pairs were asked already
struct ArcReplay { uint8_t* obs; uint32_t n, hUsed, aUsed; const float* h; const float* a; };
float __cdecl HeadReplay(void* c) { auto* r = static_cast<ArcReplay*>(c); return r->hUsed < r->n ? r->h[r->hUsed++] : HeadCb(r->obs); }
float __cdecl AtanReplay(void* c, float y, float x) { auto* r = static_cast<ArcReplay*>(c); return r->aUsed < r->n ? r->a[r->aUsed++] : Atan2Cb(nullptr, y, x); }
int ComputeReplay(int pc, const BsrIn& in, const BsrEntry* e, int n, ArcReplay& rp, float* best) {
    if (pc == 53) { InterlockedIncrement(&g_pc53); return bsr_evaluate_pc53(&in, e, n, AtanReplay, HeadReplay, &rp, best); }
    if (bsr_plain_exact(&in, e, n)) return bsr_evaluate_ex(&in, e, n, AtanReplay, HeadReplay, &rp, best);
    InterlockedIncrement(&g_x87);
    return bsr_evaluate_x87(&in, e, n, AtanReplay, HeadReplay, &rp, best, 24);
}

// a call that runs in the DLL after all: its positions, as 0x8048A0 reads them (poses are clean: Gather refreshed them)
void OwnPos(BsrIn& in, const uint8_t* obs, const uint8_t* tgt) {
    in.tx = Field<float>(tgt, 0xFC); in.tz = Field<float>(tgt, 0x104);
    in.ox = Field<float>(obs, 0xFC); in.oz = Field<float>(obs, 0x104);
}

// -1 = no answer (caller takes the local path), else as SensDecide. Pre() passed (c->ocls, c->table).
int UsePlan(uint8_t* obs, uint8_t* tgt, uint32_t mask, float scale, float* out, SensCtx* c, int pc) {
    Plan* pp = t_plan;
    if (!pp || !pp->active || !pp->inPass) return -1;
    Plan& p = *pp;
    if (p.cursor >= p.items.size()) { p.active = false; InterlockedIncrement(&g_r64Mismatch); return -1; }
    const uint32_t i = p.cursor;
    const lg::SensorItem& it = p.items[i];
    const PlanX& x = p.x[i];
    if (x.obs != obs || x.tgt != tgt || mask != 0xFFu || Bits(scale) != x.scaleBits || x.pass != p.pass || uint32_t(pc) != p.pc) {
        DropPlan(p); InterlockedIncrement(&g_r64Mismatch); return -1;
    }
    ++p.cursor;
    lg::SensorRes r = p.res[i];
#ifdef SENSOR64_TEST_HOOKS
    if (g_testCorrupt) { const uint32_t u = Bits(r.best) ^ 1u; memcpy(&r.best, &u, 4); }
#endif
    if ((it.flags & lg::SI_LOCAL) || !(r.flags & lg::SR_OK)) { InterlockedIncrement(&g_r64Local); return -1; }
    if (c->table != (x.table != nullptr)) { InterlockedIncrement(&g_r64Stale); return -1; }
    if (g_checkEvery > 0 && InterlockedIncrement(&g_seq) % g_checkEvery == 0) {   // the exe runs, SensCheck compares
        c->has64 = true; c->idx64 = i;
        return 2;
    }
    InterlockedIncrement(&g_rep);
    if (!c->table) {                                             // 0x8048C1: nothing called, nothing written
        InterlockedIncrement(&g_r64Ans);
        c->eax = 0;
        c->ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obs));
        c->edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(tgt));
        Summary();
        return 0;
    }
    int found = 0;
    float best = 0.0f;
    uint32_t ecx = static_cast<uint32_t>(x.count) * 7u, edx = x.begin;
    if (g_recheckCalls) {
        // exact: the exe's callees now, in its order (Gather), then vt[50h] + atan2 as often as the exe asks them
        BsrIn in;
        const BsrEntry* ents;
        int n;
        uint32_t begin;
        bool refreshed = false;
        Gather(obs, tgt, mask, scale, c->ocls, in, ents, n, begin, nullptr, &refreshed);
        ecx = static_cast<uint32_t>(n) * 7u; edx = begin;
        if (refreshed || !SameAsPlan(p, i, in, ents, n, begin, c->ocls)) {   // refreshed: a pose got dirty after the mirror frame
            InterlockedIncrement(&g_r64Stale);
            OwnPos(in, obs, tgt);
            found = Compute(pc, in, ents, n, obs, &best);
        } else {
            const uint32_t arcs = r.flags >> lg::kSensorArcShift;
            uint32_t j = 0;
            float hj = 0.0f;
            for (; j < arcs; ++j) {                              // 0x804AE4 heading, per arc entry (the atan2 is pure: the worker's)
                hj = HeadCb(obs);
                if (Bits(hj) != Bits(it.heading)) break;
            }
            if (j == arcs) { found = int(r.found); best = r.best; InterlockedIncrement(&g_r64Ans); }
            else {                                               // a getter answered differently: local core, pairs 0..j replayed
                InterlockedIncrement(&g_r64ArcDiff);
                OwnPos(in, obs, tgt);
                std::vector<float> hs(j + 1, it.heading), as(j + 1, Atan2Cb(nullptr, in.tx - in.ox, in.tz - in.oz));   // atan2 is pure: the same for every pair
                hs[j] = hj;
                ArcReplay rp{obs, j + 1, 0, 0, hs.data(), as.data()};
                found = ComputeReplay(pc, in, ents, n, rp, &best);
            }
        }
    } else {
        // fast: memory inputs re-read only, the callee answers of plan time are trusted (CHUA THU, see HOOK_NOTES)
        if (!Recheck(it, x, p.ents.data() + (it.nEntries ? it.entryFirst : 0), r.slotIn, obs, tgt)) {
            InterlockedIncrement(&g_r64Stale);
            BsrIn in;
            const BsrEntry* ents;
            int n;
            uint32_t begin;
            Gather(obs, tgt, mask, scale, c->ocls, in, ents, n, begin);
            ecx = static_cast<uint32_t>(n) * 7u; edx = begin;
            found = Compute(pc, in, ents, n, obs, &best);
        } else { found = int(r.found); best = r.best; InterlockedIncrement(&g_r64Ans); }
    }
    if (out) memcpy(out, &best, 4);                              // 0x804BC3
    c->eax = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)) & 0xFFFFFF00u) | (found ? 1u : 0u);
    c->ecx = ecx; c->edx = edx;
    Summary();
    return 0;
}

// 0 = done by C++ (registers in c), 1 = run the exe, 2 = run the exe and then SensCheck (sampled check)
int __fastcall SensDecide(uint8_t* obs, uint8_t* tgt, uint32_t mask, float scale, float* out, SensCtx* c) {
    c->obs = obs; c->tgt = tgt; c->mask = mask; c->scale = scale; c->out = out;
    if (g_off) return ToExe();
    const int pc = CwPc();
    if (!pc) { InterlockedIncrement(&g_otherPc); return ToExe(); }
    c->pc = pc;
    if (!Pre(obs, tgt, c->ocls, c->table)) return ToExe();
    c->has64 = false;
    if (g_r64) {                                                 // SENSOR64: the worker's answer for this planned call
        const int r = UsePlan(obs, tgt, mask, scale, out, c, pc);
        if (r >= 0) return r;
    }
    if (g_checkEvery > 0 && InterlockedIncrement(&g_seq) % g_checkEvery == 0) return 2;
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
    uint32_t begin;
    Gather(obs, tgt, mask, scale, c->ocls, in, ents, n, begin);
    float best = 0.0f;
    const int found = Compute(pc, in, ents, n, obs, &best);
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
    bool w64 = false;                                            // SENSOR64: compared the worker's answer
    if (!c->table) {
        eax = 0;
        ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c->obs));
        edx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c->tgt));
    } else {
        BsrIn in;
        const BsrEntry* ents;
        int n;
        uint32_t begin;
        Gather(c->obs, c->tgt, c->mask, c->scale, c->ocls, in, ents, n, begin);
        int found;
        if (c->has64 && t_plan && c->idx64 < t_plan->items.size() && SameAsPlan(*t_plan, c->idx64, in, ents, n, begin, c->ocls)) {
            found = int(t_plan->res[c->idx64].found);           // same inputs at the call: the worker's answer is checked
            best = t_plan->res[c->idx64].best;
            w64 = true;
        } else found = Compute(c->pc, in, ents, n, c->obs, &best);
        eax = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c->out)) & 0xFFFFFF00u) | (found ? 1u : 0u);
        ecx = static_cast<uint32_t>(n) * 7u;
        edx = begin;
        if (c->out && !Same(*c->out, best)) differ = true;
    }
    if (regs[2] != eax || regs[1] != ecx || regs[0] != edx) differ = true;
    if (w64) { InterlockedIncrement(&g_r64Check); if (differ) InterlockedIncrement(&g_r64CheckDiff); }
    if (differ && InterlockedIncrement(&g_diff) <= 20)
        Log(w64 ? "sensor64: DIFF (replace check, worker answer, PC%d): exe EAX %08X ECX %08X EDX %08X best %g, 64-bit %08X %08X %08X best %g"
                     : "sensor: DIFF (replace check, PC%d): exe EAX %08X ECX %08X EDX %08X best %g, C++ %08X %08X %08X best %g", c->pc, regs[2], regs[1],
            regs[0], c->out ? double(*c->out) : 0.0, eax, ecx, edx, double(best));
    CheckDone(differ);
    Summary();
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

void MirrorFlush() {   // exit (FlushReports)
    Log("BSPCHECK sensor_mirror plans=%ld plans_no_mirror=%ld items=%ld fallback=%ld no_mirror=%ld late=%ld tgt_missing=%ld obs_missing=%ld "
        "tgt_stale=%ld obs_stale=%ld atan_edge=%ld wait_sum_us=%ld wait_max_us=%ld", g_mPlans2, g_mPlansOld, g_mAsked, g_mNoPos, g_mWhy[1], g_mWhy[2],
        g_mWhy[3], g_mWhy[4], g_mWhy[5], g_mWhy[6], g_mWhy[7], g_mWaitUs, g_mWaitMax);
}

void __cdecl R64AtExit() {
    g_r64 = false;
    AcquireSRWLockExclusive(&g_clLock);
    if (g_clOk) { g_cl.Stop(); g_clOk = false; }
    ReleaseSRWLockExclusive(&g_clLock);
    AcquireSRWLockExclusive(&g_capLock);
    if (g_cap) { fclose(g_cap); g_cap = nullptr; }
    ReleaseSRWLockExclusive(&g_capLock);
}

// [sensor] replace64=1 (with replace=1): worker + the 0x806840 hook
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

// L 09/12 (bsptool asked): own COMP line for the 64-bit path, so the grader can credit sensor64 apart from the 32-bit replace.
// calls = calls answered by the worker; fallback = planned-but-local + stale input + no plan + arc replay; bad = check differ.
void Comp64(CompStats& s) {
    s.mode = (g_r64 || g_r64Hooked) && !g_off ? "remote64" : "off";
    s.calls = g_r64Ans;
    s.fallback = g_r64Local + g_r64Stale + g_p64NoPlan + g_r64ArcDiff;   // arc getter changed: exact local replay
    s.bad = g_r64CheckDiff;
}

void InstallR64() {
    g_budget = double(IniInt("sensor", "budget_us", 3000));
    g_maxItems = uint32_t(IniInt("sensor", "max_items", 65536));
    g_recheckCalls = IniInt("sensor", "recheck_calls", 1) != 0;
    const int spin = IniInt("sensor", "spin_us", 200);
    int ringKb = IniInt("sensor", "ring_kb", 4096);
    if (ringKb < 64 || (ringKb & (ringKb - 1))) ringKb = 4096;
    char worker[MAX_PATH] = {};
    IniString("sensor", "worker", "", worker, sizeof worker);
    if (!worker[0]) {
        GetModuleFileNameA(nullptr, worker, sizeof worker);
        if (char* s = strrchr(worker, '\\')) strcpy_s(s + 1, sizeof worker - size_t(s + 1 - worker), "bsp_logic64.exe");
    }
    g_cl.module = "sensor";   // S5: BSP.exe may serve this ring
    g_clOk = g_cl.Create(uint32_t(ringKb) * 1024u, uint32_t(ringKb) * 256u, worker, unsigned(spin < 0 ? 0 : spin));
    if (!g_clOk && g_cl.h) g_clOk = true;   // mapping is there, worker late: Recover() retries, local path until then
    if (const int cap = IniInt("sensor", "capture", 0); cap > 0) { if (fopen_s(&g_cap, "bsp_sensor64_cap.bin", "wb") != 0) g_cap = nullptr; g_capLeft = cap; }
    auto* t = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!t) { Log("sensor64: trampoline alloc failed - replace64 off"); return; }
    memcpy(t, kPassOrig, sizeof kPassOrig);
    t[7] = 0xE9;
    const int32_t rel = int32_t((kPass + 7) - (uintptr_t(t) + 12));
    memcpy(t + 8, &rel, 4);
    FlushInstructionCache(GetCurrentProcess(), t, 32);
    g_passTramp = reinterpret_cast<PassFn>(t);
    g_r64 = true;   // before the jmp: a pass on another thread may enter PassHook at once
    if (!HookJmpCounted("sensor64 pass", kPass, kPassOrig, sizeof kPassOrig, reinterpret_cast<const void*>(&PassHook), &g_passCalls)) {
        g_r64 = false;
        Log("sensor64: 0x806840 not hooked - replace64 off (local C++ path only)");
        return;
    }
    g_r64Hooked = true;
    AddFlush(&MirrorFlush);
    atexit(&R64AtExit);
    CompRegister("sensor64", "remote64", &Comp64);
    Log("sensor64: worker %s %s (rings %d KB + %d KB, spin %d us, budget %.0f us, max %u calls per plan, capture %ld, recheck_calls %d); "
        "0x806840 -> PassHook: one plan per recon rebuild (194 passes), op 0x2D0/0x2D1",
        worker, g_cl.h && g_cl.WorkerPid() ? "started" : (g_clOk ? "starting" : "NOT started (local path only)"), ringKb, ringKb / 4, spin, g_budget,
        g_maxItems, g_capLeft, int(g_recheckCalls));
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
            if (IniInt("sensor", "replace64", 0)) InstallR64();
            CompRegister("sensor", "replace", &Comp);
        }
    } else if (HookJmpCounted("sensor", kEval, kOrig, sizeof kOrig, reinterpret_cast<const void*>(&EvalHook), &g_calls)) {
        Log("sensor: 0x8048A0 -> EvalHook (shadow, B14)");
        CompRegister("sensor", "shadow", &Comp);
    }
}
}  // namespace ultra::sensor
