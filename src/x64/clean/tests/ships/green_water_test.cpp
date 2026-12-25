// green_water_test.cpp - ships::sea::GreenWater and bowWaveOf without a game (tools/sea/check_green_water.py builds and runs it, and its planted faults).
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif
#include <cstdio>
#include <initializer_list>
#include "green_water.h"

using namespace ships::sea;

struct Hull { const char* name; float length, beam, mass, deck, speed, motion; };   // mass in t; motion: how far the stem goes up and down (sd, m, at Hs 4.5 m)
// numbers of the flights BOW_T0 / T1 (IJN23, Hs 4.5 m, head sea): the deck at the stem above the still water, its movement, the speed
constexpr Hull kFubuki{"Fubuki", 118, 10.4f, 2000, 3.2f, 19.2f, 1.05f}, kCruiser{"cruiser", 162, 15, 7000, 4.3f, 17.8f, 0.73f}, kYamato{"Yamato", 262, 36.9f, 70000, 7.5f, 12.6f, 0.54f};

// waves over the bow in 600 s: a sea of 12 sines (sd = Hs / 4, met every 3 .. 8 s), the stem moves on its own in the same band
int series(const Hull& ship, float hs, float speed, float headingCos = -1.0f) {
    GreenWater water;
    int count = 0;
    for (int i = 0; i < 12000; ++i) {
        const float t = i * 0.05f;
        float wave = 0, stem = 0;
        for (int k = 0; k < 12; ++k) {
            const float w = 0.8f + 0.11f * k;
            wave += std::sin(w * t + 2.4f * k * k); stem += std::sin((w + 0.013f) * t + 1.7f * k * k + 1.0f);
        }
        const float sd = hs / 4 / std::sqrt(6.0f);
        count += water.step(0.05f, hs, speed, headingCos, wave * sd + bowWaveOf(speed, ship.length, ship.beam, ship.mass) - ship.deck - stem * ship.motion * hs / 4.5f / std::sqrt(6.0f)) > 0;
    }
    return count;
}

int main() {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#endif
    // the water rises from 1 m below the deck to `over` in 0.1 s
    auto fires = [](float over, float hs = 3, float speed = 15, float headingCos = -1, float before = -1) {
        GreenWater water;
        water.step(0.1f, hs, speed, headingCos, before);
        return water.step(0.1f, hs, speed, headingCos, over) > 0;
    };
    if (!fires(0.3f)) return 1;
    if (fires(-0.3f) || fires(0.0f)) return 2;                              // the crest stays below the deck
    if (fires(0.6f, 3, 15, -1, 0.3f)) return 3;                              // it was over already: one start a wave
    if (GreenWater{}.step(0.1f, 3, 15, -1, 0.5f) > 0) return 3;              // a new ship with its deck under water
    for (float hs : {0.0f, 0.5f, 1.25f}) if (fires(0.5f, hs)) return 4;      // a calm sea
    for (float speed : {-5.0f, 0.0f, 3.0f}) if (fires(0.5f, 3, speed)) return 5;   // at rest, astern
    if (fires(0.5f, 3, 15, -0.1f) || fires(0.5f, 3, 15, 1)) return 6;        // a sea from abeam, from astern
    GreenWater water;
    auto wave = [&](float seconds) { water.step(seconds, 3, 15, -1, -1); return water.step(0.05f, 3, 15, -1, 0.3f) > 0; };
    if (!wave(1) || wave(1) || !wave(3)) return 7;                           // the water of one wave runs off first
    GreenWater soft, hard;
    soft.step(1, 3, 15, -1, -0.02f); hard.step(1, 3, 15, -1, -0.2f);
    if (!(soft.step(0.05f, 3, 15, -1, 0.02f) < hard.step(0.05f, 3, 15, -1, 0.2f))) return 8;
    GreenWater broken;
    broken.step(0.1f, 3, 15, -1, -1);
    if (broken.step(0.1f, 3, 15, -1, std::nanf("")) > 0) return 9;
    // the ship's own wave: 0 at rest, higher with speed, that of bsp_r4host_wake.inl prepShip
    const auto own = [](const Hull& s, float speed) { return bowWaveOf(speed, s.length, s.beam, s.mass); };
    if (own(kFubuki, 0) != 0 || own(kFubuki, -4) != 0 || !(own(kFubuki, 8) < own(kFubuki, 15)) || own(kFubuki, 19.2f) < 0.8f || own(kFubuki, 19.2f) > 2.5f || own(kYamato, 12.6f) > 3) return 10;
    int n[8], i = 0;
    for (const Hull& s : {kFubuki, kCruiser, kYamato}) for (float hs : {1.0f, 4.5f}) n[i++] = series(s, hs, s.speed);
    n[6] = series(kFubuki, 4.5f, 0); n[7] = series(kFubuki, 1.9f, kFubuki.speed);
    std::printf("in 600 s, Hs 1.0 / 4.5 m: Fubuki %d / %d, cruiser %d / %d, Yamato %d / %d; Fubuki at rest %d, at Hs 1.9 m %d; own wave Fubuki %.2f m, Yamato %.2f m\n",
                n[0], n[1], n[2], n[3], n[4], n[5], n[6], n[7], own(kFubuki, kFubuki.speed), own(kYamato, kYamato.speed));
    const bool isLikely = !n[0] && !n[2] && !n[4] && !n[6] && n[1] >= 30 && n[1] <= 100 && n[3] < n[1] && n[5] <= 6 && n[7] <= n[1] / 6;
    return isLikely ? 0 : 11;
}
