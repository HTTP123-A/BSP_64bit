// frame_clock.h (B17 frameloop, claude2 09/12/2026): the fixed-step clock of BSP_Game_RunFixedSimulationSteps 0x875BB0
// as pure C++ (no exe, no Windows). Same source for the x86 DLL (hook\frameloop.cpp) and a 64-bit host (S3, tools\clock64_test.cpp).
//
// Exe state (all float except the counters, addresses for the 32-bit adapter):
//   F876A4 sim    sim clock          F876AC acc   accumulator        F876A8 raw   raw sum of deltas
//   F876B0 steps  step counter (u32) F876B4 rem   remainder handed to the interpolation wave (0 after a step)
//   F876A1 inStep byte, 1 while steps run      E0B6CC flip (u16, 1-flip each step), F876B8 prevFlip (u16)
// Exe arithmetic (x87, listing dis\00875BB0.asm, opcodes checked: DE EA = fsubp st(2),st; DC E9 = fsub st(1),st):
//   sim = sim - acc; acc = acc + delta; raw = delta + raw                    (float operands, one rounding each)
//   while (acc >= STEP) { sim = sim + STEP; ++steps; prevFlip = flip; flip = 1 - flip; inStep = 1;
//                         <step body>; acc = acc - STEP; rem = 0 }
//   if any step ran: inStep = 0;   sim = acc + sim;   interp = delta > 0 && acc > 0  (then rem = acc after the wave)
//   STEP = double 0x3FA99999A0000000 = (double)0.05f exactly.
// Bit-exactness: every operation is float (+/-) float with one rounding. At x87 PC24 that is the float result (24-bit
// mantissa, extended exponent: equal for normal results); at PC53 the double rounding of a float +/- is innocuous
// (53 >= 2*24+2). So SSE float here is bit-exact against the exe at PC24 and PC53 except when a result is denormal
// (|x| < 1.18e-38: impossible for sums of 0.05-grained clocks unless exactly 0; tested offline anyway).
// NaN: acc >= STEP is false for NaN (exe: fcomi + jb/jae, unordered = CF=1 -> no step); delta > 0 false for NaN.
#pragma once
#include <cstdint>

namespace frameclock {

constexpr float kStepF = 0.05f;            // 0xD0DE84 = 0x3D4CCCCD, the dt the step children get

struct State {
    float sim, raw, acc;   // F876A4, F876A8, F876AC
    uint32_t steps;        // F876B0
    float rem;             // F876B4
    uint8_t inStep;        // F876A1
    uint16_t flip;         // E0B6CC (low word)
    uint16_t prevFlip;     // F876B8
};

// Gate failed (no game / no local player / mode 2 not ready): exe zeroes acc, sim, raw (in that order) and returns.
inline void Reset(State& s) { s.acc = 0.0f; s.sim = 0.0f; s.raw = 0.0f; }

// Start of the call, before the loop.
inline void Enter(State& s, float delta) {
    const float acc = s.acc;
    s.sim = s.sim - acc;
    s.acc = acc + delta;
    s.raw = delta + s.raw;
}
inline bool Due(const State& s) { return s.acc >= kStepF; }   // (double)acc >= (double)0.05f == float compare

// Start of one step (before 0x8079B0). flipDword = the exe's `1 - dword [E0B6CC]`: only its low word is stored.
inline void BeginStep(State& s) {
    s.sim = s.sim + kStepF;
    s.steps += 1u;
    s.prevFlip = s.flip;
    s.flip = uint16_t(1u - s.flip);
    s.inStep = 1;
}
inline void EndStep(State& s) { s.rem = 0.0f; s.acc = s.acc - kStepF; }

// After the loop. Returns true when the interpolation wave runs (the caller then sets rem = acc after the wave).
inline bool Leave(State& s, bool anyStep, float delta) {
    if (anyStep) s.inStep = 0;
    s.sim = s.acc + s.sim;
    return delta > 0.0f && s.acc > 0.0f;
}

// Whole call without a step body (host side planning, S3): number of steps this delta gives, state updated as the exe
// would leave it IF the step body does not write the clock globals (assumed, not checked in game; the 32-bit adapter
// never assumes it: it reloads the globals from exe memory before each piece, exactly where the exe reads memory).
inline uint32_t Advance(State& s, float delta, bool* interp = nullptr) {
    Enter(s, delta);
    uint32_t n = 0;
    while (Due(s)) { BeginStep(s); EndStep(s); ++n; }
    const bool i = Leave(s, n != 0, delta);
    if (i) s.rem = s.acc;
    if (interp) *interp = i;
    return n;
}

}  // namespace frameclock
