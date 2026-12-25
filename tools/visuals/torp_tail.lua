-- ==== torp_tail.lua (tools/visuals; test runs only): a destroyer fires torpedoes in front of a script camera; appended to a mission's own script with TORP set in front.
-- TORP = { think = name of the mission's think function, shooter, target = entity names, t0 = clock of the set-up, ahead, abeam = place of the target from the shooter
-- (m; abeam > 0 = starboard), move = "shooter": the shooter is put beside the target instead, skip = the mission's first think is left out too (its film), order = "crew" (SetFireTarget, the crew fires by itself) | "force" (crew trains, NavigatorForceTorpedo at t1) | "none" (PLANT: no attack
-- order, torpedoes off), t1, cam = { x, y, z }, look = { x, y, z } in the shooter's own frame (x starboard, z ahead), hour }. After the mission's first think only this runs.
-- Lines in engine.log: TORP set / TORP order / TORP new id .. / TORP p id t x y z | ship x y z yaw / TORP ERROR. ====
TORP.seen = {}; TORP.n = 0; TORP.step = 0
function TORPShip(u) local p = GetPosition(u); local ok, r = pcall(GetRotation, u); return p, (ok and type(r) == "table" and r.y) or 0 end
function TORPTick()
	local t = GameTime(); local s, g = FindEntity(TORP.shooter), FindEntity(TORP.target)
	if not s or not g then if not TORP.no then TORP.no = true; print((TORP.step > 0 and "TORP gone " or "TORP ERROR no ") .. (s and TORP.target or TORP.shooter)) end return end
	if TORP.step == 0 and t >= TORP.t0 then
		TORP.step = 1; TORP.last = 0
		if TORP.hour then pcall(SetDayTime, TORP.hour) end
		pcall(Blackout, false, "", 0)
		for _, u in ipairs({ s, g }) do pcall(LeaveFormation, u); pcall(SetInvincible, u, 0.5); pcall(NavigatorSetTorpedoEvasion, u, false); pcall(ArtilleryEnable, u, false); pcall(AAEnable, u, false); pcall(UnitHoldFire, u) end
		pcall(SetSkillLevel, s, SKILL_ELITE)
		local p, yaw = TORPShip(s); local c, n = math.cos(math.rad(yaw)), math.sin(math.rad(yaw)); local a, b = TORP.ahead, TORP.abeam   -- GetRotation: degrees
		if TORP.move == "shooter" then local w = GetPosition(g); p = { x = w.x - n * a - c * b, y = p.y, z = w.z - c * a + n * b }; pcall(PutTo, s, p) end
		TORP.go = { x = p.x + n * 6000, y = 0, z = p.z + c * 6000 }
		local q = { x = p.x + n * a + c * b, y = 0, z = p.z + c * a - n * b }
		local ok, e = true, "shooter moved"; if TORP.move ~= "shooter" then ok, e = pcall(PutTo, g, q) end
		pcall(NavigatorMoveToPos, s, TORP.go); pcall(NavigatorMoveToPos, g, { x = q.x + n * 6000, y = 0, z = q.z + c * 6000 })
		print(string.format("TORP set t %.2f shooter %s class %s at %.1f %.1f %.1f yaw %.3f target %s to %.0f %.0f: %s %s", t, tostring(s.Name), tostring(s.Class and s.Class.ID), p.x, p.y, p.z, yaw, tostring(g.Name), q.x, q.z, tostring(ok), tostring(e)))
	end
	if TORP.step == 0 then return end
	if TORP.step == 1 and t >= TORP.t0 + 1 then
		TORP.step = 2
		local function P(v) return { ["pos"] = { ["x"] = v[1], ["y"] = v[2], ["z"] = v[3] }, ["parent"] = s } end
		local m = {}
		for _, w in ipairs({ 0, 400 }) do m[#m + 1] = { ["postype"] = "camera", ["position"] = P(TORP.cam), ["moveTime"] = w, ["transformtype"] = "keepall" }; m[#m + 1] = { ["postype"] = "target", ["position"] = P(TORP.look), ["moveTime"] = w, ["transformtype"] = "keepall" } end
		local ok, e = pcall(luaIngameMovie, m, nil, false); pcall(BlackBars, false)
		print(string.format("TORP camera t %.2f %s %s", t, tostring(ok), tostring(e)))
	end
	if t >= TORP.last + 5 then
		TORP.last = t
		if TORP.order == "none" then pcall(TorpedoEnable, s, false)
		else
			pcall(SetForcedReconLevel, g, 2, s.Party); pcall(ShipSetTorpedoStock, s, 20); local a, e = pcall(TorpedoEnable, s, true); local b, f = pcall(SetFireTarget, s, g)
			if not TORP.said then TORP.said = true; print(string.format("TORP order t %.2f %s enable %s %s target %s %s", t, TORP.order, tostring(a), tostring(e), tostring(b), tostring(f))) end
		end
		local p, yaw = TORPShip(s); local q = GetPosition(g); print(string.format("TORP ships t %.2f shooter %.1f %.2f %.1f yaw %.3f target %.1f %.2f %.1f", t, p.x, p.y, p.z, yaw, q.x, q.y, q.z))
	end
	if TORP.order == "force" and t >= TORP.t1 and not TORP.forced then TORP.forced = true; local ok, e = pcall(NavigatorForceTorpedo, s); print(string.format("TORP force t %.2f %s %s", t, tostring(ok), tostring(e))) end
end
-- the positions: SetWait allows no think below 0.5 s, so ten small scripts think in turn, 0.05 s apart
function TORPLook()
	local s = FindEntity(TORP.shooter); if not s or TORP.step == 0 then return end
	local t = GameTime(); if t == TORP.lastLook then return end TORP.lastLook = t
	for _, o in pairs(GetShipTorpedoes(s) or {}) do
		local k = o.ID or tostring(o)
		if not TORP.seen[k] then TORP.n = TORP.n + 1; TORP.seen[k] = t; print(string.format("TORP new %s t %.3f number %d", tostring(k), t, TORP.n)) end
		if t - TORP.seen[k] < 2.5 and TORP.n <= 24 then
			local p = GetPosition(o); local q, yaw = TORPShip(s)
			print(string.format("TORP p %s t %.3f %.2f %.3f %.2f | ship %.2f %.3f %.2f yaw %.4f", tostring(k), t, p.x, p.y, p.z, q.x, q.y, q.z, yaw))
		end
	end
end
function TORPProbeInit(this) SetThink(this, "TORPProbeThink"); TORP.probes = (TORP.probes or 0) + 1; this.k = TORP.probes; SetWait(this, 0.5 + 0.05 * this.k) end
function TORPProbeThink(this, msg) SetWait(this, 0.5); local ok, e = pcall(TORPLook); if not ok and not TORP.err then TORP.err = true; print("TORP ERROR look " .. tostring(e)) end end
TORP.inner = _G[TORP.think]
_G[TORP.think] = function(this, msg)
	if msg == nil or type(msg) ~= "table" then pcall(SetWait, this, 0.01) end
	local ok, e = pcall(TORPTick); if not ok and not TORP.err then TORP.err = true; print("TORP ERROR " .. tostring(e)) end
	if TORP.done1 or TORP.skip then if not TORP.done1 then TORP.done1 = true; for i = 1, 10 do pcall(CreateScript, "TORPProbeInit") end end return end
	TORP.done1 = true; for i = 1, 10 do pcall(CreateScript, "TORPProbeInit") end
	return TORP.inner(this, msg)
end
