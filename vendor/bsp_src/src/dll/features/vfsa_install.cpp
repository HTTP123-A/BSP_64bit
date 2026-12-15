// vfsa_install.cpp (L 11/12): installs the claude3 vfs/asset port (modules/vfs_asset, job port_vfs_asset_1211, 53 functions,
// harness PC24/PC53 0 off, ABI checked by run_vfsa.py --abi). L re-checked all 53 rows with tools/hookcheck.py against
// out/game/bsp_hybrid.exe: prologue bytes equal, every reachable ret == pop (tail jumps followed). No overlap with
// VFSHOOK / VFS64 (HOOK_NOTES).
// [vfs_asset] replace=1 (default 0 = nothing), enable_mask / _hi / _hi2 / _hi3 = hex masks of sites 0-255 (default all; round 3: 108 sites, fn to 111), seh=1 to include
// the 13 functions whose exe version has an SEH frame (HOOK_NOTES: the C++ builds none; switch them on last, default off).
// CHUA THU in game.
#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>

extern "C" {
struct Vfsa32Site { int fn; uint32_t addr; uint8_t n; uint8_t prolog[11]; uint8_t pop; void* entry; const char* name; };
extern const Vfsa32Site vfsa32_sites[];
extern const int vfsa32_nsites;
extern volatile long vfsa32_calls[256];   // round 3: vfsa32_nfn = 256
extern volatile long vfsa32_pc53[256];
extern const int vfsa32_nfn;
extern volatile long vfsa_diag;                                   // [vfs_asset] diag=1 (port round 2)
extern void(__cdecl* volatile vfsa_diag_log)(const char* line);
extern volatile int vfsa32_lift_checks;                          // o_port_entry_cost step a: [hook] lift_checks
}

namespace ultra::vfsaport {
namespace {
volatile LONG g_diagLines;   // 11/12 (coordinator): cap the diag log - first 200 lines, then a count only
void __cdecl DiagLog(const char* line) {
    const LONG n = InterlockedIncrement(&g_diagLines);
    if (n <= 200) Log("vfs_asset diag: %s", line);
    else if (n == 201) Log("vfs_asset diag: more than 200 lines - only counted from now (BSPCHECK vfsaport_diag_lines)");
}
const uint32_t kSeh[] = {0xBF3770, 0xBF5190, 0xBE4620, 0xBEE690, 0xBDF4C0, 0xBDD440, 0xBDD6E0, 0xBDF310, 0xBDD0A0,
                         0xB4B1E0, 0xB49B60, 0xB49C70, 0xB4B6F0, 0x84FCE0, 0xBF52A0, 0xBDBC70, 0xBDC680, 0xBE7CD0,
                         0x469BF0, 0xB89FE0, 0x71AED0, 0xB86780, 0x71ABB0, 0xB7FF80, 0xA789C0, 0x7FA220, 0x719000,
                         0x71ACD0, 0x71B5C0, 0x6FAF00, 0xA85500, 0x991310, 0xBF09B0, 0xBB5000, 0x9C2D00, 0x991CE0,
                         0xA86B40, 0x46CF40, 0x768530, 0x5BAF30, 0x8D9F20, 0x7B3000, 0x970FF0, 0x44BE50, 0x96CF10,
                         0x9A6D40, 0xA874D0, 0xA83450, 0xA78FB0, 0xA835B0, 0xA86BF0, 0x7FC9F0, 0xA82EA0, 0xA87060,
                         0xA87390, 0x7FEFE0, 0xB891A0, 0x719080, 0xB19F90, 0x717250, 0xB7F430, 0x71B3E0, 0xB89DB0,
                         0x7175D0, 0xB80720, 0xB811C0, 0xBE0FC0, 0xBD3EC0, 0xBE1F60, 0xBB5F40, 0xBE7FA0, 0xBE6EE0,
                         0xBB97B0, 0xBDE9C0, 0xBE6760, 0xBB5910, 0xBE0080};   // HOOK_NOTES.md: exe has an SEH frame
bool IsSeh(uint32_t a) { for (uint32_t s : kSeh) if (s == a) return true; return false; }
volatile LONG g_ok;
void Comp(CompStats& s) {
    long long n = 0, p53 = 0; int used = 0;
    for (int k = 0; k < vfsa32_nfn; k++) { n += vfsa32_calls[k]; p53 += vfsa32_pc53[k]; used += vfsa32_calls[k] > 0; }
    s.calls = n; s.mode = "replace";
    Log("BSPCHECK vfsaport_hooked=%ld vfsaport_calls=%lld vfsaport_used=%d vfsaport_pc53=%lld vfsaport_diag_lines=%ld", g_ok, n, used, p53, g_diagLines);
}
}  // namespace

void Install() {
    if (!IniInt("vfs_asset", "replace", 0)) return;
    vfsa32_lift_checks = IniInt("hook", "lift_checks", 0) ? 1 : 0;   // once, before any HookJmp (1 = today's counters)
    if (IniInt("vfs_asset", "diag", 0)) { vfsa_diag_log = &DiagLog; vfsa_diag = 1; }   // B495E0: count >= 32 / slot returned twice (crash 02:57 suspect)
    char buf[64];
    unsigned long long masks[4];   // enable_mask, _hi, _hi2, _hi3 = sites 0-63, 64-127, 128-191, 192-255 (default all)
    const char* keys[4] = {"enable_mask", "enable_mask_hi", "enable_mask_hi2", "enable_mask_hi3"};
    for (int m = 0; m < 4; m++) { IniString("vfs_asset", keys[m], "0xFFFFFFFFFFFFFFFF", buf, sizeof buf); masks[m] = _strtoui64(buf, nullptr, 0); }
    const bool seh = IniInt("vfs_asset", "seh", 0) != 0;
    int ok = 0, bad = 0, off = 0, sehOff = 0;
    for (int k = 0; k < vfsa32_nsites; k++) {
        const Vfsa32Site& s = vfsa32_sites[k];
        if (s.fn < 0 || s.fn >= vfsa32_nfn || s.fn > 255 || !((masks[s.fn >> 6] >> (s.fn & 63)) & 1)) { ++off; continue; }
        if (s.addr == 0xBF52A0) { ++off; continue; }   // indirect jump at BF52E7, not verifiable (check_sites 11/12)
        // 0x7F9500: the exe tail-jumps through [0xF87458]; round 3 port calls that void(void) callback and returns (same effect)
        if (IsSeh(s.addr) && !seh) { ++sehOff; continue; }
        char nm[96]; snprintf(nm, sizeof nm, "vfs_asset %s", s.name);
        if (HookJmpCounted(nm, s.addr, s.prolog, s.n, s.entry, &vfsa32_calls[s.fn])) ++ok; else ++bad;
    }
    g_ok = ok;
    Log("vfs_asset port: %d of %d sites REPLACED by the C++ port (%d off by mask, %d SEH sites off - seh=1 to include, %d failed) - claude3 port_vfs_asset_1211, CHUA THU",
        ok, vfsa32_nsites, off, sehOff, bad);
    if (ok) CompRegister("vfsaport", "replace", &Comp);
}
}  // namespace ultra::vfsaport
