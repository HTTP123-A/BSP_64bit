// x87 + - * / sqrt of translated code against the chip: random values, float values and values built to give ties, 24- and 53-bit mode
#include "../../runtime/x32lift.h"
#include <cstdio>
#include <random>
using namespace x32;
extern "C" { void x_add(double*, const double*, const double*, const u16*); void x_sub(double*, const double*, const double*, const u16*); void x_mul(double*, const double*, const double*, const u16*); void x_div(double*, const double*, const double*, const u16*); void x_sqrt(double*, const double*, const double*, const u16*); }
int main() {
    std::mt19937_64 g(7); long bad[5][2] = {}, n = 0; const u16 cw[2] = {0x7F, 0x27F};
    auto val = [&](int kind) { const double m = (double)(g() >> 11) / 9007199254740992.0 + 1; const int e = (int)(g() % 60) - 30; double v = std::ldexp(m, e); if (kind % 3 == 1) v = (float)v; if (kind % 3 == 2) v = std::ldexp((double)((g() & 0xFFFFFF) * 2 + 1), e - 24) + ((g() & 3) ? 0 : std::ldexp(1.0, e - 45)); return (g() & 1) ? v : -v; };
    for (long i = 0; i < 30000000; ++i, ++n) {
        const double a = val((int)(g() % 3)), b = val((int)(g() % 3)), s = std::fabs(a); const int k = (int)(i & 1); double r[5], q[5] = {xadd(cw[k], a, b), xsub(cw[k], a, b), xmul(cw[k], a, b), xdiv(cw[k], a, b), xsqrt(cw[k], s)};
        x_add(r, &a, &b, &cw[k]); x_sub(r + 1, &a, &b, &cw[k]); x_mul(r + 2, &a, &b, &cw[k]); x_div(r + 3, &a, &b, &cw[k]); x_sqrt(r + 4, &s, &s, &cw[k]);
        for (int o = 0; o < 5; ++o) if (memcmp(&r[o], &q[o], 8)) { if (!bad[o][k]++) printf("op %d cw %X: %a %a chip %a ours %a\n", o, cw[k], a, b, r[o], q[o]); }
    }
    for (int k = 0; k < 2; ++k) printf("cw %04X: add %ld sub %ld mul %ld div %ld sqrt %ld different of %ld\n", cw[k], bad[0][k], bad[1][k], bad[2][k], bad[3][k], bad[4][k], n / 2);
    return 0;
}
