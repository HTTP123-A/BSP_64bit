-- ==== fxstage_tail.lua (tools/visuals; test runs only): appended to IJN23 (Defense of the Fijis, storm) behind FXS = { battle = clock or nil, poses = {..} }.
-- At clock 26 two Fubuki of the player are spawned and run 8 km into the waves at full speed ([heel] spray / [sea_fx] green water; the sea of spray_tail.lua),
-- the first is the player's unit. At FXS.battle an allied line (South Dakota 406 mm, KGV 356 mm, York 203 mm, Cleveland 152 mm, Fletcher 127 mm) is spawned
-- ahead of them and fires at them, Yamato (460 / 155 / 127 mm) is spawned beside them and fires back; SB2C attack the destroyers, D4Y the allied line (flak of both navies).
-- FXS.poses = { { at, who = "dd" | "bb" | "us", dist, theta, rho } }: script camera. FXS.noplanes = true: no planes. Everybody is invincible (0.5).
-- FXS.off = 4000: the destroyers are spawned that far from the player's unit and it is not changed: every ask is then only counted ("farther than 3000 m"),
-- green water asks = farther + started + over the cap - spray asks (green water has no counter of its own in the log).
-- FXS.farships = { classes }: a second group 6.5 km ahead (FXS.farAt) for the same count beside filmed ships (keep the camera on "dd").
-- FXS.runs = { classes }: these run into the waves too (59 = Yamato beside the destroyers); FXS.still = { classes }: these stay at rest 600 m abeam of them.
-- The first class of FXS.ships is the filmed one and the player's ("dd", ship 1 of the lines), whichever is spawned first. In a mission without storm the same tail works (IJN17 calm, IJN20).
-- Lines "FXS ..." in engine.log. Judges: flak_judge.py, bow_judge.py. ====
for _, c in ipairs({ 73, 75, 14, 71, 59, 7, 9, 21, 18, 23, 38, 159 }) do PrepareClass(c) end
FXS.mine = { [73] = true, [75] = true, [14] = true, [71] = true }
for _, c in ipairs(FXS.runs or {}) do FXS.mine[c] = true end
FXS.film = (FXS.ships or { 73 })[1]; FXS.run = { x = math.cos(0.4 * math.pi), z = math.sin(0.4 * math.pi) }; FXS.k = 0; FXS.dd = {}; FXS.us = {}; FXS.last = 0; FXS.prev = {}; FXS.late = {}
function FXSSpawned(...)
	for _, u in ipairs(arg) do
		if u and u.Class then
			local id = u.Class.ID; local p = GetPosition(u); pcall(SetInvincible, u, 0.5)
			print(string.format("FXS spawned %s class %s at %.0f %.0f %.0f", tostring(u.Name), tostring(id), p.x, p.y, p.z))
			if id == 38 then pcall(PilotSetTarget, u, FXS.dd[1]) elseif id == 159 then FXS.late[#FXS.late + 1] = u
			elseif id == 59 and not FXS.mine[59] then FXS.bb = u
			elseif FXS.mine[id] then
				if FXS.dd[1] and FXS.dd[1].Class.ID ~= FXS.film and id == FXS.film then table.insert(FXS.dd, 1, u); FXS.prev = {} else FXS.dd[#FXS.dd + 1] = u end; if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
				pcall(NavigatorMoveToPos, u, { x = p.x - FXS.run.x * 8000, y = 0, z = p.z - FXS.run.z * 8000 }); pcall(SetShipSpeed, u, KTS(40))
				if FXS.dd[1] == u and not FXS.off then pcall(SetSelectedUnit, u) end
			else FXS.us[#FXS.us + 1] = u end
		end
	end
end
function FXSStill(...)
	for _, u in ipairs(arg) do if u and u.Class then
		pcall(SetInvincible, u, 0.5); if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end; pcall(NavigatorStop, u); pcall(SetShipSpeed, u, 0)
		local p = GetPosition(u); print(string.format("FXS at rest %s class %s at %.0f %.0f %.0f", tostring(u.Name), tostring(u.Class.ID), p.x, p.y, p.z))
	end end
end
local function spawn(party, race, list, x, y, z, look, callback)
	local g = {}
	for i, c in ipairs(list) do g[i] = { ["Type"] = c, ["Name"] = "FXS " .. c .. "_" .. i, ["Crew"] = 3, ["Race"] = race, ["WingCount"] = y > 0 and 5 or nil, ["Equipment"] = y > 0 and 1 or nil } end
	local ok, e = pcall(SpawnNew, { ["party"] = party, ["groupMembers"] = g, ["area"] = { ["refPos"] = { ["x"] = x, ["y"] = y, ["z"] = z }, ["angleRange"] = { luaRAD(0), luaRAD(180) }, ["lookAt"] = look },
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 100, ["enemyHorizontal"] = 200, ["ownVertical"] = 50, ["enemyVertical"] = 50, ["formationHorizontal"] = 250 }, ["callback"] = callback or "FXSSpawned" })
	print(string.format("FXS spawn %d of class %d at %.0f %.0f %.0f: %s %s", #list, list[1], x, y, z, tostring(ok), tostring(e)))
end
function FXSTick()
	local t = GameTime(); if t < 26 then return end
	if not FXS.t0 then      -- two destroyers of the player (Fubuki) on their way into the waves from the start
		FXS.t0 = t; local s = GetPosition(GetSelectedUnit() or Mission.IJNShips[1]); local r = FXS.run; local far = FXS.off or 900
		spawn(PARTY_JAPANESE, JAPAN, FXS.ships or { 73, 73 }, s.x - r.x * far, 0, s.z - r.z * far, { ["x"] = s.x - r.x * 9000, ["y"] = 0, ["z"] = s.z - r.z * 9000 })
		if FXS.still then spawn(PARTY_JAPANESE, JAPAN, FXS.still, s.x - r.x * far - r.z * 600, 0, s.z - r.z * far + r.x * 600, { ["x"] = s.x - r.x * 9000, ["y"] = 0, ["z"] = s.z - r.z * 9000 }, "FXSStill") end
		if FXS.farships then local f = FXS.farAt or 6500; spawn(PARTY_JAPANESE, JAPAN, FXS.farships, s.x - r.x * f, 0, s.z - r.z * f, { ["x"] = s.x - r.x * 12000, ["y"] = 0, ["z"] = s.z - r.z * 12000 }) end
		return
	end
	if #FXS.dd == 0 then return end
	local lead = FXS.dd[1]; if not lead or lead.Dead then if not FXS.gone then FXS.gone = true; print("FXS lead destroyer gone") end; return end
	local p = GetPosition(lead); local r = FXS.run
	if FXS.battle and t >= FXS.battle and not FXS.fought then
		FXS.fought = t; local look = { ["x"] = p.x, ["y"] = 0, ["z"] = p.z }
		spawn(PARTY_ALLIED, USA, { 7, 9, 21, 18, 23 }, p.x - r.x * 3600, 0, p.z - r.z * 3600, look)
		spawn(PARTY_JAPANESE, JAPAN, { 59 }, p.x - r.z * 500, 0, p.z + r.x * 500, { ["x"] = p.x - r.x * 9000, ["y"] = 0, ["z"] = p.z - r.z * 9000 })
		if not FXS.noplanes then
			spawn(PARTY_ALLIED, USA, { 38, 38 }, p.x + r.z * 3000, 900, p.z - r.x * 3000, look)
			spawn(PARTY_JAPANESE, JAPAN, { 159, 159 }, p.x - r.x * 1200, 900, p.z - r.z * 1200, { ["x"] = p.x - r.x * 9000, ["y"] = 0, ["z"] = p.z - r.z * 9000 })
		end
	end
	if FXS.fought and #FXS.us > 0 then
		local aim = FXS.bb and not FXS.bb.Dead and FXS.bb or lead
		for i, u in ipairs(FXS.us) do if not u.Dead then pcall(UnitFreeAttack, u); pcall(NavigatorAttackMove, u, i % 2 == 1 and aim or lead, {}) end end
		if FXS.bb and not FXS.bb.Dead then pcall(UnitFreeAttack, FXS.bb); pcall(NavigatorAttackMove, FXS.bb, FXS.us[1], {}) end
		for i, u in ipairs(FXS.late) do if not u.Dead then pcall(PilotSetTarget, u, FXS.us[1 + i % #FXS.us]) end end; FXS.late = {}
	end
	local q = FXS.poses[FXS.k + 1]
	if q and t >= q.at then
		local u = q.who == "bb" and FXS.bb or q.who == "us" and FXS.us[1] or q.who == "own" and Mission.IJNShips[1] or lead
		FXS.k = FXS.k + 1; local n = FXS.poses[FXS.k + 1]; local P = {}
		for _, m in ipairs({ 0, (n and n.at or q.at + 60) - q.at }) do P[#P + 1] = { ["postype"] = "cameraandtarget", ["target"] = u, ["distance"] = q.dist, ["theta"] = q.theta, ["rho"] = q.rho, ["moveTime"] = m } end
		local ok, e = pcall(luaIngameMovie, P, nil, false); pcall(BlackBars, false)
		print(string.format("FXS pose %d t %.1f %s (%s) dist %d theta %d rho %d: %s %s", FXS.k, t, q.who, tostring(u.Name), q.dist, q.theta, q.rho, tostring(ok), tostring(e)))
	end
	if t - FXS.last >= 10 then
		local dt = t - FXS.last; FXS.last = t
		for i, u in ipairs(FXS.dd) do if not u.Dead then
			local a = GetPosition(u); local b = FXS.prev[i]
			if b then local vx, vz = (a.x - b.x) / dt, (a.z - b.z) / dt; local v = math.sqrt(vx * vx + vz * vz)
				print(string.format("FXS t %.0f ship %d %s at %.0f %.0f %.1f m/s cos to the waves %.2f", t, i, tostring(u.Name), a.x, a.z, v, v > 0.1 and (vx * r.x + vz * r.z) / v or 0)) end
			FXS.prev[i] = { x = a.x, z = a.z } end end
	end
end
local FXS_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(FXSTick); if not ok and not FXS.said then FXS.said = true; print("FXS ERROR " .. tostring(e)) end
	return FXS_think(this, msg)
end
