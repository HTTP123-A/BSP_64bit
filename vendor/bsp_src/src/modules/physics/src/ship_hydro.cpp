// ship_hydro.cpp - port 0x9329C0 (+HEEL/WAVEROLL) + 0x74F930 + 0x74F2E0, khop bit PC24.
//
// Vi sao float la du: o PC24 moi phep x87 (FADD/FSUB/FMUL/FDIV/FSQRT) lam tron ve 24 bit, giong
// phep float SSE. Cac hang double trong ham (0.5, 10.0, 100.0, -1.0) deu dung chinh xac o float,
// nen khong co lam tron kep. Ngoai le: exponent mo rong cua x87 (gia tri trung gian ngoai dai
// float) va fsin cua WAVEROLL - xem README.
// Thu tu cong/nhan chep THEO LISTING (dia chi ghi o tung dong). Dung /fp:precise, khong FMA.
#include "bsp_ship.h"

#include <cmath>
#include <cstring>

namespace {

struct V3 { float x, y, z; };

inline V3 add(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 sub(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 mul(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
// (a.x*b.x + a.y*b.y) + a.z*b.z : cap dau giao hoan nen thu tu trong cap khong quan trong
inline float dot(V3 a, V3 b) { return (a.x * b.x + a.y * b.y) + a.z * b.z; }
// 0x4F9B30
inline V3 cross(V3 a, V3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
// SSE MINSS/MAXSS: NaN -> toan hang thu hai
inline float minss(float a, float b) { return a < b ? a : b; }
inline float maxss(float a, float b) { return a > b ? a : b; }

struct M34 { V3 r0, r1, r2, p; };
inline M34 load34(const float* f) {
    return {{f[0], f[1], f[2]}, {f[3], f[4], f[5]}, {f[6], f[7], f[8]}, {f[9], f[10], f[11]}};
}
// 0x4142E0: out.x = ((r1.x*p.y + r0.x*p.x) + r2.x*p.z) + pos.x
inline V3 xform(const M34& m, V3 p) {
    return {((m.r0.x * p.x + m.r1.x * p.y) + m.r2.x * p.z) + m.p.x,
            ((m.r0.y * p.x + m.r1.y * p.y) + m.r2.y * p.z) + m.p.y,
            ((m.r0.z * p.x + m.r1.z * p.y) + m.r2.z * p.z) + m.p.z};
}
// 0x42B260
inline V3 normalize(V3 v) {
    const float lsq = (v.y * v.y + v.x * v.x) + v.z * v.z;
    float d;
    if ((double)lsq > 1.0842021724855044e-10)   // double 0xCE3820, FCOMI ... JBE
        d = std::sqrt(lsq);                      // CRT 0xBF7030 -> float
    else
        d = (float)1.0e-5;                       // double 0xCE3C70 -> FSTP m32
    return {v.x / d, v.y / d, v.z / d};
}

// 0x74F930 LeakManager tick
void leak_tick(const BspsHydroIn* in, BspsHydroOut* o, float dt) {
    const uint32_t n = in->n_leak;
    float total = 0.0f, trate = 0.0f;
    for (uint32_t i = 0; i < n; ++i) {
        float r = o->leak_rate[i];
        if (0.001f > r) { r = 0.0f; o->leak_rate[i] = 0.0f; }   // 0x74F961 COMISS, JBE
        const float c = in->leak_ceiling;
        const float capped = (r > c) ? c : r;                    // FCOMI r, c ; JBE
        trate = r + trate;                                        // 0x74F99B
        o->leak_water[i] = capped * dt + o->leak_water[i];        // 0x74F9B4..BE
    }
    for (uint32_t i = 0; i < n; ++i) total = o->leak_water[i] + total;   // 0x74F9D3
    if (total > 0.0f && !in->out_of_action) {
        const float h = in->health;                               // 0x923BE0 (+5Dh = 0)
        const float q = (((1.0f - h) * in->leak_cap_factor) * in->leak_capacity) / total;
        if (1.0f > q) {                                           // FLD1, FCOMIP, JBE
            for (uint32_t i = 0; i < n; ++i) {
                o->leak_water[i] = o->leak_water[i] * q;
                o->leak_rate[i] = 0.0f;
            }
            total = q * total;
        }
    }
    o->leak_total = total;
    o->leak_total_rate = trate;
    o->leak_flag = total > 0.01f ? 1 : 0;
}

// 0x74F2E0 mo-men nuoc vao, theo pose don vi (hang cach 16 byte o exe)
V3 leak_heel(const BspsHydroIn* in, const BspsHydroOut* o) {
    const M34 m = load34(in->unit_pose);
    V3 out{0.0f, 0.0f, 0.0f};
    for (uint32_t i = 0; i < in->n_leak; ++i) {
        const float px = in->leak_point[i][0], py = in->leak_point[i][1], pz = in->leak_point[i][2];
        const float t1 = (m.r1.x * py + m.r0.x * px) + m.r2.x * pz;    // 0x74F3A7..CF
        const float t3 = (m.r0.z * px + m.r1.z * py) + m.r2.z * pz;    // 0x74F3D3..E4
        const float wv = o->leak_water[i];
        const float dx = (wv * t3) * 10.0f;
        const float dz = (wv * t1) * 10.0f;
        out.z = out.z - dz;
        out.x = out.x + dx;
    }
    return out;
}

}  // namespace

extern "C" uint32_t bsps_version(void) { return 0x00010100u; }   // 1.1: BspsPatch.flags (HEEL2)
extern "C" uint32_t bsps_sizeof_in(void) { return (uint32_t)sizeof(BspsHydroIn); }
extern "C" uint32_t bsps_sizeof_out(void) { return (uint32_t)sizeof(BspsHydroOut); }

extern "C" int bsps_hydro(const BspsHydroIn* in, BspsWaterFn water, void* ctx, BspsHydroOut* o) {
    std::memset(o, 0, sizeof(*o));
    if (in->n_elem == 0 || in->n_elem > BSPS_MAX_ELEM || in->n_leak > BSPS_MAX_LEAK) return -1;
    o->leak_flag = in->leak_flag;
    o->leak_total = in->leak_total;
    o->leak_total_rate = in->leak_total_rate;
    std::memcpy(o->leak_rate, in->leak_rate, sizeof(float) * in->n_leak);
    std::memcpy(o->leak_water, in->leak_water, sizeof(float) * in->n_leak);
    if (in->disabled) {                       // 0x9329CF..0x932A1A
        o->disabled_path = 1;
        return 0;
    }
    // vat lieu 0x932A42..0x932A7E
    int mat;
    if (in->is_sub) mat = 2;
    else mat = (100.0 > (double)in->mass) ? 1 : 0;
    const float* rec = in->materials[mat];
    const float cL = rec[0], cN = rec[1], cLFel = rec[2], cNFel = rec[3];
    const float cLOld = rec[4], cNOld = rec[5], cLEl = rec[6];
    const float exponent = (mat == 1) ? 2.0f : rec[11];          // 0x932B53
    float tot = in->mass + in->leak_total;                        // 0x932B72 (unit+10FCh)
    if (!(1.0f <= tot) && !std::isnan(tot)) tot = 1.0f;           // FLD1 FCOMIP JBE
    const float water10fc = in->leak_total;
    const V3 v{in->v[0], in->v[1], in->v[2]};
    const V3 w{in->w[0], in->w[1], in->w[2]};
    const M34 m = load34(in->body);
    const uint32_t n = in->n_elem;
    const float fcount = (float)n;
    const float mix = in->is_sub ? 0.0f : 0.5f;                   // 0x932E33 / 0xCE3800
    float carried = 0.0f;                                         // [esp+74h], KHONG khoi tao o exe
    float sumAbove = 0.0f, sumSpan = 0.0f;                        // HEEL2: chi cho BSPS_PATCH_WR_SUBFADE (khong vao luc)
    V3 F{0.0f, 0.0f, 0.0f}, T{0.0f, 0.0f, 0.0f};                  // ctrl+378h / +384h
    for (uint32_t i = 0; i < n; ++i) {
        const BspsElement& e = in->elem[i];
        const V3 lp{e.pos[0], e.pos[1], e.pos[2]};
        const V3 wp = xform(m, lp);
        const V3 pv = xform(m, V3{e.pos[0], 0.0f, e.pos[2]});
        const V3 arm = sub(pv, m.p);                               // 0x932D07
        const float hw = water(ctx, wp.x, wp.z);                   // 0x932D6B
        const float above = wp.y - hw;                             // FSUBR qword
        const V3 c = cross(w, arm);                                // 0x932D8B
        const V3 vr{v.x + c.x, c.y + v.y, c.z + v.z};
        const float span = e.deck - e.keel;                        // 0x932DCB
        sumAbove = sumAbove + above;
        sumSpan = sumSpan + span;
        float cl = (above > span) ? span : above;                  // FCOMIP ... JBE
        if (0.0f > cl) cl = 0.0f;                                  // COMISS, JBE
        const float depth = span - cl;                             // 0x932E05
        const float sspan = e.waterline - e.keel;                  // 0x932E18
        const float shape = depth * (mix * (depth / sspan) + (1.0f - mix));  // 0x932E44..6B
        const float buoy = e.coeff * shape;                        // 0x932EE3
        const float ssq = (vr.y * vr.y + vr.x * vr.x) + vr.z * vr.z;   // 0x932EED..0x932F07
        const float speed = std::sqrt(ssq);                        // 0xBF7030
        V3 ef{0.0f, 0.0f, 0.0f};                                   // [esp+2Ch]
        if (depth > 0.0f && !(ssq == 0.0f)) {                      // COMISS JBE ; UCOMISS JNP
            ++o->submerged;
            const float frac = depth / span;                       // 0x932FB5
            if (exponent == 1.0f) carried = frac;
            else if (exponent == 2.0f) carried = frac * frac;
            else if (exponent == 0.5f) carried = std::sqrt(frac);
            const float ds = ((in->mass / fcount) * carried) * 10.0f;   // 0x93301E..0x93303E
            const V3 dir = normalize(vr);                          // 0x933063
            const float d1 = (m.r1.x * dir.x + m.r1.y * dir.y) + m.r1.z * dir.z;
            const V3 pu = mul(m.r1, d1);                           // 0x9330A8 -> [esp+88h]
            const float d2 = (m.r2.x * dir.x + m.r2.y * dir.y) + m.r2.z * dir.z;
            const V3 pf = mul(m.r2, d2);                           // -> [esp+1D4h]
            const float d0 = (m.r0.x * dir.x + m.r0.y * dir.y) + m.r0.z * dir.z;
            const V3 pl = mul(m.r0, d0);                           // -> [esp+12Ch]
            const float lat = ssq * cNOld + speed * cLOld;         // 0x933199..0x9331AF
            const V3 a = mul(mul(pl, lat), ds);                    // [1ECh] -> [144h]
            ef = {0.0f - a.x, 0.0f - a.y, 0.0f - a.z};             // 0x933223..0x93324A
            const float fwd = (speed * cLEl) * ds;                 // 0x93324E..0x933259
            const V3 b = mul(pf, fwd);
            ef = sub(ef, b);                                       // 0x933295..0x9332BE
            float vert;
            if (!(0.0f <= dir.y)) vert = ssq * cN + speed * cL;    // 0x9332CC (dir.y < 0)
            else vert = ssq * cNFel + speed * cLFel;               // 0x933372
            const V3 cc = mul(mul(pu, vert), ds);
            ef = sub(ef, cc);
        }
        // 0x93341B kep xung
        const float dtm = in->dt / tot;
        const V3 dv = mul(ef, dtm);
        float af = (m.r2.x * dv.x + m.r2.y * dv.y) + m.r2.z * dv.z;   // [esp+20h]
        float al = (m.r0.x * dv.x + m.r0.y * dv.y) + m.r0.z * dv.z;   // [esp+3Ch]
        float au = (m.r1.x * dv.x + m.r1.y * dv.y) + m.r1.z * dv.z;   // [esp+18h]
        const float vf = (m.r2.x * vr.x + m.r2.y * vr.y) + m.r2.z * vr.z;
        const float vl = (m.r0.x * vr.x + m.r0.y * vr.y) + m.r0.z * vr.z;
        const float vu = (m.r1.x * vr.x + m.r1.y * vr.y) + m.r1.z * vr.z;
        const float lim = -1.0f / fcount;                          // 0x9335DD FDIVR qword -1.0
        if (lim > af / vf) af = lim * vf;
        if (lim > al / vl) al = lim * vl;
        if (lim > au / vu) au = lim * vu;
        const V3 up = mul(m.r1, au / dtm);
        const V3 lt = mul(m.r0, al / dtm);
        const V3 fw = mul(m.r2, af / dtm);
        const V3 sum = add(add(fw, lt), up);                       // 0x9336E7..0x93375E
        V3 fe{sum.x + 0.0f, sum.y + buoy, 0.0f + sum.z};          // 0x933765..0x93378B
        const float vfwd = (m.r2.x * v.x + m.r2.y * v.y) + m.r2.z * v.z;   // 0x933799
        if (!in->out_of_action && i == n - 1 && mat == 1 && vfwd > 0.0f) {
            o->ran_planing = 1;
            const float mag = (((in->width * in->length) * depth) / span) * vfwd;
            const V3 lift = mul(m.r1, mag);
            const float half = in->length * 0.5f;
            const V3 parm = mul(m.r2, half);
            T = sub(T, cross(lift, parm));                         // 0x933918..0x93394B
        }
        F = {fe.x + F.x, F.y + fe.y, fe.z + F.z};                  // 0x93395B..0x9339A1
        const V3 tq = cross(arm, fe);                              // 0x9339A7
        T = {tq.x + T.x, tq.y + T.y, tq.z + T.z};
    }
    // sau vong lap
    leak_tick(in, o, in->dt);                                      // 0x933A01
    float s[6] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};             // ctrl+68h..+7Ch
    s[1] = 0.0f - water10fc * 10.0f;                               // 0x933A31..0x933A4F
    const V3 lh = leak_heel(in, o);                                // 0x933A52
    s[3] = lh.x + s[3];
    s[4] = lh.y + s[4];
    s[5] = lh.z + s[5];
    F = {s[0] + F.x, s[1] + F.y, s[2] + F.z};                      // 0x933A7A..
    // HEEL 0xCE1220 (thay 'fld [esi+384h]')
    const BspsPatch& P = in->patch;
    if (P.heel && !(P.flags & BSPS_PATCH_HEEL_OFF)) {             // HEEL2 thay so hang nay khi [heel] model=1
        const float a = (w.x * m.r1.x + w.y * m.r1.y) + w.z * m.r1.z;
        const float b = (v.x * m.r2.x + v.y * m.r2.y) + v.z * m.r2.z;
        float c = a * b;
        c = minss(c, P.heel_amax);
        c = maxss(c, P.heel_amin);
        const float r = m.r0.y * P.heel_lim;
        float f = P.heel_one;
        if (c < 0.0f || std::isnan(c)) f = f + r; else f = f - r;   // COMISS ; JB
        f = minss(f, P.heel_one);
        f = maxss(f, 0.0f);
        c = c * f;
        c = c * P.heel_k;
        c = c * in->mass;
        T.x = m.r2.x * c + T.x;
        T.y = m.r2.y * c + T.y;
        T.z = m.r2.z * c + T.z;
    }
    if (P.heel && P.waveroll) {                                    // duoi HEEL 0xCE135B -> 0xCE19C0
        float amp = P.wave_height * P.wr_kh;
        float cs = std::sqrt(P.choppy * P.wr_kc);
        amp = amp * cs;
        if (P.is_rain) amp = amp * P.wr_rain;
        amp = amp - P.wr_base;
        amp = maxss(amp, P.wr_min);
        amp = minss(amp, P.wr_max);
        if ((P.flags & BSPS_PATCH_WR_SUBFADE) && in->is_sub)       // HEEL2: tau ngam lan khong lac theo song
            amp = amp * (1.0f - bsps_sub_fraction(sumAbove / fcount, sumSpan / fcount));
        if (amp > P.wr_min) {
            amp = amp * in->mass;
            // x87: fild qword t ; fmul qword k ; fild phase ; fmul dword p ; faddp ; fsin
            const double t = (double)(int64_t)P.interrupt_time;   // FILD chinh xac (< 2^53)
            const float a1 = (float)(t * P.wr_k1);                 // PC24: lam tron 24 bit
            const float b1 = (float)P.phase * P.wr_p1;
            const float s1 = (float)std::sin((double)(a1 + b1));
            const float a2 = (float)(t * P.wr_k2);
            const float b2 = (float)P.phase * P.wr_p2;
            const float s2 = (float)std::sin((double)(a2 + b2));
            const float k1 = (amp * P.wr_roll) * s1;
            T.x = m.r2.x * k1 + T.x;
            T.y = m.r2.y * k1 + T.y;
            T.z = m.r2.z * k1 + T.z;
            const float k2 = (amp * P.wr_pitch) * s2;
            T.x = m.r0.x * k2 + T.x;
            T.y = m.r0.y * k2 + T.y;
            T.z = m.r0.z * k2 + T.z;
        }
    }
    T = {T.x + s[3], s[4] + T.y, s[5] + T.z};                      // 0x933AA7..0x933ACE
    o->force[0] = F.x; o->force[1] = F.y; o->force[2] = F.z;
    o->torque[0] = T.x; o->torque[1] = T.y; o->torque[2] = T.z;
    std::memcpy(o->scratch, s, sizeof(s));
    return 0;
}
