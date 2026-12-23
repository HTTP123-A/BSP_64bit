#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <initializer_list>
#include "green_water.h"

using ships::sea::GreenWater;

int series(float length, float hs) {
    GreenWater water;
    int count = 0;
    for (int i = 0; i < 12000; ++i) {
        const float phase = i * 0.05f * 1.57079633f;
        const float amplitude = 1.0f + 0.65f * std::sin(i * 0.006f);
        const float deck = 0.35f + amplitude * std::cos(phase);
        const float vertical = -1.57079633f * amplitude * std::sin(phase) + 0.078f * std::cos(i * 0.006f) * std::cos(phase);
        const float wave = 0.45f * std::sin(phase);
        count += water.step(0.05f, hs, length, 15.43f, -1, deck, wave, vertical) > 0;
    }
    return count;
}

int main() {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    auto fires = [](float hs, float deck, float wave, float vertical, float heading = -1) {
        return GreenWater{}.step(0.1f, hs, 115, 15, heading, deck, wave, vertical) > 0;
    };
    if (!fires(3, 2, 3, -3)) return 1;
    if (fires(3, 2, 1, -3) || fires(3, 2, 2, -3)) return 2;
    if (fires(3, 2, 3, 1) || fires(3, 2, 3, 0)) return 3;
    for (float hs : {0.0f, 0.1f, 0.5f, 1.25f})
        if (fires(hs, 2, 3, -12)) return 4;
    GreenWater water;
    auto plunge = [&](float dt) { return water.step(dt, 3, 115, 15, -1, 2, 3, -3) > 0; };
    if (!plunge(1) || plunge(1) || plunge(20) || !plunge(1)) return 5;
    if (fires(3, 2, 3, -12, -0.1f)) return 6;
    const int dd = series(115, 3), bb = series(270, 3);
    const int stormDD = series(115, 5), stormBB = series(270, 5);
    std::printf("600 s Hs 3 DD %d BB %d, Hs 5 DD %d BB %d\n", dd, bb, stormDD, stormBB);
    return dd >= 10 && dd <= 30 && !bb && stormBB > 0 && stormDD > 2 * stormBB ? 0 : 7;
}
