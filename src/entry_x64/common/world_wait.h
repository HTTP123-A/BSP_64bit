// world_wait.h - C1 readers (claude_sub world_readers, 14/12/2026): read the world mirror AT ONE GIVEN worker frame. CHUA THU in game.
// The DLL publishes a mirror frame at the moment its 32-bit caller needs the positions (dll\features\world_reader.cpp: start of the
// fixed step), and puts the number of that frame into its question. The mirror thread needs some 10-100 us to copy and apply it, so the
// logic thread waits here (bounded) until the 64-bit world IS that frame. Any other frame is refused: a reader never gets positions of
// another tick without saying so. Worker side only (x64); no windows.h (see world_access.h).
#pragma once
#include <chrono>
#include <cstdint>
#include <thread>
#include "world_access.h"
#include "../host/world64.h"

namespace wacc {

enum : uint32_t { kFrameOk = 0, kFrameNoMirror = 1, kFrameLate = 2, kFrameNewer = 3 };
struct FrameWait { uint32_t result = kFrameNoMirror, haveFrame = 0, haveStep = 0, waitedUs = 0; };

// one unit's row in the frame of `world`: nullptr + why when the reader must ask the old way
enum : uint32_t { kRowOk = 0, kRowMissing = 1, kRowStalePose = 2 };
inline const float* RowPos(const w64::World& w, uint32_t key, uint32_t& why) {
    const w64::EntityId e = w.FindKey(key);
    const w64::Unit* u = e ? w.unit.Get(e) : nullptr;
    const w64::Body* b = e ? w.body.Get(e) : nullptr;
    if (!u || !b || u->seenFrame != w.frameNo + 1) { why = kRowMissing; return nullptr; }
    if (u->flags & 4u) { why = kRowStalePose; return nullptr; }   // wlink::kFlagPoseStale >> 16: the exe would refresh it first
    why = kRowOk;
    return b->Pos();
}

}  // namespace wacc
