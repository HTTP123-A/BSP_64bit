// pilot.h - what an AI pilot does next in an attack or a dogfight: only the decision, from plain facts. Entering a phase (controls, chance, timers) stays
// with the caller.
#pragma once
#include "geometry.h"
#include <cstdint>

namespace ai {
enum class FireOrder : uint32_t { kPrepareOnly = 0, kOnCommand = 1, kFree = 2 };      // the unit's weapon order as the game numbers it

// ---- gun and rocket runs on ships and ground targets
enum class AttackPhase : uint8_t { kTravel, kFollowLeader, kPrepare, kApproach, kAim, kBreakAway, kRun, kOther };
struct AttackFacts {
    AttackPhase now;
    FireOrder order;
    bool commanded;                                                          // the target was ordered, not found
    bool hasTarget;                                                          // one was found
    bool leads;                                                              // not a wingman
    bool inPosition;                                                         // runCanStart
    bool breakAwayDone;
    bool aimDone;                                                            // shot, or the chance is gone
};
inline bool isFighting(bool commanded, FireOrder order, bool hasTarget) { return commanded || (order == FireOrder::kFree && hasTarget); }
inline bool runCanStart(float distance, float cruiseSpeed, float gunRange) { return distance < gunRange + 2.0f * cruiseSpeed; }      // two seconds of flight before the guns reach
inline AttackPhase nextAttackPhase(const AttackFacts& f) {
    if (!isFighting(f.commanded, f.order, f.hasTarget)) return f.leads ? AttackPhase::kTravel : AttackPhase::kFollowLeader;
    if (f.order == FireOrder::kPrepareOnly) return AttackPhase::kPrepare;
    switch (f.now) {
    case AttackPhase::kRun: return f.commanded ? AttackPhase::kApproach : AttackPhase::kRun;
    case AttackPhase::kBreakAway: return f.breakAwayDone ? AttackPhase::kApproach : AttackPhase::kBreakAway;
    case AttackPhase::kApproach: return f.inPosition ? AttackPhase::kAim : AttackPhase::kApproach;
    case AttackPhase::kAim: return f.aimDone ? AttackPhase::kBreakAway : AttackPhase::kAim;
    default: return f.commanded ? AttackPhase::kApproach : AttackPhase::kRun;       // first order to fight
    }
}

// ---- dogfight
enum class DogfightPhase : uint8_t { kTravel, kFollowLeader, kPrepare, kAvoidTurn, kManeuver, kChase, kEvasionA, kEvasionB, kOther };
enum class DogfightStart : uint8_t {                                         // what the caller does before it enters `next`
    kNothing,
    kEngage,                                                                 // the engage routine picks the phase itself
    kFreshManeuver,                                                          // no manoeuvre chosen, timer 0
    kDrawManeuver,                                                           // manoeuvre and time by chance
    kDrawManeuverOrShoot,                                                    // the same, looking at the target first
    kDrawEvasion,                                                            // evasion A or B by chance
};
struct DogfightFacts {
    DogfightPhase now;
    FireOrder order;
    bool commanded, hasTarget, leads;
    bool collisionAhead;                                                     // see looksAhead
    bool turnThreatened;                                                     // avoid turn: somebody is behind
    bool turnDone;                                                           // avoid turn: its time is over
    bool maneuverDone;
    float evasionTimeA, evasionTimeB;                                        // what is left
};
struct DogfightStep { DogfightPhase next; DogfightStart start; };
inline bool maneuverDone(float closeness, float errorX, float errorY) { return closeness > 1.0f && length(Vec2{errorX, errorY}) < 0.8f; }      // near enough and pointing at the target
// does the next decision depend on collisionAhead? Looking costs time, so ask only then
inline bool looksAhead(const DogfightFacts& f) {
    return isFighting(f.commanded, f.order, f.hasTarget) && f.order != FireOrder::kPrepareOnly && f.now > DogfightPhase::kPrepare && f.now != DogfightPhase::kAvoidTurn;
}
inline DogfightStep nextDogfightStep(const DogfightFacts& f) {
    using P = DogfightPhase;
    using S = DogfightStart;
    const DogfightStep stay{f.now, S::kNothing};
    if (!isFighting(f.commanded, f.order, f.hasTarget)) return {f.leads ? P::kTravel : P::kFollowLeader, S::kNothing};
    if (f.now == P::kTravel || f.now == P::kFollowLeader) return {f.now, S::kEngage};
    if (f.order == FireOrder::kPrepareOnly) return {P::kPrepare, S::kNothing};
    if (f.now == P::kPrepare) return {f.now, S::kEngage};
    if (f.now != P::kAvoidTurn && f.collisionAhead) return {P::kAvoidTurn, S::kNothing};
    switch (f.now) {
    case P::kChase: return f.commanded ? DogfightStep{P::kManeuver, S::kFreshManeuver} : stay;
    case P::kAvoidTurn: return f.turnThreatened ? DogfightStep{f.now, S::kDrawEvasion} : f.turnDone ? DogfightStep{P::kManeuver, S::kDrawManeuver} : stay;
    case P::kManeuver: return f.maneuverDone ? DogfightStep{P::kAvoidTurn, S::kNothing} : stay;
    case P::kEvasionA: return f.evasionTimeA < 0.0f ? DogfightStep{P::kManeuver, S::kDrawManeuverOrShoot} : stay;
    case P::kEvasionB: return f.evasionTimeB < 0.0f ? DogfightStep{P::kManeuver, S::kDrawManeuverOrShoot} : stay;
    default: return stay;
    }
}
}  // namespace ai
