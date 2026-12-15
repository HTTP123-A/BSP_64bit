// hostfn.cpp - exe functions written by hand (lifter/host_vas.txt), slow paths of the x87 arithmetic
#include "guest.h"
namespace x32 {
// memcpy / memmove jump into their own middle through biased tables: the lifter cannot follow
static void cpy(Cpu& c) { const u32 d = m32(c.esp + 4); memmove(&m8(d), &m8(m32(c.esp + 8)), m32(c.esp + 12)); c.eax = d; c.esp += 4; }
void f_00BF7680(Cpu& c) { cpy(c); }
void f_00BF87E0(Cpu& c) { cpy(c); }
// s = nearest double, err = sign of (exact - s)
static double fin(double s, double err) {
    const double a = std::fabs(s);
    if (err != 0 && std::isfinite(s)) { u64 b; memcpy(&b, &s, 8); if ((b & 0x1FFFFFFFu) == 0x10000000u) s = std::nextafter(s, err > 0 ? INFINITY : -INFINITY); }
    if (a >= 1.17549435e-38 && a <= 3.4028234e+38) return (double)(float)s;
    return rpc(0, s);
}
double slow_add(double a, double b) { const double s = a + b, t = s - a; return fin(s, (a - (s - t)) + (b - t)); }
double slow_mul(double a, double b) { const double s = a * b; return fin(s, std::fma(a, b, -s)); }
double slow_div(double a, double b) { const double s = a / b, e = std::fma(-s, b, a); return fin(s, b < 0 ? -e : e); }
double slow_sqrt(double a) { const double s = std::sqrt(a); return fin(s, std::fma(-s, s, a)); }
}
