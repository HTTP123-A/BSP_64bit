// perf_threads.h - [perf] threads=0/1 in the renderer's ini (boot\d3d9.ini or G64_D3D9_INI; set once at the renderer's start, ring.cpp perfStart).
// 1 = the helpers of the frame's job pool (own/shared/frame_queue.h) and of the jobs pool (jobs.cpp) are woken one by the other: the game's
// thread pays one wake a round instead of one for every sleeping helper; the corner bounds of big particle buffers (own/scene/sprite_bounds.h)
// are summed by the jobs helpers. 0 (default, until flown) = as before. Same results either way: only who does the work and when.
#pragma once
#include <atomic>
namespace perf {
inline std::atomic<int> threads{0};
inline bool chained() { return threads.load(std::memory_order_relaxed) > 0; }
}  // namespace perf
