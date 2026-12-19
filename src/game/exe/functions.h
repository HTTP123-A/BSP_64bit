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
inline bool gunAimAcceptsDevice(const void* unit, u32 group, const void* gun) { return script::thiscall<bool, 0x954210>(unit, group, gun); }   // lifted; Unit_GunAimMessageAcceptsDevice (weapon_groups.cpp filters missiles first)
inline void applyGunAim(const void* unit, const void* message) { return script::thiscall<void, 0x959C20>(unit, message); }   // lifted; Unit_ApplyGunAimMessage (weapon_groups.cpp: groups 6 / 7 = passes as 2, 3, 4)
inline bool hasWeaponGroup(const void* unit, s32 group) { return script::thiscall<bool, 0x9542B0>(unit, group); }   // port; Unit_HasWeaponGroup (weapon_more5_h.h); now weapons/weapon_groups.h
inline bool roleOpenToSlot(const void* unit, u32 role, u32 slot) { return script::thiscall<bool, 0x59BBD0>(unit, role, slot); }   // lifted; Unit_IsRoleOpenToSlot
inline bool directorAllows(u32 what, const void* unit) { return script::fastcall<bool, 0x71C060>(reinterpret_cast<const void*>(static_cast<uintptr_t>(what)), unit); }   // lifted; Unit_DirectorFlagsAllow (2 = may be given an attack order; HudUnitPickScreen_CycleTarget asks it)
}  // namespace unit
namespace vehicle {
inline void move(const void* vehiclePart, float seconds) { return script::thiscall<void, 0x825F20>(vehiclePart, seconds); }   // lifted; the ship part at +0x310 of a ship
inline void showPlace(const void* vehiclePart, float seconds) { return script::thiscall<void, 0x811AB0>(vehiclePart, seconds); }   // port; ue32_run_shifted_controller_update_811ab0
}  // namespace vehicle
namespace airBase {
inline void move(const void* airBase, float seconds) { return script::thiscall<void, 0x6CDC70>(airBase, seconds); }   // lifted
inline bool mayFollow(const void* airBase, const void* command, const void* target) { return script::thiscall<bool, 0x6BA6A0>(airBase, command, target); }   // lifted
inline bool getProperty(const void* airBase, const void* name, void* answer) { return script::thiscall<bool, 0x6C6630>(airBase, name, answer); }   // port; BSP_AirOpsBlock_GetProperty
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
inline void* planeOfNote(const void* note) { return script::thiscall<void*, 0x758CF0>(note); }   // lifted; the plane a PlaneNote names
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
namespace crt {
inline void free(u32 memory) { return script::cdecl_<void, 0xBF6989>(memory); }   // lifted; the game's free (CRT); a guest address
}  // namespace crt
namespace stringArray {
inline void resize(void* array, s32 count) { return script::thiscall<void, 0x427110>(array, count); }   // lifted; Array<String> of the game
inline void reserve(void* array, s32 count) { return script::thiscall<void, 0x426520>(array, count); }   // lifted
inline void append(void* array, const void* text) { return script::thiscall<void, 0x4CDC20>(array, text); }   // lifted
}  // namespace stringArray
namespace sectionArray {
inline void resize(void* array, s32 count) { return script::thiscall<void, 0xB73840>(array, count); }   // lifted; Array<Ref<Section>> of a mesh
inline void reserve(void* array, s32 count) { return script::thiscall<void, 0xB72E10>(array, count); }   // lifted
}  // namespace sectionArray
namespace mesh {
inline void forgetSections(void* mesh) { return script::thiscall<void, 0xB73C10>(mesh); }   // cpp; src/x64 render/geometry.cpp forgetSections
}  // namespace mesh
namespace section {
inline void* take(u32 size) { return script::thiscall<void*, 0xB85EE0>(reinterpret_cast<const void*>(static_cast<uintptr_t>(size))); }   // lifted; memory for a Section (0x60) from its pool; the size in ecx
inline void setMaterial(void* section, void* material) { return script::thiscall<void, 0xB864C0>(section, material); }   // cpp; src/x64 render/geometry.cpp setMaterial
}  // namespace section
namespace material {
inline void* take(u32 size) { return script::thiscall<void*, 0xB18780>(reinterpret_cast<const void*>(static_cast<uintptr_t>(size))); }   // lifted; memory for a Material (0x110); the size in ecx
inline void* copyConstruct(void* memory, const void* from) { return script::thiscall<void*, 0xB18B60>(memory, from); }   // lifted
}  // namespace material
namespace weaponGroups {
inline bool anyUnitHasGroup(const void* screen, s32 group) { return script::thiscall<bool, 0x545B30>(screen, group); }   // port; HudWeaponGroupScreen_AnyUnitHasGroup (weapon_more3.h); now weapons/weapon_groups.h
inline void setAllGroupRoles(const void* screen, u32 on) { return script::thiscall<void, 0x545BD0>(screen, on); }   // port; HudWeaponGroupScreen_SetAllGroupRoles (weapon_more3.h)
inline void setUnitGroupRoles(const void* screen, const void* unit, u32 on) { return script::thiscall<void, 0x545410>(screen, unit, on); }   // lifted; HudWeaponGroupScreen_SetUnitGroupRoles; now weapons/weapon_groups.h
inline void showAaHint(const void* screen) { return script::thiscall<void, 0x548360>(screen); }   // lifted; HudWeaponGroupScreen_TriggerAAHint
inline void layoutSights(const void* screen, s32 sight) { return script::thiscall<void, 0x547A20>(screen, sight); }   // port; HudWeaponGroup_LayoutSightsForKind (weapon_more4.h)
inline void stepGroup(const void* screen, u32 forward, u32 unused) { return script::thiscall<void, 0x548410>(screen, forward, unused); }   // lifted; HudWeaponGroupScreen_StepGroup; now weapons/weapon_groups.h
inline void selectGroup(const void* screen, s32 group) { return script::thiscall<void, 0x5484B0>(screen, group); }   // lifted; HudWeaponGroupScreen_SelectGroup; now weapons/weapon_groups.h
inline void updateSight(const void* screen) { return script::thiscall<void, 0x548300>(screen); }   // port; HudWeaponGroupScreen_UpdateGroupSight (weapon_more3.h); now weapons/weapon_groups.h
inline bool servesUnit(const void* screen, const void* unit) { return script::thiscall<bool, 0x545370>(screen, unit); }   // cpp; weapons/parts/weapon_groups.cpp iServe (table)
inline bool servesAnyUnit(const void* screen, u32 role) { return script::thiscall<bool, 0x545B80>(screen, role); }   // cpp; weapons/parts/weapon_groups.cpp iServeAny
inline bool holdsGroup(const void* screen) { return script::thiscall<bool, 0x545E50>(screen); }   // cpp; HudWeaponGroup_HoldsKindRole; weapons/parts/weapon_groups.cpp (table)
}  // namespace weaponGroups
namespace gun {
inline bool isAntiAir(const void* gun) { return script::thiscall<bool, 0x728A90>(gun); }   // lifted; Gun_IsAntiAirKind
inline bool isArtillery(const void* gun) { return script::thiscall<bool, 0x5459B0>(gun); }   // lifted; Gun_IsArtilleryKind
}  // namespace gun
namespace unitPick {
inline void cycleTarget(const void* screen) { return script::thiscall<void, 0x526720>(screen); }   // port; HudUnitPickScreen_CycleTarget (right click): the attack order that weapons/parts/target_pick.h gives for X
}  // namespace unitPick
namespace airOpsBlock {
inline bool hasQueueRecords(const void* airBase) { return script::thiscall<bool, 0x7584B0>(airBase); }   // lifted; BSP_AirOpsBlock_HasQueueRecords; was airBase::isBusy
}  // namespace airOpsBlock
namespace mod {
inline void landingSpeedLimit() { return script::cdecl_<void, 0x12519E0>(); }   // lifted; a patch of the mod in .ultra2 (JETLAND): the command in eax, keeps all registers
inline int unitGone() { return script::cdecl_<int, 0x12527F3>(); }   // lifted; a patch of the mod in .ultra2: a unit is gone (planes, AI sub nodes)
inline void luaSlotRecordsOf() { return script::cdecl_<void, 0x122F4A0>(); }   // readable; LUASLOT_C in .ultra: ebx = the Lua state owner, answers esi = its first slot record and eax = how many fit (50 in the owner, 340 in its block)
inline void luaSlotBlockRelease() { return script::cdecl_<void, 0x122F4BE>(); }   // readable; LUASLOT_C in .ultra: ecx = the owner being destroyed; gives its slot block back, keeps all registers
inline void luaSlotMoveToBlock() { return script::cdecl_<void, 0x122F4F5>(); }   // readable; LUASLOT_C in .ultra: ebx = the owner; moves its slots into a free block (eax = the block, 0 = none), keeps the other registers
inline void luaSlotRegister(u32 owner, s32 slot, u32 object) { return script::stdcall_<void, 0x122F5E7>(owner, slot, object); }   // readable; LUASLOT_C in .ultra: an object starts looking at a slot of the owner; keeps all registers
inline int luaGetPositionGuarded(u32 lua) { return script::fastcall<int, 0x12524A2>(reinterpret_cast<const void*>(static_cast<uintptr_t>(lua))); }   // readable; safepos in .ultra2: Lua GetPosition of a unit the engine has freed answers nil
inline int unitReadable(u32 unit) { return script::fastcall<int, 0x12526A3>(reinterpret_cast<const void*>(static_cast<uintptr_t>(unit))); }   // readable; safepos in .ultra2: the unit and its end lie in readable memory
inline bool memoryReadable(u32 address) { return script::cdecl_<bool, 0x1252AF7>(address); }   // readable; safepos in .ultra2: the page of the address is committed and readable (VirtualQuery, remembered for the tick)
}  // namespace mod
}  // namespace exe
