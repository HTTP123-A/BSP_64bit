#include "../feature_bounds.h"
#include "../../../renderer/src/host_dx11/flag_wave.h"
#include <unordered_map>
using u32 = uint32_t;
using namespace flagw;
#include "velocity.inc"

static flagpk::Inst flag(float wind, float bearing, V3 ship) {
    struct Config { float wind, windFrom; };
    auto cfg = [=]() { return Config{wind, bearing}; };
#include "wind.inc"
    const M4 world{{{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}}};
    const Rest rest{{}, {2.5f,0,0}, {0,-1,0}, {}};
    return build(1, 0, world, rest, rel, 0, 1, 2);
}
static void cases() {
    check("matching ship cancels wind", [](bool bad) {
        auto a = flag(6, 0, {0,0,bad ? 6.f : -6.f});
        return a.amp == 0 && a.freq == .45f && a.droop == 1.25f && a.waves == 1.15f;
    });
    check("headwind m/s, metres and Hz", [](bool bad) {
        auto a = flag(6, 0, {0,0,bad ? 0.f : 4.f});
        return nearValue(a.amp, .275f) && nearValue(a.freq, 1.75f) && a.droop == 0 &&
               nearValue(a.fly[2], -2.5f) && nearValue(a.waves, 1.4092593f);
    });
    check("bearing degrees and transverse speed", [](bool bad) {
        auto a = flag(3, bad ? -90.f : 90.f, {0,0,4});
        return nearValue(a.fly[0], -1.5f) && nearValue(a.fly[2], -2) &&
               nearValue(a.amp, .1375f) && nearValue(a.freq, 1.1f);
    });
    check("frequency stops and minimum length", [](bool bad) {
        auto a = waveFor(bad ? 1.f : 40.f, missing);
        return a.freq == 5 && nearValue(a.amp, .0055f) && a.waves == 1.5f && waveFor(0, 100).freq == .2f;
    });
    check("velocity per id, seconds and discontinuities", [](bool bad) {
        tracks().clear();
        if (len(velocityOf(1, {}, 0)) || len(velocityOf(2, {10,0,0}, 1))) return false;
        return velocityOf(1, {1,0,0}, .125f).x == 4 && velocityOf(1, {}, missing).x == 4 &&
               velocityOf(1, {61,0,0}, 1.125f).x == 60 &&
               velocityOf(1, {122,0,0}, 2).x == 0 && velocityOf(1, {123,0,0}, bad ? 3.f : 3.01f).x == 0;
    });
}
