// lg_frame64.h - FRAME64 (claude2 b17_b18_bit64, 09/12/2026): B17 fixed-step clock decision of 0x875BB0
// BSP_Game_RunFixedSimulationSteps on the 64-bit worker bsp_logic64.exe. Included by BOTH sides (adapter32\frame64.cpp in
// bsp_ultra.dll x86, the worker x64, the tests). Op block 0x3A0..0x3BF (lg_ipc.h: reserved 09/12 for claude2 B17/B18; audio64
// runs as its own process on the B18 audio-host block 0x280.., so 0x3A0..0x3BF is frame64 only).
//
//   0x3A0 FRAME_PLAN_IN   count 1, FramePlanReq  (adapter -> worker): the clock as the exe has it at 0x875C08 (gate passed,
//                         mirror adopted) + this frame's delta
//   0x3A1 FRAME_PLAN_OUT  count 1, FramePlanRes  (worker -> adapter): the whole frame decided at once: how many steps, the
//                         clock after Enter, after every BeginStep / EndStep, after Leave, interpolation flag + alpha
//   0x3A2 FRAME_STATS     no payload; answered with one Frame64StatsRec (totals since OP_RESET)
//   0x3A3..0x3BF free.
//
// The arithmetic is frame_owner.h (B17 frame replace, MOD\migrate\frame\include), the same source the DLL's [frame] replace
// runs, here without the x87 reference (SSE float: bit-exact with the exe's x87 at PC24 and PC53 for non-denormal results,
// frame_clock.h). A frame whose arithmetic touches a denormal (or NaN/inf) is flagged FP_F_DENORM: the adapter computes that
// frame itself with the x87 reference (fallback, not an error). Rules (lg_ipc.h): fixed-width types, pack(1), static_assert
// x86 == x64, no pointers.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "lg_ipc.h"
#if __has_include("../../frame/include/frame_owner.h")
#include "../../frame/include/frame_owner.h"            // MOD\migrate\frame64\include -> MOD\migrate\frame\include
#elif __has_include("../../../../migrate/frame/include/frame_owner.h")
#include "../../../../migrate/frame/include/frame_owner.h"
#else
#include "frame_owner.h"                                 // /I MOD\migrate\frame\include
#endif
#ifndef LG_FRAME64_MUT
#define LG_FRAME64_MUT 0   // test builds only: 1 = one extra step, 2 = acc 1 ulp off after the last EndStep, 3 = no interpolation
#endif

namespace lg {

enum : uint16_t { OP_FRAME_PLAN_IN = 0x3A0, OP_FRAME_PLAN_OUT = 0x3A1, OP_FRAME_STATS = 0x3A2 };

constexpr uint32_t kFrame64MaxSteps = 24;   // more steps in one frame (a 1.2 s hitch) -> FP_F_TRUNC, the DLL decides it

#pragma pack(push, 1)
// frameclock::State as fixed-width fields (same order; floats as bits)
struct FrameClock64 {
    uint32_t sim, raw, acc, steps, rem;
    uint8_t inStep, _pad0;
    uint16_t flip, prevFlip, _pad1;
};
static_assert(offsetof(FrameClock64, sim) == 0, "FrameClock64.sim");
static_assert(offsetof(FrameClock64, raw) == 4, "FrameClock64.raw");
static_assert(offsetof(FrameClock64, acc) == 8, "FrameClock64.acc");
static_assert(offsetof(FrameClock64, steps) == 12, "FrameClock64.steps");
static_assert(offsetof(FrameClock64, rem) == 16, "FrameClock64.rem");
static_assert(offsetof(FrameClock64, inStep) == 20, "FrameClock64.inStep");
static_assert(offsetof(FrameClock64, _pad0) == 21, "FrameClock64._pad0");
static_assert(offsetof(FrameClock64, flip) == 22, "FrameClock64.flip");
static_assert(offsetof(FrameClock64, prevFlip) == 24, "FrameClock64.prevFlip");
static_assert(offsetof(FrameClock64, _pad1) == 26, "FrameClock64._pad1");
static_assert(sizeof(FrameClock64) == 28, "FrameClock64");

struct FramePlanReq {
    uint32_t seq;          // adapter frame counter (echoed)
    uint32_t deltaBits;    // float delta, [esp+18h] at 0x875C08
    uint32_t flags;        // bit0 = caller x87 PC53 (information only: the plan is the same at PC24/PC53)
    uint32_t _pad;
    FrameClock64 before;   // exe globals at 0x875C08 (after adopt)
    uint32_t _pad2;
};
static_assert(offsetof(FramePlanReq, seq) == 0, "FramePlanReq.seq");
static_assert(offsetof(FramePlanReq, deltaBits) == 4, "FramePlanReq.deltaBits");
static_assert(offsetof(FramePlanReq, flags) == 8, "FramePlanReq.flags");
static_assert(offsetof(FramePlanReq, _pad) == 12, "FramePlanReq._pad");
static_assert(offsetof(FramePlanReq, before) == 16, "FramePlanReq.before");
static_assert(offsetof(FramePlanReq, _pad2) == 44, "FramePlanReq._pad2");
static_assert(sizeof(FramePlanReq) == 48, "FramePlanReq");

// one step: the clock written at 0x875C5F..0x875C9A (BeginStep) and at 0x875EDF..0x875EFA (EndStep)
struct FrameStep64 {
    uint32_t sim, steps;          // after BeginStep
    uint16_t flip, prevFlip;      // after BeginStep (inStep = 1)
    uint32_t accEnd, remEnd;      // after EndStep
};
static_assert(offsetof(FrameStep64, sim) == 0, "FrameStep64.sim");
static_assert(offsetof(FrameStep64, steps) == 4, "FrameStep64.steps");
static_assert(offsetof(FrameStep64, flip) == 8, "FrameStep64.flip");
static_assert(offsetof(FrameStep64, prevFlip) == 10, "FrameStep64.prevFlip");
static_assert(offsetof(FrameStep64, accEnd) == 12, "FrameStep64.accEnd");
static_assert(offsetof(FrameStep64, remEnd) == 16, "FrameStep64.remEnd");
static_assert(sizeof(FrameStep64) == 20, "FrameStep64");

enum : uint32_t { FP_F_INTERP = 1, FP_F_DENORM = 2, FP_F_TRUNC = 4, FP_F_BAD = 8 };
struct FramePlanRes {
    uint32_t seq, flags, nSteps;
    uint32_t alphaBits;    // float acc / 0.05f after Leave (interpolation alpha, information: the exe's wave reads rem = acc)
    uint32_t enterSim, enterAcc, enterRaw;   // after Enter (0x875C08..0x875C3D)
    FrameClock64 after;    // after Leave (+ rem = acc when the wave runs, as the exe leaves it at 0x875FC9)
    FrameStep64 step[kFrame64MaxSteps];
};
static_assert(offsetof(FramePlanRes, seq) == 0, "FramePlanRes.seq");
static_assert(offsetof(FramePlanRes, flags) == 4, "FramePlanRes.flags");
static_assert(offsetof(FramePlanRes, nSteps) == 8, "FramePlanRes.nSteps");
static_assert(offsetof(FramePlanRes, alphaBits) == 12, "FramePlanRes.alphaBits");
static_assert(offsetof(FramePlanRes, enterSim) == 16, "FramePlanRes.enterSim");
static_assert(offsetof(FramePlanRes, enterAcc) == 20, "FramePlanRes.enterAcc");
static_assert(offsetof(FramePlanRes, enterRaw) == 24, "FramePlanRes.enterRaw");
static_assert(offsetof(FramePlanRes, after) == 28, "FramePlanRes.after");
static_assert(offsetof(FramePlanRes, step) == 56, "FramePlanRes.step");
static_assert(sizeof(FramePlanRes) == 28 + 28 + 20 * kFrame64MaxSteps, "FramePlanRes");

struct Frame64StatsRec { uint64_t plans, steps, interp, denorm, trunc, bad; };
static_assert(offsetof(Frame64StatsRec, plans) == 0, "Frame64StatsRec.plans");
static_assert(offsetof(Frame64StatsRec, steps) == 8, "Frame64StatsRec.steps");
static_assert(offsetof(Frame64StatsRec, interp) == 16, "Frame64StatsRec.interp");
static_assert(offsetof(Frame64StatsRec, denorm) == 24, "Frame64StatsRec.denorm");
static_assert(offsetof(Frame64StatsRec, trunc) == 32, "Frame64StatsRec.trunc");
static_assert(offsetof(Frame64StatsRec, bad) == 40, "Frame64StatsRec.bad");
static_assert(sizeof(Frame64StatsRec) == 48, "Frame64StatsRec");
#pragma pack(pop)

inline uint32_t F64Bits(float f) { uint32_t b; std::memcpy(&b, &f, 4); return b; }
inline float F64Float(uint32_t b) { float f; std::memcpy(&f, &b, 4); return f; }
inline FrameClock64 ToClock64(const frameclock::State& s) {
    FrameClock64 c{};
    c.sim = F64Bits(s.sim); c.raw = F64Bits(s.raw); c.acc = F64Bits(s.acc); c.steps = s.steps; c.rem = F64Bits(s.rem);
    c.inStep = s.inStep; c.flip = s.flip; c.prevFlip = s.prevFlip;
    return c;
}
inline frameclock::State FromClock64(const FrameClock64& c) {
    frameclock::State s{};
    s.sim = F64Float(c.sim); s.raw = F64Float(c.raw); s.acc = F64Float(c.acc); s.steps = c.steps; s.rem = F64Float(c.rem);
    s.inStep = c.inStep; s.flip = c.flip; s.prevFlip = c.prevFlip;
    return s;
}

}  // namespace lg
