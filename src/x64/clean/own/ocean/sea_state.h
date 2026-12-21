// sea_state.h - which way the waves of the mission run, for those outside the ocean (ships/heel.cpp, [heel] sea=1).
// The ocean spectrum tells it whenever its wind is set (spectrum.cpp setAll, setWind): the waves follow the wind, (cos, sin) on the world's x and z
// as Spectrum::windCosine / windSine. Before the first wind of a mission nothing is known and the reader takes a quartering sea.
#pragma once
#include <atomic>

namespace game::ocean::sea_state {
inline std::atomic<float> runCosine{1.0f}, runSine{0.0f};
inline std::atomic<bool> isKnown{false};
inline void tellWind(float cosine, float sine) {
    if (!(cosine == cosine) || !(sine == sine)) return;
    runCosine.store(cosine, std::memory_order_relaxed);
    runSine.store(sine, std::memory_order_relaxed);
    isKnown.store(true, std::memory_order_release);
}
}  // namespace game::ocean::sea_state
