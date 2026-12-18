// world_reader.cpp - C1 readers (claude_sub world_readers, 14/12/2026): WHEN the world mirror is written for our 64-bit readers.
// CHUA THU in game.
//
// The mirror's own point is r4shadow FrameEnd. That frame is NOT what the bots read. Fixed step 0x875BB0 (0.05 s), poses +CCh..+107h:
//   0x8079B0 recon (every 3 s: the sensor)      the pose drawn last: ahead of the last step by the rest of the clock at that drawn frame
//   wave 1  0x8750A0  node vt+4(0.05), vt+0Ch   every unit's pose := exactly the step's
//   wave 2  0x875B90  sub nodes: directors, bots and guns READ the poses (gunbot: 0x71F290 -> 0x9F5DA0 -> 0x9F5B70)
//   wave 3  0x874FE0, Dyn ..                    the step itself
//   after the steps  0x875160 vt+4(rest)        poses moved on by the rest of the clock for drawing; then FrameEnd
// Flight A101 compared the bots' poses with the FrameEnd frame: 910 of 910 differed, all by the same ~0.11 step of their own movement.
// So the bots' frame is written between wave 1 and wave 2. Both waves are over when their calls return: no job runs here.
// The place is the C++ walk of the waves, [fast_lists] tick=1 (default) with [rest_lift3] lifting 0x875BB0: fast_lists::after_wave.
// The write is world::PublishNow(): an extra frame. Frames of one step carry the same gameFrame; readers ask for a frame by its number.
#include "world_reader.h"
#include <windows.h>
#include "ultra.h"
#include "world_publish.h"
#include "../../entry_x64/common/world_link.h"

namespace fast_lists { extern void(__cdecl* after_wave)(int wave); extern volatile long tick_on; }   // modules\fast_lists\src\fast_lists.cpp

namespace ultra::world::reader {
namespace {
const wlink::WorldBlock* g_b;
FrameFn g_after;
long g_steps, g_written, g_notWritten, g_logged;
LONGLONG g_qpcSum, g_qpcMax;

uint32_t Step() { return *reinterpret_cast<const volatile uint32_t*>(0xF876B0); }

void __cdecl AfterWave(int wave) {   // game thread, inside 0x875BB0
    if (wave != 1) return;
    const uint32_t step = Step();
    InterlockedIncrement(&g_steps);
    LARGE_INTEGER t0, t1;
    QueryPerformanceCounter(&t0);
    const uint32_t l0 = g_b ? wlink::LoadAcquire(&g_b->h.latest) : 0;
    world::PublishNow(nullptr);
    const uint32_t l1 = g_b ? wlink::LoadAcquire(&g_b->h.latest) : 0;
    QueryPerformanceCounter(&t1);
    const LONGLONG dq = t1.QuadPart - t0.QuadPart;
    g_qpcSum += dq; if (dq > g_qpcMax) g_qpcMax = dq;
    const bool ok = l1 != l0 && l1 && g_b->frame[(l1 - 1) & 1].h.gameFrame == step;
    if (ok) InterlockedIncrement(&g_written);
    else {
        const char* why = !g_b ? "no mirror section (no BSP.exe)" : "the mirror frame was not written (walk refused, or the mirror is off: see the world: lines)";
        InterlockedIncrement(&g_notWritten);
        if (g_logged++ < 40) Log("world reader: step %u: %s", step, why);
    }
    g_after(step, ok, ok ? l1 - 1 : 0);
}

void Flush() {
    if (!g_steps) Log("world reader: NO frame was written for the bots: the C++ walk of the step's waves never ran ([fast_lists] tick=%ld, needs 1 and [rest_lift3] replace=1)",
                      fast_lists::tick_on);
    LARGE_INTEGER f; QueryPerformanceFrequency(&f);
    const double us = 1e6 / double(f.QuadPart);
    Log("BSPCHECK world_reader steps=%ld written=%ld not_written=%ld write_avg_us=%.1f write_max_us=%.1f", g_steps, g_written, g_notWritten,
        g_steps ? double(g_qpcSum) * us / g_steps : 0.0, double(g_qpcMax) * us);
}

}  // namespace

void AttachEarly() {
    char name[96];
    const DWORD n = GetEnvironmentVariableA(wlink::kEnvName, name, sizeof name);
    if (!n || n >= sizeof name) return;
    HANDLE m = OpenFileMappingA(FILE_MAP_READ, FALSE, name);
    auto* b = m ? static_cast<const wlink::WorldBlock*>(MapViewOfFile(m, FILE_MAP_READ, 0, 0, sizeof(wlink::WorldBlock))) : nullptr;
    if (m) CloseHandle(m);   // the view keeps the section
    if (b && (wlink::LoadAcquire(&b->h.magic) != wlink::kMagic || b->h.version != wlink::kVersion || b->h.totalBytes != sizeof(wlink::WorldBlock))) {
        UnmapViewOfFile(b);   // world::Attach logs the version difference
        b = nullptr;
    }
    g_b = b;
}

void ArmEveryStep(FrameFn after) {
    g_after = after;
    fast_lists::after_wave = &AfterWave;
    AddFlush(&Flush);
    Log("world reader: a mirror frame is written after wave 1 of every fixed step, before the bots' wave 2 ([fast_lists] tick=1)");
}

bool Ready(const char*& why) {
    if (!g_b) { why = "no world mirror (the game runs without BSP.exe, or its section was refused)"; return false; }
    const uint32_t st = g_b->h.workerState;
    if (st == wlink::kWorkerNone) { why = "this DLL does not write the mirror (section refused: see the world: lines)"; return false; }
    if (st == wlink::kWorkerOff) { why = "the mirror is off for this run (BSP.exe gone, or too many refused frames: see the world: lines)"; return false; }
    return true;
}
bool FrameNow(uint32_t& frameNo, const char*& why) {
    if (!Ready(why)) return false;
    if (world::PublishNow(&frameNo)) return true;
    why = "the mirror frame was not written (walk refused, over the row cap, or not the game thread: see the world: lines)";
    return false;
}

bool InFixedStep() { return *reinterpret_cast<const volatile uint8_t*>(0xF876A1) != 0; }
}  // namespace ultra::world::reader
