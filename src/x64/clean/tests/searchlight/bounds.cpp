#include "../night_keys.h"

static void cases() {
    Settings s;
    s.searchlights = true;
    const bool alive = false, dead = true;
    const float origin[3]{}, forward[3]{0, 1, 2};
    float aim[3]{};
    check("O needs a live player", [&](bool bad) {
        return keys(s, bad ? 269 : 270, &alive).beam && !keys(s, 270, nullptr).beam &&
               !keys(s, 270, &dead).beam && !keys({}, 270, &alive).beam;
    });
    check("O toggle and daylight reset", [&](bool bad) {
        PlayerLamp p;
        auto tap = [&](float t, bool night) { return playerLamp(s, p, true, night, t, origin, nullptr, forward, aim); };
        return tap(0, true) && !tap(.6f, true) && tap(2, true) && !tap(2.5f, bad) && !p.on && !p.signalUntil;
    });
    check("double tap strictly under 600 ms", [&](bool bad) {
        PlayerLamp p;
        return playerLamp(s, p, true, true, 0, origin, nullptr, forward, aim) &&
               playerLamp(s, p, true, true, bad ? .6f : .599f, origin, nullptr, forward, aim) &&
               p.on && nearValue(p.signalUntil, 6.599f) && nearValue(p.lastPress, .599f);
    });
    check("Morse quarter seconds and repeat", [](bool bad) {
        const char pattern[] = "1011100010111000000";
        for (int i = 0; i < 38; ++i)
            if (morseLevel(2 + i * (bad ? .5f : .25f), 2) != float(pattern[i % 19] - '0')) return false;
        return morseLevel(2.249f, 2) == 1 && morseLevel(1, 2) == 1;
    });
    check("selected range and fallback metres", [&](bool bad) {
        PlayerLamp p{true};
        float target[] = {3120.f, 0.f, 0.f};
        auto point = [&](const float* f) { return playerLamp(s, p, false, true, 1, origin, target, f, aim); };
        if (!point(forward) || aim[0] != 3120) return false;
        target[0] = bad ? 3119.f : 3121.f;
        if (!point(forward) || aim[2] != 1800 || !nearValue(aim[1], -21.6f)) return false;
        target[0] = missing;
        return !point(origin) && point(forward) && aim[2] == 1800;
    });
    check("beam pool and expiry", [&](bool bad) {
        Sky sky;
        for (uintptr_t i = 1; i <= 16; ++i) if (!holdBeam(sky, i, 0, origin, forward, 0)) return false;
        if (holdBeam(sky, 17, 0, origin, forward, 0) || !beamUser(sky, 16, 2.49f)) return false;
        sweep(s, sky, bad ? 2.49f : 2.5f);
        return holdBeam(sky, 17, 0, origin, forward, 3);
    });
    check("signal suppresses illumination for six seconds", [&](bool bad) {
        PlayerLamp p;
        if (!playerLamp(s, p, true, true, 1, origin, nullptr, forward, aim) ||
            !playerLamp(s, p, true, true, 1.5f, origin, nullptr, forward, aim)) return false;
        Sky sky;
        if (!holdBeam(sky, 1, 0, origin, aim, 7)) return false;
        sky.beams[0].signalUntil = bad ? p.lastPress : p.signalUntil;
        Light light{};
        return litAt(s, sky, 0, 0, 100, 7.49f) == 0 && litAt(s, sky, 0, 0, 100, 7.5f) == 1 &&
               lightsFor(s, sky, 7.5f, origin, 1, &light) == 1 && light.kind == 1 && light.length == 2340;
    });
}
