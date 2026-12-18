// frame_packet.cpp (parallel_frame_1312, 13/12/2026, CHUA THU in game) - game glue of the frame packet, piece 1 = shadow atlas (SHBU).
// [frame_packet]
//   shadow=0         0 = today (default: no shared memory, no record, Bind / Begin / hooks cost one global test each)
//                    1 = new way (packet), 2 = compare (the old way still draws; the host checks the packet against it)
//   drsh=0 scne=0 refl=0   the same switch (0, 1, 2) for the depth pre-pass, the main scene and the reflection (render64_e2_1312)
//   gui=0            the same switch for the interface (GUI effects drawn in the scene pass), needs scne != 0
//   walk=0           E2, needs shadow != 0: 1 = one scene walk for the 4 shadow cascades, 2 = compare (walk beside the 4 old ones)
//   ab_frames=0      N: blocks of N frames old way / new way in turn, main-thread ms of both in "frame_packet A/B ms"
//   key_check=3      switch 1: a mesh + material is compared by the host in its first N frames before it is drawn from the packet
//   check_frames=60  mode 1: the first N frames after each table generation run as compare (the host learns materialBad)
//   log_every=600    frames between "frame_packet A/B" lines
//   gen_on_native=0  1 = every native retire (r4shadow SpGenBump site) restarts the keys (FP_DESIGN text); 0 = only when the
//                    retired r4 id was used by an observed shadow draw (SpGenBump fires ~5x per frame: a68 flight, short_path.cpp)
//   special=1        0 = the special pass [effect+138h] (mode-2 pass of a material) stays the old way
// Off when [render_core] short_path != 0 (both replace the same Bind; logged), when [r4] enabled=0 or Bind 0xB44750 is not hooked.
#include "frame_packet.h"
#include "../ultra.h"
#include <intrin.h>
#include <cstdio>
#include <cstring>

namespace ultra::rendercore {
extern bool g_fpBindHooked;                                   // render_core_install.cpp: the Bind entry 0xB44750 is ours
void FpWorld(std::uint32_t node, std::uint32_t out[16]);      // render_core_game32.cpp: render_core::NodeWorldLinear
void FpState(std::uint32_t pass, std::uint32_t entry, std::uint32_t stages);   // render_core::ApplyPassStateLinear
std::uint32_t FpBlocks(std::uint32_t pass, std::uint32_t entry, std::uint32_t pairs);   // render_core::EntryBlocksLinear
std::uint32_t FpBindMesh(std::uint32_t entry);                // render_core::BindMeshLinear
std::uint32_t FpFade(std::uint32_t entry);                    // render_core::EntryFadeLinear
}

namespace ultra::fpk {
namespace {
bool g_installed;
W NativeTid() { return static_cast<W>(__readfsdword(0x24)); }
void ExitLog() { LogStats(true); }
// rdtsc ticks per ms, measured against QPC since Install (invariant TSC)
LARGE_INTEGER g_q0, g_qf;
std::uint64_t g_t0;
std::uint64_t TicksPerMs() {
    LARGE_INTEGER q; QueryPerformanceCounter(&q);
    const std::uint64_t t = __rdtsc() - g_t0, us = static_cast<std::uint64_t>(q.QuadPart - g_q0.QuadPart) * 1000 / static_cast<std::uint64_t>(g_qf.QuadPart);
    return us ? t / us : 0;
}
int Switch(const char* key) {
    const int v = IniInt("frame_packet", key, 0);
    if (v >= 0 && v <= 2) return v;
    Log("frame_packet: [frame_packet] %s=%d is not 0, 1 or 2: off", key, v);
    return 0;
}
}  // namespace

void Install() {
    Config c{};
    c.mode = Switch("shadow");
    c.drsh = Switch("drsh");
    c.scne = Switch("scne");
    c.refl = Switch("refl");
    c.walk = c.mode ? Switch("walk") : 0;
    c.abFrames = IniInt("frame_packet", "ab_frames", 0);
    c.keyCheck = IniInt("frame_packet", "key_check", 3);
    c.checkFrames = IniInt("frame_packet", "check_frames", 60);
    c.logEvery = IniInt("frame_packet", "log_every", 600);
    c.genOnNative = IniInt("frame_packet", "gen_on_native", 0);
    c.cost = IniInt("frame_packet", "cost", 0);
    c.ahead = IniInt("frame_packet", "ahead", 1);
    c.allowSpecial = IniInt("frame_packet", "special", 1);
    c.gui = c.scne ? Switch("gui") : 0;
    if (c.abFrames < 0) c.abFrames = 0;
    const char* off = nullptr;
    if (IniInt("render_core", "short_path", 0)) off = "[render_core] short_path is on (same Bind entry)";
    else if (!IniInt("r4", "enabled", 0)) off = "[r4] enabled=0 (no ring, no host)";
    else if (!rendercore::g_fpBindHooked) off = "Bind 0xB44750 is not hooked ([render_core] enabled/replace)";
    if (!c.Any() || off) {
        Log("frame_packet: off (today's path)%s%s", c.Any() ? ": " : "", c.Any() ? off : "");
        return;
    }
    SetHooks(&rendercore::FpWorld, &NativeTid, 0);
    SetStateHooks(&rendercore::FpState, &rendercore::FpFade, &rendercore::FpBlocks, &rendercore::FpBindMesh);
    QueryPerformanceFrequency(&g_qf); QueryPerformanceCounter(&g_q0); g_t0 = __rdtsc();
    SetTickRate(&TicksPerMs);
    if (!Configure(c, &Log)) { Log("frame_packet: out of memory for the tables: off"); return; }
    g_installed = true;
    AddFlush(&ExitLog);
    Log("frame_packet: shadow=%d drsh=%d scne=%d refl=%d gui=%d walk=%d ab_frames=%d key_check=%d check_frames=%d log_every=%d gen_on_native=%d special=%d: "
        "waits for the r4 ring and a host with the frame packet bit (CHUA THU)", c.mode, c.drsh, c.scne, c.refl, c.gui, c.walk, c.abFrames, c.keyCheck,
        c.checkFrames, c.logEvery, c.genOnNative, c.allowSpecial);
}

void OnRingStart(W gamePid, const Recorder& rec) {
    if (!g_installed || g_on) return;
    char name[64];
    sprintf_s(name, "Local\\bsp_fp_%lu", static_cast<unsigned long>(gamePid));
    HANDLE h = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, fp::kMappingBytes, name);
    if (!h) { Log("frame_packet: CreateFileMapping %s failed %lu: off", name, GetLastError()); return; }
    const bool existed = GetLastError() == ERROR_ALREADY_EXISTS;
    auto* base = static_cast<unsigned char*>(MapViewOfFile(h, FILE_MAP_ALL_ACCESS, 0, 0, fp::kMappingBytes));
    if (!base) { Log("frame_packet: MapViewOfFile %s failed %lu: off", name, GetLastError()); CloseHandle(h); return; }
    if (existed) std::memset(base, 0, fp::kMappingBytes);   // a new mapping is zero already
    Attach(base, gamePid, rec);                              // the handle stays open for the session (the host opens the name)
    Log("frame_packet: shared memory %s %u KB (header %u, 3 slots of %u KB, %u meshes, %u materials); objects go into it only "
        "when the host sets caps bit %u and hostOpen=1", name, fp::kMappingBytes >> 10, fp::kHeaderBytes, fp::SlotLayout::kBytes >> 10,
        fp::kMaxMeshes, fp::kMaxMaterials, fp::kHostCapFramePacket);
}
}  // namespace ultra::fpk
