// short_path.h (short_path_build_1312 helper B, DX11 13/12) - the short draw path for B44750 (Bind). CHUA THU in game.
// A fast draw = ONE sp::Program (short_path_ops.h): the exact device calls the old way (B44750 -> renderer setters ->
// B43410 -> draw slot) would make, in its order, issued by the r4 recorder under one lock. The renderer caches, refcounts,
// constant mirror, node caches and [108FBF4h] are kept exactly as the old way leaves them, so old and fast draws mix freely.
// No windows.h / d3d9.h here (module code). Called by src\ultra\features\render_core_game32.cpp (Bind) and r4shadow.cpp.
#pragma once
#include <cstdint>
#include "short_path_ops.h"

namespace sp {
// groups: bit0 shadow, bit1 reflect, bit2 drsh, bit3 scne. S1 implements shadow; GroupOf() classifies all for the counters.
enum Group : int { GR_SHADOW = 0, GR_REFLECT = 1, GR_DRSH = 2, GR_SCNE = 3, GR_UNKNOWN = 4, GR_COUNT = 5 };

struct Settings {
    int mode;           // [render_core] short_path: 0 off, 1 fast, 2 checking (old way draws, prediction compared)
    unsigned groups;    // short_groups bits (see Group)
    int checkFrames;    // short_check_frames: mode 1, first N frames after each mission start run as checking
    int ab;             // short_ab: mode 1, alternate fast / old way every N frames and log both halves
    // helper B additions (zero = default, so an aggregate init with the 4 fields above keeps working):
    void (*log)(const char* fmt, ...);   // log sink (ultra::Log); null = no log lines
    int fastSpecial;    // 1 = mode-2 special passes ([effect+138h], B45372..B45384) may go fast; 0 = old way (BRIEF decision 3)
};
extern volatile int g_on;   // 0 = off; the Bind entry tests only this

void Configure(const Settings&);   // once, at install (main thread or loader, before the first Bind)
using OldWayFn = void (*)(std::uint32_t pass, std::uint32_t entry, std::uint32_t arg);
void Bind(std::uint32_t pass, std::uint32_t entry, std::uint32_t arg, OldWayFn oldWay);   // fast, or calls oldWay
void OnFrame(double frameMs);      // main thread, once per frame
void OnMissionStart();             // restarts short_check_frames
void ReleaseAll(const char* why);  // drop every packet and its refs (mission unload, device Reset); bumps the generation
void LogStats(bool atExit);        // BSPCHECK lines
int GroupOf(std::uint32_t pass, std::uint32_t entry);   // GR_*; see the GROUP PREDICATE comment in short_path.cpp

// ---- offline test interface (J\test). Production code never calls these.
namespace test {
using InvokeFn = std::uint32_t (*)(std::uint32_t target, std::uint32_t self, const std::uint32_t* args, std::uint32_t n);
// guest memory = base + guest address (0 in the game DLL); invoke = exe call (thiscall self / stdcall args);
// threadId = current thread id (the DLL reads the TEB). Any argument 0 keeps the current one.
void SetGuest(std::uintptr_t base, InvokeFn invoke, std::uint32_t (*threadId)());
struct Counts {
    std::uint64_t draws[GR_COUNT], fast[GR_COUNT], builds, flushes, compared, diffs, packets, submitFail, undone;
    std::uint64_t reason[64];
};
Counts Get();
const char* ReasonName(int r);
void Reset();                      // forget everything (tables, counters), as after Configure
#ifdef SP_MUTATIONS
extern int g_mutation;             // one invalidation / sync rule removed (see kMutName in short_path.cpp)
int MutationCount();
const char* MutationName(int m);
#endif
}  // namespace test
}  // namespace sp
