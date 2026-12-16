// weapon_group_ids.h - the numbers of the weapon groups and how many there are (shared/limits.h names the limit; weapon_groups.h has the table).
#pragma once
#include <cstdint>

namespace weapon_groups {
// The group numbers are the game's own (HudWeaponGroupScreen +44h); they are also what GetPlayerActWeapon indexes.
// 6 and 7 are ours (16/12, msl_groups): the missiles leave groups 2..4 and get keys 5 and 6 (Inputs.lua IC_MSL_ASM / IC_MSL_SAM).
enum class WeaponGroup : int32_t { None = 0, AaGun = 1, AntiAir = 2, Artillery = 3, Torpedo = 4, DepthCharge = 5, AntiShip = 6, Sam = 7 };
constexpr int32_t kWeaponGroupCount = 8;
// Limits of the network (MOD/docs/MISSILE_GROUPS_5_6.md 6.2): the gun-aim message 79h carries the group in 3 bits (writer 75FFF0), so at most
// 8 groups; the role mask of message 4Bh has 9 bits and the game uses all of them (511), so new groups get no role bits (roleBits 0).
constexpr int32_t kMaxWeaponGroups = 8;
static_assert(kWeaponGroupCount <= kMaxWeaponGroups, "the gun-aim message has 3 bits for the group");
// Our input actions: the number of each is its IC_ line in tables\Inputs.lua (assets; the rows: tools/msl_groups/inputs_patch.lua).
// Free numbers only: not named in the stock Inputs.lua and no exe call of input::actionPressed / actionRepeats with them (scan 17/12:
// 278 = IC_SM_CHANGE_WEAPON, read by the exe; 280.. are taken). tools/build/inputs_check.py (player.py "names") fails on a number used twice
// or on a line here that does not match Inputs.lua.
constexpr uint32_t kAntiShipAction = 275;       // Inputs.lua IC_MSL_ASM (key 5): group 6
constexpr uint32_t kSamAction = 276;            // Inputs.lua IC_MSL_SAM (key 6): group 7
constexpr uint32_t kCycleMissileAction = 277;   // Inputs.lua IC_MSL_CYCLE (G): the next missile type of the group (the group's own key does the same)
constexpr uint32_t kPickTargetAction = 279;     // Inputs.lua IC_PICK_TARGET (X): the unit under the crosshair becomes the target
}  // namespace weapon_groups
