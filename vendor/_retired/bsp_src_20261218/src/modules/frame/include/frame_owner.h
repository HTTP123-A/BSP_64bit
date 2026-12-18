// frame_owner.h (claude2 b17_frame_replace, 09/12/2026): the C++ OWNER of the fixed-step clock of 0x875BB0
// (BSP_Game_RunFixedSimulationSteps). Pure C++, no exe, no Windows: same source for the x86 DLL (hook\frame_replace.cpp,
// [frame] replace=1) and a 64-bit host (tools\owner64_test.cpp replays the exe's golden traces through it).
//
// Ownership model: Owner::st is the clock. The exe's globals (F876A4 sim, F876A8 raw, F876AC acc, F876B0 steps,
// F876B4 rem, F876A1 inStep, E0B6CC flip low word, F876B8 prevFlip) are a MIRROR the C++ writes for the exe's readers.
// Before every piece of clock arithmetic the owner compares the mirror with what it wrote last (Sync): a field changed
// by someone else (a step child, a mission load, ...) is ADOPTED (counted per field), because the exe re-reads those
// globals from memory at exactly these points. So the result is the exe's in every case, and the adopt counters tell
// whether a 64-bit host could own the clock alone (S3: adopts == 0 in game).
//
// Arithmetic: the exe's sequence (listing ..\dis\00875BB0.asm), one float rounding per op (see frame_clock.h for why
// SSE float == x87 at PC24 and PC53 for non-denormal results). Each op goes through Add/Sub: with `ref` set (x86 DLL:
// the same op done with x87 at the caller's control word, i.e. what the exe would compute) and `check` on, a result
// whose bits differ is replaced by the x87 one (the game never sees a difference), counted, and the owner switches to
// x87 for good (`x87only`); the DLL then hands the clock back to the exe code (fallback).
#pragma once
#include <cstdint>
#include <cstring>
#include "frame_clock.h"

namespace frameowner {

using frameclock::State;
constexpr float kStep = frameclock::kStepF;   // 0xD0DE84 float; the exe compares with 0xD7A270 = (double)0.05f: same value

enum Field : uint32_t { kSim = 1, kRaw = 2, kAcc = 4, kSteps = 8, kRem = 16, kInStep = 32, kFlip = 64, kPrevFlip = 128 };
constexpr int kFields = 8;
inline const char* FieldName(int i) {
    static const char* n[kFields] = {"sim", "raw", "acc", "steps", "rem", "inStep", "flip", "prevFlip"};
    return i >= 0 && i < kFields ? n[i] : "?";
}
inline uint32_t Fb(float f) { uint32_t b; std::memcpy(&b, &f, 4); return b; }
inline uint32_t DiffMask(const State& a, const State& b) {
    uint32_t m = 0;
    if (Fb(a.sim) != Fb(b.sim)) m |= kSim;
    if (Fb(a.raw) != Fb(b.raw)) m |= kRaw;
    if (Fb(a.acc) != Fb(b.acc)) m |= kAcc;
    if (a.steps != b.steps) m |= kSteps;
    if (Fb(a.rem) != Fb(b.rem)) m |= kRem;
    if (a.inStep != b.inStep) m |= kInStep;
    if (a.flip != b.flip) m |= kFlip;
    if (a.prevFlip != b.prevFlip) m |= kPrevFlip;
    return m;
}

// x87 reference ops (x86 only): r = a op b, one x87 rounding at the current control word, stored as float.
using RefFn = float (*)(float a, float b);

struct Owner {
    State st{};
    bool have = false;        // st valid (first Sync adopts silently)
    RefFn refAdd = nullptr, refSub = nullptr;
    bool check = true;        // compare every op with the reference (when set)
    bool x87only = false;     // after a difference: reference results only
    uint64_t adopts = 0, adoptField[kFields] = {}, ops = 0, diffs = 0;
    uint32_t lastAdoptMask = 0;
    // first difference (for the log): op 0 add / 1 sub, operands, sse and x87 bits
    struct DiffInfo { int op; uint32_t a, b, sse, x87; } firstDiff{};
    int mutation = 0;         // offline test only: 1 = steps += 2, 2 = no interpolation (proves the test can fail)

    // The exe's view (its globals) before a piece of arithmetic. Returns the mask of adopted fields.
    uint32_t Sync(const State& mem) {
        if (!have) { st = mem; have = true; return 0; }
        const uint32_t m = DiffMask(st, mem);
        if (m) {
            ++adopts;
            for (int i = 0; i < kFields; ++i) if (m & (1u << i)) ++adoptField[i];
            lastAdoptMask = m;
            st = mem;
        }
        return m;
    }
    float Op(int op, float a, float b) {
        ++ops;
        const RefFn ref = op ? refSub : refAdd;
        if (x87only && ref) return ref(a, b);
        const float s = op ? a - b : a + b;
        if (check && ref) {
            const float x = ref(a, b);
            if (Fb(x) != Fb(s)) {
                if (!diffs) firstDiff = {op, Fb(a), Fb(b), Fb(s), Fb(x)};
                ++diffs;
                x87only = true;
                return x;
            }
        }
        return s;
    }
    float Add(float a, float b) { return Op(0, a, b); }
    float Sub(float a, float b) { return Op(1, a, b); }

    // 0x875C08..0x875C3D: sim = sim - acc; acc = acc + delta; raw = delta + raw   (writes sim, acc, raw)
    void Enter(float delta) {
        const float acc = st.acc;
        st.sim = Sub(st.sim, acc);
        st.acc = Add(acc, delta);
        st.raw = Add(delta, st.raw);
    }
    // fcomi (double)acc vs (double)0.05f; jb = below or unordered -> no step
    bool Due() const { return st.acc >= kStep; }
    // 0x875C5F..0x875C9A: sim = STEP + sim; ++steps; prevFlip = flip; flip = 1 - flip (low word); inStep = 1
    void BeginStep() {
        st.sim = Add(kStep, st.sim);
        st.steps += mutation == 1 ? 2u : 1u;
        st.prevFlip = st.flip;
        st.flip = uint16_t(1u - st.flip);
        st.inStep = 1;
    }
    // 0x875EDF..0x875EFA: rem = +0; acc = acc - STEP   (writes rem, acc)
    void EndStep() { st.rem = 0.0f; st.acc = Sub(st.acc, kStep); }
    // 0x875F0E..0x875F3D: [inStep = 0 if a step ran]; sim = acc + sim; interpolation wave when delta > 0 && acc > 0.
    // The exe stores rem = acc after the wave (0x875FC9): predicted here so the next Sync does not count it.
    bool Leave(bool anyStep, float delta) {
        if (anyStep) st.inStep = 0;
        st.sim = Add(st.acc, st.sim);
        const bool interp = mutation == 2 ? false : (delta > 0.0f && st.acc > 0.0f);
        if (interp) st.rem = st.acc;
        return interp;
    }
    // 0x876000: gate failed -> acc = sim = raw = +0
    void Reset() { st.acc = 0.0f; st.sim = 0.0f; st.raw = 0.0f; }

    // Whole call with no step body in between (host planning / golden replay): the exe's result when no child writes
    // the clock (the DLL never assumes that: it Syncs before every piece).
    uint32_t Advance(float delta, bool* interp = nullptr) {
        Enter(delta);
        uint32_t n = 0;
        while (Due()) { BeginStep(); EndStep(); ++n; }
        const bool i = Leave(n != 0, delta);
        if (interp) *interp = i;
        return n;
    }
};

}  // namespace frameowner
