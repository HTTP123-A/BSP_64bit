// check.cpp - start check of the patches. Call patches_gate() right after load_image() and patches_args() when the command line is known.
//  1. the loaded exe is the image of patches/image.py: every place it changed holds the new bytes (a plain bsp_hybrid.exe or an old image is named)
//  2. the translation (game_core) was made from the same image: game_core/image.txt, written by the lifter = MD5 of the image; no file = said so, not an error
//  3. PATCHES.tsv: state "clean:module" = our C++, named when its switch is off; "open!" = the game is wrong or dies without it, "open" = comfort
// strict = false: log only. strict = true (boot/paths.txt strict=1): the program does not start when 1 or 2 fails or a row is "open!".
#include "../runtime/guest.h"
#include "image_id.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <share.h>
#include <string>
namespace x32 {
bool rep_on(const char* module, u32 va);                                    // clean/replace.cpp: switched on in clean/replace.ini
static const struct Site { u32 va, n; u8 b[12]; } g_site[] = {
#include "image_sites.inc"
};
int patches_gate(bool strict) {                                            // number of problems that stop a strict start
    int bad = 0; u32 same = 0, first = 0; const u32 all = sizeof g_site / sizeof *g_site;
    for (const Site& s : g_site) { if (!memcmp(gp(s.va), s.b, s.n)) ++same; else if (!first) first = s.va; }
    if (same == all) glog("patches: the loaded exe is the image %s, %u places", IMAGE_MD5, all);
    else { ++bad; glog("patches: WRONG EXE LOADED: %u of %u places of patches/image.py are there, first wrong one %08X. boot.exe must carry obj/bsp_guest.exe of patches/image.py as resource BSP_GUEST (boot/guest.rc)", same, all, first); }
    char l[1200]; FILE* f = _fsopen("game_core\\image.txt", "r", _SH_DENYNO);
    if (!f) glog("patches: game_core/image.txt is missing: not known which exe was translated");
    else { l[0] = 0; fgets(l, sizeof l, f); fclose(f); l[strcspn(l, "\r\n \t")] = 0; if (_stricmp(l, IMAGE_MD5)) { ++bad; glog("patches: THE TRANSLATION IS OF ANOTHER EXE (%s, now %s): run the lifter again", l, IMAGE_MD5); } }
    f = _fsopen("PATCHES.tsv", "r", _SH_DENYNO); if (!f) { glog("patches: PATCHES.tsv is missing"); ++bad; }
    else {
        u32 rows = 0, open = 0; std::string must, later;
        while (fgets(l, sizeof l, f)) {
            ++rows; const char* c[6] = {l}; int k = 1; for (char* p = l; *p && k < 6; ++p) if (*p == '\t') { *p = 0; c[k++] = p + 1; }
            if (k == 6 && !strncmp(c[0], "clean:", 6)) { if (!rep_on(c[0] + 6, strtoul(c[2], nullptr, 16))) later += std::string(" | ") + c[3] + " (switch " + (c[0] + 6) + ")"; continue; }
            if (k < 6 || strncmp(c[0], "open", 4)) continue;
            ++open; if (c[0][4] == '!') { ++bad; must += std::string(" | ") + c[3]; } else later += std::string(" | ") + c[3];
        }
        fclose(f); glog("patches: %u rows, %u open. Needed:%s. Later:%s", rows ? rows - 1 : 0, open, must.empty() ? " none" : must.c_str(), later.empty() ? " none" : later.c_str());
    }
    if (bad && strict) gstop(nullptr, "patches: %d problem(s), see the lines above (strict=1 in boot/paths.txt)", bad);
    return bad;
}
void patches_args(const char* text) {                                      // the game's own options (old: AlterBSP). Only when the image is loaded: elsewhere this is not our memory
    const Site& s = g_site[0]; if (memcmp(gp(s.va), s.b, s.n)) return;
    strncpy_s(gp<char>(IMAGE_COMMAND_LINE), 1024, text, _TRUNCATE); glog("patches: command line for the game: \"%s\"", gp<char>(IMAGE_COMMAND_LINE));
}
}
