// night_light_test.cpp - own/fx/night_light.h ([night] of bsp_ultra.ini): star shells only at night, the flare's light rises, holds, falls off
// and ends after its burn time, the sky cap recycles the oldest, a searchlight user is seen farther (never past the day range), the renderer
// gets the nearest light_count lights. No game. Built and run by night_light.py: as it is (must pass), then once per plant
// /DNIGHT_LIGHT_PLANT=1..10 (each must fail): 1 day shells, 2 no burn out, 3 no user penalty, 4 no light cap, 5 no flare cap,
// 6 key dead, 7 no follow, 8 AA everywhere, 9 cone ignored, 10 Morse steady.
#include "../../own/fx/night_light.h"
#include <cstdio>

namespace {
using namespace night_light;
int failures = 0;
void expect(bool ok, const char* what, double a = 0, double b = 0) {
    if (!ok) { ++failures; std::printf("FAIL %s (%g, %g)\n", what, a, b); }
}
Settings on() { Settings s; s.starShells = true; s.searchlights = true; return s; }

void starShellsOnlyAtNight() {
    const Settings s = on();
    expect(!mayFire(s, false, kJapan, 100.0f, -1e9f), "no star shell by day (IJN)");
    expect(!mayFire(s, false, kAllies, 100.0f, -1e9f), "no star shell by day (USN)");
    expect(mayFire(s, true, kJapan, 100.0f, -1e9f), "a star shell at night");
    expect(!mayFire(s, true, kJapan, 100.0f, 90.0f), "IJN cooldown holds", s.coolIjnS);
    expect(mayFire(s, true, kJapan, 100.0f, 100.0f - s.coolIjnS - 0.1f), "IJN cooldown over");
    expect(!mayFire(s, true, kAllies, 100.0f, 100.0f - s.coolIjnS - 0.1f), "USN waits longer than the IJN", s.coolUsnS);
    Settings off = s; off.starShells = false;
    expect(!mayFire(off, true, kJapan, 100.0f, -1e9f), "key off: never");
    expect(mayNotLight(false) && !mayNotLight(true), "a ship under hold fire lights nothing, another one may");
    float bx, bz; burstPlace(s, 0, 0, 0, 1000, &bx, &bz);
    expect(bx == 0.0f && bz > 1000.0f + s.beyondM - 1.0f, "the burst is beyond the target", bx, bz);
}

void flareBurnsOut() {
    const Settings s = on();
    Sky k;
    const int at = addFlare(s, k, 0, 0, kJapan, 10.0f);
    expect(at >= 0, "a flare is added");
    float y = 0;
    const float l0 = flareLight(s, k.flares[at], 10.1f, &y);
    expect(l0 > 0.0f && l0 < 0.5f, "ignition: light rises", l0);
    const float l1 = flareLight(s, k.flares[at], 10.0f + 20.0f, &y);
    expect(l1 > 0.99f, "full light mid-burn", l1);
    expect(y < s.burstAltM && y > s.burstAltM - 20.0f * s.fallMs - 1.0f, "it falls", y);
    const float l2 = flareLight(s, k.flares[at], 10.0f + s.burnS - 2.0f, &y);
    expect(l2 > 0.0f && l2 < 0.5f, "fading in the last seconds", l2);
    const float l3 = flareLight(s, k.flares[at], 10.0f + s.burnS + 0.5f, &y);
    expect(l3 == 0.0f, "no light after the burn time", l3);
    sweep(s, k, 10.0f + s.burnS + 1.0f);
    expect(liveFlares(k) == 0, "the slot is free after the burn", liveFlares(k));
    // light falls off with distance from the flare, nothing beyond the radius
    Sky k2; addFlare(s, k2, 0, 0, kJapan, 0.0f);
    const float now = 20.0f; float fy; flareLight(s, k2.flares[0], now, &fy);
    const float close = litAt(s, k2, 0, fy - 100.0f, 0, now), half = litAt(s, k2, 0, fy - 600.0f, 0, now), outside = litAt(s, k2, s.radiusM + 50.0f, fy, 0, now);
    expect(close > half && half > 0.0f, "light falls off", close, half);
    expect(outside == 0.0f, "nothing beyond the radius", outside);
    // a new mission (clock back) clears the sky
    Sky k3; addFlare(s, k3, 0, 0, kJapan, 500.0f); sweep(s, k3, 500.0f); sweep(s, k3, 3.0f);
    expect(liveFlares(k3) == 0, "a clock jump back clears the flares", liveFlares(k3));
}

void flareCap() {
    Settings s = on(); s.maxFlares = 4;
    Sky k;
    for (int i = 0; i < 6; ++i) addFlare(s, k, float(i * 10), 0, kJapan, 1.0f + i);
    expect(liveFlares(k) == 4, "at most max_flares in the air", liveFlares(k), s.maxFlares);
    expect(k.recycled == 2, "the oldest are recycled", k.recycled);
    bool oldestGone = true;
    for (const Flare& f : k.flares) if (f.live && f.start < 2.5f) oldestGone = false;
    expect(oldestGone, "the two oldest went");
}

void searchlights() {
    const Settings s = on();
    Sky k;
    const uintptr_t user = 0x1000, other = 0x2000;
    const float lamp[3] = {0, 22, 0}, target[3] = {0, 8, 1500};
    expect(holdBeam(k, user, kJapan, lamp, target, 5.0f), "a beam goes on");
    expect(beamUser(k, user, 6.0f), "its ship is a light user");
    expect(!beamUser(k, other, 6.0f), "another ship is not");
    expect(litAt(s, k, 0, 8, 1500, 6.0f) == 1.0f, "the target in the beam is lit");
    expect(litAt(s, k, 600, 8, 1500, 6.0f) == 0.0f, "beside the beam is dark");
    // the penalty: by night (factor 0.3) the user is seen up to user_bonus x farther, capped at the day range
    const float night = 0.3f;
    const float b = visionBonus(s, night, 0.0f, true);
    expect(b > 2.9f && b * night <= 1.0001f, "a light user is seen from far, never past the day range", b);
    const float none = visionBonus(s, night, 0.0f, false);
    expect(none == 1.0f, "no light: no change", none);
    const float lit = visionBonus(s, night, 1.0f, false);
    expect(lit > 2.0f, "a lit target is seen farther", lit);
    expect(visionBonus(s, 1.0f, 1.0f, true) == 1.0f, "by day nothing changes");
    expect(visionBonus(s, 0.5f, 0.0f, true) * 0.5f <= 1.0001f, "cap at the day range", visionBonus(s, 0.5f, 0.0f, true));
    sweep(s, k, 5.0f + kBeamHold + 0.1f);
    expect(!beamUser(k, user, 5.0f + kBeamHold + 0.1f), "a beam not asked again goes out");
}

void lightCap() {
    Settings s = on(); s.maxFlares = kMost;
    Sky k;
    for (int i = 0; i < 12; ++i) addFlare(s, k, float(i) * 1000.0f, 0, kJapan, 0.0f);
    const float lamp[3] = {0, 22, 0}, target[3] = {0, 8, 1000};
    holdBeam(k, 0x10, kJapan, lamp, target, 5.0f);
    Light out[2 * kMost];
    const float eye[3] = {0, 50, 0};
    const int n = lightsFor(s, k, 5.0f, eye, 4, out);
    expect(n == 4, "light_count caps the lights sent", n);
    bool nearest = true;
    for (int i = 0; i < n; ++i) if (out[i].kind == 0 && out[i].x > 3000.0f) nearest = false;
    expect(nearest, "the nearest go first");
    const int m = lightsFor(s, k, 5.0f, eye, 100, out);
    expect(m <= kMostLights, "never more than the renderer takes", m, kMostLights);
}

void playerLampKeys() {
    const Settings s = on();
    PlayerLamp p;
    const float lamp[3] = {0, 22, 0}, fwd[3] = {0, 0, 1}, sel[3] = {800, 10, 600};
    float aim[3];
    expect(!playerLamp(s, p, false, true, 1.0f, lamp, nullptr, fwd, aim), "off until the key");
    expect(playerLamp(s, p, true, true, 2.0f, lamp, nullptr, fwd, aim), "the key switches it on");
    expect(aim[2] > 1000.0f && aim[0] == 0.0f, "no selection: along the camera", aim[0], aim[2]);
    expect(playerLamp(s, p, false, true, 3.0f, lamp, sel, fwd, aim), "stays on");
    expect(aim[0] == sel[0] && aim[2] == sel[2], "the beam follows the selected unit", aim[0], aim[2]);
    const float plane[3] = {300, 900, 900};
    playerLamp(s, p, false, true, 3.5f, lamp, plane, fwd, aim);
    expect(aim[1] == plane[1], "the beam rises to a selected plane", aim[1]);
    expect(!playerLamp(s, p, true, true, 5.0f, lamp, nullptr, fwd, aim), "the key switches it off");
    playerLamp(s, p, true, true, 6.0f, lamp, nullptr, fwd, aim);
    playerLamp(s, p, true, true, 6.2f, lamp, nullptr, fwd, aim);
    expect(p.on && p.signalUntil > 6.2f, "a double press flashes Morse", p.signalUntil);
    expect(!playerLamp(s, p, false, false, 7.0f, lamp, nullptr, fwd, aim), "out by day");
}

void coneAndAa() {
    const Settings s = on();
    Sky k;
    const float lamp[3] = {0, 22, 0}, target[3] = {0, 700, 1500};      // a beam raised at a plane
    holdBeam(k, 0x30, kJapan, lamp, target, 1.0f);
    expect(aaScatterAt(s, k, 0, 700, 1500, 2.0f) == s.aaLitScatter, "AA bonus for the plane in the beam", aaScatterAt(s, k, 0, 700, 1500, 2.0f));
    expect(aaScatterAt(s, k, 900, 700, 1500, 2.0f) == 1.0f, "no AA bonus beside the beam");
    expect(litAt(s, k, 0, 700, 1500, 2.0f) == 1.0f, "inside the cone: lit (seen farther)");
    expect(litAt(s, k, 500, 300, 1200, 2.0f) == 0.0f, "outside the cone: not lit");
    const float b = visionBonus(s, 0.3f, litAt(s, k, 500, 300, 1200, 2.0f), false);
    expect(b == 1.0f, "no detection bonus outside the cone", b);
    expect(beamUser(k, 0x30, 2.0f) && visionBonus(s, 0.3f, 0.0f, true) > 1.0f, "the light user is seen farther while on");
    Settings off = s; off.searchlights = false;
    expect(aaScatterAt(off, k, 0, 700, 1500, 2.0f) == 1.0f, "key off: no AA bonus");
}
void morseFlashes() {
    const Settings s = on();
    Sky k;
    const float lamp[3] = {0, 22, 0}, target[3] = {0, 8, 1000}, eye[3] = {0, 50, 0};
    holdBeam(k, 0x40, kJapan, lamp, target, 10.0f);
    k.beams[0].signalUntil = 10.0f + s.signalS;
    int light = 0, dark = 0; Light out[kMostLights];
    for (float t = 10.05f; t < 12.0f; t += 0.25f) (lightsFor(s, k, t, eye, 8, out) ? light : dark)++;
    expect(light > 0 && dark > 0, "a Morse lamp flashes: light and dark", light, dark);
    expect(lightsFor(s, k, 10.05f, eye, 8, out) == 1, "the signal starts with a flash");
}
}  // namespace

int main() {
    morseFlashes();
    playerLampKeys();
    coneAndAa();
    starShellsOnlyAtNight();
    flareBurnsOut();
    flareCap();
    searchlights();
    lightCap();
    std::printf("night_light: %s (%d failures)\n", failures ? "FAIL" : "ok", failures);
    return failures ? 1 : 0;
}
