// missile_look_test.cpp - the rules of a missile's look (own/weapons/missiles/missile_look.h, missile_look_marks.h) without the game. run.py plants the faults
#include "../../own/weapons/missiles/missile_look_marks.h"
#include <cstdio>
#include <limits>
#include <thread>
#include <vector>
using namespace weapons::missile::look;
static int failed = 0;
#define CHECK(...) do { if (!(__VA_ARGS__)) { ++failed; std::printf("FAIL %d: %s\n", __LINE__, #__VA_ARGS__); } } while (0)

static void stages() {
    struct { int vehicle; float seconds; } const ships[] = {{970, 3}, {972, 6}, {980, 5}, {981, 5}, {983, 5}};
    for (const auto& s : ships) {
        CHECK(stageOf(s.vehicle, -1.0f) == Stage::None);
        CHECK(stageOf(s.vehicle, 0.0f) == Stage::Boost);
        CHECK(stageOf(s.vehicle, s.seconds - 0.05f) == Stage::Boost);
        CHECK(stageOf(s.vehicle, s.seconds) == Stage::Cruise);
        CHECK(flameOf(s.vehicle, Stage::Boost) == Flame::Booster);
        int changes = 0;                                                   // one change in a flight of 10 minutes, step by step as the game adds it up
        Stage was = stageOf(s.vehicle, 0.0f);
        float t = 0.0f, at = 0.0f;
        for (int i = 0; i < 12000; ++i) { t += 0.05f; if (const Stage now = stageOf(s.vehicle, t); now != was) { ++changes; at = t; was = now; } }
        CHECK(changes == 1 && std::fabs(at - s.seconds) < 0.06f);
    }
    CHECK(flameOf(970, Stage::Cruise) == Flame::Turbojet && flameOf(972, Stage::Cruise) == Flame::Turbojet && flameOf(981, Stage::Cruise) == Flame::Turbojet);
    CHECK(flameOf(980, Stage::Cruise) == Flame::Ramjet && flameOf(983, Stage::Cruise) == Flame::Ramjet);
    for (const int v : {973, 997, 998, 1010, 1011, 1029, 0, 12345}) CHECK(stageOf(v, 0.0f) == Stage::Boost && stageOf(v, 600.0f) == Stage::Boost);
    for (const int v : {994, 995, 983, 1026}) CHECK(fliesAsPlane(v) && lookOf(v).vehicle == v);   // each has a look of its own
    for (const int v : {0, 970, 1010, 1001, 25}) CHECK(!fliesAsPlane(v));
    for (const int v : {1000, 1001, 1013, 1014, 1015}) CHECK(stageOf(v, 0.0f) == Stage::Cruise && flameOf(v, Stage::Cruise) == Flame::Turbojet);
    for (const Look& l : kLooks) CHECK(std::fabs(tailOf(l.metres) + 0.5f * l.metres) < 0.001f);   // the fire is behind the middle, as far as the tail
    for (const Look& l : kLooks) { CHECK(l.metres > 2.0f && l.metres < 13.0f); CHECK(flameOf(l.vehicle, Stage::None) == Flame::Dark); }
    CHECK(stageOf(970, std::numeric_limits<float>::quiet_NaN()) == Stage::None);
}
static void glow() {
    for (const int lines : {720, 1080, 2160}) for (const float angle : {0.15f, 0.7f, 1.0f}) for (const bool atNight : {false, true})
        for (const Flame flame : {Flame::Turbojet, Flame::PlainRocket, Flame::AirToAir, Flame::Ramjet, Flame::Booster}) {
            const float focal = focalOf(lines, angle);
            float before = 2.0f;
            const float closeBy = glowOf(flame, 50.0f, focal, atNight).brightness;
            for (float d = 50.0f; d <= 20000.0f; d *= 1.1f) {
                const Glow g = glowOf(flame, d, focal, atNight);
                CHECK(g.pixels >= 1.7f);                                   // "never smaller than a few pixels"
                CHECK(g.pixels >= fireOf(flame).metres * focal / d * 0.999f);   // nor than the fire
                CHECK(std::fabs(g.metres * focal / d - g.pixels) < 0.01f * g.pixels);   // the width in the world covers these pixels there
                CHECK(g.brightness < before);                              // falls ...
                CHECK(g.brightness >= 0.12f && g.brightness >= 0.4f * closeBy && g.brightness <= 1.0f);   // ... never to nothing
                before = g.brightness;
                const Glows two = glowsOf(flame, d, focal, atNight);
                CHECK(two.count == kGlowPictures && two.picture[1].size > 0.0f && two.picture[0].size > two.picture[1].size);
                CHECK((two.picture[1].colour >> 24) == 1 && (two.picture[1].colour & 255) > 20);
            }
        }
    const float focal = focalOf(1080, 0.7f);
    for (const float d : {100.0f, 1000.0f, 5000.0f, 20000.0f}) {
        CHECK(glowOf(Flame::Booster, d, focal, false).brightness > glowOf(Flame::Turbojet, d, focal, false).brightness);
        CHECK(glowOf(Flame::Booster, d, focal, false).pixels > glowOf(Flame::Turbojet, d, focal, false).pixels);
    }
    const float nan = std::numeric_limits<float>::quiet_NaN(), endless = std::numeric_limits<float>::infinity();
    for (const float d : {0.0f, -0.0f, -5.0f, -20000.0f, nan, endless, -endless}) {
        const Glow g = glowOf(Flame::Booster, d, focal, false);
        CHECK(g.brightness == 0.0f && g.metres == 0.0f && g.pixels == 0.0f);
        CHECK(glowsOf(Flame::Booster, d, focal, false).count == 0);
        CHECK(pixelsOf(5.0f, d, focal) == 0.0f);
    }
    for (const float d : {1e-30f, 0.001f, 0.5f}) { const Glow g = glowOf(Flame::Booster, d, focal, false); CHECK(std::isfinite(g.pixels) && std::isfinite(g.metres) && g.metres < 3.0f && g.pixels < 2.0f * focal); }
    CHECK(glowOf(Flame::Booster, 100.0f, 0.0f, false).brightness == 0.0f && glowOf(Flame::Booster, 100.0f, nan, false).brightness == 0.0f);
    CHECK(glowOf(Flame::Dark, 100.0f, focal, false).brightness == 0.0f);
    CHECK(std::isfinite(focalOf(0, 0.0f)) && std::isfinite(focalOf(-1, nan)));
}
static void haze() {
    const Haze thick{200.0f, 6500.0f, 1.0f}, thin{200.0f, 7000.0f, 0.4f}, none{}, odd{500.0f, 500.0f, 1.0f};
    CHECK(hazeAt(thick, 100.0f) == 0.0f && hazeAt(thick, 6500.0f) == 1.0f && hazeAt(thick, 20000.0f) == 1.0f && hazeAt(none, 5000.0f) == 0.0f && hazeAt(odd, 5000.0f) == 0.0f);
    CHECK(drawnAt(thin, 15000.0f) == 15000.0f && drawnAt(none, 15000.0f) == 15000.0f && drawnAt(odd, 15000.0f) == 15000.0f && drawnAt(thick, 2000.0f) == 2000.0f);
    const float focal = focalOf(1440, 0.7f);
    for (const Haze& h : {thick, thin, none}) for (const Flame flame : {Flame::Turbojet, Flame::Booster}) for (const bool atNight : {false, true})
        for (float d = 50.0f; d <= 20000.0f; d *= 1.1f) {
            const float at = drawnAt(h, d), takes = hazeAt(h, at);
            CHECK(at <= d && at > 0.0f && takes <= kMostHaze + 1e-4f);
            const Glows g = glowsOf(flame, d, focal, atNight, at / d, takes), plain = glowsOf(flame, d, focal, atNight);
            CHECK(std::fabs(g.picture[1].size / at - plain.picture[1].size / d) < 1e-4f * plain.picture[1].size / d + 1e-9f);   // the same size in the picture
            CHECK((g.picture[1].colour >> 16 & 255) * (1.0f - takes) > 30.0f);  // of 255: what the shader leaves of it
        }
}
static void map() {
    static AddressMap<64> m;
    CHECK(m.find(0x1000) == -1);
    for (uint32_t i = 0; i < 40; ++i) CHECK(m.put(0x1000 + i * 16, int(i)));
    for (uint32_t i = 0; i < 40; i += 2) m.drop(0x1000 + i * 16);
    for (uint32_t i = 0; i < 40; ++i) CHECK(m.find(0x1000 + i * 16) == (i % 2 ? int(i) : -1));
    CHECK(m.put(0x1010, 7) && m.find(0x1010) == 7 && m.used() == 20);
    m.drop(0x1010, 3);                                                     // the memory is another shot's by now: the old owner takes nothing away
    CHECK(m.find(0x1010) == 7);
    int more = 0;
    for (uint32_t i = 0; i < 100; ++i) more += m.put(0x9000 + i * 16, 1);
    CHECK(more == 28 && !m.put(0, 1));                                     // full is said, not written past the end
    for (uint32_t a = 0x1000; a < 0x9000 + 1600; a += 16) m.drop(a);
    CHECK(m.used() == 0 && m.find(0x1010) == -1);
    static AddressMap<1024> busy;                                          // the jobs of many rockets at once
    std::vector<std::thread> jobs;
    std::atomic<int> wrong{0};
    for (int j = 0; j < 8; ++j) jobs.emplace_back([j, &wrong] {
        for (int round = 0; round < 3000; ++round) for (uint32_t i = 0; i < 20; ++i) {
            const uint32_t a = 0x100000u * (j + 1) + i * 0x640;
            busy.put(a, j); if (busy.find(a) != j) ++wrong; busy.drop(a, j); if (busy.find(a) != -1) ++wrong;
        }
    });
    for (auto& t : jobs) t.join();
    CHECK(wrong == 0 && busy.used() == 0);
}
int main() {
    stages(); glow(); haze(); map();
    nodeDrawn(0x5000); CHECK(modelNodes.put(0x5000, 3)); nodeDrawn(0x5000); CHECK(marks[3].modelDrawn == 1 && marks[0].modelDrawn == 0);
    std::printf(failed ? "missile_look: %d FAILED\n" : "missile_look: OK\n", failed);
    return failed != 0;
}
