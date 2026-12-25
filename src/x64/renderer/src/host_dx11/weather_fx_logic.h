// weather_fx_logic.h - what the renderer makes of a weather packet (weather_fx_packet.h): the sea's cbRainFx (ocean_v5/rain_fx.hlsli) and the
// lift of the final pass / sky for a lightning flash. No Direct3D here: bsp_r4host_rainfx.inl uses it, and so does the offline test
// (src/x64/clean/tests/weather_fx/weather_fx_test.cpp: dry = no rings, flash gone within 0.5 s, thunder distance / 343 m/s, cost estimate).
#pragma once
#include "weather_fx_packet.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace weatherfx {
// [v] keys (bsp_r4host.cpp parseV; the Video menu writes them as render.<key>):
//   rain_rings   0 off, 1 low (1 ring layer, rings to 60 m), 2 medium (2 layers, 100 m), 3 high (3 layers, 150 m)
//   rain_sea     0 off, 1 = rougher, choppier sea while it rains (roughness + rainSeaRough, slopes x (1 + rainSeaSlope) at full rain)
//   lightning_fx 0 off (the game's own flash only), 1 = the flash on the sea + exposure kick, 2 = + sky and clouds lit
//   lightning_kick N = exposure x (1 + N / 100) at a full flash (80: about +0.85 EV; replay 22/12: 120 washed the frame out)
struct Keys { int rings = 2, sea = 1, lightning = 2, kick = 80; };
constexpr float kRingDistance[4] = {0.f, 60.f, 100.f, 150.f};
constexpr float kRainSeaRough = 0.05f, kRainSeaSlope = 0.35f, kSkyLift = 2.0f, kSeaFlash = 0.45f;
constexpr unsigned kStaleFrames = 30;                  // no packet for this many host frames: the weather is over (mission left, old DLL)

struct RainCb { float rain[4], flash[4], sea[4]; };     // = cbRainFx (b5)
static_assert(sizeof(RainCb) == 48, "cbRainFx");

inline Keys clampKeys(Keys k) {
    k.rings = std::clamp(k.rings, 0, 3); k.sea = std::clamp(k.sea, 0, 1); k.lightning = std::clamp(k.lightning, 0, 2); k.kick = std::clamp(k.kick, 0, 400);
    return k;
}
// factor on the final pass's exposure (hdrfinalpass c80.x) and on the sky / cloud brightness constants for this frame's flash,
// before the limit below
inline float exposureGain(const Packet& p, bool fresh, const Keys& k) { return fresh && k.lightning >= 1 && p.flash > 0.f ? 1.f + k.kick / 100.f * std::min(p.flash, 1.f) : 1.f; }
inline float skyGain(const Packet& p, bool fresh, const Keys& k) { return fresh && k.lightning >= 2 && p.flash > 0.f ? 1.f + kSkyLift * std::min(p.flash, 1.f) : 1.f; }
// The limit (25.12). Both together are x 5.4 at a full flash. A dark picture can take that; a storm sky that is grey-white already became one white sheet without a
// cloud (IJN23). A tone curve goes to white as 1 - exp(-x): the bright part of the picture, at the level `bright` (0 .. 1, bsp_r4host_flashmeter.inl: all but the
// brightest kBrightShare of the picture is darker), may be lifted until it stands at kWhiteEdge, no further: this is the room, x 1.15 at least so that a flash is
// always seen. A weaker flash goes toward the room, it is not cut at it, so that a flash still rises and decays. The exposure (ships, sea and sky) comes first,
// the sky alone gets what is left; the sea mirrors that sky, so its own lift goes down with it.
constexpr float kBrightShare = 0.04f, kWhiteEdge = 0.965f, kLeastRoom = 1.15f, kUnknownBright = 0.9f;
struct FlashGain { float exposure, sky, sea; };                              // sea: share of kSeaFlash
inline float flashRoom(float bright) {
    const float b = std::isfinite(bright) && bright >= 0.f ? std::clamp(bright, 0.02f, 0.99f) : kUnknownBright;
    return std::max(std::log(1.f - kWhiteEdge) / std::log(1.f - b), kLeastRoom);
}
inline FlashGain flashGain(const Packet& p, bool fresh, const Keys& k, float bright) {
    const float e = exposureGain(p, fresh, k), s = skyGain(p, fresh, k), over = flashRoom(bright) - 1.f;
    const float total = 1.f + over * (1.f - std::exp(-(e * s - 1.f) / over));
    const float exposure = std::min(e, total), sky = total / exposure;
    return {exposure, sky, s > 1.f ? std::max((sky - 1.f) / (s - 1.f), 0.15f) : 1.f};
}

// the constants of the sea draw; false = nothing to do (dry and no flash): the host then leaves b5 unbound (reads 0)
inline bool seaConstants(const Packet& p, bool fresh, const Keys& k, float seconds, float bright, RainCb& cb) {
    std::memset(&cb, 0, sizeof cb);
    if (!fresh) return false;
    const float rain = std::isfinite(p.rain) ? std::clamp(p.rain, 0.f, 1.f) : 0.f;
    if (rain > 0.f && (k.rings > 0 || k.sea > 0)) {
        cb.rain[0] = rain; cb.rain[1] = (float)k.rings; cb.rain[2] = kRingDistance[k.rings]; cb.rain[3] = std::fmod(std::max(seconds, 0.f), 4096.f);
        if (k.sea) { cb.sea[0] = kRainSeaRough; cb.sea[1] = kRainSeaSlope; }
    }
    const float flash = std::isfinite(p.flash) ? std::clamp(p.flash, 0.f, 1.f) : 0.f;
    if (flash > 0.f && k.lightning > 0) {
        float d[3] = {p.dirX, p.dirY, p.dirZ}; const float n = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        if (n > 1e-4f) { cb.flash[0] = d[0] / n; cb.flash[1] = d[1] / n; cb.flash[2] = d[2] / n; cb.flash[3] = flash; cb.sea[2] = kSeaFlash * flashGain(p, fresh, k, bright).sea; }
    }
    return cb.rain[0] > 0.f || cb.flash[3] > 0.f;
}
// what a draw's constants get during a flash (names = the game's shader files): 0 nothing; 1 final pass (PS c80.x x exposureGain);
// 2 sky box (PS c78.x = sky brightness x skyGain); 3 cloud8 / cloud10 (VS c91.xyz ambient-cube scale and c93.xyz added colour x skyGain)
inline int kickKind(const char* ps, const char* vs) {
    auto starts = [](const char* s, const char* p) { return s && std::strncmp(s, p, std::strlen(p)) == 0; };
    if (starts(ps, "hdrfinalpass")) return 1;
    if (starts(ps, "skybox")) return 2;
    if (starts(vs, "cloud8") || starts(vs, "cloud10")) return 3;
    return 0;
}

// GPU cost estimate of the sea PS additions (ms), for the budget of visual_realism_1222.md section 5 (sea pass row: rain rings +0.2 ms on
// the 1650 at 1080p). Model: covered pixels x extra ALU / GPU rate. Ring layers: ~60 instructions each incl. 2 lattice loads, only within the ring
// distance (screenFraction); rain sea + flash: ~25 instructions over the whole sea. Rates (sustained FP32 instructions per ms, ~35 % of peak):
// GTX 1650 (896 lanes x 1.67 GHz) ~ 0.52e9, RTX 3080 (8704 x 1.71 GHz) ~ 5.2e9.
inline double seaCostMs(int width, int height, double seaShare, double ringShare, int layers, bool flash, double instrPerMs) {
    const double px = double(width) * height;
    const double instr = px * seaShare * (25.0 + (flash ? 20.0 : 0.0)) + px * ringShare * 60.0 * layers;
    return instr / instrPerMs;
}
}  // namespace weatherfx
