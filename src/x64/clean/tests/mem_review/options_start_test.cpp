// options_start_test.cpp - review5 item 1: the options.txt a Windows player starts with, from the launcher to the samples the scene gets
#include "guest_test.h"
#include "../../../boot/options_start.h"
#include "../../../renderer/src/host_dx11/msaa_use.h"

using bsp::options_start::text;
static std::string valueOf(const std::string& o, const char* key) {             // as the game reads the file: the last line of a key wins
    std::string r = "missing"; const std::string k = std::string(key) + " ";
    for (size_t a = 0; a < o.size();) { size_t e = o.find('\n', a); if (e == o.npos) e = o.size(); std::string l = o.substr(a, e - a); a = e + 1; if (!l.empty() && l.back() == '\r') l.pop_back(); if (!l.compare(0, k.size(), k)) r = l.substr(k.size()); }
    return r;
}
static u32 samples(const std::string& o) {                                      // the menu's default 4x, the launcher's msaa=4, a card that has all
    const std::string aa = valueOf(o, "Antialias");
    return bsp::msaa::samples({aa == "missing" ? 0u : u32(std::atoi(aa.c_str())), 4, 4, false}, [](u32) { return true; });   // missing: 8D7710 leaves +58 = 0
}
TEST("a first start on Windows (no options.txt, or 0 bytes) has the anti-aliasing the menu shows") {
    const std::string o = text("", 1920, 1080, false);
    CHECK(valueOf(o, "Resolution") == "1920 1080"); CHECK(valueOf(o, "Fullscreen") == "1"); CHECK(samples(o) == 4);
    CHECK(text(o, 1920, 1080, true) == o);                                        // the second start changes nothing
}
TEST("the 0 a first start of an older package saved is moved once, the player's own choice stays") {
    const std::string old = "Language englishauthentic\r\nFullscreen 1\r\nResolution 1920 1080\r\nVsync 1\r\nAntialias 0\r\nClouds 1\r\n";
    const std::string now = text(old, 1920, 1080, false);
    CHECK(samples(now) == 4); CHECK(now == "Language englishauthentic\r\nFullscreen 1\r\nResolution 1920 1080\r\nVsync 1\r\nAntialias 8\r\nClouds 1\r\n");
    CHECK(text(old, 1920, 1080, true) == old);
    const std::string two = "Antialias 2\nResolution 800 600";
    CHECK(text(two, 1920, 1080, false) == "Antialias 2\nResolution 1920 1080\r\nFullscreen 1\r\n");
}
TEST("the desktop's size and full screen at every start, in the first line, a line without its end, a longer word of the same start") {
    CHECK(text("Resolution 1 2\r\nAntialias 8", 3, 4, true) == "Resolution 3 4\r\nAntialias 8\r\nFullscreen 1\r\n");
    CHECK(text("\nFullscreen 0\r\nAntialias 8\r\n", 3, 4, true) == "\nFullscreen 1\r\nAntialias 8\r\nResolution 3 4\r\n");
    CHECK(text("NoResolution 5\r\nAntialias 8\r\n", 3, 4, true) == "NoResolution 5\r\nAntialias 8\r\nResolution 3 4\r\nFullscreen 1\r\n");
}
