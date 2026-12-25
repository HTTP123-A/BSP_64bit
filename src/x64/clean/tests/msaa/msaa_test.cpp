// msaa_test.cpp - the sample count rule of renderer/src/host_dx11/msaa_use.h (game, menu, launcher, card, upscaler). Runs on Windows and Linux.
//   msaa_test                                     the rule and its plants (exit 0 = all hold)
//   msaa_test use CAP OPTIONS SHIPPED ANTIALIAS   what a start with these files gives on a card with 8x (run.py: the files bsp.sh writes); prints "xN reason"
#include "../../../renderer/src/host_dx11/msaa_use.h"
#include "../../own/menu/options/video_model.h"
#include <cstdio>
#include <cstring>
using namespace bsp::msaa;
static int g_failed;
#define CHECK(c, ...) do { if (!(c)) { ++g_failed; std::printf("FAIL line %d: ", __LINE__); std::printf(__VA_ARGS__); std::printf("\n"); } } while (0)

int main(int argc, char** argv) {
    const auto all = [](uint32_t) { return true; };
    if (argc == 6 && !std::strcmp(argv[1], "use")) {   // as d3d9/ring.cpp start_lib + msaa_cap do it on Linux
        const std::string opt = argv[3], shipped = std::string(argv[4]) + ",", user = opt.compare(0, shipped.size(), shipped) == 0 ? opt.substr(shipped.size()) : "";
        const Ask a{(uint32_t)std::atoi(argv[5]), optionSamples(opt), launcherCap(std::atoi(argv[2]), opt, user), false};
        const uint32_t n = samples(a, all); std::printf("x%u %s\n", n, whyNot(a, n).c_str()); return 0;
    }
    // 1. the menu's choice is what the scene gets when nobody else speaks; every single other voice that lowers it is named
    for (uint32_t m : {1u, 2u, 4u, 8u}) {
        const std::string o = "aniso=16,msaa=4,aa=0,msaa=" + std::to_string(m), user = "msaa=" + std::to_string(m);
        for (int ini : {-1, 4}) {   // Linux: no line; Windows: the launcher's 4
            const Ask a{8, optionSamples(o), launcherCap(ini, o, user), false};
            CHECK(samples(a, all) == m && whyNot(a, m).empty(), "menu x%u, launcher %d: x%u (%s)", m, ini, samples(a, all), whyNot(a, samples(a, all)).c_str());
        }
        const Ask game{0, m, 8, false}, cap{8, m, 1, false}, up{8, m, 8, true}, card{8, m, 8, false};
        CHECK(samples(game, all) == 1 && samples(cap, all) == 1 && samples(up, all) == 1 && samples(card, [](uint32_t n) { return n < 2; }) == 1, "x%u is not lowered by game / launcher / upscaler / card", m);
        if (m > 1) {
            CHECK(whyNot(game, 1).find("Video page") != std::string::npos, "reason of the game: %s", whyNot(game, 1).c_str());
            CHECK(whyNot(cap, 1).find("boot.ini") != std::string::npos, "reason of the launcher: %s", whyNot(cap, 1).c_str());
            CHECK(whyNot(up, 1).find("upscaler") != std::string::npos, "reason of the upscaler: %s", whyNot(up, 1).c_str());
            CHECK(whyNot(card, 1).find("card") != std::string::npos, "reason of the card: %s", whyNot(card, 1).c_str());
        }
    }
    CHECK(samples({8, 8, 8, false}, [](uint32_t n) { return n <= 4; }) == 4, "a card without 8x does not get 4x");
    CHECK(samples({1, 8, 8, false}, all) == 4, "D3DMULTISAMPLE_NONMASKABLE is 4 samples");
    CHECK(optionSamples("xmsaa=2,a=1") == 0 && optionSamples("msaa=2,msaa=8,aa=1") == 8 && optionSamples("msaa=2,xmsaa=8") == 2, "last msaa= of the options");
    CHECK(launcherCap(1, "msaa=4", "") == 1 && launcherCap(0, "msaa=4", "") == 1, "the player's own msaa=1 in boot.ini is kept");
    CHECK(launcherCap(4, "msaa=4,msaa=8", "msaa=8") == 8 && launcherCap(-1, "aniso=16", "") == 4, "8x over the launcher's 4; no word at all: 4");
    // 2. the menu offers what the card has, by the renderer's word 34, and presets fall back
    using namespace bsp::video;
    const Item& aa = *itemById("aa"); Caps c{}; c.probed = true; c.vramMb = 11264; c.hardware = kNeedVram6;
    const auto offered = [&](unsigned word) { int m = 0; const Caps k = withRenderer(c, 0, 0, word); for (int i = 0; i < choiceCount(aa); ++i) m |= available(aa.choices[i], k) << i; return m; };
    CHECK(offered(0) == 15, "no renderer word: every choice (%d)", offered(0));
    CHECK(offered(capsWord(all, 4)) == 15 && offered(capsWord([](uint32_t n) { return n <= 4; }, 4)) == 7 && offered(capsWord([](uint32_t) { return false; }, 1)) == 1, "choices by the card's sample counts");
    CHECK(presetChoice(aa, 3, withRenderer(c, 0, 0, capsWord([](uint32_t n) { return n <= 4; }, 4))) == 2, "Ultra on a card without 8x takes 4x");
    CHECK(((capsWord(all, 8) >> 8) & 15) == 8 && (capsWord(all, 8) & kCapsValid), "samples in use in the word");
    CHECK(available(aa.choices[3], c), "plant: a page that does not read the word offers 8x on every card");
    std::printf("msaa rule: %d failed\n", g_failed);
    return g_failed ? 1 : 0;
}
