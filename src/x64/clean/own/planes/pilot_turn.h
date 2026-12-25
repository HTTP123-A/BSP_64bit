// pilot_turn.h - what one thread reads while it thinks for one plane. The pilots of a step run on several threads at once, so the heights of a
// plane's class must never go into the settings all of them share: 42E740 (own/shared/library_objects.h) answers with this thread's own copy.
#pragma once
#include <cstdint>

namespace ceilings {
struct PilotTurn {
    uint32_t settings = 0;                                                  // this thread's copy of PlaneGlobals, 0 = the shared one
    float fightHeight = 0.0f;                                               // a dogfight: how high this pilot may climb, 0 = the squadron's height
    int depth = 0;                                                          // turns under way on this thread
};
inline thread_local PilotTurn turn;
}  // namespace ceilings
