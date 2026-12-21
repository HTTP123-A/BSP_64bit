// progress.h - how far a unit is with its orders: native state, found by the shell of its director.
#pragma once
#include <cstdint>

namespace weapons {
enum Active { kNothing = 0, kQueue = 1, kOverride = 2 };
enum Stage { kRuns = 0, kWaitsForNext = 1, kDone = 2 };
}

namespace weapons::director {
// The queue and the order that goes before it each run on their own.
struct Run {
    std::uint8_t runs = 0;                                                // the unit took the order and works on it
    std::int32_t stage = kRuns;

    void restart() { runs = 0; stage = kRuns; }
};

struct Progress {
    std::int32_t active = kNothing;                                       // which of the two the unit follows
    float overrideLock = -1.0f;                                           // below 0: a direct order may be given, above 0: no new target either ?
    Run queue, direct;

    Run& of(bool isQueue) { return isQueue ? queue : direct; }
    void restart() { queue.restart(); direct.restart(); }
};

Progress& progressOf(std::uint32_t director);
Progress& progressOf(const void* director);
void beginProgress(const void* director);
}  // namespace weapons::director
