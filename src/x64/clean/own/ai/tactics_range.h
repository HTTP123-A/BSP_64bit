// tactics_range.h - the ranges that tactics.cpp (module ai_tactics) gives the gun ring (gun_ring.cpp chooseRange): per ship, the least distance it
// keeps from its target while its group stands off or bombards, and the most while it closes in (tactics.h stageStep, duelStep; 0 = free). A row
// lives a few game seconds: without
// fresh rows (module off, its wrap not installed, the Linux test host that does not build tactics.cpp) the ring is the game's own.
// Header-only storage (no link from gun_ring to the module); game thread only.
#pragma once
#include <cstdint>

namespace game::ai::tactics_range {
#ifdef TACTICS_PLANTS
inline bool plantedZero() { return ::tactics::planted("ringzero"); }                 // the offline test puts the old fault back (tests/tactics T21)
#else
inline bool plantedZero() { return false; }
#endif
struct Row { std::uint32_t ship = 0; float minRange = 0, maxRange = 0, until = 0; };
inline Row g_rows[96];
inline void set(std::uint32_t ship, float minRange, float maxRange, float until) {
    Row* free = nullptr;
    for (Row& r : g_rows) {
        if (r.ship == ship) { r = Row{ship, minRange, maxRange, until}; return; }
        if (!free && (r.ship == 0 || r.until < until - 30.0f)) free = &r;          // empty, or stale for 30 s
    }
    if (free) *free = Row{ship, minRange, maxRange, until};
}
inline float bound(std::uint32_t ship, float now, float range) {              // range as the row allows it
    for (const Row& r : g_rows)
        if (r.ship == ship && r.until >= now) {
            if (r.maxRange > 0.0f && range > r.maxRange) range = r.maxRange;
            if ((r.minRange > 0.0f || plantedZero()) && range < r.minRange) range = r.minRange;    // 0 = no least range: the game's -1000 m (right through: ramming, a submarine, passing) stays
            return range;
        }
    return range;
}
inline void clear() { for (Row& r : g_rows) r = Row{}; }
}  // namespace game::ai::tactics_range
