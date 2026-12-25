// unit_state.h - the small state of a unit, each part with few readers: when it last fought, how well the player's salvo holds together,
// how long it may stay outside the map, and the clocks of its damage.
#pragma once
#include <bit>
#include <cstdint>

namespace units {
struct Fire {
    float spread = 1.0f;                                                     // of the player's shells, 0 .. 1
    float triggerAt;                                                         // game time at which he last held the trigger
    std::uint8_t triggerWasHeld = 0;
    float firedAt = -1.0f, smokeAt = -1.0f, artilleryAt = -1.0f;             // game time of the last shot of any gun, the last smoke, the last artillery shot
    float artilleryPause = 0.0f, torpedoPause = 0.0f;                        // seconds until the next gun of that kind may fire (the guns of a ship do not fire all at once)
};
enum Zone : std::int32_t { kInside = 1, kWarned = 2, kMustLeave = 3 };
struct Border {
    std::int32_t zone = kInside;
    float seconds = 60.0f;                                                   // until it has left
};
struct Clocks {
    float healthSeen;                                                        // the health at the last look of the damage effects (the constructor below the unit's sets it)
    float age = 0.0f;                                                        // seconds since the unit was made
    float effectCheck = 0.0f;                                                // until the next look of the damage effects (every 0.2 s)
    float failureSeconds = 0.0f;                                             // after a failure (InferiorFailure), until it takes damage again
};
struct Launch {
    std::uint8_t launching;                                                  // a submarine is putting a plane out (the constructor leaves it as the memory was)
    std::int32_t lastSlot = -1;                                              // the slot of the plane launched last (of ten)
    std::int32_t catapultStock = 0;                                          // planes the catapult may still launch
};
struct UnitState { Fire fire; Border border; Clocks clocks; Launch launch; std::uint32_t lockedWeapons = 0; /* the groups of guns the captain forbids (LockedWeapons) */ };

UnitState& stateOf(std::uint32_t unit);
UnitState& stateOf(const void* unit);
void startState(void* unit);                                                 // in its constructor
void endState(void* unit);
bool alive(std::uint32_t unit);                                              // between its constructor and its destructor (memguard 24.12: holders of a unit that may die first ask)
bool alive(const void* unit);

// The three that a save file and a mission script know, in their order there.
inline constexpr int kSavedTimes = 3;
inline float& savedTime(UnitState& times, int i) {
    return i == 0 ? times.border.seconds : i == 1 ? times.fire.firedAt : times.fire.smokeAt;
}
}
