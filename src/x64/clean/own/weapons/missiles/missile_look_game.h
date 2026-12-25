// missile_look_game.h - the three moments of a rocket (shot kinds Rocket and Missile) at which its looks are cared for; missile_look.cpp does it.
// rocket = the address of the game's object. Every other shot is left alone.
// The files of the shots reach it through these places only, empty in a program that is built without missile_look.cpp (the judge's host, the unit tests).
#pragma once
#include <atomic>
#include <cstdint>

namespace weapons::missile::look {
inline std::atomic<void (*)(uint32_t rocket, float seconds)> onStep{nullptr};
inline std::atomic<void (*)(uint32_t rocket)> onPicture{nullptr}, onEnd{nullptr};
// a missile that is still a plane of the game (missile_look.h fliesAsPlane), once for each picture (planes/plane_body.cpp). Addresses in the game's memory;
// effects: the first of its `effectCount` engine effects
struct PlaneMissile { uint32_t plane; int32_t vehicle, number; uint32_t root, effects; int32_t effectCount; bool isGone; };
inline std::atomic<void (*)(const PlaneMissile& missile)> onPlanePicture{nullptr};
// the ID in Lua of the shot with this Flight part, 0 = not in the list. missile_flight.cpp sets it: missile_look.cpp links without Lua, as missile_inbox.cpp
inline std::atomic<double (*)(uint32_t flight)> idInList{nullptr};

// the end of its air step (rocket_step.cpp, a FrameJobPool worker): booster -> cruise, a fire that is missing
inline void stepped(uint32_t rocket, float seconds) { if (const auto f = onStep.load(std::memory_order_acquire)) f(rocket, seconds); }
// it was placed for a picture (shots/bomb_picture.h, a FrameJobPool worker): its model, its glow, its log line
inline void shown(uint32_t rocket) { if (const auto f = onPicture.load(std::memory_order_acquire)) f(rocket); }
inline void planeShown(const PlaneMissile& missile) { if (const auto f = onPlanePicture.load(std::memory_order_acquire)) f(missile); }
// its destructor (planes: plane_unit_instance_destruct.cpp), any thread: only the address is used
inline void ended(uint32_t rocket) { if (const auto f = onEnd.load(std::memory_order_acquire)) f(rocket); }
}  // namespace weapons::missile::look
