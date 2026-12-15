// cascade_walk.h (render64_e2_1312 E2, 14/12/2026; CHUA THU in game). x86 only.
// The shadow atlas has 4 cameras (A8EA20); the exe walks the whole scene once for each of them (0xB72190, four jobs run one after the
// other on the main thread, A8EC8C). With [frame_packet] walk=1 the first of the four walks does the work of all: every node is visited
// once with the set of cascades that still see it, and a surface the host can draw goes into the frame packet ONCE, with that set as a
// mask (fpk::WalkObject). Everything else gets its 40-byte entry in each cascade's queue exactly as before, in the same order.
#pragma once
#include <cstdint>

namespace fast_scene {
// Called by Traverse for a camera of kind 2 while the frame packet is on. true: this camera's walk is done.
bool CascadeWalk(std::uint32_t scene, std::uint32_t ctx);
}
