#include "../replace/clean.h"
namespace ultra { bool HookFn(const char* name, uintptr_t at, const uint8_t* orig, size_t len, x32::Fn fn); }
// ACTUATOR (08/12, session L, B9 sprint S0): shadow of BSP_ActuatorChannel_Step 0x7DE1E0 against the C++ core
// (src\shared\actuator_core.*, bit-exact with the exe bytes at PC24 in Unicorn: MOD\migrate\anim\harness_anim.py, 8000 cases,
// 4/4 mutations caught). ActuatorBlock_Step 0x7DE3A0 calls it with call rel32 at 0x7DE3B1 / 0x7DE3D8 / 0x7DE400; the three calls
// are pointed at ChanHook: it reads the channel, runs the original, and compares position +4h, moving +8h and stamp +18h.
//   [actuator]
//   enabled=1
//   replace=0       ; 1: the C++ core does the channel step, the exe function is not called (below). Default 0 = shadow as before.
//   check_every=64  ; replace=1: every n-th call runs the exe and compares; a difference -> exe for the rest of the process
//
// REPLACE (09/12 claude2 MOD\agents\claude2\replace_act_sensor, CHUA THU in game; native selftest act_sensor_selftest.cpp maps
// the vanilla exe and compares the whole object region, the registers and the x87 stack with the exe, PC24 and PC53):
//  - the three call sites point at ChanThunk (naked). It keeps ECX / EDX and leaves EAX as the exe does: AH = lahf of the last
//    ucomiss the exe ran (0x7DE1F3 pos vs 1.0, or 0x7DE20B pos vs 0.0), the rest of EAX unchanged. Exe paths jump to / call
//    0x7DE1E0 with the caller's registers, so every register is the exe's on every path.
//  - x87 control word of the calling thread (and MXCSR at its default 1F80h): PC24 (CW & 0F3Fh = 003Fh) -> act_channel_step,
//    PC53 (023Fh) -> act_channel_step_pc53, any other -> exe (counted "other x87 CW").
//  - exe fallback (counted): the channel moves and speed, dt or pos is NaN (two NaN operands: x87 and SSE pick different
//    NaNs); at PC24 a step speed*dt in the float denormal range (x87 rounds to 24 bits, then denormalizes on fstp); channel not
//    readable (SEH); the function was switched off after a checked difference.
//  - write set = the exe's: ch+8 (byte, always), and when moving ch+4 (float) and ch+18h (= [0xF876A4]). The exe also stores
//    the step into its own dt argument slot (0x7DE249): dead stack after ret 4, not reproduced.
//  - callers read no register (MOD\migrate\logic64\tools\callsite_regs.py: the push ecx at 0x7DE3D1 / 0x7DE3F9 only makes
//    room for the next dt); 0x7DE3A0 itself is a vtable slot (0xD08638), hence the exact EAX / ECX / EDX anyway.
#include <cstddef>
#include <cstring>
#include <cmath>
#include <xmmintrin.h>
#include "ultra.h"
#include "actuator_core.h"

namespace ultra::actuator {
namespace {
constexpr uintptr_t kChanStep = 0x7DE1E0, kClock = 0xF876A4;
constexpr uintptr_t kSiteChan1 = 0x7DE3B1, kSiteChan2 = 0x7DE3D8, kSiteChan3 = 0x7DE400;
using StepFn = x32::GuestFn<x32::CC_THISCALL, void(uint8_t* ch, float dt)>;
const auto ChanOrig = x32::fn_cast<StepFn>(x32::core_va(kChanStep));
volatile long g_calls, g_moving, g_diff, g_unread;
volatile long g_sumAt;                  // GetTickCount of the last summary

// ---- replace mode state (see the header)
bool g_replace;
int g_checkEvery = 64;
volatile long g_off;                    // 1 = a checked call differed: the exe for the rest of the process
volatile long g_seq, g_rep, g_fallback, g_otherPc, g_check, g_checkDiff;

bool Read(const uint8_t* ch, ActChannelIo& io) {
    __try {
        io = ActChannelIo{ch[1], ch[8], Field<float>(ch, 4), Field<float>(ch, 0xC), At<float>(kClock), Field<float>(ch, 0x18)};
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void Summary() {
    const DWORD now = GetTickCount();
    const long last = g_sumAt;
    if (now - static_cast<DWORD>(last) < ultra::ReportMs()) return;   // 09/12: [ultra] report_s, 0 at exit flush
    if (InterlockedCompareExchange(&g_sumAt, static_cast<long>(now), last) != last) return;   // another thread logs this one
    Log("actuator: channel steps %ld (moving %ld), DIFF %ld, unread %ld", g_calls, g_moving, g_diff, g_unread);
    if (g_replace)
        Log("actuator: replace %ld by C++, exe fallback %ld, check %ld differ %ld (other x87 CW %ld; back to exe %ld)", g_rep, g_fallback,
            g_check, g_checkDiff, g_otherPc, g_off);
}
void Comp(ultra::CompStats& s) {   // 09/12 COMP line
    if (g_replace) { s.calls = g_rep; s.fallback = g_fallback; s.bad = g_checkDiff; s.mode = "replace"; }
    else { s.calls = g_calls; s.bad = g_diff; s.mode = "shadow"; }
}

// the exe result for an input read before it ran: compare with the channel now (and EAX when known)
bool Compare(uint8_t* ch, ActChannelIo io, float dt, int pc) {
    if (pc == 53) act_channel_step_pc53(&io, dt);
    else act_channel_step(&io, dt);
    if (io.moving) InterlockedIncrement(&g_moving);
    const float pos = Field<float>(ch, 4), stamp = Field<float>(ch, 0x18);
    if (memcmp(&pos, &io.pos, 4) != 0 || ch[8] != io.moving || memcmp(&stamp, &io.stamp, 4) != 0) {
        const long k = InterlockedIncrement(&g_diff);
        if (k <= 20)
            Log("actuator: DIFF #%ld ch %p: game pos %.7g moving %u stamp %.7g, core %.7g / %u / %.7g (target %u speed %.7g dt %.7g)", k,
                static_cast<void*>(ch), static_cast<double>(pos), ch[8], static_cast<double>(stamp), static_cast<double>(io.pos), io.moving,
                static_cast<double>(io.stamp), io.target, static_cast<double>(io.speed), static_cast<double>(dt));
        return true;
    }
    return false;
}

void __fastcall ChanHook(uint8_t* ch, void*, float dt) {   // replace=0: the shadow as before
    ActChannelIo io{};
    const bool ok = Read(ch, io);
    ChanOrig(ch, dt);
    InterlockedIncrement(&g_calls);
    if (!ok) { InterlockedIncrement(&g_unread); return; }
    Compare(ch, io, dt, 24);
    Summary();
}

// ---- replace
// x87_mode_1312: PC64 (037F) -> the _pc53 core. The exe step is fmul by +-1 (exact), one float x float product (exact in 48 bits) and
// one add stored to float: the sum rounded to 53 or to 64 bits and then to 24 differs at most in a double-rounding tie (<= 1 float
// ULP, rare), inside the tolerance rules. [x87] any_pc=0 = old gate (PC24/PC53 only).
int CwPc() {   // 24 / 53, 0 = other (x87 rounding / precision / masks, or MXCSR not 1F80h: the C++ core runs on SSE)
    static int s_any = -1;
    if (s_any < 0) s_any = IniInt("x87", "any_pc", 1) != 0;
    uint16_t cw = 0;
    cw = x32::asm_cw();
    if ((_mm_getcsr() & 0xFFC0u) != 0x1F80u) return 0;
    switch (cw & 0x0F3Fu) {
    case 0x003Fu: return 24;
    case 0x023Fu: return 53;
    case 0x033Fu: return s_any ? 53 : 0;
    default: return 0;
    }
}
uint8_t Lahf(float a, float b) {   // AH after ucomiss a, b ; lahf (ZF PF CF, bit 1 always set)
    if (a != a || b != b) return 0x47;
    if (a < b) return 0x03;
    if (a > b) return 0x02;
    return 0x42;
}
uint8_t AhOf(const ActChannelIo& in) {
    const uint8_t f1 = Lahf(in.pos, 1.0f);                       // 0x7DE1F0
    if (f1 == 0x42 && in.target) return f1;                      // 0x7DE203: at 1.0 heading to 1.0, stop
    return Lahf(in.pos, 0.0f);                                   // 0x7DE208
}
bool Exact(const ActChannelIo& in, float dt, int pc) {
    if ((in.pos == 1.0f && in.target) || (in.pos == 0.0f && !in.target)) return true;   // stop: no arithmetic
    if (std::isnan(in.speed) || std::isnan(dt) || std::isnan(in.pos)) return false;
    if (pc == 24) {
        const double p = static_cast<double>(in.speed) * static_cast<double>(dt);       // exact
        if (p != 0.0 && p > -2.0 * 1.1754943508222875e-38 && p < 2.0 * 1.1754943508222875e-38) return false;
    }
    return true;
}

struct ChanCtx {          // on ChanThunk's stack
    uint32_t eaxOut;      // +0: EAX to leave (C++ path)
    uint8_t* ch;
    float dt;
    uint32_t eaxIn;
    int pc;
    ActChannelIo io;      // input read before the exe ran (check path)
};
static_assert(sizeof(ChanCtx) <= 48 && offsetof(ChanCtx, eaxOut) == 0, "ChanThunk frame");

void CheckDone(bool differ) {
    InterlockedIncrement(&g_check);
    if (!differ) return;
    InterlockedIncrement(&g_checkDiff);
    if (InterlockedExchange(&g_off, 1) == 0)
        Log("actuator: replace: a checked call differs from the exe, the channel step runs the exe for the rest of the process");
}

int ToExe() {   // counted fallback; the 60 s line must also come when every call goes to the exe (switched off, other CW)
    InterlockedIncrement(&g_fallback);
    Summary();
    return 1;
}

// 0 = done by C++ (c->eaxOut), 1 = run the exe, 2 = run the exe and then ChanCheck (sampled check)
int __fastcall ChanDecide(uint8_t* ch, ChanCtx* c, float dt, uint32_t eaxIn) {
    c->ch = ch;
    c->dt = dt;
    c->eaxIn = eaxIn;
    if (g_off) return ToExe();
    const int pc = CwPc();
    if (!pc) { InterlockedIncrement(&g_otherPc); return ToExe(); }
    c->pc = pc;
    if (!Read(ch, c->io) || !Exact(c->io, dt, pc)) return ToExe();
    if (g_checkEvery > 0 && InterlockedIncrement(&g_seq) % g_checkEvery == 0) return 2;
    ActChannelIo io = c->io;
    if (pc == 53) act_channel_step_pc53(&io, dt);
    else act_channel_step(&io, dt);
    ch[8] = io.moving;                                           // 0x7DE217 / 0x7DE225
    if (io.moving) {
        memcpy(ch + 4, &io.pos, 4);                              // 0x7DE255 / 0x7DE26F
        memcpy(ch + 0x18, &io.stamp, 4);                         // 0x7DE27C
    }
    c->eaxOut = (eaxIn & 0xFFFF00FFu) | (static_cast<uint32_t>(AhOf(c->io)) << 8);
    InterlockedIncrement(&g_rep);
    Summary();
    return 0;
}
void __fastcall ChanCheck(ChanCtx* c, uint32_t exeEax) {
    InterlockedIncrement(&g_calls);
    bool differ = Compare(c->ch, c->io, c->dt, c->pc);
    const uint32_t want = (c->eaxIn & 0xFFFF00FFu) | (static_cast<uint32_t>(AhOf(c->io)) << 8);
    if (exeEax != want) {
        differ = true;
        if (InterlockedIncrement(&g_diff) <= 20) Log("actuator: DIFF EAX ch %p: exe %08X, C++ %08X", static_cast<void*>(c->ch), exeEax, want);
    }
    CheckDone(differ);
    Summary();
}

uintptr_t g_chanOrig = kChanStep;
void* g_decideFn = reinterpret_cast<void*>(&ChanDecide);
void* g_checkFn = reinterpret_cast<void*>(&ChanCheck);

// thiscall(ch) float dt, ret 4 (as 0x7DE1E0)
void ChanThunk() {}
void ChanGuest(x32::Cpu& c) {
    ChanCtx x{}; const x32::u32 sp = c.esp, ax = c.eax, cx = c.ecx, dx = c.edx; float dt; memcpy(&dt, x32::gp(sp + 4), 4);
    const int k = ChanDecide(reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(cx)), &x, dt, ax);
    c.ecx = cx; c.edx = dx;
    if (!k) { c.eax = x.eaxOut; c.esp = sp + 8; return; }
    c.eax = ax; x32::core_fn(kChanStep)(c);
    if (k == 2) { const x32::Cpu keep = c; ChanCheck(&x, c.eax); c.eax = keep.eax; c.ecx = keep.ecx; c.edx = keep.edx; }
}

bool Retarget(uintptr_t, const void* hook) { HookJmp("actuator", kChanStep, nullptr, 0, hook); return true; }
}  // namespace

void Install() {
    g_replace = IniInt("actuator", "replace", 0) != 0;
    g_checkEvery = IniInt("actuator", "check_every", 64);
    const void* hook = g_replace ? reinterpret_cast<const void*>(&ChanThunk) : reinterpret_cast<const void*>(&ChanHook);
    int n = 0;
    const uintptr_t sites[3] = {kSiteChan1, kSiteChan2, kSiteChan3};
    if (g_replace) n = HookFn("actuator", kChanStep, nullptr, 0, &ChanGuest) ? 3 : 0; else for (uintptr_t s : sites) n += Retarget(s, hook) ? 1 : 0;
    g_sumAt = static_cast<long>(GetTickCount());
    ultra::AddFlush(&Summary);
    ultra::CompRegister("actuator", g_replace ? "replace" : "shadow", &Comp);
    if (g_replace)
        Log("actuator: channel step replace (C++ core, exe checked every %d calls, PC24/PC53 only): %d/3 call sites hooked (core act_channel_step / _pc53)",
            g_checkEvery, n);
    else
        Log("actuator: channel step shadow, %d/3 call sites hooked (core act_channel_step)", n);
}
}  // namespace ultra::actuator
