// sea_scene_packet.h - the scene of the mission for the sea colours of the renderer (job J3, 22.12: sea colour by region, ocean_v5/sea_presets.tsv).
// Sender: clean/own/fx/ship_wake.cpp (module "ship_wake", same game update as the ship list): the mission's scene file, when it changes and
// every 600 pictures (a renderer started again gets it too). Receiver: bsp_r4host.cpp (seaScene), only with [v] ocean_v5=1 and ocean_v5_region=1.
// Fixed-width fields only, no pointers (same rule as frame_packet.h). The renderer sets kHostCapSeaScene; without it nothing is sent.
#pragma once
#include <cstdint>

namespace seasc {
constexpr uint16_t OP_SEA_SCENE = 0x1B5;      // Scene, once per mission (and every 600 pictures). Was 0x1B3 = OP_HOST_STATE of traces (bsp_r4host_wake.inl); 0x1B4 is vflak splash foam, 0x1B6 island life, 0x1B8 weather
constexpr uint32_t kHostCapSeaScene = 256;    // R4Header::reserved[r7s::kHostCapsIndex] (1, 2, 16, 32, 64, 128 are taken)

#pragma pack(push, 4)
struct Scene {
    uint32_t version;                         // 1
    char path[124];                           // the mission's scene file as the game names it ("universe/Scenes/missions/IJN/ijn_12_panama.scn"), 0-terminated
};
#pragma pack(pop)
static_assert(sizeof(Scene) == 128, "sea scene packet layout");
}  // namespace seasc
