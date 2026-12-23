// rep_rules.h - the rule of replace.ini, one copy for the Windows game (replace.cpp) and the Linux host (linux/bsp_linux_sim.cpp serve):
// which line decides whether the C++ row of `module` at `va` runs. Lines "key=N" (';' starts a comment); the strongest line wins:
// ADDRESS:module, ADDRESS, module, then the module the row came from (ADDRESS:old, old), then all; no line = the translation runs.
#pragma once
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
namespace x32::rep_rules {
using Switches = std::map<std::string, int>;
// one line of the file: " key = N" (key up to 99 characters, no '=' or space in it)
inline void parse(Switches& sw, const char* l) {
    if (l[0] == ';') return;
    while (*l && std::isspace(static_cast<unsigned char>(*l))) ++l;
    const char* k = l; while (*l && *l != '=' && *l != ' ' && l - k < 99) ++l;
    if (l == k) return;
    const std::string key(k, l);
    while (*l && std::isspace(static_cast<unsigned char>(*l))) ++l;
    if (*l++ != '=') return;
    char* end; const long long v = std::strtoll(l, &end, 10);
    if (end != l) sw[key] = static_cast<int>(v);
}
inline Switches read(std::FILE* f) { Switches sw; char l[200]; if (f) while (std::fgets(l, sizeof l, f)) parse(sw, l); return sw; }
// before: the module of BSP_Source the row moved from ("" if none)
inline bool on(const Switches& sw, const char* module, unsigned va, const char* before) {
    char h[16], one[100], old[100];
    std::snprintf(h, sizeof h, "%08X", va); std::snprintf(one, sizeof one, "%s:%s", h, module); std::snprintf(old, sizeof old, "%s:%s", h, before);
    // "00B156C0:render_scene=0": two texts for one address, only the one of this module is meant
    for (const char* k : {va ? (const char*)one : "", va ? (const char*)h : "", module, *before ? (const char*)old : "", before, "all"})
        if (*k) if (auto i = sw.find(k); i != sw.end()) return i->second != 0;
    return false;                                                         // no line, or no replace.ini at all: the translated function
}
}
