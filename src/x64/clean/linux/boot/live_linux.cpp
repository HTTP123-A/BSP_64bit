// live_linux.cpp - M1 join (linux_m1): live() of imports/live.h on Linux (imp_live.cpp, the Windows raw-input part, is not built here).
// Same file as boot.exe: <home>/boot/live.ini, lines key=number (tools/linux_pkg/bsp.sh writes it), the caller's default when absent. G64_LIVE_<key>=n in the environment wins (tests).
// Hidden runs: window=0, sound=0 or 2 (SDL_AUDIODRIVER does not silence the mixer: miniaudio opens Pulse or ALSA itself).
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
        // the line format of imp_live.cpp (Windows): a line without a number is no line, blanks round the key do not count
        if (FILE* f = std::fopen(p.c_str(), "r")) {
            char l[200], k[60]; int v; while (std::fgets(l, sizeof l, f)) if (l[0] != ';' && std::sscanf(l, " %59[^= ] = %d", k, &v) == 2) r[k] = v; std::fclose(f);
            std::string t; for (const auto& x : r) t += " " + x.first + "=" + std::to_string(x.second); glog("boot/live.ini:%s", t.c_str()); }
        return r; }();
    const std::string env = std::string("G64_LIVE_") + key; if (const char* v = std::getenv(env.c_str())) return std::atoi(v);
    const auto i = m.find(key); return i == m.end() ? def : i->second;
}
}
