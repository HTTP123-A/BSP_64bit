// live_linux.cpp - M1 join (linux_m1): live() of imports/live.h on Linux (imp_live.cpp, the Windows raw-input part, is not built here).
// Same file as boot.exe: <home>/boot/live.ini, lines key=number, every key 0 when absent. G64_LIVE_<key>=n in the environment wins (tests).
// Owner rule on big: no window, no sound (window/sound stay 0 there; SDL_AUDIODRIVER=dummy anyway).
#include "../../../runtime/guest.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
namespace x32 {
const std::string& home();
int live(const char* key, int def) {
    static const std::map<std::string, int> m = [] {
        std::map<std::string, int> r; std::string p = home() + "boot/live.ini";
        if (FILE* f = std::fopen(p.c_str(), "r")) { char l[256]; while (std::fgets(l, sizeof l, f)) { char* e = std::strchr(l, '='); if (!e || *l == ';' || *l == '#') continue; *e = 0; std::string k = l; while (!k.empty() && k.back() <= ' ') k.pop_back(); r[k] = std::atoi(e + 1); } std::fclose(f); }
        return r; }();
    const std::string env = std::string("G64_LIVE_") + key; if (const char* v = std::getenv(env.c_str())) return std::atoi(v);
    const auto i = m.find(key); return i == m.end() ? def : i->second;
}
}
