-- ==== CREW flight tail (test package only, carrier4 24.12): deck crew and AA crews in peace and at battle stations, seen by the SAME cameras.
-- Appended to usn_13_truk.lua (USN13). lua_Think is replaced: the mission's own film, air raids and objectives never start, so the only alarm is ours.
--   2 s   the Fletcher DD_1 is put alone 10-14 km from every ship, a cargo ship (class 87 / 85 / .., the only classes here with walking paths) alone too
--   peace: cameras ddA, ddB, g22 (Bofors tub), g28; CR_PULL: 3 enemy warships 3.5 km off DD_1; ddA, ddB, g22, g28, g24 again at the same angles
--   the cargo ship: peace view, at CR_MPULL two US destroyers 3.5 km off it (its walkers hurry in); the cruiser Santa the same at CR_CPULL
--   CR_KILL: the mounts 22, 23, 28 of DD_1 are destroyed (camera g22); CR_AWAY: the enemies go far away again -> stand down after 60 s
-- Lines "CRW ..." in engine.log; the posts are counted by the game's own "deck_crew: N ships known" line every 60 mission seconds (deck_crew.cpp
-- report()): at 60 (peace), 120 (battle stations), 240 (mounts destroyed), 300 (peace again) the camera is at DD_1. Judge: crew_judge.py ====
CR = { step = 0, done = {}, killed = {}, foes = {}, home = {} }
CR_PULL, CR_MPULL, CR_CPULL, CR_KILL, CR_AWAY, CR_END = 84, 148, 176, 203, 225, 304
CR_PLAN = { { 2, "ddA" }, { 24, "ddB" }, { 36, "g22" }, { 46, "g28" }, { 54, "ddA" }, { 100, "ddB" }, { 110, "g22" }, { 122, "g28" }, { 130, "g24" },
	{ 136, "maru" }, { 166, "cru" }, { 186, "cg16" }, { 196, "g22" }, { 212, "g28" }, { 218, "ddA" } }
-- luaCamOnTargetFree(target, elevation deg, azimuth deg, distance m)
CR_FREE = { ddA = { "dd", 20, 53, 50 }, ddB = { "dd", 30, 212, 50 }, maru = { "maru", 25, 60, 60 }, cru = { "cru", 20, 60, 75 } }
-- a mount by its number in the class table (Platforms), the camera in the ship's own frame: outward, up, along (m from the mount)
CR_GUN = { g22 = { "dd", 22, 9, 6, 6 }, g28 = { "dd", 28, 7, 6, -8 }, g24 = { "dd", 24, 8, 5, 5 }, cg16 = { "cru", 16, 11, 7, 7 } }
function CRSay(f, ...) print("CRW " .. string.format(f, ...)) end
function CRV(p) return string.format("%.1f %.1f %.1f", p.x, p.y, p.z) end
function CRShips()
	local seen, all = {}, {}
	for _, party in pairs({ PARTY_JAPANESE, PARTY_ALLIED }) do
		local r = recon and recon[party]
		if r then for _, x in pairs(r.own) do for _, u in pairs(x) do
			if u and not u.Dead and u.Class and not seen[u] and luaGetType(u) == "ship" then seen[u] = true; all[#all + 1] = u end
		end end end
	end
	return all
end
-- a place r m from c, towards `to` (+-75 deg), as far as can be from every ship
function CRLonely(c, to, r, all, skip)
	local base, best, bd = math.atan2(to.x - c.x, to.z - c.z), nil, -1
	for i = -5, 5 do
		local a = base + math.rad(15 * i); local p = { x = c.x + r * math.sin(a), y = 0, z = c.z + r * math.cos(a) }
		local m = 1e9
		for _, u in ipairs(all) do if u ~= skip then local q = GetPosition(u); m = math.min(m, math.sqrt((q.x - p.x) ^ 2 + (q.z - p.z) ^ 2)) end end
		if m > bd then best, bd = p, m end
	end
	return best, bd
end
function CRQuiet(u)
	pcall(ArtilleryEnable, u, false); pcall(TorpedoEnable, u, false)
	if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
end
function CRSetup()
	local all = CRShips()
	CR.dd = FindEntity("DD_1"); CR.cru = FindEntity("Santa"); CR.us = { FindEntity("DD_20"), FindEntity("DD_21") }
	local war = {}
	for _, id in ipairs({ 87, 85, 224 }) do for _, u in ipairs(all) do if not CR.maru and u.Party ~= CR.dd.Party and u.Class.ID == id then CR.maru = u end end end
	for _, u in ipairs(all) do if u.Party ~= CR.dd.Party then
		local n = string.lower(tostring(u.Class.Name)); local ok, h = pcall(GetHpPercentage, u)
		if ok and h and h > 0.9 and not string.find(n, "globals", 1, true) and not string.find(n, "katori", 1, true) then war[#war + 1] = u end
	end end
	CR.war = war
	CRSay("ships %d, enemy warships %d, dd %s class %s, cargo %s class %s, cruiser %s class %s", #all, #war, tostring(CR.dd.Name), tostring(CR.dd.Class.ID),
		tostring(CR.maru and CR.maru.Name), tostring(CR.maru and CR.maru.Class.ID), tostring(CR.cru and CR.cru.Name), tostring(CR.cru and CR.cru.Class.ID))
	local c, to = GetPosition(CR.dd), GetPosition(war[1])
	CRQuiet(CR.dd)
	local p, d = CRLonely(c, to, 12000, all, CR.dd); PutTo(CR.dd, p); CRSay("dd put %s, nearest ship %.0f m", CRV(p), d)
	if CR.maru then
		CRQuiet(CR.maru); local q, e = CRLonely(p, to, 14000, all, CR.maru); PutTo(CR.maru, q); pcall(NavigatorStop, CR.maru); CRSay("cargo put %s, nearest ship %.0f m", CRV(q), e)
	end
	pcall(SetSelectedUnit, CR.dd)
	pcall(NavigatorMoveToPos, CR.dd, { x = p.x + (to.x - p.x) * 0.3, y = 0, z = p.z + (to.z - p.z) * 0.3 })
end
-- up to n of list are put round u (side, along)
function CRPull(list, n, u, what)
	local offs = { { 3500, 800 }, { 3900, 1500 }, { -3700, 1000 } }; local k = 0
	while k < n and #list > 0 do
		local f = table.remove(list, 1)
		if f and not f.Dead then
			k = k + 1; CRQuiet(f); CR.foes[#CR.foes + 1] = f; CR.home[f] = GetPosition(f)
			local ok, e = pcall(PutRelTo, f, u, { ["x"] = offs[k][1], ["y"] = 0, ["z"] = offs[k][2] }); pcall(SetInvincible, f, true); pcall(NavigatorStop, f)
			CRSay("pull %s: %s %s -> %.0f m off %s %s %s", what, tostring(f.Name), tostring(f.Class.Name), luaGetDistance(f, u), tostring(u.Name), tostring(ok), tostring(e))
		end
	end
end
-- the axes of a ship in the world and a point of the world in its frame
function CRLocal(u, w)
	local o, r = RelativePosition(u, { x = 0, y = 0, z = 0 }), {}
	for _, a in ipairs({ "x", "y", "z" }) do
		local v = { x = 0, y = 0, z = 0 }; v[a] = 1; local e = RelativePosition(u, v)
		r[a] = (e.x - o.x) * (w.x - o.x) + (e.y - o.y) * (w.y - o.y) + (e.z - o.z) * (w.z - o.z)
	end
	return r
end
function CRView(name)
	local t = GameTime(); local f, g = CR_FREE[name], CR_GUN[name]
	if f then
		local u = CR[f[1]]; if not u or u.Dead then CRSay("view %s: no ship", name); return end
		luaCamOnTargetFree(u, f[2], f[3], f[4], false, "noupdate", 1)
		CRSay("view %s t %.1f %s elevation %d azimuth %d distance %d", name, t, tostring(u.Name), f[2], f[3], f[4])
	else
		local u = CR[g[1]]; if not u or u.Dead then CRSay("view %s: no ship", name); return end
		CR.at = CR.at or {}
		if not CR.at[name] then                          -- once: the same place in the ship's frame every time
			local gun = GetGun(u, g[2], true); if not gun then CRSay("view %s: no gun %d", name, g[2]); return end
			CR.at[name] = CRLocal(u, GetPosition(gun))
		end
		local p = CR.at[name]; local s = p.x < -0.75 and -1 or 1
		local cam = { x = p.x + s * g[3], y = p.y + g[4], z = p.z + g[5] }
		EnableInput(false)
		for _, m in ipairs({ { "camera", cam }, { "target", { x = p.x, y = p.y + 0.8, z = p.z } } }) do
			MovCamNew_AddPosition({ ["postype"] = m[1], ["position"] = { ["parent"] = u, ["pos"] = { ["x"] = m[2].x, ["y"] = m[2].y, ["z"] = m[2].z } },
				["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall", ["smoothtime"] = 0 })
		end
		CRSay("view %s t %.1f %s mount %d at %s, camera %s (ship frame)", name, t, tostring(u.Name), g[2], CRV(p), CRV(cam))
	end
	pcall(EnableInput, true); pcall(BlackBars, false)
end
function CRGunState(what)
	for _, n in ipairs({ 22, 23, 28, 24 }) do
		local ok, g = pcall(GetGun, CR.dd, n, true)
		if ok and g then
			local a, h = pcall(GetHpPercentage, g)
			CRSay("mount %d %s: dead %s hp %s", n, what, tostring(g.Dead), tostring(h))
		else CRSay("mount %d %s: gone", n, what) end
	end
end
function CROnce(key, at, t, f) if t >= at and not CR.done[key] then CR.done[key] = true; f() end end
function CRTick()
	local t = GameTime()
	if t < 1 then return end
	CROnce("setup", 1, t, CRSetup)
	CROnce("dark", 1.5, t, function() pcall(Blackout, false, "", 0.5) end)
	while CR_PLAN[CR.step + 1] and t >= CR_PLAN[CR.step + 1][1] do CR.step = CR.step + 1; CR.want = CR_PLAN[CR.step][2] end
	if CR.want then local w = CR.want; CR.want = nil; CRView(w) end
	CROnce("pull", CR_PULL, t, function() CRSay("alarm t %.1f", t); CRPull(CR.war, 3, CR.dd, "dd") end)
	CROnce("mpull", CR_MPULL, t, function() if CR.maru then CRSay("cargo alarm t %.1f", t); CRPull(CR.us, 2, CR.maru, "cargo") end end)
	CROnce("cpull", CR_CPULL, t, function() if CR.cru then CRSay("cruiser alarm t %.1f", t); CRPull(CR.war, 2, CR.cru, "cruiser") end end)
	CROnce("kill", CR_KILL, t, function()
		pcall(FailureRepairEnable, CR.dd, false); pcall(RepairEnable, CR.dd, false); CRGunState("before")
		for _, n in ipairs({ 22, 23, 28 }) do local g = GetGun(CR.dd, n, true); if g then local ok, e = pcall(AddDamage, g, 100000); CRSay("mount %d AddDamage %s %s", n, tostring(ok), tostring(e)) end end
	end)
	CROnce("kill2", CR_KILL + 1, t, function()
		CRGunState("after damage")
		for _, n in ipairs({ 22, 23, 28 }) do
			local g = GetGun(CR.dd, n, true)
			if g and not g.Dead then local a, e = pcall(SetFailure, g, "destroyed"); CRSay("mount %d SetFailure %s %s", n, tostring(a), tostring(e)) end
		end
	end)
	CROnce("kill3", CR_KILL + 3, t, function() CRGunState("destroyed?") end)
	CROnce("away", CR_AWAY, t, function()
		for _, f in ipairs(CR.foes) do if not f.Dead and CR.home[f] then pcall(PutTo, f, CR.home[f]) end end
		CRSay("enemies away t %.1f, nearest %.0f m", t, luaGetDistance(CR.dd, CR.foes[1]))
	end)
	CROnce("state240", 238, t, function() CRGunState("at 238") end)
	CROnce("end", CR_END, t, function() CRGunState("at the end"); CRSay("done t %.1f", t) end)
end
function lua_Think(this, msg)
	local ok, e = pcall(CRTick)
	if not ok and (CR.err or 0) < 5 then CR.err = (CR.err or 0) + 1; print("CRW ERROR " .. tostring(e)) end
end
