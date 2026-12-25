-- ==== GUNSOUND flight (test package only): how loud each weapon really is in the game (branch gunsound2, owner 24.12: "the 5-inch is hardly heard,
-- some aircraft machine guns sound like the jets' 30 mm"). TRN9 (Community Ships - Allied), a sound stage: ONE weapon fires at a time, the camera (=
-- the listener) at a known distance, everything else holds fire, the music is faded out; then a melee with everything at once. GSND_SET (a line
-- GUNSOUND.sh writes before this file): "ww2" = 5-inch, 40 mm, 20 mm, propeller fighters; "jet" = the 5-inch and an F6F as reference, F-86F (1952),
-- MiG-15bis (1951), F9F-5 (1950), jet melee. Ship guns: GunForceFire of the mounts at the gun's own rate (no target needed), 20 mm: the ship's own AA
-- against circling, invincible fighters; planes: PlaneSetGunfire of the squadron leader.
-- Lines: "GSND start ...", "GSND P <key> on|off t <mission clock> dist <m> ...", "GSND D <key> t .. dist .." (each second), "GSND DONE". The sound itself
-- is in guest64.log ("sound meter:" every 5 s, "snd ev" with sound_log=1). Judge: gunsound_judge.py ====
GSND_SET = GSND_SET or "ww2"
GSND = { i = 0, state = "next", u = {}, nextShot = {}, shots = 0, lastD = 0, lastStep = -1 }
GSND.DD, GSND.OIL = 23, 35                 -- Fletcher 1943 (5 x 5"/38 on platforms 1-5, Bofors on 20-23 and 28), US tanker (seven Oerlikons, nothing else)
GSND.G5 = { 1, 2, 3, 4, 5 }
GSND.G40 = { 20, 21, 22, 23, 28 }
GSND.SETTLE, GSND.TAIL = 4, 7              -- s before / after the firing: the camera arrives, the long tails (5" 6 s) die away
GSND.sets = {
	ww2 = {
		{ key = "quiet",      ship = "dd",  dist = 150, secs = 16 },
		{ key = "5in_150",    ship = "dd",  dist = 150, secs = 22, guns = GSND.G5,  period = 3.67 },
		{ key = "40mm_150",   ship = "dd",  dist = 150, secs = 22, guns = GSND.G40, period = 0.5 },
		{ key = "20mm_150",   ship = "oil", dist = 150, secs = 32, aa = true },
		{ key = "5in_400",    ship = "dd",  dist = 400, secs = 22, guns = GSND.G5,  period = 3.67 },
		{ key = "40mm_400",   ship = "dd",  dist = 400, secs = 22, guns = GSND.G40, period = 0.5 },
		{ key = "f6f_60",     class = 26,   dist = 60,  secs = 22 },      -- 6 x .50
		{ key = "hurri_60",   class = 134,  dist = 60,  secs = 22 },      -- 4 x 20 mm Hispano
		{ key = "zero_60",    class = 150,  dist = 60,  secs = 22 },      -- 2 x 7.7 mm + 2 x 20 mm
		{ key = "ki84_60",    class = 334,  dist = 60,  secs = 22 },      -- 4 x 13.2 mm in the table; its row was the 30 mm one
		{ key = "kikka_60",   class = 183,  dist = 60,  secs = 22 },      -- 30 mm, the reference of the 30 mm sound
		{ key = "melee",      ship = "dd",  dist = 400, secs = 45, melee = { 150, 334 } },
	},
	jet = {
		{ key = "quiet",      ship = "dd",  dist = 150, secs = 16 },
		{ key = "5in_150",    ship = "dd",  dist = 150, secs = 22, guns = GSND.G5,  period = 3.67 },
		{ key = "f6f_60",     class = 26,   dist = 60,  secs = 22 },
		{ key = "f86_60",     class = 1952, dist = 60,  secs = 22 },      -- 6 x .50
		{ key = "mig15_60",   class = 1951, dist = 60,  secs = 22 },      -- 37 mm + 2 x 23 mm
		{ key = "f9f_60",     class = 1950, dist = 60,  secs = 22 },      -- 4 x 20 mm
		{ key = "f86_250",    class = 1952, dist = 250, secs = 22 },
		{ key = "melee",      ship = "dd",  dist = 400, secs = 45, melee = { 1951 } },
	},
}
GSND.phases = GSND.sets[GSND_SET]
function GSNDLog(s) print("GSND " .. s) end
function GSNDPlan()   -- mission seconds the stage needs (GUNSOUND.sh asks this file offline: play=)
	local s = 15
	for _, p in ipairs(GSND.phases) do s = s + GSND.SETTLE + p.secs + GSND.TAIL + (p.class and 4 or 0) end
	return s
end
function GSNDClasses()
	local c = { GSND.DD, GSND.OIL }
	for _, p in ipairs(GSND.phases) do
		if p.class then table.insert(c, p.class) end
		for _, m in ipairs(p.melee or {}) do table.insert(c, m) end
	end
	return c
end
GSND_gamePrecache = luaPrecacheUnits
function luaPrecacheUnits()
	GSND_gamePrecache()
	for _, c in ipairs(GSNDClasses()) do PrepareClass(c) end
end
AirTargets.enabled = false                 -- the range's own fighters: only when a phase wants them
AirTargets.radius, AirTargets.alt, AirTargets.first, AirTargets.respawn, AirTargets.wing = { 500, 700, 900 }, { 150, 200, 250 }, 0, 6, 2
luaCheckMusic = function() end             -- no music changes; MusicFade(0) at every phase
GSND_airSpawned = luaAirTargetsSpawned
GSND.foes = {}
function luaAirTargetsSpawned(unit)
	table.insert(GSND.foes, unit)
	pcall(SetInvincible, unit, 0.9)          -- nothing falls or explodes while the 20 mm is measured
	return GSND_airSpawned(unit)
end
function GSNDSpawned(...)
	for _, u in ipairs(arg or { ... }) do
		if u and u.Name then
			GSND.u[u.Name] = u
			pcall(SetInvincible, u, 0.9)
			GSNDLog("spawned " .. tostring(u.Name) .. " class " .. tostring(u.Class and u.Class.ID))
		end
	end
end
function GSNDUnit(name)   -- the spawned unit; the callback may not come (GUNDOTS, B20.11 Lenovo): look it up by name
	local u = GSND.u[name]
	if not u then
		local ok, e = pcall(FindEntity, name)
		if ok and e then GSNDSpawned(e); u = e end
	end
	if u and not u.Dead then return u end
end
function GSNDSpawn(name, class, x, y, z, wing)
	local m = { ["Type"] = class, ["Name"] = name, ["Crew"] = 1, ["Race"] = USA }
	if wing then m["WingCount"] = wing; m["Equipment"] = 0 end
	local ok, e = pcall(SpawnNew, { ["party"] = PARTY_ALLIED, ["groupMembers"] = { m },
		["area"] = { ["refPos"] = { ["x"] = x, ["y"] = y, ["z"] = z }, ["angleRange"] = { 0, DEG(10) } }, ["callback"] = "GSNDSpawned",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 120, ["enemyHorizontal"] = 120, ["ownVertical"] = 120, ["enemyVertical"] = 120, ["formationHorizontal"] = 100 } })
	if not ok then GSNDLog("ERROR spawn " .. name .. " " .. tostring(e)) end
end
function GSNDDist(u)      -- listener (camera) to the unit, m
	local okC, s = pcall(GetCameraState)
	local okP, p = pcall(GetPosition, u)
	local c = okC and s and s.Position
	if not c or not okP or not p then return -1 end
	return math.sqrt((c.x - p.x) ^ 2 + (c.y - p.y) ^ 2 + (c.z - p.z) ^ 2)
end
function GSNDHold(u) pcall(AAEnable, u, false); pcall(ArtilleryEnable, u, false); pcall(TorpedoEnable, u, false); pcall(UnitHoldFire, u) end
function GSNDRemove(u)    -- taken out of the world at once, without wreck and explosion
	if u and not u.Dead then pcall(SetInvincible, u, false); pcall(Kill, u, true) end
end
function GSNDCircle(sq, r, alt, t)   -- as luaAirTargetsThink: a point a little further round a circle about the stage
	if GSND.nextMove and t < GSND.nextMove then return end
	GSND.nextMove = t + 1
	local q, c = GetPosition(sq), GSND.c
	local phi = math.atan2(q.x - c.x, q.z - c.z) + 0.5
	pcall(PilotMoveTo, sq, { ["x"] = c.x + r * math.sin(phi), ["y"] = alt, ["z"] = c.z + r * math.cos(phi) })
	pcall(SquadronSetTravelAlt, sq, alt, true)
end
function GSNDSubject(p)   -- unit of the phase, thing the camera sits on
	if p.class then
		local sq = GSNDUnit("GSND " .. p.key)
		if not sq then return nil end
		local ok, pl = pcall(GetSquadronPlane, sq, 0)
		return sq, (ok and pl) or sq
	end
	local s = GSNDUnit(p.ship == "dd" and "GSND DD" or "GSND OIL")
	return s, s
end
function GSNDFire(p, u, t)
	if p.guns then
		for k, n in ipairs(p.guns) do
			if t >= (GSND.nextShot[k] or 0) then
				local ok, g = pcall(GetGun, u, n, true)
				if ok and g then
					local okF, e = pcall(GunForceFire, g)
					if okF then GSND.shots = GSND.shots + 1 elseif not p.said then p.said = true; GSNDLog("ERROR " .. p.key .. " fire " .. tostring(e)) end
				elseif not p.said then p.said = true; GSNDLog("ERROR " .. p.key .. " no gun on platform " .. n) end
				GSND.nextShot[k] = t + p.period
			end
		end
	elseif p.class then
		pcall(PlaneSetGunfire, u, true)
	end
end
function GSNDTick()
	local t = GameTime()
	if t < 10 or GSND.state == "done" or t - GSND.lastStep < 0.04 then return end
	GSND.lastStep = t
	if not GSND.c then
		Mission.DDAttackFirstTime = false          -- the range's own surprise attack stays away
		local pu = Mission.PlayerUnit or GetSelectedUnit()
		local ok, c = pcall(GetPosition, pu)
		if not ok or not c then return end
		GSND.c, GSND.pu = { x = c.x, z = c.z }, pu
		GSNDLog(string.format("start set %s phases %d at %.0f %.0f t %.1f", GSND_SET, table.getn(GSND.phases), c.x, c.z, t))
		GSNDSpawn("GSND DD", GSND.DD, c.x + 450, 0, c.z + 250)
		GSNDSpawn("GSND OIL", GSND.OIL, c.x - 450, 0, c.z + 250)
		GSND.ready = t + 5
		return
	end
	if t < GSND.ready then return end
	if GSND.state == "next" then
		GSND.i = GSND.i + 1
		local p = GSND.phases[GSND.i]
		if not p then GSND.state = "done"; GSNDLog(string.format("DONE t %.1f", t)); return end
		GSND.state, GSND.since, GSND.nextShot, GSND.shots, GSND.nextMove = "wait", t, {}, 0, nil
		pcall(MusicFade, 0)
		if GSND.pu and not GSND.pu.Dead then GSNDHold(GSND.pu) end      -- the player's headquarters has 28 mm mounts of its own
		for _, n in ipairs({ "GSND DD", "GSND OIL" }) do local s = GSNDUnit(n); if s then GSNDHold(s); pcall(NavigatorStop, s) end end
		if p.class then
			local a = 2 * GSND.i
			GSNDSpawn("GSND " .. p.key, p.class, GSND.c.x + 1500 * math.sin(a), 600, GSND.c.z + 1500 * math.cos(a), 1)
		end
		return
	end
	local p = GSND.phases[GSND.i]
	local u, on = GSNDSubject(p)
	if not u then
		if t - GSND.since > 20 then GSNDLog("ERROR " .. p.key .. " no unit"); GSND.state = "next" end
		return
	end
	if p.class then GSNDCircle(u, 1500, 600, t) end
	if GSND.state == "wait" then
		pcall(luaCamOnTargetFree, on, 8, p.class and 180 or 90, p.dist, false, "noupdate", 0.3); pcall(EnableInput, true)
		if p.aa or p.melee then
			if p.melee then AirTargets.classes = p.melee; AirTargets.wing = 3 end
			Mission.AirSlots = nil; AirTargets.enabled = true
		end
		GSND.state, GSND.since = "settle", t
	elseif GSND.state == "settle" then
		if t - GSND.since >= GSND.SETTLE then
			if p.aa then pcall(AAEnable, u, true); pcall(UnitFreeFire, u) end
			if p.melee then
				for _, n in ipairs({ "GSND DD", "GSND OIL" }) do local s = GSNDUnit(n); if s then pcall(AAEnable, s, true); pcall(ArtilleryEnable, s, true); pcall(UnitFreeAttack, s) end end
			end
			GSND.state, GSND.since, GSND.lastD = "fire", t, t
			GSNDLog(string.format("P %s on t %.2f dist %.0f plan %d", p.key, t, GSNDDist(on), p.dist))
		end
	elseif GSND.state == "fire" then
		if t - GSND.since >= p.secs then
			if p.class then pcall(PlaneSetGunfire, u, false) end
			if p.aa or p.melee then
				AirTargets.enabled = false; Mission.AirSlots = nil
				for _, f in ipairs(GSND.foes) do GSNDRemove(f) end
				GSND.foes = {}
				for _, n in ipairs({ "GSND DD", "GSND OIL" }) do local s = GSNDUnit(n); if s then GSNDHold(s) end end
			end
			GSND.state, GSND.since = "tail", t
			GSNDLog(string.format("P %s off t %.2f dist %.0f shots %d", p.key, t, GSNDDist(on), GSND.shots))
			return
		end
		if p.key ~= "quiet" then GSNDFire(p, u, t) end
		if t - GSND.lastD >= 1 then GSND.lastD = t; GSNDLog(string.format("D %s t %.2f dist %.0f", p.key, t, GSNDDist(on))) end
	elseif GSND.state == "tail" and t - GSND.since >= GSND.TAIL then
		if p.class then GSNDRemove(u); GSND.u["GSND " .. p.key] = nil end
		GSND.state = "next"
	end
end
function GSNDSafe()
	local ok, e = pcall(GSNDTick)
	if not ok and not GSND.said then GSND.said = true; GSNDLog("ERROR tick " .. tostring(e)) end
end
GSND_think = luaUSN_SeaTraining_think
function luaUSN_SeaTraining_think(this, msg)
	if not GSND.wrapped and type(luaSmartTick) == "function" then   -- the range thinks every 3 s; smartweapons.lua's loops many times a second (as SAMFX)
		GSND.wrapped = true
		luaSmartTick = function() GSNDSafe() end      -- in place of the script weapons: no missile, no jet AI is heard on this stage
	end
	GSNDSafe()
	return GSND_think(this, msg)
end
