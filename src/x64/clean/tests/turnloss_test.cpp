// turnloss_test.cpp : offline numbers of the speed loss in turns (x64\turnloss_rule.h) on the real engine law bsps_axial (0x92D300 port).
// Full ahead 20 s, full rudder until 180 deg of heading change, rudder to centre, 120 s more; then a steady full-rudder turn of 150 s.
// Steering as 0x92E8C0: rudder moves 0.5 /s, yaw rate moves toward YawRate(rudder) at 2 rad/s^2; YawRate = rudder * v / R0 (0x82ECB0 with a
// flat radius curve, R0 assumed per class: only the ratio on/off matters). Side speed 0 (the water forces damp it). dt = 1/30 s.
// Build (x64 cl of proto\env64.txt): cl /nologo /O2 /std:c++20 /EHsc /I..\x64 /I..\gen_src\modules\physics\include turnloss_test.cpp ..\gen_src\modules\physics\src\ship_motion.cpp
#include "turnloss_rule.h"
#include "bsp_ship.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

struct Cls { const char* name; float L, B, top, accel, retard, R0; uint32_t kind; };
struct Res { float v0, v5, v10, vmin, t90, t180, diam, rec90, rec99, steady, t90loss; };

static float Step1(const Cls& k, bool on, const turnloss::Tune& t, const turnloss::Ship& sh, float& f, float& vf, float& psi, float& w,
                   float& rud, float cmd, float& x, float& z, float dt) {
    rud += std::fmax(-0.5f * dt, std::fmin(0.5f * dt, cmd - rud));                 // rudder 0.5 /s
    const float want = rud * vf / k.R0, rmax = std::fabs(vf / k.R0);
    w += std::fmax(-2.0f * dt, std::fmin(2.0f * dt, want - w));                      // yaw accel 2 rad/s^2
    float target = k.top;
    if (on) {
        const float q = rmax > 1e-5f ? turnloss::Clamp(std::fabs(w) / rmax, 0, 1) : 0;
        f = turnloss::Step(f, sh, target >= t.floor && vf >= 0 ? q : 0.0f, 0, dt, t);
        target = turnloss::Target(target, f, t);
    }
    BspsAxialIn in{}; BspsAxialOut o;
    in.dt = dt; in.target = target; in.accel = k.accel; in.retard = k.retard;
    const float fx = std::sin(psi), fz = std::cos(psi);
    float b[12] = {fz, 0, -fx, 0, 1, 0, fx, 0, fz, 0, 0, 0};
    memcpy(in.body, b, 48);
    in.v[0] = fx * vf; in.v[2] = fz * vf;
    bsps_axial(&in, &o);
    vf = o.v[0] * fx + o.v[2] * fz;
    psi += w * dt; x += std::sin(psi) * vf * dt; z += std::cos(psi) * vf * dt;
    return target;
}

static Res Run(const Cls& k, bool on, float cmd) {
    turnloss::Tune t; const turnloss::Ship sh = turnloss::ShipOf(k.L, k.B, k.top, k.kind, t);
    const float dt = 1.0f / 30;
    Res r{}; float f = 1, vf = k.top, psi = 0, w = 0, rud = 0, x = 0, z = 0;
    for (int i = 0; i < 600; ++i) Step1(k, on, t, sh, f, vf, psi, w, rud, 0, x, z, dt);
    r.v0 = vf; r.vmin = vf;
    const float x0 = x; float xmax = 0, tt = 0;
    while (std::fabs(psi) < 3.14159265f && tt < 600) {                                  // turn until 180 deg
        Step1(k, on, t, sh, f, vf, psi, w, rud, cmd, x, z, dt); tt += dt;
        if (std::fabs(tt - 5) < dt / 2) r.v5 = vf;
        if (std::fabs(tt - 10) < dt / 2) r.v10 = vf;
        if (!r.t90 && std::fabs(psi) >= 1.5707963f) r.t90 = tt;
        r.vmin = std::fmin(r.vmin, vf); xmax = std::fmax(xmax, std::fabs(x - x0));
    }
    r.t180 = tt; r.diam = xmax;                                                          // tactical diameter: side offset at 180 deg
    tt = 0;
    while (tt < 300 && !(r.rec99 && r.rec90)) {
        Step1(k, on, t, sh, f, vf, psi, w, rud, 0, x, z, dt); tt += dt;
        r.vmin = std::fmin(r.vmin, vf);
        if (!r.rec90 && vf >= 0.90f * r.v0 && tt > 1) r.rec90 = tt;
        if (!r.rec99 && vf >= 0.99f * r.v0 && tt > 1) r.rec99 = tt;
    }
    // steady turn: 150 s of the same rudder from a straight run; time to 90 % of the speed loss
    f = 1; vf = k.top; psi = 0; w = 0; rud = 0;
    float vs[4500]; for (int i = 0; i < 4500; ++i) { Step1(k, on, t, sh, f, vf, psi, w, rud, cmd, x, z, dt); vs[i] = vf; }
    r.steady = vf;
    const float lim = k.top - 0.9f * (k.top - vf);
    for (int i = 0; i < 4500; ++i) if (vs[i] <= lim) { r.t90loss = (i + 1) * dt; break; }
    return r;
}

int main() {
    const Cls cls[] = {{"Fletcher 1943 (DD)", 110, 10, 18.78f, 3, 2, 350, turnloss::kDD},
                       {"Cleveland 1945 (CL)", 180, 16, 16.72f, 3, 2, 550, turnloss::kCruiser},
                       {"Iowa 1944 (BB)", 220, 33, 16.98f, 1.5f, 1, 750, turnloss::kBB},
                       {"Elco PT (PT, x0.4)", 24, 4, 25.72f, 4, 4, 120, turnloss::kPT}};
    const float kn = 1.943844f;
    int bad = 0;
    for (const Cls& k : cls) {
        const turnloss::Ship sh = turnloss::ShipOf(k.L, k.B, k.top, k.kind, turnloss::Tune{});
        printf("%s: c %.3f tau_in %.1f s tau_out %.1f s\n", k.name, sh.c, sh.tau_in, sh.tau_out);
        for (float cmd : {1.0f, 0.5f}) {
            const Res a = Run(k, false, cmd), b = Run(k, true, cmd);
            printf("  rudder %.1f       %8s %8s\n", cmd, "off", "on");
            printf("    V0 kn          %8.1f %8.1f\n", a.v0 * kn, b.v0 * kn);
            printf("    v @5s kn       %8.1f %8.1f\n", a.v5 * kn, b.v5 * kn);
            printf("    v @10s kn      %8.1f %8.1f\n", a.v10 * kn, b.v10 * kn);
            printf("    v min kn       %8.1f %8.1f\n", a.vmin * kn, b.vmin * kn);
            printf("    t 90/180 s     %4.1f/%4.1f %4.1f/%4.1f\n", a.t90, a.t180, b.t90, b.t180);
            printf("    diameter m     %8.0f %8.0f  (%+.1f %%)\n", a.diam, b.diam, 100 * (b.diam / a.diam - 1));
            printf("    recover 90/99%% s %4.1f/%4.1f %4.1f/%4.1f\n", a.rec90, a.rec99, b.rec90, b.rec99);
            printf("    steady turn    %8.3f %8.3f  x V0 (%.1f kn), 90 %% of the loss after %.1f s\n", a.steady / a.v0, b.steady / b.v0, b.steady * kn, b.t90loss);
            if (std::fabs(a.v0 - k.top) > 1e-3f || std::fabs(b.v0 - a.v0) > 1e-6f) { printf("    FAIL: straight speed changed\n"); ++bad; }
            if (std::fabs(b.diam / a.diam - 1) > 0.10f) { printf("    FAIL: diameter off by more than 10 %%\n"); ++bad; }
            if (b.vmin < 3.0f) { printf("    FAIL: below 3 m/s\n"); ++bad; }
        }
    }
    // the switch off: target passes unchanged; f = 1 gives back the same float
    for (float tg : {0.0f, 2.9f, 3.0f, 16.98f, -5.0f}) if (turnloss::Target(tg, 1.0f, turnloss::Tune{}) != tg) { printf("FAIL: Target(f=1) %g\n", tg); ++bad; }
    printf(bad ? "%d FAILED\n" : "all checks passed\n", bad);
    return bad != 0;
}
