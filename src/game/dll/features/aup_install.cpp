// aup_install.cpp (L 11/12): installs the claude3 audio port (modules/audio_port, job port_audio_1211, 29 functions: 2D/3D
// channels, FMOD Event, listener, SoundSystem_Update; harness PC24/PC53 0 off, ABI 0 errors). L re-checked all 29 rows with
// tools/hookcheck.py against out/game/bsp_hybrid.exe: prologue bytes equal, every reachable ret == pop; no SEH prologues.
// [audio_port] replace=1 (default 0 = nothing), enable_mask = hex bit mask of site numbers (default all; HOOK_NOTES groups:
// 2D channel bits 1-6,11-16; 3D channel/event 7,8,17-22,27; event/params 23-26). Round 3 (84 sites, ids to 127 via enable_mask_hi): seh=1 adds the 30 sites
// with an SEH-frame prologue (default 0). CHUA THU in game.
#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct AupSite { int fn; uint32_t addr; int pop; void* entry; const char* name; int n; unsigned char prolog[12]; };   // same layout in round 3
extern const AupSite aup32_sites[];
extern const int aup32_nsites;
extern volatile long aup32_calls[128];   // round 3: ids 0..127
extern volatile long aup32_pc53[128];
}

namespace ultra::aupport {
namespace {
const uint32_t kSeh[] = {0xA7BD90, 0xA89C80, 0xA7DC70, 0xA7C480, 0xA7E490, 0xA7BFE0, 0xA7E0D0, 0xA7DE10, 0xA85440,
                         0xA7BBE0, 0xA83850, 0xA7F2F0, 0xA7D120, 0xA83120, 0xA83FD0, 0xA84D70, 0xA7C740, 0x4C7FA0,
                         0x4C9870, 0x4C1B90, 0x5B7FC0, 0x702CC0, 0x5B8C30, 0x5BBC10, 0x5BC640, 0x5F59F0, 0x65FAA0,
                         0x8D5430, 0x97DC80, 0x985C50};   // check_sites 11/12 round 3: 30 SEH-frame prologues   // round 2: SEH-frame prologue (hookcheck scan 11/12), C++ builds none
bool IsSeh(uint32_t a) { for (uint32_t s : kSeh) if (s == a) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < 128; k++) { n += aup32_calls[k]; p53 += aup32_pc53[k]; used += aup32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK audioport_hooked=%ld audioport_calls=%lld audioport_used=%d audioport_pc53=%lld", g_ok, n, used, p53);
}
}  // namespace

void Install() {
    if (!IniInt("audio_port", "replace", 0)) return;
    char buf[64];
    IniString("audio_port", "enable_mask", "0xFFFFFFFFFFFFFFFF", buf, sizeof buf);
    const unsigned long long mask = _strtoui64(buf, nullptr, 0);
    char bufHi[64];
    IniString("audio_port", "enable_mask_hi", "0xFFFFFFFFFFFFFFFF", bufHi, sizeof bufHi);   // ids 64..127 (round 3)
    const unsigned long long maskHi = _strtoui64(bufHi, nullptr, 0);
    const bool seh = IniInt("audio_port", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0;
    for (int k = 0; k < aup32_nsites; k++) {
        const AupSite& s = aup32_sites[k];
        if (s.fn < 0 || s.fn > 127 || !(s.fn < 64 ? ((mask >> s.fn) & 1) : ((maskHi >> (s.fn - 64)) & 1))) { ++off; continue; }
        if (IsSeh(s.addr) && !seh) { ++sehOff; continue; }
        char nm[96]; snprintf(nm, sizeof nm, "audio_port %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, (uint32_t)s.n, s.entry, &aup32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("audio_port: %d of %d sites REPLACED by the C++ port (%d off by mask, %d SEH off - seh=1, %d failed) - claude3 port_audio_1211, CHUA THU", ok, aup32_nsites, off, sehOff, bad);
    if (ok) CompRegister("audioport", "replace", &Comp);
}
}  // namespace ultra::aupport
