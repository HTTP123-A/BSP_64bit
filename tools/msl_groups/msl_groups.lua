-- msl_groups.lua - missile groups 5 (anti-ship / land attack) and 6 (SAM / AAM) for ships, proof of option B
-- (MOD\docs\MISSILE_GROUPS_5_6.md). Lua 5.1, game style (table.getn, no #). NOT installed, NOT tried in the game.
--
-- What it does:
--   key 5 (IC_MSL_ASM)   : enter the anti-ship group of the selected ship; pressed again = next anti-ship type
--   key 6 (IC_MSL_SAM)   : enter the SAM group; pressed again = next SAM type
--   key G (IC_MSL_CYCLE) : in a missile group = next type of that group; outside = enter group 5 (else 6)
--   keys 1..4 (IC_GUNC_*) or LShift (IC_GUNC_CHANGE): leave the missile group (the exe takes its stock group again)
--   click (IC_GUN_FIRE) in a missile group: one missile of the selected type (MslGroupsFire)
-- The types come from the tables smartweapons.lua already has: SmartAuto.slots (anti-ship) and the SAM slots
-- (StandardAuto.slots, local there: needs one line "SmartStandardAuto = StandardAuto" like SmartSamProfiles).
-- Engine calls go through MslGroups.env so the offline test (test_msl_groups.lua) runs without the game.

MslGroups = MslGroups or {}
MslGroups.ASM, MslGroups.SAM = 5, 6       -- group numbers as the player sees them (keys)
MslGroups.names = { [5] = "ANTI-SHIP", [6] = "SAM" }
MslGroups.state = MslGroups.state or {}   -- per ship key: { group = 0|5|6, pick = { [5] = typeKey, [6] = typeKey } }

local function msgNames(cls)
	local m = SmartMissile and SmartMissile[cls]
	if m and m.name then return m.name end
	local s = SmartSamProfiles and SmartSamProfiles[cls]
	if s and s.name then return s.name end
	return "MSL " .. tostring(cls)
end

-- types of one ship class: { [5] = { {key = cls, label = "Harpoon", slots = {4}, land = bool}, ... }, [6] = {...} }
-- order = order of SmartAuto.slots (the mod's own preference), one entry per missile class, slots merged
function MslGroupsTypes(classId)
	local out = { [5] = {}, [6] = {} }
	local function add(group, cls, slot)
		local list = out[group]
		for i = 1, table.getn(list) do
			if list[i].key == cls then
				table.insert(list[i].slots, slot)
				return
			end
		end
		local m = SmartMissile and SmartMissile[cls]
		table.insert(list, { key = cls, label = msgNames(cls), slots = { slot }, land = m and m.land or false })
	end
	local auto = SmartAuto and SmartAuto.slots and SmartAuto.slots[classId]
	if auto then
		for i = 1, table.getn(auto) do add(5, auto[i][2], auto[i][1]) end
	end
	local std = SmartStandardAuto
	local slot = std and std.slots and std.slots[classId]
	if slot then
		local cls = std.launchClass and std.launchClass[classId] or 973
		if type(slot) == "table" then
			for i = 1, table.getn(slot) do add(6, cls, slot[i]) end
		else
			add(6, cls, slot)
		end
	end
	return out
end

local function shipKey(ship)
	return tostring(ship.Class and ship.Class.ID) .. "/" .. tostring(ship.Party) .. "/" .. tostring(ship.Name)
end

local function stateOf(ship)
	local k = shipKey(ship)
	local s = MslGroups.state[k]
	if not s then
		s = { group = 0, pick = {} }
		MslGroups.state[k] = s
	end
	return s
end

-- a type can fire: one of its launchers is there and not dead, and it has rounds (env.ready, default true)
local function typeReady(ship, t)
	local env = MslGroups.env
	for i = 1, table.getn(t.slots) do
		if env.ready(ship, t.slots[i], t.key) then return true end
	end
	return false
end

-- next ready type after the current pick (wraps); same pick when it is the only one; nil when none can fire
local function nextType(ship, group, list, cur)
	local n = table.getn(list)
	if n == 0 then return nil end
	local start = 0
	for i = 1, n do
		if list[i].key == cur then start = i end
	end
	for step = 1, n do
		local i = start + step
		if i > n then i = i - n end
		if typeReady(ship, list[i]) then return list[i] end
	end
	return nil
end

local function find(list, key)
	for i = 1, table.getn(list) do
		if list[i].key == key then return list[i], i end
	end
	return nil, 0
end

-- HUD line in the style of the stock selector text: "ANTI-SHIP  HARPOON  1/2"
function MslGroupsHudText(ship)
	local s = ship and MslGroups.state[shipKey(ship)]
	if not s or s.group == 0 then return nil end
	local list = MslGroupsTypes(ship.Class.ID)[s.group]
	local t, i = find(list, s.pick[s.group])
	if not t then
		return MslGroups.names[s.group] .. "  EMPTY"
	end
	local text = MslGroups.names[s.group] .. "  " .. string.upper(t.label) .. "  " .. i .. "/" .. table.getn(list)
	if not typeReady(ship, t) then text = text .. "  EMPTY" end
	return text
end

local function show(ship)
	local text = MslGroupsHudText(ship)
	MslGroups.env.hud(text, ship)
	return text
end

-- key 5 / 6: enter the group (keeps the last pick of that ship) or, already in it, the next type
function MslGroupsKey(group)
	local env = MslGroups.env
	local ship = env.selected()
	if not ship or not ship.Class then return nil end
	local list = MslGroupsTypes(ship.Class.ID)[group]
	if table.getn(list) == 0 then return nil end           -- ship has no missile of that group: key does nothing
	local s = stateOf(ship)
	if s.group == group then
		local t = nextType(ship, group, list, s.pick[group])
		if t then s.pick[group] = t.key end
	else
		local cur = find(list, s.pick[group])
		if not cur or not typeReady(ship, cur) then         -- no pick yet or its launchers are gone: first ready type
			local t = nextType(ship, group, list, s.pick[group])
			s.pick[group] = t and t.key or (cur and cur.key) or list[1].key
		end
		s.group = group
		env.enter(ship, group)                                -- C++: park the stock group (no stock gun fires on a click)
	end
	return show(ship)
end

function MslGroupsCycle()
	local ship = MslGroups.env.selected()
	if not ship or not ship.Class then return nil end
	local s = stateOf(ship)
	if s.group ~= 0 then return MslGroupsKey(s.group) end
	local types = MslGroupsTypes(ship.Class.ID)
	if table.getn(types[5]) > 0 then return MslGroupsKey(5) end
	return MslGroupsKey(6)
end

-- keys 1..4 / LShift: back to the stock groups
function MslGroupsLeave()
	local ship = MslGroups.env.selected()
	if not ship then return end
	local s = MslGroups.state[shipKey(ship)]
	if s and s.group ~= 0 then
		s.group = 0
		MslGroups.env.leave(ship)
		MslGroups.env.hud(nil, ship)
	end
end

-- click in a missile group: one missile of the picked type from its first launcher that can fire
function MslGroupsFire()
	local env = MslGroups.env
	local ship = env.selected()
	if not ship or not ship.Class then return false end
	local s = MslGroups.state[shipKey(ship)]
	if not s or s.group == 0 then return false end
	local t = find(MslGroupsTypes(ship.Class.ID)[s.group], s.pick[s.group])
	if not t then return false end
	for i = 1, table.getn(t.slots) do
		if env.ready(ship, t.slots[i], t.key) and env.fire(ship, t.slots[i], t.key, s.group) then
			show(ship)
			return true
		end
	end
	show(ship)
	return false
end

-- the game's engine calls (replaced by the offline test)
MslGroups.env = MslGroups.env or {
	selected = function() return luaSmartSelected and luaSmartSelected() end,
	ready = function(ship, slot, cls)
		local ok, gun = pcall(GetGun, ship, slot)
		return ok and gun ~= nil and not gun.Dead
	end,
	fire = function(ship, slot, cls, group)
		if group == 5 then
			if luaFcManualOk and not luaFcManualOk(ship, cls, false) then return false end
			local ok, gun = pcall(GetGun, ship, slot)
			if not ok or not gun then return false end
			local okF, res = pcall(GunForceFireWithAngle, gun, 0, 0)
			if okF and res ~= false then
				if luaSmartManualFire then luaSmartManualFire() end
				return true
			end
			return false
		end
		-- group 6: the manual SAM launch of smartweapons (StandardAuto manualRounds) needs an export there, design §4
		return SmartStandardManualLaunch and SmartStandardManualLaunch(ship, slot, cls) or false
	end,
	hud = function(text, ship)
		-- C++ binding of option B (WeaponInfo_Text of the stock HUD); until then the narrative line like the AAM status
		if Ultra and Ultra.HudWeaponLine then
			Ultra.HudWeaponLine(text or "")
		elseif text then
			if not (MissionNarrativeUrgent and pcall(MissionNarrativeUrgent, text)) then MissionNarrative(text) end
		end
	end,
	enter = function(ship, group) if Ultra and Ultra.MslGroupMode then Ultra.MslGroupMode(group) end end,
	leave = function(ship) if Ultra and Ultra.MslGroupMode then Ultra.MslGroupMode(0) end end,
}

-- listeners (same pattern as luaAamStart / luaSmartStart); the IC_MSL_* ids are added to Inputs.lua (inputs_patch.lua)
function MslGroupsStart()
	if not (IC_MSL_ASM and AddListener and IsListenerActive) then return end
	local rows = {
		{ "MslAsmKey", "MslGroupsKeyAsm", { IC_MSL_ASM } },
		{ "MslSamKey", "MslGroupsKeySam", { IC_MSL_SAM } },
		{ "MslCycleKey", "MslGroupsCycle", { IC_MSL_CYCLE } },
		{ "MslLeaveKey", "MslGroupsLeave", { IC_GUNC_AAFLAK, IC_GUNC_ARTILLERY, IC_GUNC_TORPEDO, IC_GUNC_DEPTHCHARGE, IC_GUNC_CHANGE } },
		{ "MslFireKey", "MslGroupsFire", { IC_GUN_FIRE } },
	}
	for i = 1, table.getn(rows) do
		local r = rows[i]
		if not IsListenerActive("input", r[1]) then
			AddListener("input", r[1], { callback = r[2], inputID = r[3], inputValue = {} })
		end
	end
end
function MslGroupsKeyAsm() return MslGroupsKey(5) end
function MslGroupsKeySam() return MslGroupsKey(6) end
