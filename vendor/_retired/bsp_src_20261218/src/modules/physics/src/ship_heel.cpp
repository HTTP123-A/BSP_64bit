// ship_heel.cpp - HEEL2 (11/12/2026): do nghieng tau khi quay tro theo vat ly, thay so hang HEEL cu
// (cave 0xCE1220: K*Mass*clamp(yaw*V, +-2), cat o 15 do - giong nhau cho moi loai tau).
//
// Mo hinh (REPORT.md cua job ship_heel_physics_1211):
//   a      = kv^2 * V * r_eff - inward * 0.125 * L * dr/dt          (gia toc huong tam, tru thanh phan vao trong)
//   r_eff  = min(|r_game|, |V| |lai| / (R/L * L))                    (yaw rate khong vuot vong quay vat ly)
//   kv     = 1 - speed_loss * |lai|                                  (tau that mat toc do khi quay, game thi khong)
//   tan phi_ss = scale * (a / g) * (KG - T/2) / GM                    (= arm_b / gm_b theo loai tau)
//   phi_c  : bo loc bac 2, chu ky lac T_roll = 2 C B / sqrt(GM) (IMO IS Code 2008, tieu chuan thoi tiet)
//   torque = S_ff sin(phi_c) + S_fb (sin phi_c - sin phi) - c (p - dphi_c/dt)   quanh truc toi r2
//     S_ff = (1 - f_sub) * do cung lac cua chinh luc noi game (tu cac phan tu noi): tau dung yen o phi_c
//     S_fb = f_sub * I w^2 (+ fb * S_ff): tau ngam lan khong co luc hoi trong game -> them mo-men BG.
// Quy uoc dau: giong cave cu (mo-men +r2 lam tang r0.y); phi > 0 cung dau voi V * r = nghieng ra ngoai.
//
// Tat dinh: chi + - * / sqrt tren float, khong goi ham CRT (atan/sin tu viet), khong trang thai an.
// Build SSE2 (x86 /arch:SSE2, x64) thi ket qua khong phu thuoc che do x87 PC24/PC53 cua luong goi
// (test\heel_test.cpp kiem bang hash o PC24, PC53 va x64).
#include "bsp_ship.h"

#include <cmath>
#include <cstring>

namespace {

struct V3 { float x, y, z; };
inline float dot(V3 a, V3 b) { return (a.x * b.x + a.y * b.y) + a.z * b.z; }
struct M34 { V3 r0, r1, r2, p; };
inline M34 load34(const float* f) {
    return {{f[0], f[1], f[2]}, {f[3], f[4], f[5]}, {f[6], f[7], f[8]}, {f[9], f[10], f[11]}};
}
inline V3 xform(const M34& m, V3 p) {   // nhu 0x4142E0
    return {((m.r0.x * p.x + m.r1.x * p.y) + m.r2.x * p.z) + m.p.x,
            ((m.r0.y * p.x + m.r1.y * p.y) + m.r2.y * p.z) + m.p.y,
            ((m.r0.z * p.x + m.r1.z * p.y) + m.r2.z * p.z) + m.p.z};
}
inline float absf(float x) { return x < 0.0f ? -x : x; }
inline float minf(float a, float b) { return a < b ? a : b; }
inline float maxf(float a, float b) { return a > b ? a : b; }
inline float clampf(float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }
inline float lerpf(float a, float b, float t) { return a + (b - a) * t; }
inline bool heelFinite(float x) { return x == x && x - x == 0.0f; }

constexpr float kPi = 3.14159265f;
constexpr float kG = 9.81f;

// atan tat dinh: |x| > 1 -> pi/2 - atan(1/x); > tan(pi/12) -> pi/6 + atan((x sqrt3 - 1)/(x + sqrt3)); chuoi Taylor
// den x^9 tren |t| <= 0.268 (sai so < 1e-7 rad).
float atan_det(float x) {
    const float ax = absf(x);
    const bool inv = ax > 1.0f;
    float t = inv ? 1.0f / ax : ax;
    const bool red = t > 0.26794919f;
    if (red) t = (t * 1.7320508f - 1.0f) / (t + 1.7320508f);
    const float t2 = t * t;
    float r = t * (1.0f + t2 * (-0.33333333f + t2 * (0.2f + t2 * (-0.14285714f + t2 * 0.11111111f))));
    if (red) r = r + 0.52359878f;
    if (inv) r = 1.5707963f - r;
    return x < 0.0f ? -r : r;
}
// sin tat dinh cho |x| <= pi/2 (goc nghieng): Taylor den x^9, sai so < 4e-6
float sin_det(float x) {
    x = clampf(x, -1.5707963f, 1.5707963f);
    const float x2 = x * x;
    return x * (1.0f - x2 / 6.0f * (1.0f - x2 / 20.0f * (1.0f - x2 / 42.0f * (1.0f - x2 / 72.0f))));
}

}  // namespace

// Bang theo loai tau. Ti so lay tu tau dai dien (nguon trong REPORT.md):
//   gm_b = GM/B, arm_b = (KG - T/2)/B, r_l = ban kinh quay on dinh / L o lai toi da, cap = goc toi da.
extern "C" void bsps_heel_defaults(BspsHeelParams* p) {
    std::memset(p, 0, sizeof(*p));
    p->scale = 1.0f;
    p->inward = 1.0f;
    p->speed_loss = 0.25f;
    p->zeta_cmd = 0.5f;
    p->zeta_body = 0.1f;
    p->fb = 0.0f;
    p->turn_limit = 1;
    const BspsHeelType t[BSPS_HT_COUNT] = {
        //  gm_b    arm_b   r_l   cap   t_roll
        {0.080f,  0.200f, 1.8f,  8.0f, 0.0f},   // BB  Iowa: B 33 m, GM 2.82 m (thiet ke chien dau), KG-T/2 ~ 6.6 m
        {0.070f,  0.190f, 2.2f, 10.0f, 0.0f},   // CA  Baltimore/New Orleans: B 21 m, GM ~1.5 m, KG-T/2 ~ 4 m
        {0.070f,  0.210f, 2.4f, 12.0f, 0.0f},   // CL  (Cruiser, L < 170 trong game)
        {0.080f,  0.240f, 2.8f, 14.0f, 0.0f},   // DD  Fletcher: B 12 m, GM ~1.0 m, KG ~5 m, T 4.1 m
        {0.080f,  0.240f, 2.2f, 10.0f, 0.0f},   // CV  Essex: B 28 m (duong nuoc), KG cao
        {0.050f,  0.190f, 1.8f, 10.0f, 0.0f},   // AP  Liberty: B 17.3 m, GM 0.6-1.0 m
        {0.120f,  0.120f, 2.0f,  8.0f, 0.0f},   // LS  LST/LSM: day phang rong, GM lon
        {0.100f, -0.040f, 2.5f,  8.0f, 0.0f},   // PT  xuong luot: luc nang day chu V -> nghieng VAO trong
        {0.055f,  0.200f, 2.5f,  5.0f, 0.0f},   // SS  noi: GM 0.38-0.50 m / B 8.3 m (WDR 58, Gato/Balao)
        {0.040f, -0.024f, 2.5f,  0.5f, 12.0f},  // SSDIVE lan: gm_b = BG/B (~0.3 m / 8 m), arm/BG = -0.6 (thap chi huy)
    };
    std::memcpy(p->type, t, sizeof(t));
}

extern "C" uint32_t bsps_heel_type(uint32_t unit_type, uint8_t is_sub, float length, float mass) {
    (void)mass;
    if (is_sub || unit_type == 8) return BSPS_HT_SS;
    switch (unit_type) {
        case 7: return BSPS_HT_DD;
        case 9: return BSPS_HT_CV;
        case 0xA: return length >= 170.0f ? BSPS_HT_CA : BSPS_HT_CL;
        case 0xB: return BSPS_HT_AP;
        case 0xC: return BSPS_HT_LS;
        case 0xD: return BSPS_HT_BB;
        case 0xE: return BSPS_HT_PT;
        default: break;
    }
    if (length < 40.0f) return BSPS_HT_PT;     // khong ro loai: doan theo chieu dai
    if (length < 130.0f) return BSPS_HT_DD;
    if (length < 170.0f) return BSPS_HT_CL;
    if (length < 215.0f) return BSPS_HT_CA;
    return BSPS_HT_BB;
}

// So hang HEEL cu, chep tu bsps_hydro (cave 0xCE1220). Chi dung cho che do shadow (hieu so moi - cu).
extern "C" void bsps_heel_legacy(const BspsHydroIn* in, float torque[3]) {
    torque[0] = torque[1] = torque[2] = 0.0f;
    const BspsPatch& P = in->patch;
    if (!P.heel || in->disabled) return;
    const M34 m = load34(in->body);
    const V3 v{in->v[0], in->v[1], in->v[2]}, w{in->w[0], in->w[1], in->w[2]};
    const float a = (w.x * m.r1.x + w.y * m.r1.y) + w.z * m.r1.z;
    const float b = (v.x * m.r2.x + v.y * m.r2.y) + v.z * m.r2.z;
    float c = a * b;
    c = c < P.heel_amax ? c : P.heel_amax;
    c = c > P.heel_amin ? c : P.heel_amin;
    const float r = m.r0.y * P.heel_lim;
    float f = P.heel_one;
    if (c < 0.0f || c != c) f = f + r; else f = f - r;
    f = f < P.heel_one ? f : P.heel_one;
    f = f > 0.0f ? f : 0.0f;
    c = ((c * f) * P.heel_k) * in->mass;
    torque[0] = m.r2.x * c; torque[1] = m.r2.y * c; torque[2] = m.r2.z * c;
}

extern "C" int bsps_heel(const BspsHydroIn* in, const BspsHeelIn* h, const BspsHeelParams* p, const float* water_h,
                         BspsWaterFn water, void* ctx, BspsHeelState* st, BspsHeelOut* o) {
    std::memset(o, 0, sizeof(*o));
    const uint32_t n = in->n_elem;
    if (n == 0 || n > BSPS_MAX_ELEM || in->disabled || !(in->dt >= 0.0f) || (!water_h && !water)) return 1;
    const M34 m = load34(in->body);
    const V3 v{in->v[0], in->v[1], in->v[2]}, w{in->w[0], in->w[1], in->w[2]};
    const bool sub = in->is_sub != 0;

    // ---- do cung lac cua luc noi game, mon nuoc, chieu cao than, muc lan (tu cac phan tu noi)
    // luc noi phan tu = coeff * depth * (mix depth/sspan + 1 - mix); tai mon nuoc can bang (depth = sspan)
    // d(luc)/d(depth) = coeff * (1 + mix); mix = 0.5 (tau), 0 (tau ngam). Canh tay don ngang = pos.x.
    const float dshape = sub ? 1.0f : 1.5f;
    float sEq = 0.0f, sumT = 0.0f, sumD = 0.0f, sumAbove = 0.0f, maxX = 0.0f;
    for (uint32_t i = 0; i < n; ++i) {
        const BspsElement& e = in->elem[i];
        const float x = e.pos[0];
        sEq = sEq + (e.coeff * dshape) * (x * x);
        sumT = sumT + (e.waterline - e.keel);
        sumD = sumD + (e.deck - e.keel);
        maxX = maxf(maxX, absf(x));
        if (sub) {
            const V3 wp = xform(m, V3{e.pos[0], e.pos[1], e.pos[2]});
            const float hw = water_h ? water_h[i] : water(ctx, wp.x, wp.z);
            sumAbove = sumAbove + (wp.y - hw);
        }
    }
    const float fn = (float)n;
    const float T = maxf(sumT / fn, 0.1f);
    const float D = maxf(sumD / fn, 0.2f);
    const float L = maxf(in->length, 1.0f);
    const float B = in->width > 0.1f ? in->width : maxf(2.0f * maxX, 0.2f);
    const float fsub = sub ? bsps_sub_fraction(sumAbove / fn, D) : 0.0f;

    // ---- trang thai: reset khi chua co, buoc nhay > 20 (1 s) hoac lui (doi man / tau moi o cung o nho)
    const uint32_t ht = bsps_heel_type(h->unit_type, in->is_sub, L, in->mass);
    bool reset = !st->valid || st->ht != ht;
    bool advance = true;
    if (!reset && h->step != 0xFFFFFFFFu) {
        const uint32_t gap = h->step - st->last_step;
        if (gap == 0) advance = false;              // goi lai trong cung buoc: khong tien bo loc
        else if (gap > 20u) reset = true;
    }
    const float r0y = clampf(m.r0.y, -0.999f, 0.999f);
    const float phiMeas = atan_det(r0y / std::sqrt(1.0f - r0y * r0y));

    // ---- dong hoc quay tro
    const BspsHeelType& ts = p->type[ht];
    const BspsHeelType& td = p->type[BSPS_HT_SSDIVE];
    const float V = dot(v, m.r2);                   // toc do toi
    const float r = dot(w, m.r1);                   // yaw rate (truc len)
    const float pr = dot(w, m.r2);                  // toc do lac (truc toi) = d(phi)/dt
    const float rud = clampf(absf(h->rudder), 0.0f, 1.0f);
    const float rl = maxf(lerpf(ts.r_l, td.r_l, fsub), 0.3f);
    float rAbs = absf(r);
    if (p->turn_limit) rAbs = minf(rAbs, (absf(V) * rud) / (rl * L));
    const float rs = r < 0.0f ? -rAbs : rAbs;
    if (reset) { st->r_prev = rs; st->rdot = 0.0f; }
    const float dt = in->dt;
    if (advance && !reset && dt > 0.0f) {
        const float raw = (rs - st->r_prev) / dt;
        st->rdot = st->rdot + (raw - st->rdot) * minf(1.0f, dt / 1.0f);   // loc 1 s
    }
    st->r_prev = rs;
    const float kv = clampf(1.0f - p->speed_loss * rud, 0.2f, 1.0f);
    const float aOut = ((kv * kv) * V) * rs;
    const float aIn = ((p->inward * 0.125f) * L) * st->rdot * (V < 0.0f ? -1.0f : 1.0f);
    const float a = aOut - aIn;

    // ---- goc on dinh muc tieu
    const float ratioS = ts.arm_b / maxf(ts.gm_b, 1e-3f);
    const float ratioD = td.arm_b / maxf(td.gm_b, 1e-3f);
    const float ratio = lerpf(ratioS, ratioD, fsub) * p->scale;
    const float cap = lerpf(ts.cap_deg, td.cap_deg, fsub) * (kPi / 180.0f);
    const float phiSs = clampf(atan_det((a / kG) * ratio), -cap, cap);

    // ---- chu ky lac: IMO T = 2 C B / sqrt(GM), C = 0.373 + 0.023 B/d - 0.043 L/100
    float tS = ts.t_roll;
    if (!(tS > 0.0f)) {
        const float gm = maxf(ts.gm_b * B, 0.05f);
        const float c = clampf(0.373f + 0.023f * clampf(B / T, 1.5f, 5.0f) - 0.043f * (L / 100.0f), 0.25f, 0.5f);
        tS = (2.0f * c * B) / std::sqrt(gm);
    }
    float tD = td.t_roll;
    if (!(tD > 0.0f)) tD = (0.8f * B) / std::sqrt(maxf(td.gm_b * B, 0.02f));
    const float tRoll = clampf(lerpf(tS, tD, fsub), 2.0f, 30.0f);
    const float wn = (2.0f * kPi) / tRoll;

    // ---- bo loc goc lenh (Euler nua an, on dinh voi dt 0.05 va T >= 2 s)
    if (reset) { st->phi_c = clampf(phiMeas, -cap, cap); st->phi_c_rate = 0.0f; }
    else if (advance && dt > 0.0f) {
        const float acc = (wn * wn) * (phiSs - st->phi_c) - ((2.0f * p->zeta_cmd) * wn) * st->phi_c_rate;
        st->phi_c_rate = st->phi_c_rate + acc * dt;
        st->phi_c = st->phi_c + st->phi_c_rate * dt;
        if (st->phi_c > cap) { st->phi_c = cap; if (st->phi_c_rate > 0.0f) st->phi_c_rate = 0.0f; }
        if (st->phi_c < -cap) { st->phi_c = -cap; if (st->phi_c_rate < 0.0f) st->phi_c_rate = 0.0f; }
    }

    // ---- mo-men quanh truc toi
    float I = 0.0f;
    if (h->inv_inertia[2] > 0.0f && heelFinite(h->inv_inertia[2])) I = 1.0f / h->inv_inertia[2];
    else I = (in->mass * (B * B + D * D)) / 12.0f;
    const float sFf = (1.0f - fsub) * sEq;
    const float sFb = (fsub * I) * (wn * wn) + p->fb * sFf;
    const float cD = (2.0f * p->zeta_body) * std::sqrt(maxf(sFf + sFb, 0.0f) * I);
    const float sinC = sin_det(st->phi_c);
    const float tq = (sFf * sinC + sFb * (sinC - r0y)) - cD * (pr - st->phi_c_rate);

    st->valid = 1;
    st->last_step = h->step;
    st->ht = ht;
    st->s_eq = sEq;
    st->t_roll = tRoll;
    o->phi_ss = phiSs; o->phi_c = st->phi_c; o->phi_meas = phiMeas;
    o->a_lat = a; o->f_sub = fsub; o->s_eq = sEq; o->ht = ht;
    if (!heelFinite(tq) || !heelFinite(st->phi_c)) {     // du lieu hong: khong ap, lan sau bat dau lai
        st->valid = 0;
        return 1;
    }
    o->torque[0] = m.r2.x * tq;
    o->torque[1] = m.r2.y * tq;
    o->torque[2] = m.r2.z * tq;
    return 0;
}
