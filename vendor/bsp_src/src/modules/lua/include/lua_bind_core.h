// B4 lua-cpp (08/12): portable core of the hot Lua bindings rewritten in C++.
// What the exe's bindings compute, without Lua and without x87, so the same code runs in the 32-bit DLL and in a 64-bit
// host and gives the SAME BITS as the exe (which runs its x87 code with precision control PC24, fldcw 0x007F).
//
// Evidence (disassembly 08/12, MOD\tools\scripts\bsp_dis.py):
//   GameTime     0x8A9320: fld dword [0xF876A4] -> LuaObject number (float -> double, exact).
//   GetPosition  0x8A7B00: e = unit.Ptr (0x888AA0: GetByName("Ptr") + lua_touserdata 0xA67910); if byte [e+0C8h] == 0
//                call 0x414DB0 (thiscall e: rebuild the world matrix at e+0CCh); table {x,y,z} = floats at e+0FCh,
//                e+100h, e+104h (0x88BA30, float -> double, exact).
//   GetRotation  0x8A7E60: same e and matrix update; 0x42D2E0 (fastcall ecx = &M e+0CCh, edx = &r0, stack r1, r2; ret 8)
//                gives 3 floats (radians), then per component (x87, PC24 in game):
//                  t = float(r + 131.9468994140625)            ; fadd qword [0xD13268] (= 42*pi), fstp dword
//                  t = float(fprem(t, 6.2831854820251465))     ; 0xBF857A -> 0xAF1C40 = fxch / fprem loop (exact)
//                  out = float((t / 3.1415927410125732) * 180) ; fdiv [0xCE3D28], fmul [0xCE3D20], fstp dword
//                -> table {x,y,z}.
// Under PC24 every x87 add/div/mul is rounded ONCE to 24 bits from the exact result (the exponent range stays extended,
// so no denormal/overflow differences for these values). In double arithmetic that is a double rounding; the helpers
// below fix it with an exact error term (TwoSum / fma), so the result is the correctly rounded float = the x87 bits.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>

namespace luabind {

constexpr double kRotAdd = 131.9468994140625;    // [0xD13268]
constexpr double kTwoPi = 6.2831854820251465;    // [0xCE3828]
constexpr double kPi = 3.1415927410125732;       // [0xCE3D28]
constexpr double kDeg = 180.0;                   // [0xCE3D20]

// round (hi + lo) exactly once to float; hi = fl64(exact), lo = exact - hi (|lo| <= ulp(hi)/2)
inline float RoundOnce(double hi, double lo) {
    const float f = static_cast<float>(hi);
    if (lo == 0.0 || !std::isfinite(hi)) return f;
    const double fd = f;
    if (fd == hi) return f;                                 // hi is a float: |lo| < half a float ulp -> f
    // the only double-rounding case: hi lies exactly halfway between f and its neighbour on hi's side
    const float other = std::nextafter(f, hi > fd ? INFINITY : -INFINITY);
    const double mid = (fd + static_cast<double>(other)) * 0.5;   // exact (two adjacent floats)
    if (hi != mid) return f;
    const bool towardOther = (other > f) == (lo > 0.0);
    return towardOther ? other : f;
}
inline float AddRn24(double a, double b) {               // x87 PC24 fadd, then fstp dword
    const double s = a + b, bb = s - a;
    const double err = (a - (s - bb)) + (b - bb);
    return RoundOnce(s, err);
}
inline float DivRn24(double a, double b) {               // x87 PC24 fdiv (a, b exact doubles)
    const double q = a / b;
    const double r = std::fma(-q, b, a);                 // exact remainder a - q*b
    return RoundOnce(q, r / b);                          // only the sign / midpoint test matters; r/b keeps the sign
}
inline float MulRn24(double a, double b) {               // x87 PC24 fmul
    const double p = a * b;
    return RoundOnce(p, std::fma(a, b, -p));
}

// ---- x87 PC24 arithmetic of the exe's Lua VM (luaV_execute 0xA6DCAD faddp / fsubp / fmulp / fdivp, math.sqrt 0xBF7030
// fsqrt; operands are doubles, the result is rounded ONCE to a 24-bit mantissa with the x87's extended exponent range and
// stored as a double). Same as the float helpers above, but scaled by a power of two first, so tiny/huge values keep 24
// bits like the x87 does (a plain float would go denormal / infinite).
inline double Rn24d(double hi, double lo) {
    if (hi == 0.0 || !std::isfinite(hi)) return hi;
    int e = 0;
    std::frexp(hi, &e);
    const float f = RoundOnce(std::ldexp(hi, -e), std::ldexp(lo, -e));
    return std::ldexp(static_cast<double>(f), e);
}
inline double Add24(double a, double b) {
    const double s = a + b, bb = s - a;
    return Rn24d(s, (a - (s - bb)) + (b - bb));
}
inline double Sub24(double a, double b) { return Add24(a, -b); }
inline double Mul24(double a, double b) { const double p = a * b; return Rn24d(p, std::fma(a, b, -p)); }
inline double Div24(double a, double b) {
    if (b == 0.0 || !std::isfinite(a) || !std::isfinite(b)) return a / b;
    const double q = a / b;
    return Rn24d(q, std::fma(-q, b, a) / b);
}
inline double Sqrt24(double a) {
    if (!(a > 0.0) || !std::isfinite(a)) return std::sqrt(a);
    const double s = std::sqrt(a);
    return Rn24d(s, std::fma(-s, s, a) / (2.0 * s));   // sign of the exact remainder decides the midpoint case
}

// GetRotation post-processing of one component (radians from 0x42D2E0 -> degrees as the exe stores them)
inline float RotPost(float r) {
    const float t = AddRn24(static_cast<double>(r), kRotAdd);
    const float m = static_cast<float>(std::fmod(static_cast<double>(t), kTwoPi));   // fprem: exact, sign of dividend
    // fdiv then fmul are two PC24 operations on the 80-bit stack: the quotient is rounded to 24 bits but NOT stored
    const float q = DivRn24(static_cast<double>(m), kPi);
    return MulRn24(static_cast<double>(q), kDeg);
}

// raw engine reads (the caller guarantees e is a live entity; x86 DLL passes the real pointer, a 64-bit host a snapshot)
struct Vec3d { double x, y, z; };
inline Vec3d PosFromEntity(const uint8_t* e) {
    float f[3];
    std::memcpy(f, e + 0xFC, sizeof f);
    return {f[0], f[1], f[2]};
}
inline double GameTimeFromGlobal(const uint8_t* g /* 0xF876A4 */) {
    float f;
    std::memcpy(&f, g, sizeof f);
    return f;
}
}  // namespace luabind
