#include "../night_keys.h"
#include "shot.inc"
struct Flight {
    Shot flight[kMost]{};
    int inFlight = 0, requests = 0, dayRefused = 0;
};
static void launch(Flight& st, const Settings& s, bool wantShell, bool night, const float* forward) {
    const float px = 10, pz = 20, now = 1;
    const int side = kJapan;
#include "launch.inc"
}
static int burst(Flight& st, const Settings& s, Sky& k, float now) {
    struct Fx { int row; float x, y, z; } fx[kMost]{};
    int nfx = 0;
#include "burst.inc"
    return nfx;
}
static void cases() {
    Settings s;
    s.starShells = true;
    const bool alive = false, dead = true;
    const float f[] = {3, 0, 4};
    check("L only, live player", [&](bool bad) {
        return keys(s, bad ? 270 : 269, &alive).shell && !keys({}, 269, &alive).shell &&
               !keys(s, 269, nullptr).shell && !keys(s, 269, &dead).shell;
    });
    check("night and flight capacity", [&](bool bad) {
        Flight st;
        launch(st, s, true, bad, f);
        const float invalid[] = {missing, 0, 0};
        launch(st, s, true, true, invalid);
        if (st.inFlight || st.dayRefused != 1) return false;
        for (int i = 0; i < 17; ++i) launch(st, s, true, true, f);
        return st.inFlight == 16 && st.flight[15].side == kJapan;
    });
    check("3150 m flight, 800 m/s and 250 m beyond", [&](bool bad) {
        Flight st;
        Sky sky;
        launch(st, s, keys(s, 269, &alive).shell, true, f);
        return st.inFlight == 1 && !burst(st, s, sky, 6.9374f) &&
               burst(st, s, sky, bad ? 6.f : 6.9375f) == 1 && !st.inFlight &&
               sky.flares[0].x == 2050 && sky.flares[0].z == 2740 && sky.flares[0].burstY == 380;
    });
    check("fall, fade, burnout", [&](bool bad) {
        Sky sky;
        addFlare(s, sky, 0, 0, 0, 1);
        const auto& a = sky.flares[0];
        float y;
        return !flareLight(s, a, 0, &y) && nearValue(flareLight(s, a, 1.3f, &y), .5f) &&
               flareLight(s, a, 57, &y) == .5f && y == 100 && !flareLight(s, a, bad ? 60.f : 61.f, &y);
    });
    check("oldest recycled, renderer cap", [&](bool bad) {
        Sky sky;
        Settings cfg = s;
        cfg.maxFlares = -1;
        if (flareCap(cfg) != 1) return false;
        cfg.maxFlares = bad ? 15 : 17;
        for (int i = 0; i < 16; ++i) if (addFlare(cfg, sky, float(i), 0, 0, float(i)) != i) return false;
        Light out[16]{};
        return addFlare(cfg, sky, 20, 0, 0, 16) == 0 && sky.recycled == 1 &&
               lightsFor(cfg, sky, 17, f, 0, nullptr) == 0 && lightsFor(cfg, sky, 17, f, 16, out) == 8;
    });
    check("side cooldown in seconds and sea cutoff", [&](bool bad) {
        Flare a{};
        a.live = true;
        a.burn = 60;
        a.burstY = 55;
        float y;
        return !mayFire(s, true, kJapan, 29.99f, 0) && mayFire(s, true, kJapan, 30, 0) &&
               !mayFire(s, true, kAllies, 44.99f, 0) && mayFire(s, true, kAllies, 45, 0) &&
               flareLight(s, a, 10, &y) == 1 && y == 5 && !flareLight(s, a, bad ? 10.f : 10.01f, &y);
    });
}
