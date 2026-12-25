// weather_fx_test.cpp - offline check of V4 rain and lightning (renderer/src/host_dx11/weather_fx_packet.h, weather_fx_logic.h). Run by run.py.
// Each check runs on the real code and on a planted fault; the plant must be caught (a check that cannot fail checks nothing).
//   1 rain rings 0 when dry           plant: rain forced on (always on)             -> CAUGHT
//   2 a flash decays to 0 within 0.5 s plant: no decay (level stays at the peak)     -> CAUGHT
//   3 thunder delay = d / 343 m/s +-10 % plant: no delay (sound speed ~infinite)     -> CAUGHT
//   4 cost within budget              plant: rings over the whole screen, 12 layers  -> CAUGHT
//   5 a flash leaves a bright sky its clouds, a dark one gets all of it    plant: the same gain for every picture (before 25.12) -> CAUGHT
#include "renderer/src/host_dx11/weather_fx_logic.h"
#include <cstdio>
#include <functional>
#include <limits>
using namespace weatherfx;

static int g_fail;
static void say(bool ok, const char* what) { std::printf("%s %s\n", ok ? "ok  " : "FAIL", what); if (!ok) ++g_fail; }

// ---- 1: dry = no ring term, at every key setting; raining = rings with the layers of the key
using SeaFn = std::function<bool(const Packet&, bool, const Keys&, float, RainCb&)>;
static bool ringsZeroWhenDry(const SeaFn& sea) {
    for (int rings = 0; rings <= 3; rings++) for (int s = 0; s <= 1; s++) for (float r : {0.f, -0.1f, std::numeric_limits<float>::quiet_NaN()}) {
        Packet p{}; p.version = 1; p.rain = r; RainCb cb; const bool any = sea(p, true, Keys{rings, s, 2, 120}, 12.f, cb);
        if (any || cb.rain[0] != 0.f || cb.rain[1] != 0.f || cb.sea[0] != 0.f || cb.sea[1] != 0.f) return false;
    }
    Packet p{}; p.version = 1; p.rain = 0.8f; RainCb cb;                    // stale packet (mission over): dry too
    if (sea(p, false, Keys{3, 1, 2, 120}, 1.f, cb) || cb.rain[0] != 0.f) return false;
    return true;
}
static bool ringsWhenRaining(const SeaFn& sea) {
    for (int rings = 1; rings <= 3; rings++) {
        Packet p{}; p.version = 1; p.rain = 0.6f; RainCb cb;
        if (!sea(p, true, Keys{rings, 1, 2, 120}, 3.f, cb) || cb.rain[0] != 0.6f || cb.rain[1] != (float)rings || cb.rain[2] != kRingDistance[rings]) return false;
    }
    return true;
}
// ---- 2: the flash as ring.cpp sends it, frame by frame at 60 and 30 fps
static float lastLitAge(const std::function<float(float, float)>& level, float dt) {
    float age = 0.f, last = 0.f;
    for (int i = 0; i < 300; i++, age += dt) if (level(1.f, age) > 0.f) last = age;
    return last;
}
// ---- 3: when the thunder of a flash `metres` away comes, stepping the storm at dt
static float thunderAfter(float metres, float speed, float dt) {
    ThunderQueue<int> q; q.speed = speed; int owner = 0, s = 0;
    q.push(&owner, metres, 7);
    for (int i = 0; i < 2000; i++) if (q.due(&owner, dt, &s)) return (i + 1) * dt;
    return -1.f;
}

// ---- 5: levels of a picture (0 .. 1) through a tone curve 1 - exp(-x), lifted by a full flash: `bright` = what the flash meter reads there
using GainFn = std::function<FlashGain(const Packet&, float)>;
static float lifted(float level, float gain) { return 1.f - std::pow(1.f - level, gain); }
static const char* flashFault(const GainFn& gains) {
    Packet p{}; p.version = 1;
    for (float bright : {0.15f, 0.4f, 0.6f, 0.8f, 0.9f, 0.96f, 0.99f, -1.f}) {
        const float b = bright < 0.f ? kUnknownBright : bright; float before = 1.f;
        for (int i = 1; i <= 20; i++) {
            p.flash = i / 20.f; const FlashGain g = gains(p, bright); const float all = g.exposure * g.sky;
            if (!(g.exposure >= 1.f && g.sky >= 1.f && all >= before)) return "a stronger flash is not brighter";
            if (g.sea < 0.f || g.sea > 1.f) return "the sea's share is none";
            before = all;
        }
        if (before < 1.12f) return "a full flash is not seen";
        if (b < 0.95f && lifted(b, before) > kWhiteEdge + 0.001f) return "the bright part of the sky burns out";
        if (b < 0.95f && lifted(b, before) - lifted(0.7f * b, before) < 0.4f * 0.3f * b) return "the clouds lose their shape";
        if (b < 0.2f && before < 4.5f) return "a dark sky hardly lights up";
    }
    return nullptr;
}

int main() {
    // 1
    const SeaFn real = [](const Packet& p, bool f, const Keys& k, float t, RainCb& c) { return seaConstants(p, f, k, t, 0.5f, c); };
    const SeaFn alwaysOn = [](const Packet& p, bool f, const Keys& k, float t, RainCb& c) { Packet q = p; q.rain = 1.f; return seaConstants(q, true, k, t, 0.5f, c); };
    say(ringsZeroWhenDry(real) && ringsWhenRaining(real), "1 rain rings: 0 when dry or stale (every key), on with the key's layers when it rains");
    say(!ringsZeroWhenDry(alwaysOn), "1 plant 'rings always on' CAUGHT");
    // 2
    const auto realLevel = [](float peak, float age) { return flashLevel(peak, age); };
    const auto noDecay = [](float peak, float) { return peak; };
    const float l60 = lastLitAge(realLevel, 1.f / 60.f), l30 = lastLitAge(realLevel, 1.f / 30.f);
    const bool monotone = [&] { float prev = 2.f; for (float a = 0.f; a < 0.6f; a += 0.005f) { const float v = flashLevel(1.f, a); if (v > prev) return false; prev = v; } return true; }();
    std::printf("     flash: level 1.00 at 0 s, %.2f at 0.1 s, %.3f at 0.3 s, last lit frame %.3f s (60 fps) / %.3f s (30 fps)\n", flashLevel(1.f, 0.1f), flashLevel(1.f, 0.3f), l60, l30);
    say(flashLevel(1.f, 0.f) == 1.f && l60 < 0.5f && l30 < 0.5f && flashLevel(1.f, 0.5f) == 0.f && monotone, "2 flash: decays to 0 within 0.5 s, never rises");
    say(!(lastLitAge(noDecay, 1.f / 60.f) < 0.5f), "2 plant 'flash does not decay' CAUGHT");
    Keys k; Packet lit{}; lit.version = 1; lit.flash = 1.f; lit.dirX = 0.f; lit.dirY = 0.3f; lit.dirZ = 1.f; Packet dark = lit; dark.flash = 0.f;
    say(exposureGain(dark, true, k) == 1.f && skyGain(dark, true, k) == 1.f && exposureGain(lit, true, k) > 1.5f && exposureGain(lit, false, k) == 1.f &&
        exposureGain(lit, true, Keys{2, 1, 0, 120}) == 1.f && skyGain(lit, true, Keys{2, 1, 1, 120}) == 1.f, "2 flash: kick only during a flash and with the key");
    // 3
    bool delayOk = true;
    for (float d : {500.f, 1000.f, 2000.f}) for (float dt : {1.f / 60.f, 1.f / 30.f}) {
        const float t = thunderAfter(d, kSoundSpeed, dt), want = d / 343.f;
        if (!(t > 0.9f * want && t < 1.1f * want)) delayOk = false;
        if (dt < 0.02f) std::printf("     thunder %4.0f m: after %.2f s (want %.2f s = d / 343 m/s)\n", d, t, want);
    }
    say(delayOk, "3 thunder: distance / 343 m/s +-10 % (500 / 1000 / 2000 m, 60 and 30 fps)");
    say(!(thunderAfter(1000.f, 1e9f, 1.f / 60.f) > 0.9f * 1000.f / 343.f), "3 plant 'no delay' CAUGHT");
    { ThunderQueue<int> q; int a = 0, b = 0, s = 0; q.push(&a, 343.f, 1); q.push(&b, 686.f, 2); bool gotA = false, gotB = false, early = false;
      for (int i = 1; i <= 180; i++) { if (q.due(&a, 1.f / 60.f, &s)) { gotA = true; early |= i < 54; } if (q.due(&b, 1.f / 60.f, &s)) { gotB = true; early |= i < 108; } }
      say(gotA && gotB && !early, "3 thunder: two storms keep their own thunders"); }
    // 4: cost of the sea additions (visual_realism_1222.md section 5: sea pass row "rain rings +0.2", total frame 1650 <= 22 ms, 3080 <= 10 ms).
    // Sea covers ~55 % of the screen from a ship; rings reach 60 / 100 / 150 m: ~8 / 12 / 16 % of the screen (bridge-height camera, 60 deg FOV).
    const double r1650 = 0.52e9, r3080 = 5.2e9;
    const double cLow1650 = seaCostMs(1920, 1080, 0.55, 0.08, 1, true, r1650), cMed1650 = seaCostMs(1920, 1080, 0.55, 0.12, 2, true, r1650);
    const double cHigh3080 = seaCostMs(2560, 1440, 0.55, 0.16, 3, true, r3080);
    const double budget1650 = 6.0 + 0.6 + 1.5 + 3.0 + 2.5 + 2.5 + 2.5, budget3080 = 2.5 + 0.8 + 0.8 + 1.2 + 1.2 + 1.0 + 1.0;   // section 5 rows
    std::printf("     cost: GTX 1650 1080p low %.3f ms, medium %.3f ms; RTX 3080 1440p high %.3f ms; frames %.1f / 22 ms and %.2f / 10 ms\n",
                cLow1650, cMed1650, cHigh3080, budget1650 + cLow1650, budget3080 + cHigh3080);
    say(cLow1650 <= 0.2 && cHigh3080 <= 0.2 && budget1650 + cLow1650 <= 22.0 && budget3080 + cHigh3080 <= 10.0, "4 cost: rain + flash on the sea within the 0.2 ms row, frames within 22 / 10 ms");
    say(!(seaCostMs(1920, 1080, 0.55, 1.0, 12, true, r1650) <= 0.2), "4 plant 'rings over the whole screen, 12 layers' CAUGHT");
    // 5
    const char* why = flashFault([](const Packet& p, float b) { return flashGain(p, true, Keys{}, b); }); if (why) std::printf("     %s\n", why);
    say(!why, "5 flash: a bright sky keeps its clouds, a dark one lights up in full, a stronger flash is brighter");
    say(flashFault([](const Packet& p, float) { return FlashGain{exposureGain(p, true, Keys{}), skyGain(p, true, Keys{}), 1.f}; }) != nullptr, "5 plant 'the same gain for every picture' CAUGHT");
    std::printf("%s\n", g_fail ? "weather_fx_test: FAIL" : "weather_fx_test: all hold, 5 plants caught");
    return g_fail ? 1 : 0;
}
