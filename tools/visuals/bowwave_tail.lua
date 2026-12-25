-- ==== bowwave_tail.lua (tools/visuals; test runs only): bow waves from held cameras, appended to a mission's own script (IJN23 storm, IJN17 calm) behind
-- BW = { ships = { { name, class, kts, side }, .. }, poses = { { at, ship name, view name }, .. } }. At clock 26 every ship is spawned on the same course,
-- 'side' metres abeam of the first, and told its speed (0 = at rest); the cameras are parented to the hull: metres right, up, ahead of the STEM (+z), scaled
-- by nothing, so a view of a destroyer and of a battleship are given apart. Lines "BW ..." in engine.log. Judge: bowwave_judge.py, for
-- BW = { ships = { { "dd", 73, 40, 0 }, { "bb", 59, 40, 260 }, { "ddslow", 73, 12, -200 }, { "bbslow", 59, 10, 560 }, { "rest", 73, 0, -420 } },
--	poses = { { 62, "dd", "front" }, { 65, "dd", "side" }, { 68, "dd", "low" }, { 71, "dd", "bridge" }, { 74, "dd", "above" }, .. the same for "bb" from 77, then "front" and
--	"above" of ddslow, bbslow, rest from 92 } }; job.env: MISSION=IJN23 (storm) or IJN17 (calm), PLAY=112, 1920 x 1080, burst_clock=62 burst_secs=49 burst_every=20. ====
BW.t = {}; BW.k = 0; BW.last = 0; BW.prev = {}; BW.run = { x = math.cos(0.4 * math.pi), z = math.sin(0.4 * math.pi) }
BW.half = { [73] = 59, [59] = 131, [14] = 95 }          -- half the length: stem of Fubuki, Yamato
BW.views = {                                            -- camera, target: right, up, ahead of the stem (m)
	[73] = { front = { 24, 9, 34, 0, 1, -8 }, side = { 46, 7, -10, 0, 2, -12 }, low = { 20, 2.6, 16, 0, 2, -10 }, bridge = { 6.5, 14, -38, 5, 0, 12 }, above = { 0, 62, -4, 0, 0, 4 }, far = { 60, 26, 70, 0, 0, -20 } },
	[59] = { front = { 48, 18, 66, 0, 2, -18 }, side = { 95, 14, -24, 0, 3, -26 }, low = { 42, 2.8, 32, 0, 3, -22 }, bridge = { 17, 34, -112, 16, 0, 8 }, above = { 0, 130, -8, 0, 0, 6 }, far = { 120, 52, 140, 0, 0, -40 } },
}
for _, s in ipairs(BW.ships) do PrepareClass(s[2]) end
function BWSpawned(...)
	for _, u in ipairs(arg) do
		if u and u.Class then for _, s in ipairs(BW.ships) do if u.Name == "BW " .. s[1] then
			BW.t[s[1]] = u; local p = GetPosition(u); pcall(SetInvincible, u, 0.5)
			if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
			if s[3] > 0 then pcall(NavigatorMoveToPos, u, { x = p.x - BW.run.x * 9000, y = 0, z = p.z - BW.run.z * 9000 }); pcall(SetShipSpeed, u, KTS(s[3])) else pcall(NavigatorStop, u); pcall(SetShipSpeed, u, 0) end
			if s == BW.ships[1] then pcall(SetSelectedUnit, u) end
			print(string.format("BW ship %s class %d asked %d kts at %.0f %.0f", s[1], u.Class.ID, s[3], p.x, p.z))
		end end end
	end
end
function BWTick()
	local t = GameTime(); if t < 26 then return end
	local r = BW.run
	if not BW.t0 then
		BW.t0 = t; local o = GetPosition(GetSelectedUnit() or Mission.IJNShips[1])
		for _, s in ipairs(BW.ships) do
			local x, z = o.x - r.x * 900 - r.z * s[4], o.z - r.z * 900 + r.x * s[4]
			local ok, e = pcall(SpawnNew, { ["party"] = PARTY_JAPANESE, ["groupMembers"] = { { ["Type"] = s[2], ["Name"] = "BW " .. s[1], ["Crew"] = 3, ["Race"] = JAPAN } }, ["area"] = { ["refPos"] = { ["x"] = x, ["y"] = 0, ["z"] = z },
				["angleRange"] = { luaRAD(0), luaRAD(180) }, ["lookAt"] = { ["x"] = x - r.x * 9000, ["y"] = 0, ["z"] = z - r.z * 9000 } },
				["excludeRadiusOverride"] = { ["ownHorizontal"] = 60, ["enemyHorizontal"] = 100, ["ownVertical"] = 50, ["enemyVertical"] = 50, ["formationHorizontal"] = 100 }, ["callback"] = "BWSpawned" })
			print(string.format("BW spawn %s: %s %s", s[1], tostring(ok), tostring(e)))
		end
		return
	end
	local q = BW.poses[BW.k + 1]
	if q and t >= q[1] then
		BW.k = BW.k + 1; local u = BW.t[q[2]]; local n = BW.poses[BW.k + 1]
		if not u or u.Dead then print("BW pose " .. BW.k .. " NO SHIP " .. q[2]); return end
		local c = u.Class.ID; local v = BW.views[c][q[3]]; local h = BW.half[c]; local hold = (n and n[1] or q[1] + 30) - q[1] + 2
		local function key(kind, x, y, z, m) return { ["postype"] = kind, ["position"] = { ["pos"] = { ["x"] = x, ["y"] = y, ["z"] = z + h }, ["parent"] = u }, ["moveTime"] = m, ["transformtype"] = "keepall" } end
		local ok, e = pcall(luaIngameMovie, { key("camera", v[1], v[2], v[3], 0), key("target", v[4], v[5], v[6], 0), key("target", v[4], v[5], v[6], hold), key("camera", v[1], v[2], v[3], hold) }, nil, false); pcall(BlackBars, false)
		print(string.format("BW pose %d t %.1f %s %s until %.1f: %s %s", BW.k, t, q[2], q[3], n and n[1] or q[1] + 30, tostring(ok), tostring(e)))
	end
	if t - BW.last >= 5 then
		local dt = t - BW.last; BW.last = t
		for k, u in pairs(BW.t) do if not u.Dead then
			local a = GetPosition(u); local b = BW.prev[k]
			if b then print(string.format("BW t %.0f %s at %.0f %.0f %.1f m/s", t, k, a.x, a.z, math.sqrt((a.x - b.x) ^ 2 + (a.z - b.z) ^ 2) / dt)) end
			BW.prev[k] = { x = a.x, z = a.z } end end
	end
end
local BW_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(BWTick); if not ok and not BW.said then BW.said = true; print("BW ERROR " .. tostring(e)) end
	return BW_think(this, msg)
end
