// ship_drive.cpp - port 0x9F3F80 DriveOrderRing va ham con (ocean-64, 08/12). PC24: moi phep x87 = phep float;
// moi hang so (0.4, 1.2, 0.05, 0.75, 1.5, 2, 16, 0.0625, pi, 2pi ...) deu la float dung (MOD\agents\codex\ship_drive\
// asm\constants.txt). So sanh theo dung nhanh x87/SSE (NaN: ja/jae khong nhay, jb/jbe nhay).
// PC53 (luong worker, CW 027F): cung thuat toan, template theo kieu trung gian R (float = PC24, double = PC53). Gia tri
// nam lai trong ST (khong qua bo nho float) tinh bang R; lam tron ve float dung tai fstp/fst dword hoac nap lai float:
//   0x92D730 tich vo huong (vy*t1C + vx*t18) + vz*t20; 0x419010 t = (x-x0)/(x1-x0), y = (y1-y0)*t + y0;
//   0x9D8B90 dx*n54 + n58*dz; 0x9D6B40 (v+2)*16+0.5 (va hi, lo) dua thang vao _ftol (fstp qword), (hi+lo)*0.5;
//   0x9F41C7 g > a84+0.05 / a84-0.05 > g; 0x9F4787 cs > b3C4*0.75; 0x9F47DE (2-|os|) + b384; 0x9F41FE dt*2 + a88.
// Phep don (a op b roi fstp) o double roi lam tron float = phep float (53 >= 2*24+2) nen giu nguyen.
#include "ship_drive.h"

#include <climits>
#include <cmath>
#include <cstring>

namespace sd {
namespace {

struct Ctx {
    const Mem& m;
    uint32_t g;   // ShipGlobals (0x424C40)
    float& F(uint32_t a) const { return m.at<float>(a); }
    int32_t& I(uint32_t a) const { return m.at<int32_t>(a); }
    uint32_t& U(uint32_t a) const { return m.at<uint32_t>(a); }
    uint8_t& B(uint32_t a) const { return m.at<uint8_t>(a); }
};

inline float fabs_bits(float x) { uint32_t u; std::memcpy(&u, &x, 4); u &= 0x7FFFFFFFu; std::memcpy(&x, &u, 4); return x; }
inline float neg0(float x) { return -0.0f - x; }   // SUBSS tu [0xD7A208]
inline int32_t ftol(double d) {                    // 0xBF7420 nhanh SSE2: fstp qword ; cvttsd2si
    if (!(d > -2147483649.0 && d < 2147483648.0)) return INT32_MIN;
    return (int32_t)d;
}
const float kPi = 3.1415927410125732f, kNegPi = -3.1415927410125732f, k2Pi = 6.2831854820251465f;

float wrap(float d) {                              // duoi chung 0x438AA0 / 0x438B10
    if (kNegPi >= d) { do d = d + k2Pi; while (kNegPi >= d); return d; }
    while (d > kPi) d = d - k2Pi;
    return d;
}
float add_wrapped_00438aa0(float a, float b) { return wrap(a + b); }
float sub_wrapped_00438b10(float a, float b) { return wrap(a - b); }

// 0x419010
template <class R>
float interp_00419010(float x0, float y0, float x1, float y1, float x) {
    if (x1 == x0) return y0;                       // FUCOMPI + LAHF/JP: NaN la "khac"
    const R t = (R(x) - R(x0)) / (R(x1) - R(x0));  // ST
    const float y = (float)((R(y1) - R(y0)) * t + R(y0));   // fstp [esp+0Ch]
    const float hi = (y0 > y1) ? y0 : y1;
    const float lo = (y1 > y0) ? y0 : y1;
    if (lo > y) return lo;
    if (y > hi) return hi;
    return y;
}

// 0x415690 (ECX v, EDX lo, stack hi)
void clamp_00415690(float& v, float lo, float hi) {
    const float x = v;
    if (lo > x) { v = lo; return; }
    v = (x > hi) ? hi : x;
}
// 0x415550
float max_00415550(float a, float b) { return a > b ? a : b; }

// 0x92D730: van toc doc truc toi cua body cua controller
// MSVC x86 tinh ham tra float khong inline bang x87 (ST0): o PC53 bi lam tron 2 lan, lech 1 ulp (match_drive --x86,
// seed 13 ca 65, blk+384). Ep inline de phep tinh o SSE (float that) nhu x64.
template <class R>
#ifdef _MSC_VER
__forceinline
#endif
float axis_speed_0092d730(const Ctx& c, uint32_t ctrl) {
    const uint32_t body = c.U(ctrl + 0x2C);
    const uint32_t tr = body + 8;
    const uint32_t mot = c.U(body + 4);
    const float vx = c.F(mot), vy = c.F(mot + 4), vz = c.F(mot + 8);
    return (float)((R(vy) * R(c.F(tr + 0x1C)) + R(vx) * R(c.F(tr + 0x18))) + R(vz) * R(c.F(tr + 0x20)));
}

// 0x42AC60
void slew_0042ac60(float& cur, float goal, float step) {
    const float c = cur;
    const float gap = fabs_bits(c - goal);
    if (step > gap) { cur = goal; return; }
    if (!(goal <= c)) cur = c + step;
    else cur = c - step;
}

// 0x9DA250 RudderFromHeadingError
template <class R>
float rudder_009da250(const Ctx& c, uint32_t blk, float err) {
    const uint32_t unit = c.U(blk + 0x3FC);
    const float x = -err;
    const float k = c.F(c.U(unit + 0x538) + 0x524) * 1.2000000476837158f;
    const float r = x / k;
    float rr;
    if (-1.0f > r) rr = -1.0f;
    else rr = (r > 1.0f) ? 1.0f : r;
    const int32_t dir = c.I(blk + 0x35C);
    if (dir == 2) rr = neg0(rr);
    const float s = axis_speed_0092d730<R>(c, c.U(unit + 0x1018));
    const float a = fabs_bits(s);
    if (0.4000000059604645f > a) return 0.0f;
    float mm = a - 0.4000000059604645f;
    if (0.0f > mm) mm = 0.0f;
    else if (mm > 1.0f) mm = 1.0f;
    float res = mm * rr;
    if ((dir == 2 && s > 0.0f) || (dir == 1 && 0.0f > s)) res = neg0(res);
    return res;
}

// 0x9D8B90 NeighbourClosingSpeed
template <class R>
float closing_009d8b90(const Ctx& c, uint32_t node, uint32_t pos, int32_t kind) {
    const uint32_t u = c.U(node + 0x14);
    if (!u || c.B(u + 0x5E) != 0 || c.B(node + 0x68) != 0) return 0.0f;
    const float s = axis_speed_0092d730<R>(c, c.U(u + 0x1018));
    const float dx = c.F(pos) - c.F(node + 0x44);
    const float dz = c.F(pos + 4) - c.F(node + 0x48);
    const float d = (float)(R(dx) * R(c.F(node + 0x54)) + R(c.F(node + 0x58)) * R(dz));   // fstp [esp+1Ch]
    if (d > 0.0f) return kind == 1 ? neg0(s) : s;
    return kind == 2 ? neg0(s) : s;
}

// 0x9EC7C0 ComputeThrottleCeiling(blk, a, b, cc)
template <class R>
float ceiling_009ec7c0(const Ctx& c, uint32_t blk, float a, float b, float cc) {
    const uint32_t G = c.g;
    const float r1 = interp_00419010<R>(0.0f, 1.0f, 1.0f, c.F(G + 0x6EC), b) * a;
    const float ar1 = (r1 > 0.0f) ? r1 : neg0(r1);
    const float v2 = interp_00419010<R>(c.F(G + 0x6CC), 1.0f, c.F(G + 0x6D0), 0.0f, ar1);
    const float ar1b = (r1 > 0.0f) ? r1 : neg0(r1);       // 0x9EC862: lai |r1| tu o arg1
    const float v3 = interp_00419010<R>(c.F(G + 0x6E0), 1.0f, c.F(G + 0x6E4), 0.0f, ar1b);
    const float v4 = interp_00419010<R>(1.0f, cc, 0.0f, c.F(G + 0x6D4), v2);
    const float v5 = interp_00419010<R>(1.0f, cc, 0.0f, c.F(G + 0x6E8), v3);
    const uint32_t unit = c.U(blk + 0x3FC);
    const float thr = c.F(unit + 0x980);
    const float at = (thr > 0.0f) ? thr : neg0(thr);
    float val;
    if (v4 > at) val = v4;
    else val = (at > v5) ? v5 : at;
    float r = val;
    const uint32_t lim = c.U(unit + 0x73C);
    if (!(c.F(lim + 0x28) < 0.0f) && !std::isnan(c.F(lim + 0x28))) {   // COMISS lim28, 0 ; JB
        const float q = c.F(lim + 0x24) / c.F(blk + 0x3C4);
        if (val > q) r = q;
    }
    if (c.B(blk + 0x364) != 0) return r;
    const float nr = -r;
    if (-0.625f > nr) return -0.625f;
    return nr;
}

// 0x9D6B40 SnapThrottleToProfile(obj = blk+4, float* out, lo, hi)
template <class R>
void snap_009d6b40(const Ctx& c, uint32_t obj, uint32_t outA, float lo, float hi) {
    float& out = c.F(outA);
    if (c.B(obj + 0x41) == 0) {
        if (!(lo < hi)) {                           // FCOMI lo, hi ; JB
            out = (float)((R(hi) + R(lo)) * R(0.5));
            return;
        }
        const float v = out;
        int32_t iv = ftol((R(v) + R(2)) * R(16) + R(0.5));          // ST0 -> _ftol, khong qua float
        const int32_t ihi = ftol((R(hi) + R(2)) * R(16) + R(0.5));
        const int32_t ilo = ftol((R(lo) + R(2)) * R(16) + R(0.5));
        if (iv < ilo) iv = ilo;
        else if (iv > ihi) iv = ihi;
        const uint8_t c0 = c.B(obj + (uint32_t)iv);
        if (c0 == 0) return;                        // 0x9D6D48: *out khong doi
        int32_t downBest = ilo, upBest = ihi, downIdx = iv, upIdx = iv;
        uint8_t al = c0, bl = c0;
        int32_t k = iv;
        if (iv > ilo) {
            do {
                if (al == 0) break;
                const uint8_t d = c.B(obj + (uint32_t)(k - 1));
                k -= 1;
                if (d < al) { al = d; downIdx = k; }
                else if (d > c0 && k > downBest) downBest = k;
            } while (k > ilo);
        }
        int32_t e = iv;
        if (iv < ihi) {
            do {
                if (bl == 0) break;
                const uint8_t d = c.B(obj + (uint32_t)(e + 1));
                e += 1;
                if (d < bl) { bl = d; upIdx = e; }
                else if (d > c0 && e < upBest) upBest = e;
            } while (e < ihi);
        }
        int32_t idx;
        if (bl > al) idx = downIdx;
        else if (bl < al) idx = upIdx;
        else if (al < c0) idx = (iv - downIdx >= upIdx - iv) ? upIdx : downIdx;
        else {
            bool lt;
            if (downBest == ilo && upBest == ihi) lt = (iv - downBest) < (upBest - iv);
            else lt = downBest < 0x40 - upBest;
            idx = lt ? downBest : upBest;
        }
        out = (float)idx * 0.0625f - 2.0f;           // FILD * qword 0.0625 ; FSUBRP 2.0
    }
    const float v = out;                            // 0x9D6CF2 kep [lo, hi]
    if (lo > v) { out = lo; return; }
    if (v > hi) { out = hi; return; }
    out = v;
}

void update_countdown(const Ctx& c, uint32_t blk, float dt) {  // 0x9F3F89
    const float t = c.F(blk + 0x380);
    if (!(t < 0.0f) && !std::isnan(t)) {        // COMISS t, 0 ; JB
        if (3.0f > c.F(blk + 0x354)) c.F(blk + 0x354) = 3.0f;
        const float t2 = t - dt;
        c.F(blk + 0x380) = t2;
        if (0.0f > t2) { c.F(blk + 0x380) = -1.0f; c.F(blk + 0x384) = 0.0f; }
    }
}

template <class R>
void drive_impl(const Mem& m, uint32_t globals, uint32_t blk, float dt) {
    const Ctx c{m, globals};
    update_countdown(c, blk, dt);
    if (c.B(blk + 0x3F5) != 0) return;
    const uint32_t unit = c.U(blk + 0x3FC);
    const int32_t slot = c.I(unit + 0x97C);
    float prevRud = c.F(unit + 0x83C + (uint32_t)slot * 32u);    // [B+1Ch]
    float prevThr = c.F(unit + 0x838 + (uint32_t)slot * 32u);    // [B+20h]
    const float s = axis_speed_0092d730<R>(c, c.U(unit + 0x1018));   // [B+18h]
    const bool notAstern = s > -0.4000000059604645f;              // [B+6]
    const bool notAhead = 0.4000000059604645f > s;                // [B+7]
    float hdg = c.F(unit + 0x1050);                               // vt[50h] = 0x6DFD60
    const int32_t dir = c.I(blk + 0x35C);
    if (dir == 2) hdg = add_wrapped_00438aa0(hdg, kPi);
    float err = sub_wrapped_00438b10(c.F(blk + 0x324), hdg);      // [B+14h]
    const bool b364 = c.B(blk + 0x364) != 0;
    const bool movingOk = dir == 0 || (dir == 1 && notAstern) || (dir == 2 && notAhead);
    const bool dirFlag = dir == 0 || (dir == 1 && b364) || (dir == 2 && !b364);
    const bool f16 = dir == 0 || (b364 ? notAstern : notAhead);
    const bool mism = (dir == 1 && c.B(blk + 0x36C) != c.B(blk + 0x364)) ||
                      (dir == 2 && c.B(blk + 0x36C) == c.B(blk + 0x364));
    const float ratio = c.F(blk + 0x37C) / c.F(unit + 0x9CC);
    const float g = interp_00419010<R>(1.0f, 1.0f, 4.0f, 0.0f, ratio);

    // 0x9F41AB khoi A84/A88/A8C
    const uint32_t A84 = blk + 0xA84, A88 = blk + 0xA88, A8C = blk + 0xA8C;
    const float a84 = c.F(A84);
    if (R(g) > R(a84) + R(0.05f)) {             // dang tang (a84+0.05 nam trong ST)
        if (1.0f > c.F(A88)) c.F(A88) = (float)(R(dt) * R(2) + R(c.F(A88)));
        if (c.F(A8C) > 0.0f) c.F(A8C) = c.F(A8C) - dt;
        if (!(c.F(A88) < 1.0f) && !std::isnan(c.F(A88))) slew_0042ac60(c.F(A84), g, 2.0f * dt);
    } else if (R(a84) - R(0.05f) > R(g)) {      // dang giam
        if (1.0f > c.F(A8C)) c.F(A8C) = c.F(A8C) + dt;
        if (c.F(A88) > 0.0f) c.F(A88) = c.F(A88) - dt;
        if (!(c.F(A8C) < 1.0f) && !std::isnan(c.F(A8C))) slew_0042ac60(c.F(A84), g, dt);
    } else {                                                      // trong dai +-0.05
        const float st = 2.0f * dt;
        slew_0042ac60(c.F(A84), g, st);
        if (c.F(A8C) > 0.0f) c.F(A8C) = c.F(A8C) - dt;
        if (c.F(A88) > 0.0f) c.F(A88) = c.F(A88) - dt;
    }
    // 0x9F4332
    {
        const float x = c.F(A84);
        if (x > 0.009999999776482582f) {
            const float x2 = x + x;
            const float v = (x2 > 1.5f) ? 1.5f : x2;
            if (v > c.F(unit + 0x102C)) c.F(unit + 0x102C) = v;
        }
    }
    // 0x9F4394 huong dung de chon sector
    const float hdgSel = movingOk ? hdg : add_wrapped_00438aa0(hdg, kPi);   // [B+0Ch]
    const uint32_t T1D0 = blk + 0x1D0, R1D4 = blk + 0x1D4;
    if (dir == 0) {
        c.F(T1D0) = 0.0f;
    } else if (c.I(blk + 0x1C8) != 0) {
        const float mx = max_00415550(1.0f, c.F(blk + 0x344));
        const float T = ceiling_009ec7c0<R>(c, blk, err, c.F(A84), mx);
        c.F(T1D0) = T;
        if (mism) {
            const float b344 = c.F(blk + 0x344);
            if (b364) { if (T > b344) c.F(T1D0) = b344; }
            else { const float nb = -b344; if (nb > T) c.F(T1D0) = nb; }
        }
    }
    snap_009d6b40<R>(c, blk + 4, T1D0, -1.5f, 1.5f);                 // 0x9F44AE
    const int32_t side = !notAstern ? 1 : (!notAhead ? 0 : (b364 ? 0 : 1));   // [B+10h]
    if (c.I(blk + 0x1C4) != 0) c.F(R1D4) = rudder_009da250<R>(c, blk, err);
    if (movingOk && dirFlag) {
        if (0.0f > c.F(blk + 0x33C)) {
            const float lo = neg0(c.F(blk + 0x348));
            clamp_00415690(c.F(R1D4), lo, c.F(blk + 0x348));
        }
    }
    int32_t col;
    {
        const float r = c.F(R1D4);
        if (r > 0.6499999761581421f) col = 0;
        else if (r > 0.25f) col = 1;
        else if (r > -0.25f) col = 2;
        else if (r > -0.6499999761581421f) col = 3;
        else col = 4;
    }
    if (!notAstern) col = 4 - col;
    const uint32_t rec = blk + (uint32_t)((side * 6 + col) * 0x2C);
    if (c.B(rec + 0x81C) != 0 || c.B(rec + 0x848) != 0) {
        if (3.0f > c.F(blk + 0x354)) c.F(blk + 0x354) = 3.0f;
        if (1.5f > c.F(unit + 0x1034)) c.F(unit + 0x1034) = 1.5f;
        if (1.5f > c.F(unit + 0x102C)) c.F(unit + 0x102C) = 1.5f;
        if (col <= 2) { if (c.B(rec + 0x81C) == 0) col += 1; }
        else { if (c.B(rec + 0x848) != 0) col += 1; }
        const uint32_t rec2 = blk + (uint32_t)((side * 6 + col) * 0x2C);
        const float h2 = c.F(rec2 + 0x828);
        const uint32_t node = c.U(rec2 + 0x82C);
        const int32_t kind = c.I(rec2 + 0x830);
        err = sub_wrapped_00438b10(h2, hdgSel);
        c.F(R1D4) = rudder_009da250<R>(c, blk, err);
        if (dir == 0) {
            if (notAstern) {
                if (!notAhead) clamp_00415690(c.F(T1D0), -1.0f, 0.0f);
            } else {
                if (notAhead) clamp_00415690(c.F(T1D0), 0.0f, 1.0f);
            }
        } else {
            if (movingOk && dirFlag && node) {           // 0x9F4725: bl = [B+9] (nap lai o 0x9F4502)
                const uint32_t nu = c.U(node + 0x14);
                if (nu && c.B(nu + 0x5E) == 0) {
                    bool stall = false;
                    if (c.I(node + 0x88) != kind) stall = true;
                    else if (c.B(nu + 0x184) != 0) {
                        const float cs = closing_009d8b90<R>(c, node, blk + 0x184, kind);
                        if (R(cs) > R(c.F(blk + 0x3C4)) * R(0.75f)) stall = true;   // b3C4*0.75 trong ST
                    }
                    if (stall) {
                        c.F(blk + 0x380) = 1.0f;
                        const float os = axis_speed_0092d730<R>(c, c.U(nu + 0x1018));
                        const float a = fabs_bits(os);
                        if (2.0f > a) c.F(blk + 0x384) = (float)((R(2) - R(a)) + R(c.F(blk + 0x384)));
                    }
                }
            }
            if (c.F(blk + 0x380) > 0.0f) {
                snap_009d6b40<R>(c, blk + 4, T1D0, -1.0f, 0.0f);
            } else {
                const float T2 = ceiling_009ec7c0<R>(c, blk, err, 1.0f, 1.0f);
                c.F(T1D0) = T2;
                if (!(T2 < 0.0f) && !std::isnan(T2)) snap_009d6b40<R>(c, blk + 4, T1D0, -0.5f, T2);
                else snap_009d6b40<R>(c, blk + 4, T1D0, T2, 0.5f);
            }
        }
    }
    // 0x9F4880 thoat ket / doi chieu
    if (dir != 0 && ((0.0f > c.F(blk + 0x380)) || c.F(blk + 0x384) > 10.0f)) {
        int32_t mode = 0;
        bool bAll0 = true, bAll1 = true;
        for (int k = 0; k < 4; ++k) {
            if (c.B(blk + 0x848 + 0x2C * k) == 0) bAll0 = false;
            if (c.B(blk + 0x950 + 0x2C * k) == 0) bAll1 = false;
        }
        const bool allBlocked = side == 0 ? bAll0 : bAll1;
        if (allBlocked) {
            if (1.5f > c.F(unit + 0x1034)) c.F(unit + 0x1034) = 1.5f;
            if (side == 0) {
                if (c.F(T1D0) > 0.0f) c.F(T1D0) = 0.0f;
                if (b364 && 0.4000000059604645f > s) mode = 1;
            } else {
                if (0.0f > c.F(T1D0)) c.F(T1D0) = 0.0f;
                if (!b364 && s > -0.4000000059604645f) mode = 1;
            }
        }
        if (!dirFlag) {
            if (c.B(blk + 0x36C) == 0 && c.I(blk + 0x370) == 0 && c.I(blk + 0x1C8) != 0) {
                const bool x = b364 ? bAll1 : bAll0;
                if (!x) mode = 2;
            }
        } else if (movingOk && !(c.F(blk + 0x384) < 10.0f) && !std::isnan(c.F(blk + 0x384))) {
            if (notAstern && notAhead) mode = 3;
        } else if (f16) {
            const int32_t e370 = c.I(blk + 0x370);
            if (e370 == 0) {
                if (mode == 0) c.I(blk + 0x378) = 0;
            } else if (c.I(blk + 0x378) == 0) {
                if (e370 == 1 || e370 == 3 || c.F(blk + 0x384) > 10.0f) {
                    mode = 4;
                    if (0.5f > c.F(unit + 0x102C)) c.F(unit + 0x102C) = 0.5f;
                }
            }
        }
        bool go;
        if (c.B(blk + 0x36C) != 0 && dirFlag && !allBlocked && mode == 0)
            go = !(c.I(blk + 0x378) == (b364 ? 2 : 1));
        else
            go = mode != 0;
        if (go) {
            if (0.5f > c.F(unit + 0x1034)) c.F(unit + 0x1034) = 0.5f;
            if (b364) {
                if (c.F(T1D0) > 0.0f) c.F(T1D0) = 0.0f;
                if (0.4000000059604645f > s) {
                    if (0.0f > c.F(blk + 0x368)) {
                        c.F(blk + 0x384) = 0.0f;
                        c.B(blk + 0x364) = 0;
                        c.F(blk + 0x374) = -1.0f;
                        c.F(blk + 0x368) = 1.0f;
                    }
                    c.I(blk + 0x378) = 1;
                }
            } else {
                if (0.0f > c.F(T1D0)) c.F(T1D0) = 0.0f;
                if (s > -0.4000000059604645f) {
                    if (0.0f > c.F(blk + 0x368)) {
                        c.F(blk + 0x384) = 0.0f;
                        c.B(blk + 0x364) = 1;
                        c.F(blk + 0x374) = -1.0f;
                        c.F(blk + 0x368) = 1.0f;
                    }
                    c.I(blk + 0x378) = 2;
                }
            }
        }
    }
    // 0x9F4B99 duoi: vung chet + slew ga / banh lai -> ring
    if (0.05f > fabs_bits(c.F(T1D0))) {
        const float s2 = axis_speed_0092d730<R>(c, c.U(unit + 0x1018));
        if (1.0f > fabs_bits(s2)) c.F(R1D4) = 0.0f;
    }
    const float st = dt * 1.5f;
    slew_0042ac60(prevThr, c.F(T1D0), st);
    slew_0042ac60(prevRud, c.F(R1D4), st);
    c.F(unit + 0x83C + (uint32_t)c.I(unit + 0x97C) * 32u) = prevRud;   // 0x80E190
    c.F(unit + 0x838 + (uint32_t)c.I(unit + 0x97C) * 32u) = prevThr;   // 0x80E170
}
}  // namespace

void drive_order_ring_009f3f80(const Mem& m, uint32_t globals, uint32_t blk, float dt) {
    drive_impl<float>(m, globals, blk, dt);
}
void drive_order_ring_009f3f80_pc53(const Mem& m, uint32_t globals, uint32_t blk, float dt) {
    drive_impl<double>(m, globals, blk, dt);
}
}  // namespace sd

extern "C" void sd_drive(uint8_t* base, uint32_t lo, uint32_t globals, uint32_t blk, float dt) {
    sd::drive_order_ring_009f3f80(sd::Mem{base, lo}, globals, blk, dt);
}
extern "C" void sd_drive_pc53(uint8_t* base, uint32_t lo, uint32_t globals, uint32_t blk, float dt) {
    sd::drive_order_ring_009f3f80_pc53(sd::Mem{base, lo}, globals, blk, dt);
}

// Kiem duong overlay cua hook shadow: lib chay tren ban sao blk[0, blkSpan) va unit[uLo, uHi) (copy tu anh), ket qua ghi
// vao outBlk / outUnit; anh heap khong duoc doi (verify\match_drive.py --overlay).
namespace {
template <void (*F)(const sd::Mem&, uint32_t, uint32_t, float)>
void drive_overlay(uint8_t* base, uint32_t lo, uint32_t globals, uint32_t blk, float dt, uint32_t blkSpan, uint32_t unit,
                   uint32_t uLo, uint32_t uHi, uint8_t* outBlk, uint8_t* outUnit) {
    std::memcpy(outBlk, base + (blk - lo), blkSpan);
    std::memcpy(outUnit, base + (unit + uLo - lo), uHi - uLo);
    const sd::Overlay ov[2] = {{blk, blk + blkSpan, outBlk}, {unit + uLo, unit + uHi, outUnit}};
    sd::Mem m{base, lo};
    m.ov = ov;
    m.nov = 2;
    F(m, globals, blk, dt);
}
}  // namespace
extern "C" void sd_drive_overlay(uint8_t* base, uint32_t lo, uint32_t globals, uint32_t blk, float dt, uint32_t blkSpan,
                                 uint32_t unit, uint32_t uLo, uint32_t uHi, uint8_t* outBlk, uint8_t* outUnit) {
    drive_overlay<sd::drive_order_ring_009f3f80>(base, lo, globals, blk, dt, blkSpan, unit, uLo, uHi, outBlk, outUnit);
}
extern "C" void sd_drive_overlay_pc53(uint8_t* base, uint32_t lo, uint32_t globals, uint32_t blk, float dt,
                                      uint32_t blkSpan, uint32_t unit, uint32_t uLo, uint32_t uHi, uint8_t* outBlk,
                                      uint8_t* outUnit) {
    drive_overlay<sd::drive_order_ring_009f3f80_pc53>(base, lo, globals, blk, dt, blkSpan, unit, uLo, uHi, outBlk,
                                                      outUnit);
}
