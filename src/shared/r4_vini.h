// r4_vini.h - the r4 renderer's V option string from bsp_ultra.ini (DX11 10/12, SAME_PATH_AUDIT item 11). ONE file for the
// hybrid host (r4host\bsp_r4host.cpp) and native64 (N3 includes it from here; it was native64\modules\N3\r4_vini.h).
//   R4VDllPart : the keys the hybrid DLL passes with --v (ultra/features/r4shadow.cpp, "preset=..,aniso=..,..,aa=..")
//   R4VHostPart: the [v] keys the host reads itself + [r7] terrain/weather/gui/post (bsp_r4host.cpp main)
//   R4VFromIni : both, in that order (native64 / the in-process lib, which has no DLL in front of it)
// Values are parsed exactly as the DLL does, because the DLL decides which ops it sends: no trimming of comments or spaces
// ("replace ; x" in [r7] = off, "fxaa ; x" in [v] aa = 0), [r7] words through r7g::ParseMode (r7g_encode.h, the DLL's rule).
// [v] and [r7] terrain/weather/gui/post have no entries in the DLL's release / replace_all default tables (settings.cpp),
// so plain GetPrivateProfile* returns what the DLL's IniInt / IniString return for them.
// Header only, Win32 + std::string; no state.
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <string>
#include <cstring>
#include <cctype>
#include <type_traits>
#include "r7g_encode.h"

namespace r4vini {

// the host's own [v] keys, in the host's order (the V string is built in this order)
inline const char* const kHostKeys[] = {
    "shadow_zbias", "scale", "sharp", "upscaler", "dlss", "cas", "lodbias", "dof", "shipmetal", "shadow_cull", "texhd", "scene_cull",
    "post_native", "magenta", "white_guard", "white_heal", "white_test", "white_min_side", "white_min_px", "white_fill",
    "white_dump", "white_dump_small", "r7_strict", "r7_tail", "scene_cull_px", "scene_cull_shadow_px", "scene_cull_dist", "ocean_v5",
    "ocean_v5_preset", "ocean_v5_mix", "ocean_v5_debug", "ocean_v5_foam", "ocean_v5_sun", "ocean_v5_haze", "ocean_v5_foamcov",
    "ocean_v5_sunvis", "ocean_v5_macro", "ocean_v5_foam2"};
inline const char* const kR7Keys[] = {"terrain", "weather", "gui", "post"};

inline void Append(std::string& s, const char* k, int v) { if (!s.empty()) s += ","; s += k; s += "="; s += std::to_string(v); }

// the DLL part: empty when nothing of it is set (the DLL then passes no --v)
inline std::string R4VDllPart(const char* ini) {
    auto I = [&](const char* k, int d) { return (int)GetPrivateProfileIntA("v", k, d, ini); };
    const int preset = I("preset", 0), aniso = I("aniso", -1), soft = I("soft_particles", -1), tone = I("tonemap", -1),
              a2c = I("a2c", -1), msaa = I("msaa", -1);
    char aa[16] = {}; GetPrivateProfileStringA("v", "aa", "", aa, sizeof aa, ini);   // not trimmed (the DLL's IniString)
    const int aaN = !_stricmp(aa, "fxaa") || !strcmp(aa, "1") ? 1 : !_stricmp(aa, "smaa") || !strcmp(aa, "2") ? 2 : aa[0] ? 0 : -1;
    if (!(preset > 0 || aniso >= 0 || soft >= 0 || tone >= 0 || a2c >= 0 || msaa >= 0 || aaN >= 0)) return std::string();
    std::string s;
    Append(s, "preset", preset); Append(s, "aniso", aniso); Append(s, "soft", soft); Append(s, "tonemap", tone);
    Append(s, "a2c", a2c); Append(s, "msaa", msaa); Append(s, "aa", aaN);
    return s;
}

// the host part: only [v] keys present (>= 0) in the ini, then [r7] groups that are not off ("r7_terrain=2" ...)
// log(key, value, raw) is called for each entry taken (raw = the [r7] text, nullptr for [v]); may be null
template <class LogFn = std::nullptr_t>
inline std::string R4VHostPart(const char* ini, LogFn log = nullptr) {
    std::string s;
    for (const char* k : kHostKeys) {
        // words read as text (GetPrivateProfileInt would read "taa" as 0): a listed word or its index as one digit; anything else = not given
        //   upscaler (taa 22/12): off|fsr1|taa|fsr2|dlss or 0..4;  dlss (dlss_linux 23/12, the menu's DLSS row, temporal::parseDlss): off|quality|balanced|performance or 0..3
        static const char* const kUp[] = {"off", "fsr1", "taa", "fsr2", "dlss"}; static const char* const kDl[] = {"off", "quality", "balanced", "performance"};
        const bool up = !strcmp(k, "upscaler"), dl = !strcmp(k, "dlss");
        if (up || dl) {
            char w[32] = {}; GetPrivateProfileStringA("v", k, "", w, sizeof w, ini); std::string t; for (char* c = w; *c && *c != ';'; ++c) if (*c != ' ' && *c != '\t') t += (char)tolower((unsigned char)*c);
            const char* const* words = up ? kUp : kDl; const int n = up ? 5 : 4; int x = -1;
            for (int i = 0; i < n; i++) if (t == words[i] || (t.size() == 1 && t[0] == '0' + i)) x = i;
            if (x >= 0) { Append(s, k, x); if constexpr (!std::is_same_v<LogFn, std::nullptr_t>) log(k, x, nullptr); }
            continue;
        }
        const int x = (int)GetPrivateProfileIntA("v", k, -1, ini);
        if (x >= 0) { Append(s, k, x); if constexpr (!std::is_same_v<LogFn, std::nullptr_t>) log(k, x, nullptr); }
    }
    for (const char* k : kR7Keys) {
        char v[32] = {}; GetPrivateProfileStringA("r7", k, "", v, sizeof v, ini);   // not trimmed (the DLL's IniString)
        const int m = r7g::ParseMode(v);
        if (m) { const std::string key = std::string("r7_") + k; Append(s, key.c_str(), m); if constexpr (!std::is_same_v<LogFn, std::nullptr_t>) log(k, m, v); }
    }
    return s;
}

inline std::string R4VFromIni(const char* ini) {
    std::string a = R4VDllPart(ini); const std::string b = R4VHostPart(ini);
    if (!b.empty()) { if (!a.empty()) a += ","; a += b; }
    return a;
}

}  // namespace r4vini
