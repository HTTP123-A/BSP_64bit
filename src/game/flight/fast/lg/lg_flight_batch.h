// lg_flight_batch.h - LOGIC64 flight batch (claude2 fast_flight, 09/12/2026): every plane's IntegrateStep 0x7D8470 of
// one game tick in one record, run on the 64-bit worker by the fast SoA kernel (flight_fast.h, AVX2 / SSE2).
// Ops 0x260..0x27F are reserved for this in lg_ipc.h (luong G); this header owns them:
//   OP_FLIGHT_STEP_IN  0x260  adapter -> worker, count = n planes, payload n x FlightPlaneIn (one tick may send several
//                             records, each <= kFlightMaxPerRec planes so a record always fits the ring)
//   OP_FLIGHT_STEP_OUT 0x261  worker -> adapter, count = n, payload n x FlightPlaneOut (same order as STEP_IN)
//   OP_FLIGHT_STATS    0x262  adapter: no payload; worker answers OP_FLIGHT_STATS count 1, one FlightStatsRec
// Records follow lg_ipc.h rules: fixed-width types, same size x86 / x64 (static_assert), `key` = the 32-bit address of
// the PlaneDynamics object in the game (never dereferenced), no pointers. The worker keeps NO per-plane state: a tick is
// self-contained (state before the step + dt + M + Minv in, state after out), so OP_RESET / restart lose nothing.
// Adapter side (portable, no WinAPI): FlightBatchCollector gathers the calls of a tick, FlightCompareState judges a
// worker answer against the game's own result with the rule of MOD\migrate\FAST_MODE_TOLERANCE.md.
#pragma once
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
#include "flight_fast.h"
#include "lg_worker.h"

namespace lg {

enum : uint16_t { OP_FLIGHT_STEP_IN = 0x260, OP_FLIGHT_STEP_OUT = 0x261, OP_FLIGHT_STATS = 0x262 };
constexpr uint32_t kFlightMaxPerRec = 128;   // 128 x 312 B = 39 KB per request record

#pragma pack(push, 4)
struct FlightPlaneIn {     // 312 B
    uint32_t key;          // 32-bit address of the PlaneDynamics (id only)
    float dt;
    float M[12], Minv[12]; // rows 0..2 of the 4x4 matrices (0x7D8470 reads only [0..10])
    uint8_t state[0xD0];   // PlaneDynamics bytes before the step
};
struct FlightPlaneOut {    // 216 B
    uint32_t key;
    uint32_t isa;          // FF_ISA_* the worker used
    uint8_t state[0xD0];   // after the step
};
struct FlightStatsRec {    // 40 B, totals since OP_RESET
    uint32_t records, planes, bad, isa;
    double usTotal, usMax;
    uint32_t maxPlanes, _pad;
};
#pragma pack(pop)
static_assert(sizeof(FlightPlaneIn) == 312 && sizeof(FlightPlaneOut) == 216 && sizeof(FlightStatsRec) == 40, "lg_flight_batch records");
static_assert(offsetof(FlightPlaneIn, state) == 104 && offsetof(FlightPlaneOut, state) == 8, "lg_flight_batch records");

// ------------------------------------------------------------------ worker side
struct FlightBatchModule {
    std::vector<float> buf;   // one AoSoA block per 8 planes, 32-byte aligned view in Soa()
    FlightStatsRec st{};
    float* Soa(uint32_t n) {
        const size_t need = size_t(ff_soa_floats(int(n))) + 8;
        if (buf.size() < need) buf.resize(need);
        return reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(buf.data()) + 31) & ~uintptr_t(31));
    }
    // n planes -> out (n records). Returns the ISA used.
    uint32_t Step(const FlightPlaneIn* in, FlightPlaneOut* out, uint32_t n) {
        float* soa = Soa(n);
        for (uint32_t i = 0; i < n; ++i) {
            float M[16] = {}, Mi[16] = {};
            std::memcpy(M, in[i].M, 48); std::memcpy(Mi, in[i].Minv, 48);
            ff_pack(soa, int(i), in[i].state, in[i].dt, M, Mi);
        }
        ff_pad(soa, int(n));
        const uint32_t isa = uint32_t(ff_integrate_soa(soa, int(n), FF_ISA_AUTO));
        for (uint32_t i = 0; i < n; ++i) {
            out[i].key = in[i].key;
            out[i].isa = isa;
            std::memcpy(out[i].state, in[i].state, 0xD0);
            ff_unpack(soa, int(i), out[i].state);
        }
        return isa;
    }
};

inline void RegisterFlightBatch(Worker& w, FlightBatchModule& m) {
    w.OnReset([](void* p) { static_cast<FlightBatchModule*>(p)->st = FlightStatsRec{}; }, &m);
    w.RegisterOp(OP_FLIGHT_STEP_IN, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<FlightBatchModule*>(p);
        const uint64_t have = r->size - sizeof(LgRec);
        if (r->count == 0 || r->count > 4096 || uint64_t(r->count) * sizeof(FlightPlaneIn) > have) { ++m.st.bad; return; }
        const auto t0 = std::chrono::steady_clock::now();
        LgRec* res = out.Reserve(OP_FLIGHT_STEP_OUT, r->count * uint32_t(sizeof(FlightPlaneOut)), r->tick, r->count);
        if (!res) return;   // ring full: the tick ends with failed=1, the adapter keeps its own results
        m.st.isa = m.Step(Payload<FlightPlaneIn>(r), Payload<FlightPlaneOut>(res), r->count);
        const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count();
        ++m.st.records; m.st.planes += r->count; m.st.usTotal += us;
        if (us > m.st.usMax) m.st.usMax = us;
        if (r->count > m.st.maxPlanes) m.st.maxPlanes = r->count;
    }, &m);
    w.RegisterOp(OP_FLIGHT_STATS, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<FlightBatchModule*>(p);
        if (LgRec* res = out.Reserve(OP_FLIGHT_STATS, sizeof(FlightStatsRec), r->tick, 1)) std::memcpy(Payload<FlightStatsRec>(res), &m.st, sizeof m.st);
    }, &m);
}

// ------------------------------------------------------------------ adapter side (portable)
// Calls of one tick. `mine` keeps the game's own result of each call (what the exe / the DLL wrote) for the shadow
// comparison when the worker's answer comes back (usually during the next tick).
struct FlightBatchCollector {
    struct Mine { uint32_t key; float dt; uint8_t pre[0xD0], post[0xD0]; float M[12], Minv[12]; };
    std::vector<FlightPlaneIn> in;
    std::vector<Mine> mine;
    bool Has(uint32_t key) const { for (const auto& q : in) if (q.key == key) return true; return false; }
    void Add(uint32_t key, const uint8_t* pre, float dt, const float* M, const float* Minv, const uint8_t* post) {
        FlightPlaneIn q;
        q.key = key; q.dt = dt;
        std::memcpy(q.M, M, 48); std::memcpy(q.Minv, Minv, 48); std::memcpy(q.state, pre, 0xD0);
        in.push_back(q);
        Mine m;
        m.key = key; m.dt = dt;
        std::memcpy(m.pre, pre, 0xD0); std::memcpy(m.post, post, 0xD0); std::memcpy(m.M, M, 48); std::memcpy(m.Minv, Minv, 48);
        mine.push_back(m);
    }
    void Clear() { in.clear(); mine.clear(); }
    // post(op, data, bytes, count) -> bool (lg::Client::Post != nullptr, or a RingW in tests); chunks of kFlightMaxPerRec
    template <class Post> bool PostAll(Post&& post) const {
        for (size_t i = 0; i < in.size(); i += kFlightMaxPerRec) {
            const uint32_t n = uint32_t(in.size() - i < kFlightMaxPerRec ? in.size() - i : kFlightMaxPerRec);
            if (!post(OP_FLIGHT_STEP_IN, &in[i], n * uint32_t(sizeof(FlightPlaneIn)), n)) return false;
        }
        return true;
    }
};

// Rule of FAST_MODE_TOLERANCE.md for one PlaneDynamics after a step: flags 0xA4 / 0xC4 equal (discrete); floats
// |a-b| <= max(atol, rtol * max(|a|, |b|, scale)), rtol = 16*2^-24*sqrt(32) (the fast kernel is float), atol 1e-6
// (1e-6/dt for the accelerations 0x58 / 0x7C), scale = operand size of the field group (vector norm of the inputs that
// feed it, |M|, |Minv|, 1/dt), because the original itself is float: the exe's PC24 and PC53 threads differ by that much.
// Returns 0 = same bits, 1 = within the rule, 2 = outside, 3 = discrete difference.
inline int FlightCompareState(const uint8_t* pre, float dt, const float* M, const float* Minv, const uint8_t* a, const uint8_t* b) {
    auto f = [](const uint8_t* d, int off) { float x; std::memcpy(&x, d + off, 4); return double(x); };
    auto n3 = [&](const uint8_t* d, int off) { return std::fmax(std::fabs(f(d, off)), std::fmax(std::fabs(f(d, off + 4)), std::fabs(f(d, off + 8)))); };
    auto mm = [](const float* m) { double x = 1; for (int i : {0, 1, 2, 4, 5, 6, 8, 9, 10}) x = std::fmax(x, std::fabs(double(m[i]))); return x; };
    if (std::memcmp(a, b, 0xD0) == 0) return 0;
    const double rtol = 16.0 * 5.9604644775390625e-08 * std::sqrt(32.0), mM = mm(M), mI = mm(Minv);
    const double acc = std::fmax(n3(a, 0x1C), std::fmax(n3(a, 0x04), n3(a, 0x40)));
    double vs = std::fmax(std::fmax(n3(pre, 0x64), n3(pre, 0x88)), std::fmax(acc * dt, std::fabs(f(pre, 0xCC))));
    vs = std::fmax(vs, std::fmax(n3(a, 0x64), std::fmax(n3(a, 0x4C), n3(a, 0xA8)))) * mM * mI;
    int worst = 0;
    for (int off = 0; off < 0xD0; off += 4) {
        uint32_t ua, ub;
        std::memcpy(&ua, a + off, 4); std::memcpy(&ub, b + off, 4);
        if (ua == ub) continue;
        if (off == 0xA4 || off == 0xC4) return 3;
        const double x = f(a, off), y = f(b, off);
        if (std::isnan(x) && std::isnan(y)) continue;
        const bool deriv = (off >= 0x58 && off < 0x64) || (off >= 0x7C && off < 0x88);
        double scale = 0;
        if (off >= 0x04 && off < 0x10) scale = mI * n3(pre, 0x10) + n3(pre, 0x04);
        else if (off >= 0x1C && off < 0x28) scale = mI * n3(pre, 0x28) + n3(pre, 0x1C);
        else if (off >= 0x40 && off < 0x4C) scale = mI * n3(pre, 0x34) + n3(pre, 0x40);
        else if ((off >= 0x4C && off < 0x58) || (off >= 0x64 && off < 0x7C) || (off >= 0xA8 && off < 0xB4)) scale = vs;
        else if (deriv) scale = vs / dt * (off < 0x64 ? mM : 1.0);
        else if (off == 0xC0) scale = std::fabs(f(pre, 0xC0)) + dt;
        const double atol = deriv ? 1e-6 / dt : 1e-6;
        const double fx = std::fabs(x) < 1.1754943508222875e-38 ? 0.0 : x, fy = std::fabs(y) < 1.1754943508222875e-38 ? 0.0 : y;
        if (!std::isfinite(x) || !std::isfinite(y)) return 2;
        const double m = std::fmax(std::fmax(std::fabs(fx), std::fabs(fy)), scale);
        const int v = std::fabs(fx - fy) <= std::fmax(atol, rtol * m) ? 1 : 2;
        if (v > worst) worst = v;
    }
    return worst;
}

}  // namespace lg
