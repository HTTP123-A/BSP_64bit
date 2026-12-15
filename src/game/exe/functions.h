// functions.h - made by tools/build/exe_names.py from exe.tsv: do not edit, change exe.tsv.
// The functions of the game that our C++ calls. A row whose state is "cpp" should not be here: call the C++ function.
#pragma once
#include "call_conv.h"

namespace ships { struct DeckTraffic; }
namespace ships { struct StationRow; }

namespace exe {
namespace ship {
inline void bindSectionPoints(const void* ship) { return script::thiscall<void, 0x81F980>(ship); }   // lifted; ShipUnit_BindSectionPoints_Provisional; what every ship does in fillInPlaces
inline bool mayFollow(const void* ship, const void* command, const void* target) { return script::thiscall<bool, 0x8162B0>(ship, command, target); }   // port; ent_cmdavail_8162b0 (AI port)
inline bool knowsCommand(const void* ship, const char* command) { return script::thiscall<bool, 0x812B00>(ship, command); }   // port; ShipUnit_IsCommandAvailable (physics_port)
inline void getProperty(const void* ship, const void* name, void* answer) { return script::thiscall<void, 0x815870>(ship, name, answer); }   // port; Ship_GetPropertyTorpedoStock
inline bool startFailureAtOnce(const void* ship, const void* name, const void* arguments) { return script::thiscall<bool, 0x827B90>(ship, name, arguments); }   // lifted
inline float yawRateNow(const void* ship, float rudder) { return script::thiscall<float, 0x811890>(ship, rudder); }   // lifted
inline void resetAfterMove(const void* ship) { return script::thiscall<void, 0x818EA0>(ship); }   // port; ue32_l3c_reset_pose_state_818ea0
inline void pointOnWake(const void* wake, float distance, void* place, void* direction, float* rest) { return script::thiscall<void, 0x810630>(wake, distance, place, direction, rest); }   // lifted
}  // namespace ship
namespace unit {
inline void update(const void* unit, float seconds) { return script::thiscall<void, 0x8255B0>(unit, seconds); }   // port; UnitInstance_Update (ue_game32.cpp)
inline void setPlace(const void* unit, const void* place) { return script::thiscall<void, 0x9583C0>(unit, place); }   // port; ue32_unit_set_world_position_9583c0
inline void setMatrix(const void* unit, const void* matrix) { return script::thiscall<void, 0x9585B0>(unit, matrix); }   // cpp; ships/unit_basics.cpp setMatrixOf(Ship*, ...): it is called for any unit, so its type must become Unit first
inline void sendToOthers(const void* unit, const void* message, u32 zero) { return script::thiscall<void, 0x77C7B0>(unit, message, zero); }   // lifted
}  // namespace unit
namespace vehicle {
inline void move(const void* vehiclePart, float seconds) { return script::thiscall<void, 0x825F20>(vehiclePart, seconds); }   // lifted; the ship part at +0x310 of a ship
inline void showPlace(const void* vehiclePart, float seconds) { return script::thiscall<void, 0x811AB0>(vehiclePart, seconds); }   // port; ue32_run_shifted_controller_update_811ab0
}  // namespace vehicle
namespace airBase {
inline void move(const void* airBase, float seconds) { return script::thiscall<void, 0x6CDC70>(airBase, seconds); }   // lifted
inline bool mayFollow(const void* airBase, const void* command, const void* target) { return script::thiscall<bool, 0x6BA6A0>(airBase, command, target); }   // lifted
inline bool getProperty(const void* airBase, const void* name, void* answer) { return script::thiscall<bool, 0x6C6630>(airBase, name, answer); }   // port; BSP_AirOpsBlock_GetProperty
inline bool isBusy(const void* airBase) { return script::thiscall<bool, 0x7584B0>(airBase); }   // lifted; ? planes wait or fly
inline bool handleMessage(const void* airBase, const void* note) { return script::thiscall<bool, 0x6CD6C0>(airBase, note); }   // lifted
}  // namespace airBase
namespace runway {
inline void move(const void* runway, float seconds) { return script::thiscall<void, 0x758090>(runway, seconds); }   // lifted
inline void followOwner(const void* runway, float seconds) { return script::thiscall<void, 0x6BEE40>(runway, seconds); }   // cpp; planes/air_traffic.cpp followOwner(Holder*, float): types differ (Runway / Holder), settle them first
}  // namespace runway
namespace body {
inline float axisSpeed(const void* body) { return script::thiscall<float, 0x92D730>(body); }   // port; UnitController_GetBodyAxisSpeed; metres per second ?
}  // namespace body
namespace deck {
inline void* planeOfNote(const void* note, float late) { return script::thiscall<void*, 0x758CF0>(note, late); }   // lifted; argcount.inc says 0 arguments: "late" belongs to slot::deck::planeArrived (src/x64 has it so)
inline ships::DeckTraffic* construct(void* memory, const void* ship) { return script::thiscall<ships::DeckTraffic*, 0x6CFAF0>(memory, ship); }   // lifted
inline void destructBase(const void* deck) { return script::thiscall<void, 0x6CEB70>(deck); }   // lifted
inline float distanceToLift(const void* deck, const void* plane) { return script::thiscall<float, 0x6CFE90>(deck, plane); }   // lifted; metres
}  // namespace deck
namespace math {
inline float turnBetween(float a, float b) { return script::stdcall_<float, 0x438B10>(a, b); }   // port; a - b, -pi .. pi (cam_game32.cpp and guns_game32.cpp both have it)
inline void approach(void* value, float target, float seconds) { return script::thiscall<void, 0x810900>(value, target, seconds); }   // lifted; a SmoothedValue
inline void directionOf(float* out, float heading) { return script::thiscall<void, 0x6BC0C0>(out, heading); }   // port; mg32_heading_dir_6bc0c0; out[2]
}  // namespace math
namespace helm {
inline void fillInOrder(void* helm, float throttle, float rudder, u32 isEmergency, s32 steps) { return script::thiscall<void, 0x812FA0>(helm, throttle, rudder, isEmergency, steps); }   // port; ue32_order_ring_backfill_812fa0
inline void clampOrder(void* out, float throttle, float rudder, u32 isEmergency) { return script::thiscall<void, 0x815440>(out, throttle, rudder, isEmergency); }   // port; ue32_order_record_construct_clamped_815440
}  // namespace helm
namespace formation {
inline const ships::StationRow* stationOf(const void* formation, const void* ship) { return script::thiscall<const ships::StationRow*, 0x70D080>(formation, ship); }   // lifted
}  // namespace formation
namespace message {
inline void constructPlace(void* message, const void* place, s32 shape) { return script::thiscall<void, 0x7EDF00>(message, place, shape); }   // lifted
}  // namespace message
}  // namespace exe
