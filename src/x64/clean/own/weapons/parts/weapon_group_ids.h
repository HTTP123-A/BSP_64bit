// weapon_group_ids.h - the numbers of the weapon groups and how many there are (shared/limits.h names the limit; weapon_groups.h has the table).
#pragma once
#include <cstdint>

namespace weapon_groups {
// The group numbers are the game's own (HudWeaponGroupScreen +44h); they are also what GetPlayerActWeapon indexes.
// 6 and 7 are ours (16/12, msl_groups): the missiles leave groups 2..4 and get keys 5 and 6 (Inputs.lua IC_MSL_ASM / IC_MSL_SAM).
// The same numbers name the missile groups of a plane (23.12): 6 its air-to-surface missiles, 7 its air-to-air missiles (weapon_groups.h planes).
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
// the old keys of the player's jet (WPNCYCLE5: 1 bombs, 2 anti-ship / ground, 3 air-to-air), rows of the mod since 30.11 (IG_PLANE, IG_BOMBER).
// The asm that read them (keys 1 / 2 / 3 through GetAsyncKeyState) does nothing in the 64-bit game (no such import), so the plane missile keys
// (weapon_groups.cpp planeMissileKeys) take them: 3 = the air-to-air missiles like 6, 1 / 2 = back to the jet's bombs / rockets.
constexpr uint32_t kAamToggleAction = 273;      // Inputs.lua IC_AAM_TOGGLE (3 on a jet): its air-to-air missiles (group 7)
constexpr uint32_t kAamFireAction = 274;        // Inputs.lua IC_AAM_FIRE (1 / 2 on a jet): out of the missile groups, back to bombs / rockets
// ours (scale_fire 21.12): key B cycles the shell kind of the artillery group (shell_kinds.h). 268 is free: not named in the stock
// Inputs.lua, no exe call of input::actionPressed / actionRepeats with it (capstone scan 21.12); KC_B (DIK 48) is bound by nothing in
// controlpresets.lua nor Inputs.lua. Its row is in tools/msl_groups/inputs_patch.lua and is NOT in assets yet: until it is, the key does
// nothing (no action 268) and this line is not in the form that tools/build/inputs_check.py checks; once assets have the row, write it
// with the checked comment form (Inputs.lua, then the name) like the lines below.
constexpr uint32_t kShellCycleAction = 268;     // IC_SHELL_CYCLE (B): the next shell kind of the artillery group
constexpr uint32_t kPickTargetAction = 279;     // Inputs.lua IC_PICK_TARGET (T): the unit under the crosshair becomes the target
}  // namespace weapon_groups
