// night_light_packet.h - the night lights of a game update (star shell flares, searchlight beams) for the renderer.
// Sender: clean/own/fx/night_light.cpp (module "night_light", [night] star_shells / searchlights of bsp_ultra.ini).
// Receiver: renderer/src/host_dx11/bsp_r4host_night.inl (a screen pass after the game's hdrfinalpass, before the post AA).
// Fixed-width fields only, no pointers (same rule as ship_wake_packet.h). The renderer sets kHostCapNightLight ([v] night_lights > 0);
// without it nothing is sent. A record with count 0 clears the lights (sent once when the last one goes out).
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace nl {
constexpr uint16_t OP_NIGHT_LIGHT = 0x1BC;      // Head + Light[count], after 0x4C40A0 when the set changed or is live (0x1B2..0x1B8 are taken)
constexpr uint32_t kHostCapNightLight = 0x10000; // R4Header::reserved[r7s::kHostCapsIndex] (1, 2, 16..1024, 0x4000 are taken)
constexpr uint32_t kMaxLights = 8;
constexpr uint32_t kVersion = 1;

#pragma pack(push, 4)
struct Head {
    uint32_t count, version, update, spare;
};
struct Light {                                   // 64 bytes, world metres, y up
    float x, y, z, radius;                       // flare: the flare and its lit sphere; beam: the lamp and the beam's length
    float r, g, b, intensity;                    // colour 0..1, intensity 0..1 (ignition, flicker, burn out)
    float dx, dy, dz, cosHalf;                   // beam: unit direction and cos(half angle); flare: 0, -1, 0 and cosHalf 0
    float length;                                // beam: metres of the visible beam (flare: 0)
    uint32_t kind;                               // 0 flare, 1 beam
    float spare[2];
};
#pragma pack(pop)
// How far the eye has closed because of the star shells: the pass adds their light to a finished picture of 0..1, eight shells over one fight made it a grey sheet with
// white hulls (flights of 24.12, IJN37). An eye opened to N times the light sees it N^(1/3) times as bright (Stevens), so every flare counts x N^(-2/3); one factor
// for the whole picture: a ship keeps its contrast to the sea. N = the shells over the place where they stand closest. One shell, or shells far apart: 1
inline float flareExposure(const Light* lights, uint32_t count) {
    float most = 1.0f;
    for (uint32_t i = 0; i < count; ++i) {
        if (lights[i].kind) continue;
        float here = 0.0f;
        for (uint32_t j = 0; j < count; ++j) {
            if (lights[j].kind) continue;
            const float dx = lights[i].x - lights[j].x, dz = lights[i].z - lights[j].z, reach = std::max(lights[j].radius, 1.0f);
            here += std::clamp(lights[j].intensity, 0.0f, 2.0f) / (1.0f + (dx * dx + dz * dz) / (reach * reach));
        }
        most = std::max(most, here);
    }
    return std::pow(most, -2.0f / 3.0f);
}
static_assert(sizeof(Head) == 16 && sizeof(Light) == 64, "night light packet layout");
}  // namespace nl
