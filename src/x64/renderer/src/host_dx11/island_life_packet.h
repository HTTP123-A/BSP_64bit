// island_life_packet.h - island life (J8 of docs/proposals/visual_realism_1222.md, 22/12): the wind for the foliage sway and the birds near islands.
// Sender: clean/own/fx/birds.cpp (module "island_life", bsp_ultra.ini [island_life]), once per picture, from the sky step of the scene.
// Receiver: the r4 renderer (renderer/src/host_dx11/bsp_r4host_birds.inl): the wind goes into cbFix.g_life of the patched foliage shaders
// (renderer/shaders/island_life), the birds into one instanced draw after the sea draw (needs [v] ocean_v5=1).
// Fixed-width fields only, no pointers (same rule as frame_packet.h). The renderer sets kHostCapIslandLife; without it nothing is sent.
#pragma once
#include <cstdint>

namespace island {
constexpr uint16_t OP_ISLAND_LIFE = 0x1B6;    // Head + Bird[count] (0x1B2 ship wake, 0x1B3 host state in traces, 0x1B0/0x1B1 particles)
constexpr uint32_t kHostCapIslandLife = 512;  // R4Header::reserved[r7s::kHostCapsIndex]: the renderer reads the packet (wind for the foliage)
constexpr uint32_t kHostCapBirds = 1024;      // ... and can draw the birds (feature level 11_0: structured buffer in the VS); 1, 2, 16, 64, 128 are taken
constexpr uint32_t kMaxBirds = 256;           // the pool of the sender; the renderer draws at most this many
constexpr uint32_t kVersion = 1;
enum Flags : uint32_t { kWind = 1, kColour = 2, kBirds = 4 };   // foliage_wind, foliage colour variation, birds on

#pragma pack(push, 4)
struct Head {
    uint32_t count, version, flags, frame;    // frame: the sender's ring frame
    float windX, windZ;                       // wind along the ground, m/s (0 = calm: no sway)
    float time;                               // game seconds since the scene began (the sway clock; stops while the game is paused)
    float spare;
};
struct Bird {                                 // 32 bytes, world metres, y up
    float x, y, z, yaw;                       // yaw: heading, radians, 0 = +z, pi/2 = +x
    float flap;                               // wing angle now (radians, up > 0)
    float bank;                               // roll about the body axis (radians, right wing down > 0)
    float span;                               // wing span (m)
    uint32_t kind;                            // 0 tern / booby (white, grey wings), 1 frigatebird (black, long forked tail)
};
#pragma pack(pop)
static_assert(sizeof(Head) == 32 && sizeof(Bird) == 32, "island life packet layout");
}  // namespace island
