// mg_core.h - shared math leaf for the math_geom port (port_math_geom_1211, 11/12/2026). CHUA THU trong game.
//
// Env-free helpers used by every mg_*.h port. The ported functions themselves (src/mg_*.h) are
//   template <class R, class E> ... name_<addr>(E& e, u32 ...)
// over ANY Env that has r8/r32/rf/w8/w32/wf/local/local_mark/local_release/call(target, ecx, args, n, kind, edx)
// (mg::HarnessEnv / Game32Env in mg_env.h, and also guns::, slod::, phy:: Envs: same member names), so other clusters
// include "mg_core.h" + "mg_vec.h"/"mg_mat.h"/... and call e.g. mg::vec3_length_419440<float>(e, v) directly.
//
// Precision model (coordinator rule 11/12): R = float  <=> x87 PC24 (device thread, CW 007F): each x87 op = one float op;
//                                            R = double <=> x87 PC53 (workers, CW 027F): each x87 op = one double op.
// Every `fstp dword` of the exe is an explicit F() (round to float) in the port. Build /fp:precise, x86 /arch:SSE2, no FMA.
// Transcendentals (fsin/fcos/fsincos/fpatan, CRT sqrt/atan/atan2) are computed in double and rounded like the exe
// (fsin/fcos are not affected by PC; CRT sqrt result is stored as float right after the call).
#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <initializer_list>

namespace mg {

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using i32 = int32_t;
using u64 = uint64_t;

// call kinds (same values as guns/slod/phy RET_*)
enum : int { K_VOID = 0, K_EAX = 1, K_ST0 = 2 };

inline float fb(u32 b) { float f; std::memcpy(&f, &b, 4); return f; }
inline u32 bf(float f) { u32 b; std::memcpy(&b, &f, 4); return b; }
inline bool nanb(u32 b) { return (b & 0x7F800000u) == 0x7F800000u && (b & 0x007FFFFFu) != 0; }
// FLD dword + FSTP dword: exact except a signalling NaN comes out quiet.
inline u32 xcopy(u32 b) { return nanb(b) ? (b | 0x00400000u) : b; }

template <class R> inline float F(R v) { return (float)v; }       // fstp dword
template <class R> inline R L(float v) { return (R)v; }          // fld dword

// transcendentals (double, then the caller rounds with F)
inline double xsin(double x) { return std::sin(x); }
inline double xcos(double x) { return std::cos(x); }
inline double xsqrt(double x) { return std::sqrt(x); }
inline double xatan(double x) { return std::atan(x); }
inline double xatan2(double y, double x) { return std::atan2(y, x); }
// CRT sqrt as called by the exe: fld dword x; call _CIsqrt; fstp dword -> float
inline float csqrt(float x) { return (float)std::sqrt((double)x); }
template <class R> inline float csqrtR(R x) { return (float)std::sqrt((double)x); }

// memory helpers over any Env
template <class E> inline float rf(E& e, u32 a) { return e.rf(a); }
template <class E> inline void cp32(E& e, u32 d, u32 s) { e.w32(d, xcopy(e.r32(s))); }   // fld/fstp copy

struct V3 { float x, y, z; };
template <class E> inline V3 ld3(E& e, u32 a) { return V3{e.rf(a), e.rf(a + 4), e.rf(a + 8)}; }
template <class E> inline void st3(E& e, u32 a, const V3& v) { e.wf(a, v.x); e.wf(a + 4, v.y); e.wf(a + 8, v.z); }

// children called through the exe (hybrid) / the Legacy32 image (native)
template <class E> inline u32 cv(E& e, u32 t, u32 ecx, std::initializer_list<u32> a, u32 edx = 0) {
    return e.call(t, ecx, a.begin(), (int)a.size(), K_VOID, edx).eax;
}
template <class E> inline u32 ci(E& e, u32 t, u32 ecx, std::initializer_list<u32> a, u32 edx = 0) {
    return e.call(t, ecx, a.begin(), (int)a.size(), K_EAX, edx).eax;
}
template <class E> inline double cd(E& e, u32 t, u32 ecx, std::initializer_list<u32> a, u32 edx = 0) {
    return e.call(t, ecx, a.begin(), (int)a.size(), K_ST0, edx).st0;
}

}  // namespace mg
