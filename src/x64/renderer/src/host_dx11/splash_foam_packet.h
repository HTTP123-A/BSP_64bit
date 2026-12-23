// splash_foam_packet.h - V6 (22/12): shell splashes that leave foam in the ocean wake foam history (visual_realism_1222.md J6).
// Sender: clean/own/fx/splash_foam.cpp (fx::splash_foam::push, flushed once per game update after 0x4C40A0). Receiver: the r4 renderer
// (renderer/src/host_dx11/bsp_r4host_wake.inl wakeh::onSplash -> cbSplash at b5 of CS_WakeFoam, wake_foam_cs.hlsl).
// Fixed-width fields only, no pointers (same rule as ship_wake_packet.h). The renderer sets kHostCapSplashFoam only with [v] ocean_v5=1,
// ocean_v5_wake=1 and ocean_v5_splash_foam=1 (default); without the bit nothing is sent. Layout checked by tools/checks/splash_foam_check.py.
#pragma once
#include <cstdint>

namespace splash {
constexpr uint16_t OP_SPLASH_FOAM = 0x1B4;       // Head + Seed[count], once per game update that had splashes (0x1B2 ship wake, 0x1B3 trace state)
constexpr uint32_t kHostCapSplashFoam = 2048;    // R4Header::reserved[r7s::kHostCapsIndex] (taken: 1, 2, 16, 32, 64, 128, 256 sea scene, 512/1024 island life, 0x4000 weather; B20.8: was 256 = kHostCapSeaScene)
constexpr uint32_t kMaxSeeds = 32;               // = fx::splash_foam::kMostSeedsPerUpdate = SPLASH_MAX of wake_foam_cs.hlsl
constexpr uint32_t kVersion = 1;

#pragma pack(push, 4)
struct Head {
    uint32_t count, version;                     // seeds that follow (1..kMaxSeeds), version 1
    uint32_t update, dropped;                    // sender's update number; seeds it dropped so far (full packet), for the renderer log
};
struct Seed {                                    // 16 bytes, game world x / z (y up), machine metres (1 shown km = 500 m)
    float x, z;
    float radius;                                // disc radius (m), > 0
    float strength;                              // foam at the centre, 0..1
};
#pragma pack(pop)
static_assert(sizeof(Head) == 16 && sizeof(Seed) == 16, "splash foam packet layout");
}  // namespace splash
