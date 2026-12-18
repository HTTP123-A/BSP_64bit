// game_calls.h - functions and variables of the game that the AI uses, by name. With the tables in dll/features/ai_clean*.cpp the only place with addresses.
#pragma once
#include "../lua_cpp/game_calls.h"
#include "game_objects.h"

namespace ai::objects {
// ---- units
constexpr int32_t kRocketPlane = 0x10, kLightPlane = 0x16;                                                                        // ? need more room to strafe
inline void freshen(Unit* unit) { if (unit->poseIsFresh == 0) refreshPose(unit); }
inline const Matrix& pose(Unit* unit) { freshen(unit); return reinterpret_cast<const Matrix&>(unit->axisX); }
inline const ai::Vec3& position(Unit* unit) { freshen(unit); return of(unit->worldPosition); }
inline const ai::Vec3& nose(Unit* unit) { freshen(unit); return of(unit->nose); }
inline const Matrix& intoAxes(Unit* unit) { return *thiscall<const Matrix*, ::game::exe::fn::entity::inverseOf>(unit); }                                     // world -> the unit's own axes
inline float headingOf(const Unit* unit) { return static_cast<float>(vcall<double, 0x50>(unit)); }
inline float speedOf(const Unit* unit) { return static_cast<float>(vcall<double, 0x38>(unit)); }
inline const gui::Vec3* velocityOf(const Unit* unit, gui::Vec3* room) { return vcall<const gui::Vec3*, 0x34>(unit, room); }
inline bool hasLeaveOrder(const Unit* unit) { return thiscall<bool, ::game::exe::fn::border::leavesOnItsOwn>(unit, 0); }                                          // its order takes it out of the map
inline bool isShooting(const Plane* plane) { return (global<uint16_t>(::game::exe::var::pictureParity) == 0 ? plane->shoots : plane->shootsToo) != 0; }       // in this frame
inline uint32_t stepNumber() { return global<volatile uint32_t>(::game::exe::var::stepNumber); }                                                      // fixed steps since the start
inline const AiTuning& aiTuning() { return *cdecl_<const AiTuning*, ::game::exe::fn::settings::tuning>(); }
inline const Side* sideOf(int32_t side) { return thiscall<const Side*, ::game::exe::fn::entity::knowledgeOf>(ptr<void>(static_cast<uint32_t>(side))); }
inline const MapBounds& mapBounds() { return *reinterpret_cast<const MapBounds*>(lua_cpp::game()); }

// ---- pilots
inline float topSpeed(const Performance* performance) { return thiscall<float, ::game::exe::fn::planes::levelSpeed>(performance); }
inline float leastSpeedShare(const Squadron* squadron) { return thiscall<float, ::game::exe::fn::menu::Squadron_WingmenWaitValue>(squadron); }                             // the least any member asks for
inline void stationOf(Squadron* squadron, int32_t rank, ai::Vec3* out) { thiscall<void, ::game::exe::fn::planes::placeInFormation>(squadron, rank, out); }
inline void watch(PlaneWatch* ref, Plane* plane) { thiscall<void*, ::game::exe::fn::planes::ObserverMember_SetTarget>(ref, plane); }
inline void unwatch(PlaneWatch* ref) { fastcall<void, ::game::exe::fn::entity::watchEnds>(static_cast<Plane*>(ref->plane), addressOf(ref)); ref->plane = nullptr; }
inline void copyLeader(Plane* plane, const gui::Vec3* velocity) { thiscall<void, ::game::exe::fn::planes::BSP_PlaneUnit_CopyLeaderVelocity_Provisional>(plane, velocity); }
inline void turnTowards(Ptr32<PilotLinks>* links, const ai::Vec3* point) { thiscall<void, ::game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint>(links, point); }
inline void climbWithin(Ptr32<PilotLinks>* links, float climb, float reach) { thiscall<void, ::game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional>(links, climb, reach); }
inline void moveStick(const PilotLinks& links) {                                                                                  // the wanted attitude goes to the pilot's hands
    const float pitch = thiscall<float, ::game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive>(static_cast<Controls*>(links.controls)), heading = thiscall<float, ::game::exe::fn::ai::BSP_BotTask_CommandedHeading>(static_cast<Controls*>(links.controls));
    thiscall<void, ::game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch>(static_cast<Pilot*>(links.pilot), heading, pitch);
}
inline void findWayToStation(FollowState* state) { thiscall<void, ::game::exe::fn::ai::BotStateFollow_SteerGeometry>(state); }
inline const ai::Vec3* aimPoint(const StrafeAim* aim, ai::Vec3* room) { return vcall<const ai::Vec3*, 0>(aim, room); }
inline void moveLeadPoint(StrafeAim* aim, float seconds) { thiscall<void, ::game::exe::fn::ai::BSP_BotApproachTargetRef_Update>(aim->leadPoint, seconds); }

// ---- tasks
inline void enterPhase(StrafeTask* task, void* phase) { thiscall<void, ::game::exe::fn::ai::BotTaskStrafe_SetState>(task, phase); }
inline void enterPhase(RocketTask* task, void* phase) { thiscall<void, ::game::exe::fn::ai::BotTaskRocket_SetState>(task, phase); }
inline void enterPhase(DogfightTask* task, void* phase) { thiscall<void, ::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState>(task, phase); }
inline bool collisionAhead(DogfightTask* task) { return thiscall<bool, ::game::exe::fn::ai::BotTaskDogfight_EarlyAimEdge>(task); }
inline void engage(DogfightTask* task) { thiscall<void, ::game::exe::fn::ai::BotTaskDogfight_EnterEngaged>(task); }
inline void drawManeuver(Maneuver* maneuver) { thiscall<void, ::game::exe::fn::other::BSP_BotStateDogfightManeuver_ArmFromAim>(maneuver); }
inline void drawManeuverOrShoot(Maneuver* maneuver) { thiscall<void, ::game::exe::fn::other::BSP_BotStateDogfightManeuver_Expire>(maneuver); }
inline void* drawEvasion(DogfightTask* task) { return thiscall<void*, ::game::exe::fn::ai::BSP_BotTaskDogfight_PickAvoidState>(task); }

// ---- paths
inline bool isMoving(const PathRunner* runner) { return vcall<bool, 0xC>(runner); }
inline void runOn(PathRunner* runner) { thiscall<void, ::game::exe::fn::other::BSP_SceneTraffic_UpdateMembers>(runner); }
inline void arrive(PathRunner* runner) { thiscall<void, ::game::exe::fn::other::BSP_TrafficRuntime_KillAllMembers>(runner); }
}  // namespace ai::objects
