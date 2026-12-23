-- inputs_patch.lua - rows of tables\Inputs.lua for the missile groups and key X (in assets since 17/12; tools/build/inputs_check.py checks them).
-- Ids 275, 276, 277, 279 are free: not named in the stock Inputs.lua and no exe call of input::actionPressed / actionRepeats with them
-- (capstone scan 17/12). 278 is IC_SM_CHANGE_WEAPON (stock, read by the exe): not ours. All below MP_LAUNCH_ABSTOCK_8 = 303.
-- Keys 5 (DIK 6), 6 (DIK 7) and G (DIK 34) are bound by nothing in controlpresets.lua nor Inputs.lua.

-- 1) next to IC_AAM_FIRE = 274:
IC_MSL_ASM = 275
IC_MSL_SAM = 276
IC_MSL_CYCLE = 277
IC_PICK_TARGET = 279	-- key T (was X = stock jump-in; tools/keys/keys_patch.py): the unit under the crosshair becomes the target (weapons/parts/target_pick.h)
IC_SHELL_CYCLE = 268	-- key B (21.12, scale_fire): the next shell kind of the artillery group (weapons/shell_kinds.h); 268 is free (capstone scan 21.12)
IC_STAR_SHELL = 269	-- key L (22.12, night_light): fire a star shell where the camera looks (fx/night_light.cpp); 269 / 270: unnamed in Inputs.lua and no exe call of actionPressed / actionRepeats with them (capstone scan 22.12)
IC_SEARCHLIGHT = 270	-- key O (22.12, night_light): the own ship's searchlight on / off

-- 2) in the input table, next to [IC_AAM_FIRE]. The Controls menu rows (rebindable) and their defaults: tools/keys/keys_patch.py; it also
--    writes the groups and pad inputs of the missile keys below into the assets' Inputs.lua (23.12) and checks them (keys_check)
local rows = {
	[IC_MSL_ASM] =
	{
		["comment"] = "IC_MSL_ASM",
		["groups"] = { IG_SHIP, IG_SUBMARINE, IG_PLANE, IG_BOMBER },	-- 23.12: submarines (smartweapons.lua, tools/msl_groups/sub_keys_patch.py), jets and bombers (weapon_groups.cpp planeMissileKeys)
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_5 }, },
		},
		{}),
	},
	[IC_MSL_SAM] =
	{
		["comment"] = "IC_MSL_SAM",
		["groups"] = { IG_SHIP, IG_SUBMARINE, IG_PLANE, IG_BOMBER },
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_6 }, },
		},
		{}),
	},
	[IC_MSL_CYCLE] =
	{
		["comment"] = "IC_MSL_CYCLE",
		["groups"] = { IG_SHIP, IG_SUBMARINE, IG_PLANE, IG_BOMBER },
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_G }, },
		},
		{	-- the pad (Xbox compatibility mode): B; LT held + B leaves the missile groups (IC_GUNC_ARTILLERY / IC_AAM_FIRE, keys_patch.py PAD_ROWS)
			{ ["press"] = { IDT_GAMECONTROLLER, BUTTON_B }, ["not"] = { { IDT_GAMECONTROLLER, BUTTON_TRIGGER_LEFT }, }, },
		}),
	},
	[IC_SHELL_CYCLE] =
	{
		["comment"] = "IC_SHELL_CYCLE",
		["groups"] = { IG_SHIP },
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_B }, },
		},
		{}),
	},
	[IC_STAR_SHELL] =
	{
		["comment"] = "IC_STAR_SHELL",
		["groups"] = { IG_SHIP },
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_L }, },
		},
		{}),
	},
	[IC_SEARCHLIGHT] =
	{
		["comment"] = "IC_SEARCHLIGHT",
		["groups"] = { IG_SHIP },
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_O }, },
		},
		{}),
	},
	[IC_PICK_TARGET] =
	{
		["comment"] = "IC_PICK_TARGET",
		["groups"] = { IG_SHIP },
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_T }, },
		},
		{}),
	},
}
return rows
