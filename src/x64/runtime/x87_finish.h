#pragma once
// Include after the x32 types and rpc declaration.
namespace x32 {
// s = nearest double, err = sign of (exact - s)
static double fin(double s, double err) {
    const double a = std::fabs(s);
    if (err != 0 && std::isfinite(s)) { u64 b; memcpy(&b, &s, 8); if ((b & 0x1FFFFFFFu) == 0x10000000u) s = std::nextafter(s, err > 0 ? INFINITY : -INFINITY); }
    if (a >= 1.17549435e-38 && a <= 3.4028234e+38) return (double)(float)s;
    return rpc(0, s);
}
}
