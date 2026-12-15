// copied by L from MOD\migrate\ai\a2_sub (bit-exact harness there, PC24 + PC53 variants); edit there, not here.
// A2 submarine core (08/12, session L). Written from the exe disassembly of 0x855250 / 0x8551C0 (listing in
// MOD\migrate\ai\A2_SUB_SPEC.md and REPORT.md). x87 runs at PC24 there: every x87 operation here is one float operation with a
// single rounding (division and addition of floats, constants 3.0 / -4.0 / 1.0 exact), so float arithmetic gives the same bits
// as long as no intermediate leaves the float exponent range. Compare branches follow FCOMI / COMISS: the "jbe"/"jb" forms are
// taken on unordered (NaN), so the C conditions below are written for the NOT-taken (ordered) side.
// PC53 (09/12, job a2_dive_pc53): game worker threads run with CW 027F. x87 then keeps 53-bit mantissas in ST and rounds to
// float only at fstp/fst dword (or a reload from a float slot). Each law is a template on the intermediate type T: float = PC24
// (unchanged bits), double = PC53. A chain kept in ST is computed in T and cast to float exactly where the asm stores it. A single
// float op stored at once gives the same bits in either mode (double rounding of one float op is innocuous), so those stay float.
// Exponent range: PC53 keeps the x87 15-bit exponent, double has 11 bits; with float inputs no chain here gets near 1e308 or
// 1e-308 (worst: curve (d-b)*t with t ~ 1e83), so double matches.
#include "sub_core.h"
#include <math.h>

template <typename T> static void air_t(SubAirIo* io, float dt) {
    io->critical = io->low = io->destroy = 0;
    float sY = io->band1 + 3.0f;                         // fadd qword 3.0 -> fstp float
    if (-4.0f > sY) sY = -4.0f;                          // fld qword -4.0; fcomi; jbe keeps sY (also on NaN)
    if (io->hullY > sY) {                                // jbe -> submerged branch (hullY <= sY or NaN)
        io->air = (float)((T)dt / io->reload + io->air);    // surfaced: fdiv; fadd [127Ch] in ST; fstp float
    } else if (!io->unlimited) {
        const float old = io->air;
        io->air = (float)((T)old - (T)dt / io->runout);   // fdiv; fsubp in ST; fstp float
        if (io->need >= io->air) {                       // jb (need < air or NaN) skips to the low test
            if (old > io->need) io->critical = 1;        // jbe (old <= need or NaN) skips
        } else if (io->warn >= io->air && old > io->warn) {     // jb (warn < air or NaN) skips; jbe skips
            io->low = 1;
        }
    }
    if (io->air > 1.0f) io->air = 1.0f;                  // comiss; jbe (air <= 1 or NaN) skips
    else if (0.0f > io->air && !io->dead) { io->air = 0.0f; io->destroy = 1; }
    if (!io->needAir) {
        if (io->need > io->air) { io->needAir = 1; return; }   // jbe (need <= air or NaN) skips
        return;                                          // 0x8553E8: needAir still 0 -> end
    }
    if (io->air > io->enough) io->needAir = 0;           // jbe (air <= enough or NaN) skips
}
void sub_air(SubAirIo* io, float dt) { air_t<float>(io, dt); }
void sub_air_pc53(SubAirIo* io, float dt) { air_t<double>(io, dt); }

void sub_crush(SubCrushIo* io, float dt) {
    io->damaged = io->report = 0;
    io->damage = 0.0f;
    const float acc = dt + io->acc;                      // fld dt; fadd [1284h]; fstp float
    io->acc = acc;
    if (!(acc > 1.0f)) return;                           // fcomi acc vs 1; jbe (acc <= 1 or NaN) returns
    if (-io->depth > io->hullY) {                        // fld hullY; fld depth; fchs; fcomi; jbe skips
        io->damage = io->dmgPerS * acc;                  // fmul [1284h] (= acc); fstp float
        io->damaged = 1;
        io->report = 1;
    }
    io->acc = 0.0f;
}

// 0x419010 (stdcall a, b, c, d, x; RET 14h): b when c == a, else lerp(b, d, (x - a) / (c - a)) clamped to [min(b,d), max(b,d)].
// t = (x-a)/(c-a) and r = (d-b)*t + b stay in ST; only r is stored (fstp dword [esp+0Ch]); the result is a float reload.
template <typename T> static float curve_t(float a, float b, float c, float d, float x) {
    if (c == a) return b;                                // fucompi; lahf; test ah,44h; jp: equal and ordered -> b
    const T t = ((T)x - a) / ((T)c - a);
    const float r = (float)(((T)d - b) * t + b);
    const float hi = (b > d) ? b : d;                    // fcomi b,d; jbe -> d
    const float lo = (d > b) ? b : d;                    // fcompi d,b; jbe -> d
    if (lo > r) return lo;
    if (r > hi) return hi;
    return r;
}
float sub_curve419010(float a, float b, float c, float d, float x) { return curve_t<float>(a, b, c, d, x); }
float sub_curve419010_pc53(float a, float b, float c, float d, float x) { return curve_t<double>(a, b, c, d, x); }

// 0x42AC60 (thiscall(float*), float target, float step): one bounded step toward target.
static void approach42ac60(float* p, float target, float step) {
    const float cur = *p;
    const float d = fabsf(cur - target);                 // fsubp st(2); and 7FFFFFFFh
    if (step > d) { *p = target; return; }               // fcomi step, |d|; jbe (step <= |d| or NaN) steps
    *p = (target > cur) ? cur + step : cur - step;       // fcompi target, cur; jbe -> subtract
}

template <typename T> static void dive_t(SubDiveIo* io, float dt) {
    io->ring844 = 2.0f;                                  // 0x936E00
    io->ring848 = -1.0f;
    int eb = io->band;
    if (io->needAir || io->needAirFn) {
        if (!(io->cls510 > 0.0f) && !(io->cls514 > 0.0f)) eb = 0;
    }
    if (io->dead) eb = 3;
    if (io->flag1278 && eb != 0) io->flag1278 = 0;
    float target = io->bands[eb & 3];
    float gain = 1.0f;
    if (io->seabedOn && io->seabed > target) {           // fcompi seabed, target; jbe skips
        target = (io->seabed > 0.0f) ? 0.0f : io->seabed;    // 0x415510(&0.0, &seabed)
        gain = 1.5f;
    }
    const float vy = io->lin[1];
    const float up = vy - io->upSpeed;
    const float dn = vy + io->downSpeed;
    const float err = target - io->hullY;
    const float aerr = (err > 0.0f) ? err : (-0.0f - err);
    float rate;
    if (eb == 0 && err > 1.0f) {
        rate = 0.0f;
    } else {
        io->flag1278 = (eb == 0);
        float v;
        if (err >= 0.0f) v = (vy > 0.05f) ? vy : 0.05f;  // comiss jb: err < 0 or NaN -> down side
        else v = (-0.05f > vy) ? vy : -0.05f;
        const float x = (float)((T)err * gain / v);      // fmul gain; fdiv v in ST; fstp float
        const float curve = curve_t<T>(0.5f, 0.0f, io->stopTime, 1.0f, x);
        const float cand = (err >= 0.0f) ? up : dn;
        rate = (float)(((T)cand - vy) * curve + vy);   // fsubp; fmulp; faddp in ST; fstp float
    }
    if (gain > 1.0f) {                                   // 0x937069: dive planes
        const float c1 = curve_t<T>(0.5f, 1.0f, 3.0f, 0.0f, io->plane1244);
        const float c2 = curve_t<T>(0.5f, 1.0f, 3.0f, 0.0f, io->plane1240);
        io->ring844 = c2;
        io->ring848 = -c1;
    }
    if (io->flag126C) {                                  // one-shot prime
        rate = -0.0f - vy;
        io->sink = rate;
        io->sink1274 = 0.0f;
        io->flag126C = 0;
    }
    const float cmpv = 0.0f;                             // 0x937133 xorps xmm0 (for +1274h = 0) also zeroes the compare value
    int dir;
    if (2.0f > aerr) dir = 0;
    else if (cmpv > err) dir = -1;
    else if (err > cmpv) dir = 1;
    else dir = 0;
    const float fwd = (float)(((T)io->lin2[1] * io->m2[1] + (T)io->lin2[0] * io->m2[0]) + (T)io->lin2[2] * io->m2[2]); // fstp float
    const float ratio = (float)(((T)fwd / io->speedRef) / (T)10 * (T)dir);  // fdivr qword; fdiv qword 10; fimul dir; fstp float
    approach42ac60(&io->pitch, ratio * -1.5f, dt * 0.5f);
    const T k = (T)dt * (T)-2;                           // stays in ST (exact)
    const float a = (float)(((T)io->m[7] + io->pitch) * k);   // fadd [ebx]; fmul st(1); fstp float
    for (int i = 0; i < 3; ++i) io->ang[i] = io->ang[i] - io->m[i] * a;
    const float b = (float)(k * io->m[1]);
    for (int i = 0; i < 3; ++i) io->ang[i] = io->m[6 + i] * b + io->ang[i];
    if (0.0f > rate) rate = 0.0f;
    const float cur = io->sink;
    float nw;
    if (cur >= rate) {                                   // fcomi cur, rate; jb (cur < rate or NaN) -> rising side
        nw = (float)((T)cur - (T)dt * io->accel * gain);   // fmulp; fmulp; fsubrp in ST; fstp float
        io->sink = (rate > nw) ? rate : nw;
    } else {
        nw = (float)((T)cur + (T)dt * io->accel);         // fmulp; faddp in ST; fstp float
        io->sink = (nw > rate) ? rate : nw;
    }
    io->lin[1] = io->lin[1] - io->sink;
}

void sub_dive(SubDiveIo* io, float dt) { dive_t<float>(io, dt); }
void sub_dive_pc53(SubDiveIo* io, float dt) { dive_t<double>(io, dt); }
