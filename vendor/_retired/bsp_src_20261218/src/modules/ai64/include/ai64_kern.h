// ai64_kern.h - AI64: the arithmetic of the coordinator's engage test 0xA2C9F0 (coord.cpp EngageReplace) as the exe's x87 does it.
// Pure functions, same bits in x86 and x64 builds.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>

namespace ai64 {

// ---- x87 emulation of coord.cpp (copied byte for byte: X87f / pc24 there are the replace path that passed in game)
inline double Pc24(double x) {
    if (x == 0.0 || !(x - x == 0.0)) return x;
    if (const double a = std::fabs(x); a >= 0x1p-126 && a < 0x1p127) return static_cast<double>(static_cast<float>(x));   // L 12/12: same 24-bit rounding for every normal float, ~20x cheaper
    int e;
    std::frexp(x, &e);
    return std::ldexp(std::nearbyint(std::ldexp(x, 24 - e)), e - 24);
}
inline float X87f(double exact53, bool pc53) { return pc53 ? float(exact53) : float(Pc24(exact53)); }

// Both operands NaN: the x87 picks the NaN (a3mem.h x87_nan2, checked on the CPU by a3_tasks\test_x87nan.cpp); SSE returns
// its first source and MSVC may commute an addition differently in x86 and x64 builds (golden seed 1 case 2219: EngMid
// PC53, pos NaN + p NaN gave ffe5ad6d in x86 and another payload in x64). So every two-operand op of the engage kernels
// takes the NaN-pair result from this rule: x86 = x64 = the exe (0xA2CA60.. fld/fsub dword, fld/fadd dword, faddp).
//   a = st0 (loaded by fld: quiet), b = the memory operand when `mem` (a signalling NaN there loses), else a register.
inline uint32_t FBits(float f) { uint32_t u; std::memcpy(&u, &f, 4); return u; }
inline float BitsF(uint32_t u) { float f; std::memcpy(&f, &u, 4); return f; }
inline bool FNan(uint32_t u) { return (u & 0x7F800000u) == 0x7F800000u && (u & 0x7FFFFFu) != 0; }
inline bool X87Nan2(float a, float b, bool mem, float& out) {
    uint32_t ua = FBits(a), ub = FBits(b);
    if (!FNan(ua) || !FNan(ub)) return false;
    ua |= 0x400000u;
    if (mem && !(ub & 0x400000u)) { out = BitsF(ua); return true; }
    ub |= 0x400000u;
    const uint32_t ma = ua & 0x7FFFFFu, mb = ub & 0x7FFFFFu;
    out = BitsF(ma > mb ? ua : mb > ma ? ub : (ua & ub));
    return true;
}
inline double X87Add(float st0, float b, bool mem) { float n; return X87Nan2(st0, b, mem, n) ? double(n) : double(st0) + double(b); }
inline double X87Sub(float st0, float m) { float n; return X87Nan2(st0, m, true, n) ? double(n) : double(st0) - double(m); }

// r*r > dx*dx + dz*dz (0xA2CA9D fcompi; ja: ordered only)
inline bool EngNear(const float lead[3], const float pos[3], float r, bool pc53) {
    const float r2 = X87f(double(r) * r, pc53);
    const float dx = X87f(X87Sub(lead[0], pos[0]), pc53);   // 0xA2CA60 fld [lead]; fsub [pos]
    const float dz = X87f(X87Sub(lead[2], pos[2]), pc53);
    const double dx2 = pc53 ? double(dx) * dx : Pc24(double(dx) * dx), dz2 = pc53 ? double(dz) * dz : Pc24(double(dz) * dz);
    float nn;
    const float d2 = X87Nan2(dz, dx, false, nn) ? nn : X87f(dz2 + dx2, pc53);   // 0xA2CA80 faddp (both squares NaN: register rule)
    return r2 > d2;
}
// (pos + p) * 0.5 per component
inline void EngMid(const float pos[3], const float p[3], bool pc53, float mid[3]) {
    // 0xA2CAA2 fld [pos]; fadd [p] / 0xA2CAB5 fld [p+4]; fadd [pos+4] / 0xA2CABF fld [p+8]; fadd [pos+8]
    const float s0 = X87f(X87Add(pos[0], p[0], true), pc53), s1 = X87f(X87Add(p[1], pos[1], true), pc53), s2 = X87f(X87Add(p[2], pos[2], true), pc53);
    mid[0] = X87f(double(s0) * 0.5, pc53); mid[1] = X87f(double(s1) * 0.5, pc53); mid[2] = X87f(double(s2) * 0.5, pc53);
}

}  // namespace ai64
