// COORD (08/12, session L, A4 / B8 sprint S1, MOD\migrate\ai\AI_MAP.md section 3): shadow of the AI coordinator's decisions against
// the C++ core (src\shared\coord_core.*, bit-exact with the exe bytes at PC24 in Unicorn: MOD\migrate\ai\a4_coord\harness_coord.py,
// 20000 + 5000 + 2000 cases, 11/11 mutations caught). Game unchanged; every hook calls the original.
//  - engage test 0xA2C9F0 (calls at 0xA2CC48, 0xA2CD39): inputs read before, force balance 0xA01230 recorded at its call 0xA2CAED,
//    core result / midpoint / side flag compared with the original's.
//  - attack order 0xA2CBD0 (calls at 0xA1A74E, 0xA1CEEF, 0xA261BA, 0xA2649C): type tests read before, the engage result and the
//    RNG 0xBD2F40 (call 0xA2CC56) recorded, the new order's vtable (0xD22C04 cautious, 0xD22BBC moveto) compared with the core.
//  - party gate 0x9FFE50 for slots 0..7 and the tuning block (0xA371A0 +1F0h radius, +208h merge distance) once a minute.
//  - coordinator tick (vtable 0xD23168 slot +8, 0xA32D50) counted. logic-64's profiler hooks 0xA32D50's entry; we go through it.
//   [coord]
//   enabled=1
//   replace=0          ; 1 = C++ runs engage 0xA2C9F0, attack order 0xA2CBD0 and party gate 0x9FFE50 (claude2 replace_ai_data 09/12)
//   check_every=64     ; replace: 1 call in N per function runs the exe and is compared; a difference -> that function back on the exe
// REPLACE (CHUA THU trong game). Same call-site retargets as the shadow (+ the 4 gate call sites 0xA18361 0xA2E124 0xA3155E 0xA32A63);
// every caller reads AL only (callsite_regs + XMM scan: replace_ai_data\coord_callsite_xmm.txt), the hooks are C++ __fastcall
// (EBX/ESI/EDI/EBP kept by the compiler, no x87 left behind). The C++ calls the exe callees in the exe's order with the exe's
// registers: tune 0xA371A0 (cdecl), pose refresh 0x414DB0 (thiscall), 0xA10C20 (thiscall), balance 0xA01230 (fastcall ECX=&mid,
// EDX=flag; ST0 compared with 0 in asm on the 80-bit value), RNG 0xBD2F40 (fastcall ECX=1; ST0 compared with the threshold in asm),
// order vtable +8 / unit vtable +5Ch (thiscall, AL), operator new 0xBF681B, ctors 0xA109B0 / 0xA10890 (thiscall, RET 8), old
// order vtable +0 (1), gate 0x4BCA50 / 0x4B5510. Callee register inputs: replace_ai_data\coord_callee_livein.txt.
// x87: engage has float math: fnstcw per call, PC24 -> pc24() emulation, PC53 -> double, other CW -> exe (counted). Attack and gate
// have no float arithmetic (the roll compare is done by the x87 itself), any CW.
// Log: "coord: replace engage R (pc53 K) attack R gate R by C++, exe fallback F, check C differ D, back B".
// The engage path's float math (radius test, midpoint) is in modules\ai64\include\ai64_kern.h. It runs after the world update: here, not in BSP.exe.
#include <cmath>
#include <cstring>
#include <intrin.h>
#include "ultra.h"
#include "coord_core.h"
#include "ai64_kern.h"

namespace ultra::coord {
namespace {
using EngageFn = bool(__thiscall*)(uint8_t* group, const float* pos);
using AttackFn = void(__thiscall*)(uint8_t* group, uint8_t* target, float thr);
using BalanceFn = float(__fastcall*)(const float* mid, int flag);
using RollFn = float(__fastcall*)(int n);
using KindFn = bool(__thiscall*)(void* obj, int kind);
using GateFn = bool(__thiscall*)(uint32_t slot);
using TuneFn = uint8_t* (__cdecl*)();
using TickFn = void(__thiscall*)(void* node, float dt);
const auto EngageOrig = reinterpret_cast<EngageFn>(0xA2C9F0);
const auto AttackOrig = reinterpret_cast<AttackFn>(0xA2CBD0);
const auto BalanceOrig = reinterpret_cast<BalanceFn>(0xA01230);
const auto RollOrig = reinterpret_cast<RollFn>(0xBD2F40);
const auto Gate = reinterpret_cast<GateFn>(0x9FFE50);
const auto Tune = reinterpret_cast<TuneFn>(0xA371A0);
constexpr uintptr_t kSlotTick = ::game::exe::var::rdata::slotTick, kTick = ::game::exe::fn::ai::AiCoordinator_FixedStepAdvance, kVtCautious = ::game::exe::vtable::CautiousAttack, kVtMoveto = ::game::exe::vtable::MoveToAttack;
TickFn g_tickOrig;

volatile long g_ticks, g_eng, g_engDiff, g_engSkip, g_att, g_attDiff, g_attSkip, g_keep, g_caut, g_move, g_gateDiff;
DWORD g_sumAt;
// recorders of the call being compared, per thread (review 09/12: x87 worker threads run game code too)
struct BalRec { bool on; float mid[3]; int flag; float bal; int n; };
struct AtkRec { bool on; int engN; bool eng; int rollN; float roll; };
thread_local BalRec g_bal;
thread_local AtkRec g_atk;

bool Clean(const uint8_t* u) { return u[0xC8] != 0; }

// ------------------------------------------------------------------ replace state (claude2 replace_ai_data)
bool g_replace;
long g_checkEvery = 64;
enum { F_ENG, F_ATT, F_GATE, F_N };
const char* const kFnName[F_N] = {"engage 0xA2C9F0", "attack 0xA2CBD0", "gate 0x9FFE50"};
struct RStat { volatile long seq, repl, pc53, other, exe, faultAfter, checks, checkDiff, back; };
RStat g_rs[F_N];
void Back(int f, const char* why) {
    if (_InterlockedExchange(&g_rs[f].back, 1) == 0) Log("coord: %s: %s - back to the exe for the rest of the process", kFnName[f], why);
}
// a replace call that is a check (runs the exe and compares)? counts the call
bool IsCheck(int f) {
    const long n = _InterlockedIncrement(&g_rs[f].seq);
    if (g_checkEvery > 0 && n % g_checkEvery == 0) { _InterlockedIncrement(&g_rs[f].checks); return true; }
    return false;
}
// 0 = PC24, 2 = PC53, both round-to-nearest; anything else (PC64, RC down/up/chop) -> the exe
int PcClass() {
    unsigned short cw;
    __asm fnstcw cw
    return (cw >> 8) & 0xF;
}
// x87 with precision control 24 bits (exponent unbounded): round to a 24-bit significand (a4s2_core.h pc24)
inline double pc24(double x) {
    if (x == 0.0 || !(x - x == 0.0)) return x;
    if (const double a = fabs(x); a >= 0x1p-126 && a < 0x1p127) return static_cast<double>(static_cast<float>(x));   // L 12/12: same 24-bit rounding for every normal float, ~20x cheaper
    int e;
    frexp(x, &e);
    return ldexp(nearbyint(ldexp(x, 24 - e)), e - 24);
}
// one x87 operation on float inputs then fstp dword: PC24 = 24-bit rounding then float, PC53 = double rounding then float
inline float X87f(double exact53, bool pc53) { return pc53 ? float(exact53) : float(pc24(exact53)); }
int RFilter(DWORD code) { return code == 0xE06D7363u ? EXCEPTION_CONTINUE_SEARCH : EXCEPTION_EXECUTE_HANDLER; }

// 0xA01230(ECX = &mid, EDX = flag) -> ST0; then fldz / fcomip / fstp / jb exactly as 0xA2CAF2: AL = (0 < balance or NaN)
__declspec(naked) bool __fastcall BalancePositive(const float* /*mid*/, int /*flag*/) {
    __asm {
        mov eax, 0xA01230
        call eax
        fldz
        fcomip st, st(1)
        fstp st(0)
        setb al
        ret
    }
}
// 0xBD2F40(ECX = 1) -> ST0 roll; fld thr; fxch; fcomip; fstp; ja as 0xA2CC5B: AL = roll > thr (ordered)
__declspec(naked) bool __fastcall RollAbove(const float* /*thr*/) {
    __asm {
        push esi
        mov esi, ecx
        mov ecx, 1
        mov eax, 0xBD2F40
        call eax
        fld dword ptr [esi]
        fxch st(1)
        fcomip st, st(1)
        fstp st(0)
        seta al
        pop esi
        ret
    }
}

// engage with the x87 precision of the caller (coord_core.cpp is the PC24 form of the same function)
void EngCore(CoordEngageIo* io, bool pc53) {
    io->called = 0; io->result = 0;
    io->mid[0] = io->mid[1] = io->mid[2] = 0.0f; io->flag = 0;
    if (io->side >= 2) return;
    const float r2 = X87f(double(io->tune1F0) * io->tune1F0, pc53);
    const float dx = X87f(double(io->lead[0]) - io->target[0], pc53);
    const float dz = X87f(double(io->lead[2]) - io->target[2], pc53);
    const double dx2 = pc53 ? double(dx) * dx : pc24(double(dx) * dx), dz2 = pc53 ? double(dz) * dz : pc24(double(dz) * dz);
    const float d2 = X87f(dz2 + dx2, pc53);
    if (r2 > d2) return;
    const float* p = io->lead;
    const float s0 = X87f(double(io->target[0]) + p[0], pc53), s1 = X87f(double(p[1]) + io->target[1], pc53),
                s2 = X87f(double(p[2]) + io->target[2], pc53);
    io->mid[0] = X87f(double(s0) * 0.5, pc53); io->mid[1] = X87f(double(s1) * 0.5, pc53); io->mid[2] = X87f(double(s2) * 0.5, pc53);
    io->flag = io->side == 0;
    io->called = 1;
    io->result = !(0.0f >= io->balance);
}

bool LeadPos(const uint8_t* g, float out[3]) {           // 0xA10C20 without the pose refresh
    if (Field<uint32_t>(g, 0x5644) == 0) { memcpy(out, reinterpret_cast<const void*>(0xF87574), 12); return true; }
    const uint8_t* head = Field<uint8_t*>(g, 0x5640);
    if (!Ptr(head)) return false;
    const uint8_t* node = Field<uint8_t*>(head, 0);
    if (!Ptr(node) || node == head) return false;
    const uint8_t* u = Field<uint8_t*>(node, 8);
    if (!Ptr(u) || !Clean(u)) return false;              // the original would refresh the pose first: not compared
    memcpy(out, u + 0xFC, 12);
    return true;
}

void Summary() {
    const DWORD now = GetTickCount();
    if (now - g_sumAt < ultra::ReportMs()) return;   // 09/12: [ultra] report_s, 0 at exit flush
    g_sumAt = now;
    float r = 0, m = 0;
    if (!ultra::Flushing()) __try {   // 09/12: not at exit: these exe calls rebuild the mission Lua host after VFS is gone (B8 AV 0xB683A6)
        if (const uint8_t* t = Tune(); Ptr(t)) { r = Field<float>(t, 0x1F0); m = Field<float>(t, 0x208); }
        for (uint32_t s = 0; s < 8; ++s) {               // party gate: game vs core
            const uint8_t* w = *reinterpret_cast<uint8_t**>(0xE188A8);
            if (!Ptr(w)) break;
            const bool game = Gate(s);
            uint8_t called = 0;
            const uint32_t mode = w[0x61C] ? reinterpret_cast<uint32_t(__thiscall*)(const void*)>(0x4BCA50)(w) : 0;
            uint8_t pf = 0;
            if (!w[0x61C] && Field<uint32_t>(w, 0x1FE4) && s <= 7)
                pf = reinterpret_cast<bool(__thiscall*)(void*)>(0x4B5510)(Field<void*>(w, 0x18CC + 4 * s)) ? 1 : 0;
            const uint8_t core = coord_party_gate(w[0x61C], mode, s, Field<uint32_t>(w, 0x1FE4), pf, &called);
            if (core != (game ? 1 : 0)) {
                const long k = InterlockedIncrement(&g_gateDiff);
                if (k <= 10) Log("coord: gate DIFF slot %u: game %d core %u (61C %u mode %u 1FE4 %u)", s, game, core, w[0x61C], mode, Field<uint32_t>(w, 0x1FE4));
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    Log("coord: ticks %ld; engage calls %ld DIFF %ld skipped %ld; attack calls %ld DIFF %ld skipped %ld (keep %ld cautious %ld moveto %ld); gate DIFF %ld; tune radius %.7g merge %.7g",
        g_ticks, g_eng, g_engDiff, g_engSkip, g_att, g_attDiff, g_attSkip, g_keep, g_caut, g_move, g_gateDiff, static_cast<double>(r), static_cast<double>(m));
    if (g_replace) {
        long ex = 0, ck = 0, cd = 0, fa = 0, bk = 0;
        for (const RStat& s : g_rs) { ex += s.exe + s.other; ck += s.checks; cd += s.checkDiff; fa += s.faultAfter; bk += s.back; }
        Log("coord: replace engage %ld (pc53 %ld) attack %ld gate %ld by C++, exe fallback %ld (fault after effects %ld), check %ld differ %ld, back %ld",
            g_rs[F_ENG].repl, g_rs[F_ENG].pc53, g_rs[F_ATT].repl, g_rs[F_GATE].repl, ex, fa, ck, cd, bk);
    }
}
void Comp(ultra::CompStats& s) {   // 09/12 COMP line
    if (g_replace) {
        long long ex = 0, cd = 0;
        for (const RStat& r : g_rs) { ex += r.exe + r.other; cd += r.checkDiff; }
        s.calls = g_rs[F_ENG].repl + g_rs[F_ATT].repl + g_rs[F_GATE].repl; s.fallback = ex; s.bad = cd; s.mode = "replace";
    } else { s.calls = g_eng + g_att; s.bad = g_engDiff + g_attDiff + g_gateDiff; s.mode = "shadow"; }
}

float __fastcall BalanceHook(const float* mid, int flag) {
    const float r = BalanceOrig(mid, flag);
    if (g_bal.on) {
        __try { memcpy(g_bal.mid, mid, 12); } __except (EXCEPTION_EXECUTE_HANDLER) {}
        g_bal.flag = flag; g_bal.bal = r; ++g_bal.n;
    }
    return r;
}

bool ReadEngage(uint8_t* g, const float* pos, CoordEngageIo& io) {
    __try {
        io = CoordEngageIo{};
        io.side = Field<int32_t>(g, 0x5638);
        io.hasMembers = Field<uint32_t>(g, 0x5644) != 0;
        if (io.side < 2) {                               // the original reads the rest only below side 2
            if (!LeadPos(g, io.lead)) return false;
            const uint8_t* t = Tune();
            if (!Ptr(t)) return false;
            io.tune1F0 = Field<float>(t, 0x1F0);
        }
        memcpy(io.target, pos, 12);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

bool EngageShadow(uint8_t* g, const float* pos, int checkPc) {   // checkPc >= 0: replace check at that x87 class
    CoordEngageIo io{};
    const bool ok = ReadEngage(g, pos, io);
    g_bal.on = true; g_bal.n = 0;
    const bool r = EngageOrig(g, pos);
    g_bal.on = false;
    InterlockedIncrement(&g_eng);
    if (g_atk.on) { ++g_atk.engN; g_atk.eng = r; }
    if (!ok) { InterlockedIncrement(&g_engSkip); Summary(); return r; }
    io.balance = g_bal.bal;
    if (checkPc >= 0) EngCore(&io, checkPc == 2);
    else coord_engage(&io);
    const bool same = io.result == (r ? 1 : 0) && io.called == (g_bal.n > 0 ? 1 : 0) &&
                      (!io.called || (memcmp(io.mid, g_bal.mid, 12) == 0 && io.flag == g_bal.flag));
    if (!same) {
        const long k = InterlockedIncrement(&g_engDiff);
        if (k <= 20)
            Log("coord: engage DIFF #%ld group %p side %d: game %d balance calls %d mid %.7g %.7g %.7g flag %d; core %u called %u mid %.7g %.7g %.7g flag %d",
                k, static_cast<void*>(g), io.side, r, g_bal.n, static_cast<double>(g_bal.mid[0]), static_cast<double>(g_bal.mid[1]),
                static_cast<double>(g_bal.mid[2]), g_bal.flag, io.result, io.called, static_cast<double>(io.mid[0]), static_cast<double>(io.mid[1]),
                static_cast<double>(io.mid[2]), io.flag);
        if (checkPc >= 0) { _InterlockedIncrement(&g_rs[F_ENG].checkDiff); Back(F_ENG, "check difference"); }
    }
    Summary();
    return r;
}

// replace: -1 = nothing done, the exe must run; else AL
int EngageReplace(uint8_t* g, const float* pos, bool pc53, uint32_t* effects, DWORD* code) {
    *effects = 0;
    __try {
        const int32_t side = Field<int32_t>(g, 0x5638);
        if (side >= 2) return 0;
        uint8_t* u = nullptr;
        const bool members = Field<uint32_t>(g, 0x5644) != 0;
        if (members) {
            uint8_t* head = Field<uint8_t*>(g, 0x5640);
            uint8_t* node = Field<uint8_t*>(head, 0);
            if (node == head) return -1;                  // the exe calls _invalid_parameter_noinfo here
            u = Field<uint8_t*>(node, 8);
        }
        ++*effects;
        const uint8_t* t = Tune();
        const float r = Field<float>(t, 0x1F0);
        const float* lead = reinterpret_cast<const float*>(0xF87574);
        if (members) {
            if (u[0xC8] == 0) reinterpret_cast<void(__thiscall*)(void*)>(0x414DB0)(u);
            lead = reinterpret_cast<const float*>(u + 0xFC);
        }
        if (::ai64::EngNear(lead, pos, r, pc53)) return 0;   // fcompi r2, d2; ja (r*r > dx*dx + dz*dz)
        const int flag = side == 0;
        const float* p = reinterpret_cast<const float*(__thiscall*)(void*)>(0xA10C20)(g);
        float mid[3];
        ::ai64::EngMid(pos, p, pc53, mid);      // X87f((pos + p) * 0.5) per component
        return BalancePositive(mid, flag) ? 1 : 0;
    } __except (RFilter(*code = GetExceptionCode())) {
        return -2;
    }
}

bool __fastcall EngageHook(uint8_t* g, void*, const float* pos) {
    if (!g_replace || g_rs[F_ENG].back) return EngageShadow(g, pos, -1);
    // inside an attack compare (the exe attack 0xA2CBD0 is running): attack needs this engage result and call count, so
    // the nested call is compared too. Without this every attack check with an engage call "differed" (review 09/12).
    if (g_atk.on) {
        const int cpc = PcClass();
        if (cpc != 0 && cpc != 2) return EngageShadow(g, pos, -1);
        _InterlockedIncrement(&g_rs[F_ENG].checks);
        return EngageShadow(g, pos, cpc);
    }
    RStat& s = g_rs[F_ENG];
    const int pc = PcClass();
    if (pc != 0 && pc != 2) { _InterlockedIncrement(&s.other); return EngageOrig(g, pos); }
    if (IsCheck(F_ENG)) return EngageShadow(g, pos, pc);
    uint32_t eff = 0;
    DWORD code = 0;
    const int r = EngageReplace(g, pos, pc == 2, &eff, &code);
    if (r >= 0) { _InterlockedIncrement(&s.repl); if (pc == 2) _InterlockedIncrement(&s.pc53); return r != 0; }
    if (r == -1 || eff == 0) { _InterlockedIncrement(&s.exe); return EngageOrig(g, pos); }
    _InterlockedIncrement(&s.faultAfter);
    Back(F_ENG, "port fault after exe calls");
    Log("coord: engage fault %08lX group %p", code, static_cast<void*>(g));
    return false;
}

float __fastcall RollHook(int n) {
    const float r = RollOrig(n);
    if (g_atk.on) { ++g_atk.rollN; g_atk.roll = r; }
    return r;
}

bool ReadAttack(uint8_t* g, uint8_t* target, CoordAttackIo& io, void** order) {
    __try {
        io = CoordAttackIo{};
        io.hasMembers = Field<uint32_t>(g, 0x5644) != 0;
        *order = Field<void*>(g, 0x564C);
        io.hasOrder = *order != nullptr;
        if (!io.hasMembers) return true;
        if (!Ptr(*order)) return false;                  // the original would call through a null order
        io.curKind6 = reinterpret_cast<KindFn>((*reinterpret_cast<void***>(*order))[2])(*order, 6) ? 1 : 0;
        io.curSameTarget = Field<uint8_t*>(*order, 0x1C) == target;
        const uint8_t* head = Field<uint8_t*>(g, 0x5640);
        const uint8_t* node = Ptr(head) ? Field<uint8_t*>(head, 0) : nullptr;
        if (!Ptr(node) || node == head) return false;
        void* u = Field<void*>(node, 8);
        if (!Ptr(u)) return false;
        io.firstKind6 = reinterpret_cast<KindFn>((*reinterpret_cast<void***>(u))[0x5C / 4])(u, 6) ? 1 : 0;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void AttackShadow(uint8_t* g, uint8_t* target, float thr, bool check) {
    CoordAttackIo io{};
    void* before = nullptr;
    const bool ok = ReadAttack(g, target, io, &before);
    g_atk.on = true; g_atk.engN = 0; g_atk.rollN = 0;
    AttackOrig(g, target, thr);
    g_atk.on = false;
    InterlockedIncrement(&g_att);
    if (!ok) { InterlockedIncrement(&g_attSkip); Summary(); return; }
    io.threshold = thr; io.engage = g_atk.eng ? 1 : 0; io.roll = g_atk.roll;
    coord_attack(&io);
    int game = 99;
    __try {
        void* after = Field<void*>(g, 0x564C);
        if (after == before) game = 0;
        else if (Ptr(after)) {
            const uintptr_t vt = *reinterpret_cast<uintptr_t*>(after);
            game = vt == kVtCautious ? 1 : vt == kVtMoveto ? 2 : 98;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    InterlockedIncrement(game == 0 ? &g_keep : game == 1 ? &g_caut : &g_move);
    if (game != io.choice || io.evalEngage != (g_atk.engN > 0 ? 1 : 0) || io.rolled != (g_atk.rollN > 0 ? 1 : 0)) {
        const long k = InterlockedIncrement(&g_attDiff);
        if (k <= 20)
            Log("coord: attack DIFF #%ld group %p: game choice %d engage calls %d rolls %d; core %u eval %u rolled %u (kind6 %u/%u same %u thr %.7g roll %.7g)",
                k, static_cast<void*>(g), game, g_atk.engN, g_atk.rollN, io.choice, io.evalEngage, io.rolled, io.curKind6, io.firstKind6,
                io.curSameTarget, static_cast<double>(thr), static_cast<double>(io.roll));
        if (check) { _InterlockedIncrement(&g_rs[F_ATT].checkDiff); Back(F_ATT, "check difference"); }
    }
    Summary();
}

// replace of 0xA2CBD0 (thiscall group, target, float thr; RET 8). Returns false when the exe must run (nothing done).
using VKind = uint8_t(__thiscall*)(void*, int);
bool AttackReplace(uint8_t* g, uint8_t* target, float thr, uint32_t* effects, DWORD* code) {
    *effects = 0;
    __try {
        if (Field<uint32_t>(g, 0x5644) == 0) return true;
        uint8_t* order = Field<uint8_t*>(g, 0x564C);
        if (!Ptr(order)) return false;                    // the exe calls through a null order: let it
        {
            uint8_t* head = Field<uint8_t*>(g, 0x5640);
            if (Field<uint8_t*>(head, 0) == head) return false;   // _invalid_parameter_noinfo in the exe
        }
        ++*effects;
        const uint8_t k6 = reinterpret_cast<VKind>((*reinterpret_cast<void***>(order))[2])(order, 6);
        if (k6 && Field<uint8_t*>(Field<uint8_t*>(g, 0x564C), 0x1C) == target) return true;
        uint8_t* head = Field<uint8_t*>(g, 0x5640);
        uint8_t* node = Field<uint8_t*>(head, 0);
        if (node == head) reinterpret_cast<void(__cdecl*)()>(0xBF6713)();
        void* u = Field<void*>(node, 8);
        bool cautious = false;
        if (!reinterpret_cast<VKind>((*reinterpret_cast<void***>(u))[0x5C / 4])(u, 6)) {
            const float* p = reinterpret_cast<const float*(__thiscall*)(void*)>(0xA10C20)(target);
            if (EngageHook(g, nullptr, p)) cautious = RollAbove(&thr);   // the exe's call 0xA2CC48 goes to the engage hook too
        }
        void* mem = reinterpret_cast<void*(__cdecl*)(uint32_t)>(0xBF681B)(cautious ? 0x2Cu : 0x20u);
        void* neu = nullptr;
        if (mem) neu = reinterpret_cast<void*(__thiscall*)(void*, void*, void*)>(cautious ? int(::game::exe::fn::ai::BSP_AiCommand_CautiousAttack_Construct) : int(::game::exe::fn::ai::BSP_AiCommand_MoveToAttack_Construct))(mem, g, target);
        void* old = Field<void*>(g, 0x564C);
        if (old) reinterpret_cast<void(__thiscall*)(void*, int)>((*reinterpret_cast<void***>(old))[0])(old, 1);
        Field<void*>(g, 0x564C) = neu;
        return true;
    } __except (RFilter(*code = GetExceptionCode())) {
        return false;
    }
}

void __fastcall AttackHook(uint8_t* g, void*, uint8_t* target, float thr) {
    if (!g_replace || g_rs[F_ATT].back) { AttackShadow(g, target, thr, false); return; }
    RStat& s = g_rs[F_ATT];
    if (IsCheck(F_ATT)) { AttackShadow(g, target, thr, true); return; }
    uint32_t eff = 0;
    DWORD code = 0;
    if (AttackReplace(g, target, thr, &eff, &code)) { _InterlockedIncrement(&s.repl); return; }
    if (eff == 0) { _InterlockedIncrement(&s.exe); AttackOrig(g, target, thr); return; }
    _InterlockedIncrement(&s.faultAfter);
    Back(F_ATT, "port fault after exe calls");
    Log("coord: attack fault %08lX group %p", code, static_cast<void*>(g));
}

// party gate 0x9FFE50 (thiscall slot) -> AL. No float, no state: the check calls both and compares.
int GateReplace(uint32_t slot, DWORD* code) {
    __try {
        uint8_t* w = *reinterpret_cast<uint8_t**>(0xE188A8);
        if (w[0x61C]) {
            const uint32_t mode = reinterpret_cast<uint32_t(__thiscall*)(void*)>(0x4BCA50)(w);
            if (mode > 3) return 1;
            return (slot == 0 || slot == 4) ? 1 : 0;
        }
        if (Field<uint32_t>(w, 0x1FE4) == 0) return slot != 0;
        if (slot > 7) return 0;
        return reinterpret_cast<bool(__thiscall*)(void*)>(0x4B5510)(Field<void*>(w, 0x18CC + 4 * slot)) ? 1 : 0;
    } __except (RFilter(*code = GetExceptionCode())) {
        return -1;
    }
}
bool __fastcall GateHook(uint32_t slot, void*) {
    RStat& s = g_rs[F_GATE];
    if (s.back) return Gate(slot);
    DWORD code = 0;
    if (IsCheck(F_GATE)) {
        const int mine = GateReplace(slot, &code);
        const bool game = Gate(slot);
        if (mine < 0 || mine != (game ? 1 : 0)) {
            _InterlockedIncrement(&s.checkDiff);
            Log("coord: gate check DIFF slot %u: exe %d C++ %d", slot, int(game), mine);
            Back(F_GATE, "check difference");
        }
        return game;
    }
    const int r = GateReplace(slot, &code);           // a fault before 0x4BCA50 / 0x4B5510 has run: the exe faults the same way
    if (r < 0) { _InterlockedIncrement(&s.exe); return Gate(slot); }
    _InterlockedIncrement(&s.repl);
    return r != 0;
}

void __fastcall TickHook(void* node, void*, float dt) {
    g_tickOrig(node, dt);
    InterlockedIncrement(&g_ticks);
    Summary();
}

bool Retarget(uintptr_t site, uintptr_t expect, const void* hook) {
    auto* c = reinterpret_cast<uint8_t*>(site);
    int32_t rel;
    memcpy(&rel, c + 1, 4);
    if (c[0] != 0xE8 || site + 5 + rel != expect) { Log("coord: %08X is not call %08X - not hooked", site, expect); return false; }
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
    g_replace = IniInt("coord", "replace", 0) != 0;
    g_checkEvery = IniInt("coord", "check_every", 64);
    if (g_checkEvery < 0) g_checkEvery = 0;
    int n = 0;
    n += Retarget(0xA2CAED, 0xA01230, reinterpret_cast<const void*>(&BalanceHook));
    n += Retarget(0xA2CC56, 0xBD2F40, reinterpret_cast<const void*>(&RollHook));
    static const uintptr_t kEngSites[] = {0xA2CC48, 0xA2CD39}, kAttSites[] = {0xA1A74E, 0xA1CEEF, 0xA261BA, 0xA2649C};
    for (uintptr_t s : kEngSites) n += Retarget(s, int(::game::exe::fn::aiGroup::shouldRouteCautiously), reinterpret_cast<const void*>(&EngageHook));
    for (uintptr_t s : kAttSites) n += Retarget(s, int(::game::exe::fn::aiGroup::orderAttackOnGroup), reinterpret_cast<const void*>(&AttackHook));
    auto* slot = reinterpret_cast<uintptr_t*>(kSlotTick);
    bool tick = false;
    if (*slot == kTick) {
        g_tickOrig = reinterpret_cast<TickFn>(*slot);
        DWORD old;
        if (VirtualProtect(slot, 4, PAGE_READWRITE, &old)) {
            *slot = reinterpret_cast<uintptr_t>(&TickHook);
            VirtualProtect(slot, 4, old, &old);
            tick = true;
        }
    }
    int ng = 0;
    if (g_replace) {
        static const uintptr_t kGateSites[] = {0xA18361, 0xA2E124, 0xA3155E, 0xA32A63};
        for (uintptr_t s : kGateSites) ng += Retarget(s, int(::game::exe::fn::ai::isPartyAiEnabled), reinterpret_cast<const void*>(&GateHook));
    }
    g_sumAt = GetTickCount();
    ultra::AddFlush(&Summary);
    ultra::CompRegister("coord", g_replace ? "replace" : "shadow", &Comp);
    Log("coord: AI coordinator shadow: %d/8 call sites hooked, tick %s (core coord_core)", n, tick ? "hooked" : "OFF");
    if (g_replace)
        Log("coord: AI coordinator replace on (engage, attack order, party gate %d/4 sites), check_every %ld (CHUA THU)", ng, g_checkEvery);
}
}  // namespace ultra::coord
