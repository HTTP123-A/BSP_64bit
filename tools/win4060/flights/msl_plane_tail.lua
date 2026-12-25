-- ==== MSL_PLANE flight (test package only): the missile keys 5 / 6 / G on the player's jet (msl groups 23.12, weapon_groups.cpp planeMissileKeys).
-- Appended to BSM01 (Pearl Harbor). At load: the F-15 and its AAM classes are prepared. At mission clock 20 s one F-15 (loadout 1: AIM-9 +
-- AIM-120C) is spawned 1500 m over the player's first unit and becomes the selected unit; the steps of MSL_PLANE.sh then press 6, 6, G, 5, 1.
-- The C++ writes "plane missiles: ..." lines in guest64.log; this tail prints "MSLP ..." lines (engine.log). Judge: MSL_PLANE.sh ====
PrepareClass(1010)   -- AIM-9 flight class before the fighter that carries it
PrepareClass(1029)   -- AIM-120C
PrepareClass(1024)   -- F-15 Eagle
MSLP = { spawned = false, plane = nil, last = 0 }
function luaMSLPSpawned(unit)
	MSLP.plane = unit
	print("MSLP spawned " .. tostring(unit and unit.Name) .. " class " .. tostring(unit and unit.Class and unit.Class.ID))
	if unit then
		pcall(SetInvincible, unit, 0.5)
		local ok, e = pcall(SetSelectedUnit, unit)
		print("MSLP selected " .. tostring(ok) .. " " .. tostring(e))
	end
end
function MSLPTick()
	local t = GameTime()
	if t < 20 then return end
	if not MSLP.spawned then
		MSLP.spawned = true
		local okU, u = pcall(GetSelectedUnit)
		local p = okU and u and GetPosition(u) or { x = 0, y = 0, z = 0 }
		local ok, e = pcall(SpawnNew, {
			["party"] = PARTY_ALLIED,
			["groupMembers"] = { { ["Type"] = 1024, ["Name"] = "MSLP Eagle", ["Crew"] = 1, ["Race"] = USA, ["WingCount"] = 1, ["Equipment"] = 8 } },
			["area"] = { ["refPos"] = { ["x"] = p.x, ["y"] = 1500, ["z"] = p.z }, ["angleRange"] = { 0, DEG(10) } },
			["callback"] = "luaMSLPSpawned",
		})
		print("MSLP spawn F-15 at " .. string.format("%.0f %.0f", p.x, p.z) .. ": " .. tostring(ok) .. " " .. tostring(e))
		return
	end
	if MSLP.plane and t - MSLP.last >= 5 then
		MSLP.last = t
		local okS, s = pcall(GetSelectedUnit)
		print(string.format("MSLP t %.0f plane dead %s selected %s", t, tostring(MSLP.plane.Dead), tostring(okS and s and s.Name)))
	end
end
MSLP_old_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(MSLPTick)
	if not ok then print("MSLP ERROR " .. tostring(e)) end
	return MSLP_old_think(this, msg)
end
