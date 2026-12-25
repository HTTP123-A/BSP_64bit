// perf_threads.h - [perf] threads=0/1, contacts and particle_jobs in the renderer's ini (boot\d3d9.ini or G64_D3D9_INI; set once at the renderer's start, ring.cpp perfStart).
// threads=1 = the helpers of the frame's job pool (own/shared/frame_queue.h) and of the jobs pool (jobs.cpp) are woken one by the other: the game's
// thread pays one wake a round instead of one for every sleeping helper; the corner bounds of big particle buffers (own/scene/sprite_bounds.h)
// are summed by the jobs helpers. 0 (default, until flown) = as before. Same results either way: only who does the work and when.
// contacts=1: physics contact tests on the jobs helpers (own/physics/contact_jobs.h), through runOnHelpers (jobs::run, set by jobs::start once
// helpers run; null = no helpers or a host without jobs.cpp).
// particle_jobs (not given = -1 = as before): 1 = stores of 1024+ camera-facing particles are drawn in three phases, two of them on the jobs helpers
// (own/effects/sprite_jobs.h; the jobs pool is started for it); 0 = the old loop. 0 and 1 log "particle jobs:" every 3600 such stores (A/B flights).
#pragma once
#include <atomic>
namespace perf {
inline std::atomic<int> threads{0};
inline bool chained() { return threads.load(std::memory_order_relaxed) > 0; }
using RunFn = void (*)(int count, int grain, void (*work)(void*, int from, int to), void* what);
inline std::atomic<RunFn> runOnHelpers{nullptr};
inline std::atomic<int> contacts{0};
inline std::atomic<int> particleJobs{-1};
}  // namespace perf
