#pragma once
#include <cstdint>

struct SaVec2 { float x, z; };
struct SaObstacle { SaVec2 pos, vel; float radius; std::uint32_t id; };
struct SaShip {
    SaVec2 pos, vel;
    float heading, length, beam, maxSpeed, maxReverse, turnRate;
};
enum class SaMode : std::uint8_t { Cruise, Avoid, Stuck, BackOff };
struct SaOutput { float desiredHeading, throttle; SaMode mode; std::uint32_t blockerId; };
struct SaState {
    SaMode mode, pending;
    float pendingTime, stalledTime, reverseTime, recoveryTime, signTime;
    SaVec2 lastPos, goal, reverseStart;
    std::int8_t sign, side;
    bool initialized, escaping;
};
void sa_init(SaState*);
SaOutput sa_step(SaState*, const SaShip&, SaVec2 waypoint,
                 const SaObstacle*, std::uint32_t nObs, float dt);
