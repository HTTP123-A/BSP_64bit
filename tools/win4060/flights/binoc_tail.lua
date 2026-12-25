-- ==== BINOC flight (test package only): TRN9 community_allied. From mission clock 15 s, every 60 s one ship class of BINOC.list
-- is spawned for the player near Replenish, heading to LookAt, and selected (the captain camera rides it, looking over the bow).
-- The flight's steps raise the binoculars (mouse button 3: 2x, 4x, 8x, down) at +15 s, turn the view left, and again at +33 s.
-- Lines (engine.log): "BINOC <k> class <id> selected at <clock>" once the camera rides it; "BINOC <k> class <id> held <n> of <m>" at the end of
-- its minute (how many 1 s looks found it still selected: the mission's own script may take the selection back). Judge: BINOC.sh ====
-- 24.12 (train1 BINOC_TRAIN: 0 of 6 selected, the player stayed in the PT boat): (1) the ship was stopped ON the spawn point and the next
-- SpawnNew waited for its 600 m exclusion circle to clear (no callback for classes 3..6): each spawn point is now 900 m further toward LookAt
-- (the earlier ships stay behind the new one, out of its bow view) with a 150 m circle; (3) once a spawn got through, the carrier (class 1) crashed
-- the game (BINOC_FIX1 / FIX2 Lenovo 24.12: guest fault C0000005 at [0 + 0Ch], last guest call 0000C0DE, right after 'BINOC 3 class 1 spawn asked'):
-- the L20.11 Essex case (docs/status/L2011_STATUS.md 6: AirOps_LoadFromScene reads [Find("NumSlots") + 0Ch] unchecked), so every member gets
-- NumSlots = 0, MaxInAirPlanes = 0 as stock scripts give carriers; (2) ForceSelectUnit() after SetSelectedUnit gave the selection to the
-- mission's own player unit again (its luaSetPlayerUnit does the same: ForceSelectUnit then GetSelectedUnit): the tail now only calls
-- SetSelectedUnit, compares by entity ID, and re-asserts it every second for the whole minute.
-- BINOC.plant = "noselect" (BINOC.sh BINOC_PLANT=noselect): spawn only, never select -> BINOC.sh must say FAIL (0 of n selected).
BINOC = { list = { %LIST% }, plant = "%PLANT%", zoom = "%ZOOM%", k = 0, first = 15, step = 60 }
-- BINOC.zoom: how the binoculars are raised. "lua" (default, BINOC.sh BINOC_ZOOM=lua): the tail presses the zoom toggle itself
-- (HackPressInput(IC_ZOOM_PC_TRICK): 2x, 4x, 8x, down) at +16, +19, +22, +25 s of each class's minute (over the bow) and at +31, +34, +37, +40 s
-- (after the steps turned the view left at about +28 s). 24.12 BINOC_FIX1..3: mouse button 3 posted to guest64_keys (step mclick) never raised
-- them (48 mclicks, 0 binocular pictures), HackPressInput did in every class. "mouse": the steps' mclicks only; "none": no press (plant: BINOC.sh
-- must say the binoculars never came up).
local BinocPrecache = luaPrecacheUnits
function luaPrecacheUnits()
	for _, c in ipairs(BINOC.list) do PrepareClass(c) end
	BinocPrecache()
end
local function same(a, b)
	if type(a) ~= "table" or type(b) ~= "table" then return false end
	if a == b then return true end
	if a.ID ~= nil and a.ID == b.ID then return true end
	return a.Name ~= nil and a.Name == b.Name
end
local function selName()
	local ok, s = pcall(GetSelectedUnit)
	if ok and type(s) == "table" then return s, tostring(s.Name) .. "/" .. tostring(s.ID) .. "/" .. tostring(s.Class and s.Class.ID) end
	return nil, "none(" .. tostring(ok) .. " " .. tostring(s) .. ")"
end
local BinocInit = luaUSN_SeaTraining
function luaUSN_SeaTraining(this)
	BinocInit(this)
	print("BINOC hook loaded, plant " .. BINOC.plant)
	luaDelay(luaBinocNext, BINOC.first)
end
function luaBinocNext()
	if BINOC.want and BINOC.k > 0 then
		print(string.format("BINOC %d class %d held %d of %d", BINOC.k, BINOC.list[BINOC.k], BINOC.held or 0, BINOC.looks or 0))
	elseif BINOC.k > 0 then
		print(string.format("BINOC %d class %d NO SPAWN CALLBACK", BINOC.k, BINOC.list[BINOC.k]))
	end
	BINOC.want = nil; BINOC.held = 0; BINOC.looks = 0; BINOC.said = false
	BINOC.k = BINOC.k + 1
	local cls = BINOC.list[BINOC.k]
	if not cls then print("BINOC done") return end
	local r = GetPosition(Mission.Replenish or Mission.SY); local l = GetPosition(Mission.NavLookat)
	local dx, dz = l.x - r.x, l.z - r.z; local n = (dx * dx + dz * dz) ^ 0.5; if n < 1 then dx, dz, n = 1, 0, 1 end
	local off = 900 * (BINOC.k - 1)   -- along the line to LookAt: open water the yard's own ships sail into
	local pos = { x = r.x + dx / n * off, y = r.y, z = r.z + dz / n * off }
	local _, before = selName()
	local ok, err = pcall(SpawnNew, {
		["party"] = PARTY_ALLIED,
		["groupMembers"] = { { ["Type"] = cls, ["Name"] = "BINOC " .. cls, ["Crew"] = 1, ["Race"] = USA, ["NumSlots"] = 0, ["MaxInAirPlanes"] = 0, }, },
		["area"] = { ["refPos"] = pos, ["angleRange"] = { DEG(0), DEG(0) }, ["lookAt"] = { x = pos.x + dx / n * 5000, y = pos.y, z = pos.z + dz / n * 5000 } },
		["callback"] = "luaBinocSpawned",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 150, ["enemyHorizontal"] = 150, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 100, },
	})
	if BINOC.zoom ~= "mouse" and BINOC.zoom ~= "none" then BINOC.zk = BINOC.k; BINOC.zn = 0; luaDelay(luaBinocZoom, 16) end
	print(string.format("BINOC %d class %d spawn asked %s %s at %.0f %.0f, selected before %s", BINOC.k, cls, tostring(ok), tostring(err), pos.x, pos.z, before))
	luaDelay(luaBinocNext, BINOC.step)
end
function luaBinocSpawned(unit)
	local u = unit
	if type(u) ~= "table" then local okF, f = pcall(FindEntity, unit); if okF and type(f) == "table" then u = f end end
	if type(u) ~= "table" then print("BINOC spawn odd " .. tostring(unit)) return end
	print(string.format("BINOC %d spawned %s id %s class %s party %s", BINOC.k, tostring(u.Name), tostring(u.ID), tostring(u.Class and u.Class.ID), tostring(u.Party)))
	BINOC.want = u; BINOC.kw = BINOC.k
	pcall(SetInvincible, u, 0.5)
	pcall(NavigatorStop, u)
	luaDelay(luaBinocSelect, 1)
end
function luaBinocSelect()
	local u = BINOC.want
	if type(u) ~= "table" or u.Dead or BINOC.kw ~= BINOC.k then return end
	local s, sn = selName()
	BINOC.looks = BINOC.looks + 1
	if same(s, u) then
		BINOC.held = BINOC.held + 1
		if not BINOC.said then BINOC.said = true; print(string.format("BINOC %d class %d selected at %.1f", BINOC.k, u.Class.ID, GameTime())) end
	elseif BINOC.plant ~= "noselect" then
		pcall(SetRoleAvailable, u, EROLF_ALL, PLAYER_1)
		local okS, eS = pcall(SetSelectedUnit, u)
		if BINOC.looks <= 3 or BINOC.looks % 10 == 0 then
			local s2, sn2 = selName()
			print(string.format("BINOC %d try %d: selected %s -> SetSelectedUnit %s %s -> %s", BINOC.k, BINOC.looks, sn, tostring(okS), tostring(eS), sn2))
		end
	elseif BINOC.looks <= 2 then
		print(string.format("BINOC %d PLANT noselect: selected %s", BINOC.k, sn))
	end
	luaDelay(luaBinocSelect, 1)
end
function luaBinocZoom()
	if BINOC.zk ~= BINOC.k then return end
	BINOC.zn = BINOC.zn + 1
	local ok, e = pcall(HackPressInput, IC_ZOOM_PC_TRICK)
	local _, sn = selName()
	print(string.format("BINOC %d zoom press %d (lua) %s %s at %.1f, selected %s", BINOC.k, BINOC.zn, tostring(ok), tostring(e), GameTime(), sn))
	if BINOC.zn == 4 then luaDelay(luaBinocZoom, 6) elseif BINOC.zn < 8 then luaDelay(luaBinocZoom, 3) end   -- +25 down, the view turns at ~+28, +31 again
end
