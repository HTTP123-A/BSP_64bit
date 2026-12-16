-- inputs_patch.lua - rows of tables\Inputs.lua for the missile groups and key X (in assets since 17/12; tools/build/inputs_check.py checks them).
-- Ids 275, 276, 277, 279 are free: not named in the stock Inputs.lua and no exe call of input::actionPressed / actionRepeats with them
-- (capstone scan 17/12). 278 is IC_SM_CHANGE_WEAPON (stock, read by the exe): not ours. All below MP_LAUNCH_ABSTOCK_8 = 303.
-- Keys 5 (DIK 6), 6 (DIK 7) and G (DIK 34) are bound by nothing in controlpresets.lua nor Inputs.lua.

-- 1) next to IC_AAM_FIRE = 274:
IC_MSL_ASM = 275
IC_MSL_SAM = 276
IC_MSL_CYCLE = 277
IC_PICK_TARGET = 279	-- key X: the unit under the crosshair becomes the target (weapons/parts/target_pick.h)

-- 2) in the input table, next to [IC_AAM_FIRE]:
local rows = {
	[IC_MSL_ASM] =
	{
		["comment"] = "IC_MSL_ASM",
		["groups"] = { IG_SHIP },	-- ships first; IG_PLANE / IG_BOMBER later (aircraft AAM)
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_5 }, },
		},
		{}),
	},
	[IC_MSL_SAM] =
	{
		["comment"] = "IC_MSL_SAM",
		["groups"] = { IG_SHIP },
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_6 }, },
		},
		{}),
	},
	[IC_MSL_CYCLE] =
	{
		["comment"] = "IC_MSL_CYCLE",
		["groups"] = { IG_SHIP },
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_G }, },
		},
		{}),
	},
	[IC_PICK_TARGET] =
	{
		["comment"] = "IC_PICK_TARGET",
		["groups"] = { IG_SHIP },
		["inputs"] = PlatformCompatibility(
		{
			{ ["press"] = { IDT_KEYBOARD, KC_X }, },
		},
		{}),
	},
}
return rows
