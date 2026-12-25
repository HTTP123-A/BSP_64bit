// weather_fx_packet.h - rain and lightning for the renderer (V4 of BSP_Source docs/proposals/visual_realism_1222.md, job brief 4).
// Sender: d3d9/ring.cpp frame_end (once per recorded frame, in a mission, only to a renderer with kHostCapWeatherFx): the rain of the
// weather (game float [F87470], 0..1, the RainEmitter's "percent" / 100) and the lightning flash that clean/own/effects/lightning.cpp
// keeps in g_flash below (written on the game thread by stepStorm, read by ring.cpp: plain 32-bit floats, a torn frame is harmless).
// Receiver: renderer/src/host_dx11/bsp_r4host_rainfx.inl (rain rings + rain roughness on the sea, flash on the sea and sky, exposure kick).
// Fixed-width fields only, no pointers (same rule as frame_packet.h / ship_wake_packet.h).
#pragma once
#include <cstdint>

namespace weatherfx {
constexpr uint16_t OP_WEATHER_FX = 0x1B8;       // Packet, once per frame in a mission (0x1B0..0x1B2 particles / ship wake)
constexpr uint32_t kHostCapWeatherFx = 0x4000;  // R4Header::reserved[r7s::kHostCapsIndex] (1, 2, 16, 32, 64, 128 are taken)
constexpr uint32_t kGameRain = 0xF87470;        // float 0..1: rain of the weather (RainEmitter_SpawnStep: percent = value x 100, streaks above 25)
constexpr uint32_t kGameWaveHeight = 0x109FF00; // float: sea state of the mission (ship_wake.cpp)
constexpr float kRainShown = 0.25f;             // below this the game shows no rain streaks: no rings either
constexpr float kFlashTau = 0.09f;              // s: e-folding time of a flash (return strokes last 30-100 ms; the eye's afterglow a little longer)
constexpr float kFlashGone = 0.45f;             // s: after this the flash is exactly 0 (the check: decays within 0.5 s)
constexpr float kSoundSpeed = 343.0f;           // m/s, dry air at 20 C: thunder comes distance / 343 s after the flash (~2.9 s per km)

#pragma pack(push, 4)
struct Packet {                                 // 48 bytes
    uint32_t version;                           // 1
    float rain;                                 // 0..1, 0 = dry (weather rain below kRainShown counts as dry)
    float flash;                                // 0..1 level of the lightning flash now (peak x exp(-age / kFlashTau), 0 after kFlashGone)
    float dirX, dirY, dirZ;                     // unit direction from the camera to the flash (world, y up); 0 0 0 = none
    float distance;                             // m from the camera to the flash
    float waveHeight;                           // [109FF00]
    float age;                                  // s since the last flash (large = none)
    uint32_t flashes;                           // flashes so far in this process (the host counts the ones it saw)
    float spare[2];
};
#pragma pack(pop)
static_assert(sizeof(Packet) == 48, "weather fx packet layout");

// what the lightning of the game did last (clean/own/effects/lightning.cpp writes, d3d9/ring.cpp reads): one per process (C++17 inline variable)
struct Flash {
    float peak = 0.f;                           // brightness of the last flash, 0..1
    float age = 1e9f;                           // s since it, advanced by stepStorm with the game's own step
    float dirX = 0.f, dirY = 0.f, dirZ = 0.f, distance = 0.f;
    uint32_t count = 0, steps = 0;              // flashes so far; steps = stepStorm calls (ring.cpp: no new step for 30 frames = no storm)
};
inline Flash g_flash;
// how heavy the scene's rain is, 0..1: the weather's percent says only whether it rains, the scene file how much (RainDropNum: 1400 = a storm, 50 = drizzle).
// Written by generated_effects/h8023b0_01.cpp when the rain is made; ring.cpp sends percent x this, so the sea gets the rain that is seen falling.
inline float sceneRain(float drops) {
    if (!(drops > 0.f)) return 0.f;
    float x = drops / 1400.f; if (x >= 1.f) return 1.f;
    float r = 0.5f * (1.f + x); for (int i = 0; i < 8; ++i) r = 0.5f * (r + x / r);   // sqrt without <cmath>
    return r < 0.15f ? 0.15f : r;
}
inline float g_sceneRain = 1.f;
// level of a flash `age` seconds old with brightness `peak`: the one formula of both sides (and of tools/checks/weather_fx_check.py)
inline float flashLevel(float peak, float age) {
    if (!(age >= 0.f) || age >= kFlashGone) return 0.f;
    float x = age / kFlashTau, e = 1.f;         // exp(-x) without <cmath>: (1 - x/16)^16 is within 0.5 % of it for x < 5 (and 0 after kFlashGone)
    const float b = 1.f - x / 16.f; if (b <= 0.f) return 0.f;
    e = b * b; e *= e; e *= e; e *= e;
    return peak * e;
}
// seconds between the flash and its thunder at `metres`
inline float thunderDelay(float metres, float speed = kSoundSpeed) { return metres > 0.f && speed > 0.f ? metres / speed : 0.f; }
// thunders on their way: a strike puts one in (where it will sound, how far the flash was), each step of its storm takes the ones whose time has come
template <class Sound, int N = 8> struct ThunderQueue {
    struct Item { const void* owner; float left; Sound sound; };
    Item items[N]{};
    float speed = kSoundSpeed;                  // m/s (the offline test plants a wrong one)
    void push(const void* owner, float metres, const Sound& sound) {
        Item* slot = &items[0];
        for (Item& t : items) { if (!t.owner) { slot = &t; break; } if (t.left < slot->left) slot = &t; }   // all full: the one due first goes (rare)
        *slot = {owner, thunderDelay(metres, speed), sound};
    }
    bool due(const void* owner, float seconds, Sound* out) {   // true once per thunder whose time has come
        bool any = false;
        for (Item& t : items) {
            if (t.owner != owner) continue;
            t.left -= seconds;
            if (!any && t.left <= 0.f) { *out = t.sound; t.owner = nullptr; any = true; }
        }
        return any;
    }
    void drop(const void* owner) { for (Item& t : items) if (t.owner == owner) t.owner = nullptr; }
};
}  // namespace weatherfx
