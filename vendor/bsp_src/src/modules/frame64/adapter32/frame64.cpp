// [frame64] enabled=1 (claude2 b17_b18_bit64, 09/12/2026; CHUA THU in game): B17 fixed-step clock decision of 0x875BB0
// BSP_Game_RunFixedSimulationSteps computed by the 64-bit worker bsp_logic64.exe ONCE PER FRAME (op 0x3A0/0x3A1,
// ..\include\lg_frame64.h); this DLL side applies it. Same three patch sites and stubs as [frame] replace=1
// (MOD\migrate\frame\hook\frame_replace.cpp, in DLL C077946B / 57C8EBB2), whose C++ owner (frame_owner.h) stays here as the
// local fallback:
//   0x875C08 (gate passed)  EnterStub: adopt the exe globals, ONE round trip: worker plans the frame (n steps, the clock after
//                           Enter / each BeginStep / each EndStep / Leave, interpolation flag + alpha) -> apply Enter, step 0
//   0x875EDF (end of a step) LoopStub: apply EndStep k, BeginStep k+1 or Leave from the plan
//   0x876000 (gate failed)  ResetStub: acc = sim = raw = 0 (no worker: three zero stores)
// The step body (8079B0 ... 903610) and the interpolation wave stay exe code, as with [frame] replace.
// A plan is used only while the exe globals are exactly what the plan left at the previous piece: a step child that writes
// the clock (adopt), a frame with a denormal / NaN / inf (worker flag), more than 24 steps, no answer within budget_us, another
// thread -> that frame (rest of it) is decided by the local owner (= [frame] replace, x87-checked): counted as fallback.
// check=1 (default): the local owner also computes every piece of worker frames and compares (bits); a difference -> local
// value used, counted bad, and with fallback=1 the worker is not asked again for the rest of the process.
// Registers / x87 / stack: identical to frame_replace.cpp (stubs push EBX/EBP/ESI/EDI like the exe; FPCW, MXCSR untouched;
// st0 = 0.05f at 0x875CA1). The round trip runs inside the C call of the stub (cdecl, callee-saved kept by the compiler).
// Ini [frame64]: enabled=1, check=1, fallback=1, budget_us=300, spin_us=200, worker= (default bsp_logic64.exe next to the
// exe), log_every=1800 (frames; 0 = only at exit). x87 reference check of the local owner: [frame64] x87_check=1.
// Do NOT enable together with [frame] replace=1 or [frameloop] replace bit 1 (same bytes): Install refuses, one log line.
#include "ultra.h"
#include "../include/lg_frame64.h"
#include "lg_client.h"
#include <intrin.h>
#include <cstdio>
#include <cstring>

namespace ultra::frame64 {
namespace {
using frameowner::Owner;
using frameclock::State;
using u32 = uint32_t;

constexpr uintptr_t kSiteEnter = 0x875C08, kSiteLoop = 0x875EDF, kSiteReset = 0x876000;
constexpr u32 kToBody = 0x875CA1, kToInterp = 0x875F43, kToTail = 0x875FD1;
const uint8_t kOrigEnter[6] = {0xD9, 0x05, 0xA4, 0x76, 0xF8, 0x00};                                   // fld dword [F876A4]
const uint8_t kOrigLoop[6] = {0xD9, 0x05, 0xAC, 0x76, 0xF8, 0x00};                                    // fld dword [F876AC]
const uint8_t kOrigReset[11] = {0x0F, 0x57, 0xC0, 0xF3, 0x0F, 0x11, 0x05, 0xAC, 0x76, 0xF8, 0x00};   // xorps; movss [F876AC]
struct Contract { uintptr_t at; uint8_t n; uint8_t b[8]; const char* what; };
const Contract kContract[] = {
    {0x875CA1, 5, {0x51, 0xD9, 0x1C, 0x24, 0xE8}, "875CA1 push ecx; fstp [esp]; call"},
    {0x875F43, 5, {0xE8, 0x28, 0xF7, 0xFF, 0xFF}, "875F43 call 875670"},
    {0x875FD1, 6, {0x8B, 0x0D, 0x04, 0xAB, 0xF8, 0x00}, "875FD1 mov ecx,[F8AB04]"},
    {0x87601B, 4, {0x59, 0xC2, 0x04, 0x00}, "87601B pop ecx; ret 4"},
    {0xD0DE84, 4, {0xCD, 0xCC, 0x4C, 0x3D}, "D0DE84 float 0.05"},
    {0xD7A270, 8, {0x00, 0x00, 0x00, 0xA0, 0x99, 0x99, 0xA9, 0x3F}, "D7A270 double (double)0.05f"},
};

constexpr u32 kSim = 0xF876A4, kRaw = 0xF876A8, kAcc = 0xF876AC, kSteps = 0xF876B0, kRem = 0xF876B4, kInStep = 0xF876A1,
              kFlip = 0xE0B6CC, kPrevFlip = 0xF876B8;
template <class T> inline volatile T& M(u32 a) { return *reinterpret_cast<volatile T*>(uintptr_t(a)); }
State Load() {
    State s{};
    s.sim = M<float>(kSim); s.raw = M<float>(kRaw); s.acc = M<float>(kAcc); s.steps = M<u32>(kSteps); s.rem = M<float>(kRem);
    s.inStep = M<uint8_t>(kInStep); s.flip = M<uint16_t>(kFlip); s.prevFlip = M<uint16_t>(kPrevFlip);
    return s;
}
inline u32 Fb(float f) { return frameowner::Fb(f); }
inline float Bf(u32 b) { return lg::F64Float(b); }

float __cdecl X87Add(float a, float b) {
    float r;
    __asm {
        fld a
        fadd b
        fstp r
    }
    return r;
}
float __cdecl X87Sub(float a, float b) {
    float r;
    __asm {
        fld a
        fsub b
        fstp r
    }
    return r;
}
uint16_t Cw() {
    uint16_t c;
    __asm fnstcw c
    return c;
}

// ---- state
Owner g_o;                       // local owner (= [frame] replace): the mirror's model, fallback arithmetic, check
volatile uint8_t g_live = 0;     // 1: stubs run; 0: original bytes go back at the next stub (x87 difference in the local path)
bool g_installed = false, g_handedBack = false, g_fallbackOn = true, g_check = true;
int g_logEvery = 1800;
DWORD g_tid = 0;
lg::Client g_cl;
bool g_clOk = false, g_workerOn = true;
double g_budget = 300.0;
u32 g_tick = 0, g_seq = 0;
// current frame
lg::FramePlanRes g_plan{};
bool g_planOk = false;           // the rest of this frame follows the plan
u32 g_k = 0;                     // steps applied this frame
u32 g_frameSteps = 0;
bool g_frameUsedLocal = false;   // some piece of this frame was decided locally
// counters
uint64_t g_frames = 0, g_gateOff = 0, g_steps = 0, g_interp = 0, g_hist[4] = {}, g_otherThread = 0;
uint64_t g_workerFrames = 0, g_localFrames = 0, g_noAnswer = 0, g_flagDenorm = 0, g_flagTrunc = 0, g_adoptBreak = 0,
         g_planBad = 0, g_checks = 0, g_shownAdopts = 0;
bool g_diffLogged = false, g_badLogged = false;
const char* g_why = "";

// COMP line (MOD\native\COMP_LINE.md): calls = frames decided by the worker plan from start to end, fallback = frames
// (partly) decided by the DLL owner (no answer, adopt mid-frame, denormal, > 24 steps, other thread), bad = plan pieces that
// differed from the local owner + x87 differences of the local owner. mode off once the clock went back to the exe.
void Comp(ultra::CompStats& s) {
    s.calls = (long long)g_workerFrames; s.fallback = (long long)g_localFrames; s.bad = (long long)(g_planBad + g_o.diffs);
    s.mode = g_handedBack ? "off" : "remote64";
}

void Summary(const char* why) {
    const Owner& o = g_o;
    Log("FRAME64 %s: frames %llu (gate-off %llu), steps %llu (0:%llu 1:%llu 2:%llu 3+:%llu), interp %llu; worker frames %llu, "
        "DLL frames %llu (no answer %llu, denormal %llu, >24 steps %llu, adopt mid-frame %llu, other thread %llu); plan checks %llu, "
        "plan differs %llu; local ops %llu x87 diffs %llu; adopts %llu; channel posted %u timeouts %u busy %u unhealthy %u launches %u, "
        "wait avg %.1f max %.1f us, worker pid %u; worker %s; clock owner %s",
        why, g_frames, g_gateOff, g_steps, g_hist[0], g_hist[1], g_hist[2], g_hist[3], g_interp, g_workerFrames, g_localFrames,
        g_noAnswer, g_flagDenorm, g_flagTrunc, g_adoptBreak, g_otherThread, g_checks, g_planBad, o.ops, o.diffs, o.adopts,
        g_cl.posted, g_cl.timeouts, g_cl.busy, g_cl.unhealthy, g_cl.launches, g_cl.waits ? g_cl.sumWaitUs / g_cl.waits : 0.0,
        g_cl.maxWaitUs, g_cl.WorkerPid(), g_workerOn && g_clOk ? "ON" : "OFF",
        g_handedBack ? "EXE (handed back)" : o.x87only ? "C++ (x87 ops)" : "worker plan / C++");
}
void FlushSummary() { if (g_installed) Summary("exit"); }

uint32_t SyncMirror(const char* where) {
    const State m = Load();
    const State before = g_o.st;
    const bool had = g_o.have;
    const uint32_t mask = g_o.Sync(m);
    if (mask && had && g_shownAdopts++ < 8) {
        char f[96]; f[0] = 0;
        for (int i = 0; i < frameowner::kFields; ++i)
            if (mask & (1u << i)) { strcat_s(f, frameowner::FieldName(i)); strcat_s(f, " "); }
        Log("FRAME64 adopt #%llu at %s, frame %llu: %s| owner sim %08X acc %08X steps %u | exe sim %08X acc %08X steps %u",
            g_o.adopts, where, g_frames, f, Fb(before.sim), Fb(before.acc), before.steps, Fb(m.sim), Fb(m.acc), m.steps);
    }
    return had ? mask : 0;
}
void AfterOps() {   // the local owner saw an x87 difference (exactly [frame] replace's rule)
    if (!g_o.diffs || g_diffLogged) return;
    g_diffLogged = true;
    const auto& d = g_o.firstDiff;
    Log("FRAME64 DIFF (local owner): %s %08X %08X: SSE %08X, x87 %08X (CW %04X, MXCSR %08X, frame %llu) -> x87 value used; %s",
        d.op ? "sub" : "add", d.a, d.b, d.sse, d.x87, unsigned(Cw()), _mm_getcsr(), g_frames,
        g_fallbackOn ? "fallback: the clock goes back to the exe code at the next piece" : "fallback=0: C++ continues with x87 ops");
    if (g_fallbackOn) g_live = 0;
}
void PlanBad(const char* piece, u32 want, u32 got) {   // worker plan differs from the local owner
    ++g_planBad;
    g_planOk = false;
    g_frameUsedLocal = true;
    if (!g_badLogged) {
        g_badLogged = true;
        Log("FRAME64 plan differs at %s (frame %llu, step %u): worker %08X, DLL %08X -> DLL value used%s", piece, g_frames, g_k, want, got,
            g_fallbackOn ? "; worker not asked again (fallback=1)" : "");
    }
    if (g_fallbackOn) g_workerOn = false;
}
void FrameDone(bool interp) {
    ++g_frames;
    g_steps += g_frameSteps; ++g_hist[g_frameSteps > 3 ? 3 : g_frameSteps];
    g_interp += interp;
    if (g_logEvery > 0 && g_frames % uint64_t(g_logEvery) == 0) Summary("summary");
}

// one round trip: the plan of this frame (false: no answer within budget, worker off, other thread)
bool AskPlan(float delta) {
    if (!g_clOk || !g_workerOn) return false;
    lg::FramePlanReq q{};
    q.seq = ++g_seq;
    q.deltaBits = Fb(delta);
    q.flags = (Cw() & 0x0300u) == 0x0200u ? 1u : 0u;
    q.before = lg::ToClock64(g_o.st);
    g_cl.Drain([](const lg::LgRec*) {});   // late answers of a timed-out frame: dropped
    const u32 tick = ++g_tick;
    bool got = false;
    if (g_cl.BeginTick(tick, 0.0) && g_cl.Post(lg::OP_FRAME_PLAN_IN, &q, sizeof q, 1) && g_cl.EndTick() && g_cl.WaitDone(tick, g_budget)) {
        g_cl.Drain([&](const lg::LgRec* r) {
            if (r->op == lg::OP_FRAME_PLAN_OUT && r->tick == tick && r->count == 1 && r->size >= sizeof(lg::LgRec) + sizeof(lg::FramePlanRes)) {
                std::memcpy(&g_plan, lg::Payload<lg::FramePlanRes>(r), sizeof g_plan);
                got = g_plan.seq == q.seq;
            }
        });
        got = got && g_cl.TickOk(tick);
    }
    if (!got) { ++g_noAnswer; return false; }
    if (g_plan.flags & lg::FP_F_DENORM) { ++g_flagDenorm; return false; }
    if (g_plan.flags & (lg::FP_F_TRUNC | lg::FP_F_BAD)) { ++g_flagTrunc; return false; }
    return true;
}

// ---- pieces: plan value applied; local owner computes when there is no plan or check=1
void PieceEnter(float delta) {
    if (g_planOk && !g_check) {
        g_o.st.sim = Bf(g_plan.enterSim); g_o.st.acc = Bf(g_plan.enterAcc); g_o.st.raw = Bf(g_plan.enterRaw);
        return;
    }
    g_o.Enter(delta);
    if (g_planOk) {
        ++g_checks;
        if (Fb(g_o.st.sim) != g_plan.enterSim) PlanBad("enter sim", g_plan.enterSim, Fb(g_o.st.sim));
        else if (Fb(g_o.st.acc) != g_plan.enterAcc) PlanBad("enter acc", g_plan.enterAcc, Fb(g_o.st.acc));
        else if (Fb(g_o.st.raw) != g_plan.enterRaw) PlanBad("enter raw", g_plan.enterRaw, Fb(g_o.st.raw));
    }
}
bool PieceDue() {
    const bool planDue = g_planOk && g_k < g_plan.nSteps;
    if (g_planOk && !g_check) return planDue;
    const bool due = g_o.Due();
    if (g_planOk) { ++g_checks; if (due != planDue) PlanBad("step decision", planDue, due); }
    return due;
}
void PieceBegin() {
    if (g_planOk && !g_check) {
        const lg::FrameStep64& s = g_plan.step[g_k];
        g_o.st.sim = Bf(s.sim); g_o.st.steps = s.steps; g_o.st.prevFlip = s.prevFlip; g_o.st.flip = s.flip; g_o.st.inStep = 1;
        return;
    }
    g_o.BeginStep();
    if (g_planOk) {
        const lg::FrameStep64& s = g_plan.step[g_k];
        ++g_checks;
        if (Fb(g_o.st.sim) != s.sim) PlanBad("step sim", s.sim, Fb(g_o.st.sim));
        else if (g_o.st.steps != s.steps) PlanBad("step counter", s.steps, g_o.st.steps);
        else if (g_o.st.flip != s.flip || g_o.st.prevFlip != s.prevFlip) PlanBad("step flip", s.flip | u32(s.prevFlip) << 16, g_o.st.flip | u32(g_o.st.prevFlip) << 16);
    }
}
void PieceEnd() {
    if (g_planOk && !g_check) {
        const lg::FrameStep64& s = g_plan.step[g_k];
        g_o.st.acc = Bf(s.accEnd); g_o.st.rem = Bf(s.remEnd);
        return;
    }
    g_o.EndStep();
    if (g_planOk) {
        const lg::FrameStep64& s = g_plan.step[g_k];
        ++g_checks;
        if (Fb(g_o.st.acc) != s.accEnd) PlanBad("step end acc", s.accEnd, Fb(g_o.st.acc));
        else if (Fb(g_o.st.rem) != s.remEnd) PlanBad("step end rem", s.remEnd, Fb(g_o.st.rem));
    }
}
bool PieceLeave(bool any, float delta) {
    if (g_planOk && !g_check) {
        if (any) g_o.st.inStep = 0;
        g_o.st.sim = Bf(g_plan.after.sim);
        const bool interp = (g_plan.flags & lg::FP_F_INTERP) != 0;
        if (interp) g_o.st.rem = Bf(g_plan.after.rem);
        return interp;
    }
    const bool interp = g_o.Leave(any, delta);
    if (g_planOk) {
        ++g_checks;
        const bool pi = (g_plan.flags & lg::FP_F_INTERP) != 0;
        const State want = lg::FromClock64(g_plan.after);
        if (pi != interp) PlanBad("interpolation flag", pi, interp);
        else if (const uint32_t m = frameowner::DiffMask(want, g_o.st)) PlanBad("clock after Leave (mask)", m, 0);
    }
    return interp;
}

void WriteBegin() {
    M<float>(kSim) = g_o.st.sim;
    M<u32>(kSteps) = g_o.st.steps;
    M<uint16_t>(kPrevFlip) = g_o.st.prevFlip;
    M<uint16_t>(kFlip) = g_o.st.flip;   // low word only, like the exe (E0B6CE/CF are other flags)
    M<uint8_t>(kInStep) = g_o.st.inStep;
}
void EndFrame(bool interp) {
    if (g_planOk && !g_frameUsedLocal) ++g_workerFrames; else ++g_localFrames;
    g_planOk = false;
    FrameDone(interp);
}
u32 Next(bool any, float delta) {
    if (PieceDue()) {
        PieceBegin();
        WriteBegin();
        ++g_frameSteps;
        AfterOps();
        return kToBody;
    }
    const bool interp = PieceLeave(any, delta);
    if (any) M<uint8_t>(kInStep) = g_o.st.inStep;
    M<float>(kSim) = g_o.st.sim;
    AfterOps();
    EndFrame(interp);
    return interp ? kToInterp : kToTail;
}

bool WriteCode(uintptr_t at, const uint8_t* b, size_t n) {
    DWORD old;
    if (!VirtualProtect(reinterpret_cast<void*>(at), n, PAGE_EXECUTE_READWRITE, &old)) return false;
    std::memcpy(reinterpret_cast<void*>(at), b, n);
    VirtualProtect(reinterpret_cast<void*>(at), n, old, &old);
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(at), n);
    return true;
}
bool IsJmpTo(uintptr_t at, const void* to) {
    const uint8_t* p = reinterpret_cast<const uint8_t*>(at);
    int32_t rel; std::memcpy(&rel, p + 1, 4);
    return p[0] == 0xE9 && at + 5 + rel == reinterpret_cast<uintptr_t>(to);
}
}  // namespace

// ---- called by the stubs (cdecl, C names for the inline asm)
extern "C" u32 __cdecl Fr64EnterC(u32 deltaBits) {
    const float delta = Bf(deltaBits);
    const DWORD t = __readfsdword(0x24);
    bool mainThread = true;
    if (!g_tid) g_tid = t; else if (t != g_tid) { ++g_otherThread; mainThread = false; }
    SyncMirror("enter");
    g_frameSteps = 0; g_k = 0;
    g_frameUsedLocal = false;
    g_planOk = mainThread && AskPlan(delta);
    if (!g_planOk) g_frameUsedLocal = true;
    PieceEnter(delta);
    M<float>(kSim) = g_o.st.sim; M<float>(kAcc) = g_o.st.acc; M<float>(kRaw) = g_o.st.raw;
    return Next(false, delta);
}
extern "C" u32 __cdecl Fr64LoopC(u32 deltaBits) {
    const float delta = Bf(deltaBits);
    if (SyncMirror("step end") && g_planOk) {   // a step child wrote the clock: the plan no longer applies
        ++g_adoptBreak;
        g_planOk = false;
        g_frameUsedLocal = true;
    }
    PieceEnd();
    M<float>(kRem) = g_o.st.rem; M<float>(kAcc) = g_o.st.acc;
    ++g_k;
    return Next(true, delta);
}
extern "C" void __cdecl Fr64ResetC() {
    SyncMirror("gate off");
    g_o.Reset();
    M<float>(kAcc) = g_o.st.acc; M<float>(kSim) = g_o.st.sim; M<float>(kRaw) = g_o.st.raw;
    ++g_gateOff;
    g_frameSteps = 0;
    FrameDone(false);
}
extern "C" void __cdecl Fr64GiveBack() {
    if (g_handedBack) return;
    const bool ok = WriteCode(kSiteEnter, kOrigEnter, 6) & WriteCode(kSiteLoop, kOrigLoop, 6) & WriteCode(kSiteReset, kOrigReset, 11);
    g_handedBack = true;
    Log("FRAME64: clock handed back to the exe code at frame %llu (original bytes %s)", g_frames, ok ? "restored" : "NOT all restored");
    Summary("hand-back");
}

namespace {
__declspec(naked) void Dispatch() {   // eax = where the exe continues
    __asm {
        cmp eax, 0x875CA1
        jne go
        fld dword ptr ds:[0x0D0DE84]  ; st0 = 0.05f, as the exe has it before push ecx; fstp [esp]; call 8079B0
    go:
        jmp eax
    }
}
__declspec(naked) void EnterStub() {   // from 0x875C08: [esp] = local slot (push ecx), [esp+4] = ret, [esp+8] = delta
    __asm {
        cmp byte ptr [g_live], 0
        je give
        push ebx                      ; 0x875C17..0x875C20, same order as the exe
        push ebp
        push esi
        push edi
        push dword ptr [esp + 0x18]   ; delta
        call Fr64EnterC
        add esp, 4
        jmp Dispatch
    give:
        call Fr64GiveBack
        mov eax, 0x875C08
        jmp eax
    }
}
__declspec(naked) void LoopStub() {    // from 0x875EDF: 4 pushes done, [esp+18h] = delta
    __asm {
        cmp byte ptr [g_live], 0
        je give
        push dword ptr [esp + 0x18]
        call Fr64LoopC
        add esp, 4
        jmp Dispatch
    give:
        call Fr64GiveBack
        mov eax, 0x875EDF
        jmp eax
    }
}
__declspec(naked) void ResetStub() {   // from 0x876000 (gate failed, no pushes)
    __asm {
        cmp byte ptr [g_live], 0
        je give
        call Fr64ResetC
        xorps xmm0, xmm0              ; the exe leaves xmm0 = 0 here
        mov eax, 0x87601B
        jmp eax
    give:
        call Fr64GiveBack
        mov eax, 0x876000
        jmp eax
    }
}

bool SelfCheck(char* why, size_t whyN) {   // SSE vs x87 on clock numbers at PC24 / PC53 (as frame_replace.cpp)
    const uint16_t cw0 = Cw();
    uint32_t s = 0x2545F491u;
    auto rnd = [&s] { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; };
    auto uf = [&](float lo, float hi) { return lo + (hi - lo) * float(rnd() & 0xFFFFFF) / 16777216.0f; };
    bool ok = true;
    for (int pc = 0; pc < 2 && ok; ++pc) {
        uint16_t cw = uint16_t((cw0 & ~0x0300u) | (pc ? 0x0200u : 0u));
        __asm fldcw cw
        for (int i = 0; i < 4000 && ok; ++i) {
            const float a = i % 7 == 0 ? 0.0f : uf(0.f, i % 3 ? 100000.f : 0.3f), b = i % 5 == 0 ? frameowner::kStep : uf(-0.05f, 2.0f);
            const float sa = a + b, sb = a - b, xa = X87Add(a, b), xb = X87Sub(a, b);
            if (Fb(sa) != Fb(xa) || Fb(sb) != Fb(xb)) {
                sprintf_s(why, whyN, "self check PC%d: %08X op %08X: SSE %08X/%08X x87 %08X/%08X", pc ? 53 : 24, Fb(a), Fb(b), Fb(sa), Fb(sb),
                          Fb(xa), Fb(xb));
                ok = false;
            }
        }
    }
    __asm fldcw cw0
    return ok;
}
}  // namespace

#ifdef FRAME64_SELFTEST
namespace test {
void Reset() {
    g_o = Owner{}; g_live = 0; g_installed = g_handedBack = false; g_fallbackOn = true; g_check = true; g_tid = 0;
    g_workerOn = true; g_planOk = false; g_k = 0; g_frameSteps = 0; g_frameUsedLocal = false; g_diffLogged = g_badLogged = false;
    g_frames = g_gateOff = g_steps = g_interp = g_otherThread = g_workerFrames = g_localFrames = g_noAnswer = g_flagDenorm = 0;
    g_flagTrunc = g_adoptBreak = g_planBad = g_checks = g_shownAdopts = 0;
    for (auto& h : g_hist) h = 0;
}
Owner& O() { return g_o; }
lg::Client& Cl() { return g_cl; }
bool Installed() { return g_installed; }
bool HandedBack() { return g_handedBack; }
uint64_t Frames() { return g_frames; }
uint64_t WorkerFrames() { return g_workerFrames; }
uint64_t LocalFrames() { return g_localFrames; }
uint64_t PlanBadCount() { return g_planBad; }
uint64_t NoAnswer() { return g_noAnswer; }
uint64_t AdoptBreak() { return g_adoptBreak; }
uint64_t Denorm() { return g_flagDenorm; }
uint64_t Checks() { return g_checks; }
bool WorkerOn() { return g_workerOn; }
void Comp(ultra::CompStats& s) { frame64::Comp(s); }
void ForceSummary() { Summary("test"); }
// uninstall for the next test phase: original bytes back (the client and its worker stay)
void Uninstall() {
    WriteCode(kSiteEnter, kOrigEnter, 6); WriteCode(kSiteLoop, kOrigLoop, 6); WriteCode(kSiteReset, kOrigReset, 11);
    g_installed = false; g_live = 0;
}
}  // namespace test
#endif

void Install() {
    static_assert(sizeof(void*) == 4, "game side");
    static char why[256];
    g_why = why; why[0] = 0;
    g_logEvery = IniInt("frame64", "log_every", 1800);
    g_check = IniInt("frame64", "check", 1) != 0;
    g_fallbackOn = IniInt("frame64", "fallback", 1) != 0;
    g_o.check = IniInt("frame64", "x87_check", 1) != 0;
    g_o.refAdd = &X87Add; g_o.refSub = &X87Sub;
    int budget = IniInt("frame64", "budget_us", 300);
    g_budget = budget < 20 ? 20.0 : budget > 20000 ? 20000.0 : double(budget);
    const int spin = IniInt("frame64", "spin_us", 200);
    if (IniInt("frameloop", "enabled", 0) && (IniInt("frameloop", "replace", 0) & 1)) {
        sprintf_s(why, "[frameloop] replace bit 1 owns the whole 0x875BB0");
        Log("FRAME64: NOT installed (%s) - exe clock kept", why);
        return;
    }
    bool bytes = !std::memcmp(reinterpret_cast<const void*>(kSiteEnter), kOrigEnter, 6) &&
                 !std::memcmp(reinterpret_cast<const void*>(kSiteLoop), kOrigLoop, 6) &&
                 !std::memcmp(reinterpret_cast<const void*>(kSiteReset), kOrigReset, 11);
    for (const Contract& c : kContract)
        if (std::memcmp(reinterpret_cast<const void*>(c.at), c.b, c.n)) { bytes = false; sprintf_s(why, "bytes differ at %s", c.what); break; }
    if (!bytes) {
        if (!why[0]) sprintf_s(why, "patch site bytes differ (875C08/875EDF/876000; [frame] replace or another hook there)");
        Log("FRAME64: NOT installed (%s) - exe clock kept", why);
        return;
    }
    if (!SelfCheck(why, sizeof why)) { Log("FRAME64: NOT installed (%s) - exe clock kept", why); return; }
    const unsigned csr = _mm_getcsr();
    if ((csr & 0xE040u) != 0) {
        if (!g_o.check) Log("FRAME64: MXCSR %08X is not the default: x87_check forced on", csr);
        g_o.check = true;
    }
    char worker[MAX_PATH] = {};
    IniString("frame64", "worker", "", worker, sizeof worker);
    if (!worker[0]) {
        GetModuleFileNameA(nullptr, worker, sizeof worker);
        if (char* s = std::strrchr(worker, '\\')) strcpy_s(s + 1, size_t(worker + sizeof worker - (s + 1)), "bsp_logic64.exe");
    }
    if (!g_cl.h) {
        g_cl.module = "frame64";   // S5: BSP.exe may serve this ring
        g_clOk = g_cl.Create(1u << 14, 1u << 14, worker, unsigned(spin < 0 ? 0 : spin), false);
        if (!g_clOk && g_cl.h) g_clOk = true;   // mapping there, worker late: Recover() retries; DLL owner until then
    } else {
        g_clOk = true;   // second Install (tests) / client made by the caller
    }
    g_live = 1;
    const bool r = HookJmp("frame64 0x876000 gate-off reset", kSiteReset, kOrigReset, 11, reinterpret_cast<const void*>(&ResetStub));
    const bool l = r && HookJmp("frame64 0x875EDF step end", kSiteLoop, kOrigLoop, 6, reinterpret_cast<const void*>(&LoopStub));
    const bool e = l && HookJmp("frame64 0x875C08 enter", kSiteEnter, kOrigEnter, 6, reinterpret_cast<const void*>(&EnterStub));
    if (!e) {
        if (IsJmpTo(kSiteLoop, reinterpret_cast<const void*>(&LoopStub))) WriteCode(kSiteLoop, kOrigLoop, 6);
        if (IsJmpTo(kSiteReset, reinterpret_cast<const void*>(&ResetStub))) WriteCode(kSiteReset, kOrigReset, 11);
        g_live = 0;
        sprintf_s(why, "HookJmp failed (enter %d, step end %d, reset %d)", int(e), int(l), int(r));
        Log("FRAME64: NOT installed (%s) - exe clock kept", why);
        return;
    }
    RegisterCalls("frame64", kSiteReset, "gate-off reset", nullptr, [](unsigned long long& n) {
        n = g_gateOff;
        return true;
    });
    RegisterCalls("frame64", kSiteEnter, "enter (completed frames)", nullptr, [](unsigned long long& n) {
        const uint64_t reset = g_gateOff, total = g_frames;
        if (total < reset) return false;
        n = total - reset;
        return true;
    });
    RegisterCalls("frame64", kSiteLoop, "step end (completed frames)", nullptr, [](unsigned long long& n) {
        n = g_steps;
        return true;
    });
    g_installed = true;
    AddFlush(&FlushSummary);
    CompRegister("frame64", "remote64", &Comp);
    Log("FRAME64: worker plans the fixed-step clock of 0x875BB0 (ops 0x3A0/0x3A1), DLL applies it at 875C08 / 875EDF / 876000; worker %s %s "
        "(budget %.0f us, spin %d us), check %d, fallback %d, x87_check %d, MXCSR %08X, CW %04X. CHUA THU",
        worker, g_clOk ? "started" : "NOT started (DLL owner only)", g_budget, spin, int(g_check), int(g_fallbackOn), int(g_o.check), csr,
        unsigned(Cw()));
}

}  // namespace ultra::frame64
