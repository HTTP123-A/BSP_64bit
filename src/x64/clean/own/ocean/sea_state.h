// sea_state.h - the one sea of the mission, for the picture (ocean/field.cpp, [ocean] sea_match=1) and for the motion (ships/heel.cpp, [heel] sea=1).
// Both read now(): Hs, Tp, wave length and slope from the scene's WaveHeight, choppiness and rain (ships/sea_motion.h seaOf(sizeOf(...))),
// and the way the waves run. The ocean spectrum tells the run whenever its wind is set (spectrum.cpp setAll, setWind): the waves follow the wind,
// (cos, sin) on the world's x and z as Spectrum::windCosine / windSine. Before the first wind of a mission nothing is known: a quartering sea.
#pragma once
#include <atomic>
#include "../ships/sea_motion.h"

namespace ultra { float IniFloat(const char*, const char*, float); }

namespace game::ocean::sea_state {
inline std::atomic<float> runCosine{1.0f}, runSine{0.0f};
inline std::atomic<bool> isKnown{false};
inline void tellWind(float cosine, float sine) {
    if (!(cosine == cosine) || !(sine == sine)) return;
    runCosine.store(cosine, std::memory_order_relaxed);
    runSine.store(sine, std::memory_order_relaxed);
    isKnown.store(true, std::memory_order_release);
}

// metres of Hs per unit of WAVEROLL's size: [heel] sea_hs, read once, the same number for the picture and the motion
inline float hsPerSize() {
    static const float value = ::ships::sea::clampedTo(::ultra::IniFloat("heel", "sea_hs", ::ships::sea::SeaSettings{}.hsPerSize), 0.0f, 10.0f);
    return value;
}

struct Now {
    ::ships::sea::Sea sea;                                                   // hs 0 = flat
    float runCosine, runSine;
    bool isKnown;
    // cos(mu) between a heading (x, z on the water) and the run of the waves; a quartering sea while the run is unknown
    float headingCosOf(float frontX, float frontZ) const {
        const float flat = std::sqrt(frontX * frontX + frontZ * frontZ);
        if (!isKnown || !(flat > 1e-3f)) return 0.7071068f;
        return (frontX * runCosine + frontZ * runSine) / flat;
    }
};
// the scene's numbers (weather::waveHeight, weather::choppiness, weather::isRaining of the exe); of the settings hsPerSize and slopeShare are used
inline Now now(float waveHeight, float choppiness, bool isRaining, const ::ships::sea::SeaSettings& settings) {
    return {::ships::sea::seaOf(::ships::sea::sizeOf(waveHeight, choppiness, isRaining), settings), runCosine.load(std::memory_order_relaxed),
            runSine.load(std::memory_order_relaxed), isKnown.load(std::memory_order_acquire)};
}

// the Hs F1 wants (the scene's WaveHeight, choppiness and rain through sea_hs): heel.cpp tells it every step of [heel] sea=1 (all ships see the
// same sea), field.cpp's sea_match pulls the picture towards it; 0 = not known
inline std::atomic<float> shipsHs{0.0f};
inline void tellShipsSea(const Now& now) { shipsHs.store(now.sea.hs, std::memory_order_relaxed); }

// ---- the sea the ships feel = the sea the picture shows ([ocean] sea_match=1).
// The picture of a scene is its spectrum: Hs_seen ~ 0.117 sqrt(WaveHeight) x HeightScale (tools/sea/sea_table.py, 263 scenes, log error 6 %),
// while F1 reads WaveHeight x sqrt(choppiness): the scene makers set HeightScale (0.5..4) for the look, and Hs_seen / Hs_F1 spans 0.75..10
// (median 2.8). No one sea_hs and no clamp the look allows (0.5..2) brings every picture to F1. So the match pulls the picture towards F1 as far
// as the look allows, and the ships move by what the picture then shows: field.cpp tells shownHs (Hs_seen x match), heel.cpp feels it.
// F1's realistic sea is the aim (sea_hs 1.2: Hs 0.5..2.5 m in usual scenes); in 90 of 263 scenes the picture reaches it within 25 %, in the
// others the ships feel the picture at half (or twice) its own look: Hs 0.5..4.5 m over all scenes, median 1.7 m (WMO sea state 2-5).
inline std::atomic<float> shownHs{0.0f};                                 // 0 = the picture is not measured (sea_match off, or a new sea)
inline void tellShownSea(float hs) { shownHs.store(::ships::sea::isFinite(hs) && hs > 0.0f ? hs : 0.0f, std::memory_order_relaxed); }
// the sea the ships feel: F1's own while the picture is not known or the scene is flat, else one of the Hs the picture shows
inline ::ships::sea::Sea feltOf(const ::ships::sea::Sea& wanted, float shown, const ::ships::sea::SeaSettings& s) {
    if (!(wanted.hs > 0.0f) || !(shown > 0.05f) || !::ships::sea::isFinite(shown)) return wanted;
    return ::ships::sea::seaOfHs(shown, s);
}

// ---- the picture against that sea ([ocean] sea_match=1, needs [heel] sea=1)
// Hs the picture shows = 4 x the standard deviation of the 64 x 64 heights (real parts: one Complex is two floats, stride 2) x the field's heightScale.
inline float spreadOf(const float* heights, int count, int stride) {
    if (!heights || count <= 1 || stride <= 0) return 0.0f;
    double sum = 0.0, squares = 0.0;
    for (int i = 0; i < count; ++i) {
        const double h = heights[i * stride];
        if (!(h == h) || h - h != 0.0) return 0.0f;                          // a broken grid tells nothing
        sum += h;
        squares += h * h;
    }
    const double mean = sum / count, variance = squares / count - mean * mean;
    return variance > 0.0 ? static_cast<float>(std::sqrt(variance)) : 0.0f;
}
inline float hsSeenOf(float spread, float heightScale) { return 4.0f * spread * std::fabs(heightScale); }
// one scale on the picture's heights so that it shows the Hs of the motion, kept within 0.5 .. 2 times today's look (the owner judges the look).
// The heights grow as the root of the spectrum amplitude: this scale on the heights is the amplitude times its square.
constexpr float kLeastMatch = 0.5f, kMostMatch = 2.0f;
inline float pictureMatch(float hsSeen, float hsWanted) {
    if (!(hsSeen > 1e-3f) || !(hsWanted > 0.0f) || !::ships::sea::isFinite(hsSeen) || !::ships::sea::isFinite(hsWanted)) return 1.0f;
    return ::ships::sea::clampedTo(hsWanted / hsSeen, kLeastMatch, kMostMatch);
}
}  // namespace game::ocean::sea_state
