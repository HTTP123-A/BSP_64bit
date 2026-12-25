// options_start.h - what the Windows launcher (launcher.cpp) puts into the player's options.txt before each start. Plain C++, no Windows: tests/mem_review/options_start_test.cpp
// runs it on Linux too. tools/linux_pkg/bsp.sh does the same for Linux in its own words (tests/lx_start, tests/msaa).
// The game reads the file once at its start (8D8190). A line that is missing keeps the value of its constructor (8D7710), and that is "Antialias 0": without the
// line a new player had no anti-aliasing although Options > Graphics said 4x (msaa_use.h: the smallest voice wins), and the game then saved the 0 for good.
#pragma once
#include <cstring>
#include <string>
namespace bsp::options_start {
inline size_t lineOf(const std::string& o, const char* key) { size_t a = o.compare(0, std::strlen(key), key) ? o.find(std::string("\n") + key) : 0; if (a != o.npos && o[a] == '\n') ++a; return a; }
inline void set(std::string& o, const char* key, const std::string& line) {
    const size_t a = lineOf(o, key);
    if (a == o.npos) { if (!o.empty() && o.back() != '\n') o += "\r\n"; o += line + "\r\n"; return; }
    size_t e = o.find_first_of("\r\n", a); if (e == o.npos) e = o.size();
    o.replace(a, e - a, line);
}
// o: the file (empty: missing or 0 bytes, a first start). w, h: the desktop. moved: this was done before for this player (the mark user\antialias_by_player)
inline std::string text(std::string o, unsigned w, unsigned h, bool moved) {
    set(o, "Resolution ", "Resolution " + std::to_string(w) + " " + std::to_string(h));
    set(o, "Fullscreen ", "Fullscreen 1");
    const size_t a = lineOf(o, "Antialias ");                                     // 8 = as many as the menu may ask for
    if (a == o.npos || (!moved && !o.compare(a, 11, "Antialias 0") && (a + 11 == o.size() || o[a + 11] == '\r' || o[a + 11] == '\n'))) set(o, "Antialias ", "Antialias 8");
    return o;
}
}
