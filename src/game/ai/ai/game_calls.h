// game_calls.h - functions and variables of the game that the AI uses, by name. With the tables in dll/features/ai_clean*.cpp the only place with addresses.
#pragma once
#include "../../script/lua_cpp/game_calls.h"
#include "game_objects.h"

namespace ai::objects {
// ---- units
constexpr int32_t kRocketPlane = 0x10, kLightPlane = 0x16;                                                                        // ? need more room to strafe
inline void freshen(Unit* unit) { if (unit->poseIsFresh == 0) refreshPose(unit); }
inline const Matrix& pose(Unit* unit) { freshen(unit); return reinterpret_cast<const Matrix&>(unit->axisX); }
inline const ai::Vec3& position(Unit* unit) { freshen(unit); return of(unit->worldPosition); }
inline const ai::Vec3& nose(Unit* unit) { freshen(unit); return of(unit->nose); }
inline const Matrix& intoAxes(Unit* unit) { return *thiscall<const Matrix*, 0x414E10>(unit); }                                     // world -> the unit's own axes
inline float headingOf(const Unit* unit) { return static_cast<float>(vcall<double, 0x50>(unit)); }
inline float speedOf(const Unit* unit) { return static_cast<float>(vcall<double, 0x38>(unit)); }
inline const gui::Vec3* velocityOf(const Unit* unit, gui::Vec3* room) { return vcall<const gui::Vec3*, 0x34>(unit, room); }
inline bool hasLeaveOrder(const Unit* unit) { return thiscall<bool, 0x811F50>(unit, 0); }                                          // its order takes it out of the map
inline bool isShooting(const Plane* plane) { return (global<uint16_t>(0xF876B8) == 0 ? plane->shoots : plane->shootsToo) != 0; }       // in this frame
inline uint32_t stepNumber() { return global<volatile uint32_t>(0xF876B0); }                                                      // fixed steps since the start
inline const AiTuning& aiTuning() { return *cdecl_<const AiTuning*, 0x42E740>(); }
inline const Side* sideOf(int32_t side) { return thiscall<const Side*, 0x8053C0>(ptr<void>(static_cast<uint32_t>(side))); }
inline const MapBounds& mapBounds() { return *reinterpret_cast<const MapBounds*>(lua_cpp::game()); }

// ---- pilots
inline float topSpeed(const Performance* performance) { return thiscall<float, 0x7C47F0>(performance); }
inline float leastSpeedShare(const Squadron* squadron) { return thiscall<float, 0x7EF2C0>(squadron); }                             // the least any member asks for
inline void stationOf(Squadron* squadron, int32_t rank, ai::Vec3* out) { thiscall<void, 0x7F23A0>(squadron, rank, out); }
inline void watch(PlaneWatch* ref, Plane* plane) { thiscall<void*, 0x6CEF40>(ref, plane); }
inline void unwatch(PlaneWatch* ref) { fastcall<void, 0x6952A0>(static_cast<Plane*>(ref->plane), addressOf(ref)); ref->plane = nullptr; }
inline void copyLeader(Plane* plane, const gui::Vec3* velocity) { thiscall<void, 0x9BE050>(plane, velocity); }
inline void turnTowards(Ptr32<PilotLinks>* links, const ai::Vec3* point) { thiscall<void, 0x9F9E40>(links, point); }
inline void climbWithin(Ptr32<PilotLinks>* links, float climb, float reach) { thiscall<void, 0x9F9ED0>(links, climb, reach); }
inline void moveStick(const PilotLinks& links) {                                                                                  // the wanted attitude goes to the pilot's hands
    const float pitch = thiscall<float, 0x99B630>(static_cast<Controls*>(links.controls)), heading = thiscall<float, 0x9A1A20>(static_cast<Controls*>(links.controls));
    thiscall<void, 0x9FABE0>(static_cast<Pilot*>(links.pilot), heading, pitch);
}
inline void findWayToStation(FollowState* state) { thiscall<void, 0x9BFEE0>(state); }
inline const ai::Vec3* aimPoint(const StrafeAim* aim, ai::Vec3* room) { return vcall<const ai::Vec3*, 0>(aim, room); }
inline void moveLeadPoint(StrafeAim* aim, float seconds) { thiscall<void, 0x9FADA0>(aim->leadPoint, seconds); }

// ---- tasks
inline void enterPhase(StrafeTask* task, void* phase) { thiscall<void, 0x9CC5B0>(task, phase); }
inline void enterPhase(RocketTask* task, void* phase) { thiscall<void, 0x7B6F50>(task, phase); }
inline void enterPhase(DogfightTask* task, void* phase) { thiscall<void, 0x9A9D50>(task, phase); }
inline bool collisionAhead(DogfightTask* task) { return thiscall<bool, 0x9AAA80>(task); }
inline void engage(DogfightTask* task) { thiscall<void, 0x9A9D90>(task); }
inline void drawManeuver(Maneuver* maneuver) { thiscall<void, 0x9A8560>(maneuver); }
inline void drawManeuverOrShoot(Maneuver* maneuver) { thiscall<void, 0x9A86F0>(maneuver); }
inline void* drawEvasion(DogfightTask* task) { return thiscall<void*, 0x9A9970>(task); }

// ---- paths
inline bool isMoving(const PathRunner* runner) { return vcall<bool, 0xC>(runner); }
inline void runOn(PathRunner* runner) { thiscall<void, 0x496BD0>(runner); }
inline void arrive(PathRunner* runner) { thiscall<void, 0x48A5A0>(runner); }
}  // namespace ai::objects
