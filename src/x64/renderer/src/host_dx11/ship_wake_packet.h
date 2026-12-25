// ship_wake_packet.h - the per-frame ship list for the wake in the ocean shader (S0 of BSP_Source docs/proposals/ship_wake_design.md).
// Sender: clean/own/fx/ship_wake.cpp (module "ship_wake", [ship_wake] enabled=1 in clean/replace.ini, default off).
// Receiver: the r4 renderer (renderer/src/host_dx11/bsp_r4host_wake.inl), used only with [v] ocean_v5=1 and ocean_v5_wake=1.
// Fixed-width fields only, no pointers (same rule as frame_packet.h). The renderer sets kHostCapShipWake; without it nothing is sent.
#pragma once
#include <cstdint>

namespace wake {
constexpr uint16_t OP_SHIP_WAKE = 0x1B2;      // Head + Ship[count], once per game update in a mission (after 0x4C40A0)
constexpr uint32_t kHostCapForgetWorld = 0x80000;   // header-only reset even without wake drawing
constexpr uint32_t kHostCapShipWake = 128;    // R4Header::reserved[r7s::kHostCapsIndex] (1, 2, 16, 32, 64 are taken)
constexpr uint32_t kMaxShips = 64;            // the sender keeps the first 64 living ships that move; the renderer picks the nearest 16

#pragma pack(push, 4)
constexpr uint32_t kForgetWorld = 0;         // header only, count zero: discard paths and foam before the next world
struct Head {
    uint32_t count, version;                  // version 1 (Ship) or 2 (Ship2)
    float waveHeight, choppy;                 // [0x109FF00], [0x109FF04]: sea state of the mission
};
struct Ship {                                 // 32 bytes, world metres, y up
    float x, z;                               // hull origin (body + 8 + 36)
    float fwdX, fwdZ;                         // forward axis r2 (x, z), not normalised
    float speed;                              // dot(v, r2), m/s, negative = going astern
    float yawRate;                            // dot(w, r1), rad/s
    float length, beam;                       // class +A0h, +A4h
};
struct Ship2 : Ship {                         // version 2 (16/12, wake S2): 40 bytes; yawRate is then the turn rate toward n = (fwdZ, -fwdX), rad/s,
    float mass;                               //   measured by the sender from the course (heading change per metre x speed); mass = class +B0h (t)
    float spare;                              // v9 (21/12): the unit's address (bit copy, u32), the key of the ship's path in the renderer; 0 = unknown
};
#pragma pack(pop)
static_assert(sizeof(Head) == 16 && sizeof(Ship) == 32 && sizeof(Ship2) == 40, "ship wake packet layout");
}  // namespace wake
