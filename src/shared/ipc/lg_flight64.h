// lg_flight64.h - LOGIC64 FLIGHT64 (logic-64, 09/12/2026): PlaneDynamics_IntegrateStep 0x7D8470 done by the 64-bit
// worker with the bit-exact port (MOD\migrate\flight\harness\ref\bsp_phys_ref.cpp: bsp_integrate_7d8470 = PC24,
// bsp_integrate_7d8470_pc53 = PC53; only sqrt, no x87, so the x64 build gives the same bits as the x86 one).
// [flight] replace=1 replace64=1 (adapter32\lg_flight.cpp): one synchronous round trip per call (spin ring); the
// result is written to the game. Busy channel / timeout / worker down -> the same port runs in the DLL (same bits).
// Ops (in the 0x260..0x27F flight block of lg_ipc.h; 0x260..0x262 belong to lg_flight_batch.h):
//   OP_FLIGHT_EXACT_IN  0x263  adapter -> worker, count = n (1 per call today), payload n x FlightExactIn
//   OP_FLIGHT_EXACT_OUT 0x264  worker -> adapter, count = n, payload n x FlightExactOut (same order)
// Rules of lg_ipc.h: fixed-width types, same size x86 / x64, `key` = 32-bit address of the PlaneDynamics (id only).
// The worker keeps no per-plane state.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "lg_worker.h"

extern "C" void bsp_integrate_7d8470(uint8_t* d, float dt, const float* M, const float* Minv);
extern "C" void bsp_integrate_7d8470_pc53(uint8_t* d, float dt, const float* M, const float* Minv);

namespace lg {

enum : uint16_t { OP_FLIGHT_EXACT_IN = 0x263, OP_FLIGHT_EXACT_OUT = 0x264 };
constexpr uint32_t kFlightExactMaxPerRec = 128;

#pragma pack(push, 4)
struct FlightExactIn {     // 316 B
    uint32_t key;          // 32-bit address of the PlaneDynamics (never dereferenced)
    uint32_t pc;           // x87 precision control of the calling game thread: 0 = PC24, 2 = PC53
    float dt;
    float M[12], Minv[12]; // rows 0..2 of the 4x4 matrices (0x7D8470 reads [0..10] only)
    uint8_t state[0xD0];   // bytes 0x00..0xCF before the step
};
static_assert(offsetof(FlightExactIn, key) == 0, "FlightExactIn.key");
static_assert(offsetof(FlightExactIn, pc) == 4, "FlightExactIn.pc");
static_assert(offsetof(FlightExactIn, dt) == 8, "FlightExactIn.dt");
static_assert(offsetof(FlightExactIn, M) == 12, "FlightExactIn.M");
static_assert(offsetof(FlightExactIn, Minv) == 60, "FlightExactIn.Minv");
struct FlightExactOut {    // 216 B
    uint32_t key;
    uint32_t pc;           // echo; 0xFFFFFFFF = pc not 0/2 (state left as it came in)
    uint8_t state[0xD0];   // after the step
};
static_assert(offsetof(FlightExactOut, key) == 0, "FlightExactOut.key");
static_assert(offsetof(FlightExactOut, pc) == 4, "FlightExactOut.pc");
#pragma pack(pop)
static_assert(sizeof(FlightExactIn) == 316 && sizeof(FlightExactOut) == 216, "lg_flight64 records");
static_assert(offsetof(FlightExactIn, state) == 108 && offsetof(FlightExactOut, state) == 8, "lg_flight64 records");

// the step itself (both sides: worker x64, DLL / test x86)
inline bool FlightExactStep(const FlightExactIn& in, FlightExactOut& out) {
    out.key = in.key;
    out.pc = in.pc;
    alignas(16) uint8_t buf[0x100] = {};
    std::memcpy(buf, in.state, 0xD0);
    float M[16] = {}, Mi[16] = {};
    std::memcpy(M, in.M, 48);
    std::memcpy(Mi, in.Minv, 48);
    if (in.pc == 0) bsp_integrate_7d8470(buf, in.dt, M, Mi);
    else if (in.pc == 2) bsp_integrate_7d8470_pc53(buf, in.dt, M, Mi);
    else { out.pc = 0xFFFFFFFFu; std::memcpy(out.state, in.state, 0xD0); return false; }
    std::memcpy(out.state, buf, 0xD0);
    return true;
}

struct FlightExactModule {
    uint64_t calls = 0, bad = 0;
};

inline void RegisterFlightExact(Worker& w, FlightExactModule& m) {
    w.RegisterOp(OP_FLIGHT_EXACT_IN, [](void* p, const LgRec* r, RingW& out) {
        auto& m = *static_cast<FlightExactModule*>(p);
        const uint64_t have = r->size - sizeof(LgRec);
        if (r->count == 0 || r->count > 4096 || uint64_t(r->count) * sizeof(FlightExactIn) > have) { ++m.bad; return; }
        LgRec* res = out.Reserve(OP_FLIGHT_EXACT_OUT, r->count * uint32_t(sizeof(FlightExactOut)), r->tick, r->count);
        if (!res) return;   // ring full: the tick ends failed, the adapter computes locally
        const FlightExactIn* in = Payload<FlightExactIn>(r);
        FlightExactOut* o = Payload<FlightExactOut>(res);
        for (uint32_t i = 0; i < r->count; ++i) FlightExactStep(in[i], o[i]);
        m.calls += r->count;
    }, &m);
}

}  // namespace lg
