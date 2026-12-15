// gw_spatial_fast.cpp - counters and log of gw_spatial_fast.h (claude_sub world_motion, 14/12/2026).
// Hooks nothing itself: the game_world entries 0x98BDB0 / 0x98BC70 run it, so it needs [game_world] replace=1.
#include "ultra.h"
#include "gw_spatial_fast.h"

namespace gw::spf {
Counters cnt{};
static void Flush() {
    if (!cnt.nodes) { ultra::Log("BSPCHECK spatial: no node refreshed"); return; }
    ultra::Log("BSPCHECK spatial steps=%ld nodes=%ld general_code_pc53=%ld", cnt.steps, cnt.nodes, cnt.general);
}
void Install() {
    if (*reinterpret_cast<const volatile u8*>(0x98BDB0) != 0xE9 || *reinterpret_cast<const volatile u8*>(0x98BC70) != 0xE9)
        ultra::Log("SPATIAL: 0x98BDB0 / 0x98BC70 are the exe's own ([game_world] replace=1 needed)");
    ultra::AddFlush(&Flush);
}
}  // namespace gw::spf
