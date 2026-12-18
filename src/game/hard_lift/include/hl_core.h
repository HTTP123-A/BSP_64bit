// hl_core.h - shared leaf for the hard_lift port (claude3 lift_hard_1211, 11/12/2026). CHUA THU trong game.
//
// Ported functions (src/<group>/<group>.h, namespace hl::<group>) are
//   template <class R, class E> ... name_<addr>(E& e, ...)          R = float (PC24) | double (PC53)
// or plain template <class E> when no x87 math. Env = hl::HarnessEnv / hl::Game32EnvT (hl_env.h).
// Precision (user rule 11/12): tolerance, not bit-exact: floats by ULP/relative error, behaviour +-15-20%; but
// data formats / save files / protocol / op-stream structure exact. x87 PC24 -> one float op per x87 op, PC53 -> double.
// Two NaN operands: x87 keeps the NaN with the larger significand (equal -> positive NaN): use nan_pick() when it
// matters (SSE takes the first operand). CRT error paths (GetLastError/TLS) are not emulated: mock CRT children.
#pragma once
#include "hl_env.h"

namespace hl {

inline float fb(u32 b) { float f; std::memcpy(&f, &b, 4); return f; }
inline u32 bf(float f) { u32 b; std::memcpy(&b, &f, 4); return b; }
inline bool nanb(u32 b) { return (b & 0x7F800000u) == 0x7F800000u && (b & 0x007FFFFFu) != 0; }
inline u32 xcopy(u32 b) { return nanb(b) ? (b | 0x00400000u) : b; }   // fld/fstp dword: sNaN -> qNaN

template <class R> inline float F(R v) { return (float)v; }   // fstp dword
template <class R> inline R L(float v) { return (R)v; }      // fld dword

// x87 rule for two NaN operands (measured, lua_binding round 3)
inline double nan_pick(double a, double b) {
    u64 x, y;
    std::memcpy(&x, &a, 8);
    std::memcpy(&y, &b, 8);
    const u64 m = 0x000FFFFFFFFFFFFFull;
    const bool na = a != a, nb_ = b != b;
    if (na && !nb_) return a;
    if (nb_ && !na) return b;
    if ((x & m) > (y & m)) return a;
    if ((y & m) > (x & m)) return b;
    u64 r = (x & m) | 0x7FF8000000000000ull;
    double d;
    std::memcpy(&d, &r, 8);
    return d;
}

// ---------------------------------------------------------------- children that stay in the exe
// The names below are the ones hybrid/tools/livein_check.py understands (target = 2nd operand, ECX passed;
// call_edx also EDX). Use e.callx(0xT, Regs{...}, ...) for children that read EBX/ESI/EDI/EAX.
template <class E> inline u32 call_v(E& e, u32 t, u32 ecx, std::initializer_list<u32> a) {
    return e.call(t, ecx, a.begin(), (int)a.size(), RET_VOID).eax;
}
template <class E> inline u32 call_i(E& e, u32 t, u32 ecx, std::initializer_list<u32> a) {
    return e.call(t, ecx, a.begin(), (int)a.size(), RET_EAX).eax;
}
template <class E> inline double call_d(E& e, u32 t, u32 ecx, std::initializer_list<u32> a) {
    return e.call(t, ecx, a.begin(), (int)a.size(), RET_ST0).st0;
}
template <class E> inline CallRet call_edx(E& e, u32 t, u32 ecx, u32 edx, std::initializer_list<u32> a, int kind) {
    return e.call(t, ecx, a.begin(), (int)a.size(), kind, edx);
}
template <class E> inline u32 vfn(E& e, u32 obj, u32 off) { return e.r32(e.r32(obj) + off); }

}  // namespace hl
