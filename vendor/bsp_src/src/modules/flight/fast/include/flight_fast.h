// flight_fast.h - "fast" variants of the flight physics (claude2 fast_flight, 09/12/2026). NOT bit-exact by contract:
// compared with the bit-exact ports (MOD\migrate\flight\harness\ref, b3_rest\ref) under MOD\migrate\FAST_MODE_TOLERANCE.md.
// Builds x64 (logic-64 worker) and x86 /arch:SSE2 (bsp_ultra.dll). AVX2 kernels are chosen at run time (cpuid).
//
//   IntegrateStep 0x7D8470  ff_integrate_soa / ff_integrate_1: SoA, 4 planes per SSE2 vector or 8 per AVX2 vector.
//                           Same float ops in the same order per lane as bsp_integrate_7d8470 (PC24), branches as
//                           masks: gives the PC24 bits; vs the PC53 threads of the game it is within the tolerance.
//   BeginStep 0x7D7C00      ff_beginstep (copy + zero, as the exe)
//   Mat4Mul 0x413920        ff_mat4mul: SSE row broadcast, sum order ((a0*b0 + a1*b1) + a2*b2) + a3*b3 = exe order
//   RefreshWorld 0x414DB0   ff_refreshworld (index form, as the harness) / ff_refreshworld_chain (pointer chain, DLL)
//   CoreLaw 0x7DB680        ff_corelaw / ff_corelaw_lifted: one build for every thread, x87 chains in double (no PC24
//                           rounding emulation), same CoreLawCtx / CoreLawCalls interface as bsp_corelaw.
//                           ff_corelaw_direct: same, guest memory read / written inline (no callback per access).
//   B3                      b3f_* (src\b3_fast.cpp): fork of b3_ref.cpp with SIMD mat4mul / iterative refresh / atan2f.
#pragma once
#include <stdint.h>

#ifndef FF_API
#if defined(FF_STATIC)
#define FF_API extern "C"
#elif defined(_WIN32)
#define FF_API extern "C" __declspec(dllexport)
#else
#define FF_API extern "C" __attribute__((visibility("default")))
#endif
#endif

// ---- AoSoA blocks for the integrator: 8 planes per block, block b = FF_FIELDS x 8 floats (2272 B, 32-byte aligned).
// Field k of plane i is soa[((i >> 3) * FF_FIELDS + k) * 8 + (i & 7)]. One block stays in L1 while it is packed,
// stepped and unpacked (a flat SoA of 1024 planes made the pack slower than the step itself).
//   k 0..51  : the 0xD0 bytes of PlaneDynamics as dwords (k = offset / 4; flags 0xA4 (k 41) and 0xC4 (k 49) as raw bits)
//   k 52     : dt
//   k 53..61 : M    rotation part m0 m1 m2 m4 m5 m6 m8 m9 m10 (only these are read by 0x7D8470)
//   k 62..70 : Minv rotation part, same order
enum { FF_NSTATE = 52, FF_DT = 52, FF_M = 53, FF_MI = 62, FF_FIELDS = 71, FF_BLOCK = 8 };
enum { FF_ISA_AUTO = 0, FF_ISA_SCALAR = 1, FF_ISA_SSE2 = 2, FF_ISA_AVX2 = 3 };

FF_API int ff_soa_floats(int n);                    // floats needed for n planes (whole blocks)
FF_API int ff_best_isa(void);                       // FF_ISA_AVX2 when the CPU + OS allow it, else FF_ISA_SSE2
FF_API void ff_pack(float* soa, int i, const uint8_t* d, float dt, const float* M, const float* Minv);
FF_API void ff_unpack(const float* soa, int i, uint8_t* d);   // writes the 0xD0 state bytes
// lanes n..(end of the last block) must hold finite data: ff_pad copies plane n-1 there
FF_API void ff_pad(float* soa, int n);
FF_API int ff_integrate_soa(float* soa, int n, int isa);   // returns the ISA used
// one plane, same signature as bsp_integrate_7d8470: scalar instance of the same kernel (no CW test, no PC53 path)
FF_API void ff_integrate_1(uint8_t* d, float dt, const float* M, const float* Minv);
// AoS convenience: n planes, state[i] = 0xD0 (or more, `stride`) bytes; dt[i]; M/Minv 16 floats each per plane.
// Packs / steps / unpacks block by block (thread-local 1-block buffer). Returns the ISA used.
FF_API int ff_integrate_aos(uint8_t* state, int stride, const float* dt, const float* M, const float* Minv, int n, int isa);

FF_API void ff_beginstep(uint8_t* d, const float* pos, const float* vel, const float* zero3);
FF_API void ff_mat4mul(const float* A, float* out, const float* B);          // out may alias A or B
FF_API void ff_refreshworld(uint8_t* nodes, int stride, const int* parent, int index);
// chain[0] = the node, chain[k + 1] = parent of chain[k] (depth entries, the last has no parent or a clean one).
// Same effect as 0x414DB0 on chain[0]; only the dirty prefix is touched.
FF_API void ff_refreshworld_chain(uint8_t* const* chain, int depth);

// CoreLaw: struct CoreLawCtx / CoreLawCalls from MOD\migrate\flight\harness\ref\bsp_phys_ref.h
struct CoreLawCtx;
struct CoreLawCalls;
FF_API void ff_corelaw(CoreLawCtx* ctx, const CoreLawCalls* calls);
FF_API void ff_corelaw_lifted(CoreLawCtx* ctx, const CoreLawCalls* calls);
// Direct memory: ctx->user must point to a struct whose FIRST field is intptr_t delta (host = guest + delta; 0 in the
// 32-bit game process). Guest loads / stores are inlined; `invoke` = the CoreLawInvoke of bsp_phys_ref.h.
typedef void (*FfCoreLawInvoke)(CoreLawCtx*, uint32_t site, uint32_t target);
FF_API void ff_corelaw_direct(CoreLawCtx* ctx, FfCoreLawInvoke invoke);
