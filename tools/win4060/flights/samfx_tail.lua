-- ==== SAMFX flight (test package only): what a missile does to the plane it hits (owner 23.12, B20.11: "a SAM hit sometimes only flashes a
-- yellow fireball and the SAM, the plane and the fireball are gone"). TRN9 (Community Ships - Allied): the range's AirTargets (enemy fighters
-- circling the player's unit) get 4 planes a squadron and come back after 4 s; at mission clock 15 s one Arleigh Burke and one Ticonderoga of
-- the player's side are spawned beside the player's unit, so the automatic Standard launches (smartweapons.lua StandardAuto) have targets.
-- Every step of smartweapons.lua's loops (luaSmartTick, wrapped: several a second; the range's think runs only every 3 s), at most every 0.1 s:
-- one "SFX M" line per missile in flight (id, class, target plane, distance), one "SFX P" line per target plane that a missile is
-- near or that has lost its life (HP, height), and the events: "SFX IMPACT" (luaStandardImpact), "SFX KILL" (every Kill of a plane: the caller
-- in the Lua stack), "SFX FAIL" (SetFailure of a plane), "SFX FX" (explosion effects), "SFX HP0" (life gone, the plane still in the world),
-- "SFX DEAD" (the plane's Dead flag: cause, seconds from HP0, metres fallen), "SFX CAM" (camera put on a target). The camera sits on the
-- target plane of the missile nearest its target, 180 m away, and stays on it until 6 s after it is dead. Judge: SAMFX.sh ====
SFX = { t0 = nil, tr = {}, killed = {}, failed = {}, cam = nil, last = 0, n = { kill = 0, fail = 0, dead = 0, vanish = 0, broke = 0, fell = 0, engine = 0, impact = 0 } }
AirTargets.wing = 4
AirTargets.respawn = 4
function SFXLog(s) print("SFX " .. s) end
function SFXId(u) return tostring(u and (u.ID or u.Name)) end
function SFXIsPlane(u)
	return type(u) == "table" and not u.Shot and u.Type ~= "PLANESQUADRON" and u.Class and u.Class.ID and
		not (SmartSamProfiles and SmartSamProfiles[u.Class.ID]) and not (SmartMissile and SmartMissile[u.Class.ID])
end
function SFXWhere()
	if SFX.inside then return SFX.inside end   -- set by the wrappers of luaStandardImpact (SAM) / luaMslDownPlane (SAM, AAM)
	if not debug or not debug.traceback then return "?" end
	local tb = debug.traceback("", 3) or ""
	local w = {}
	for fn in (string.gmatch or string.gfind)(tb, "in function '?([%w_]+)'?") do if fn ~= "SFXWhere" and fn ~= "Kill" and fn ~= "pcall" and fn ~= "SetFailure" then table.insert(w, fn) end if table.getn(w) >= 3 then break end end
	return table.concat(w, "<")
end
SFX_gameKill = Kill
Kill = function(u, ...)
	if SFXIsPlane(u) and not u.Dead then
		local okP, p = pcall(GetPosition, u)
		SFX.killed[SFXId(u)] = GameTime()
		SFX.n.kill = SFX.n.kill + 1
		SFXLog(string.format("KILL t %.2f plane %s class %s type %s y %.0f by %s", GameTime(), SFXId(u), tostring(u.Class.ID), tostring(u.Type), okP and p and p.y or -1, SFXWhere()))
	end
	return SFX_gameKill(u, ...)
end
SFX_gameSetFailure = SetFailure
SetFailure = function(u, name, ...)
	if SFXIsPlane(u) then
		SFX.failed[SFXId(u)] = GameTime()
		SFX.n.fail = SFX.n.fail + 1
		SFXLog(string.format("FAIL t %.2f plane %s %s by %s", GameTime(), SFXId(u), tostring(name), SFXWhere()))
	end
	return SFX_gameSetFailure(u, name, ...)
end
SFX_gameAddDamage = AddDamage
AddDamage = function(u, v, ...)
	if SFXIsPlane(u) and SFX.tr[SFXId(u)] then SFXLog(string.format("DAMAGE t %.2f plane %s %s by %s", GameTime(), SFXId(u), tostring(v), SFXWhere())) end
	return SFX_gameAddDamage(u, v, ...)
end
SFX_gameEffect = Effect
Effect = function(name, p, ...)
	if type(name) == "string" and (string.find(name, "Explosion") or string.find(name, "Impact5Inch")) and type(p) == "table" and select("#", ...) == 0 then
		SFXLog(string.format("FX t %.2f %s at %.0f %.0f %.0f", GameTime(), name, p.x or 0, p.y or 0, p.z or 0))
	end
	return SFX_gameEffect(name, p, ...)
end
function SFXWrapImpact()   -- smartweapons.lua is loaded by the range's think (luaSmartBoot): wrap its impact once it is there
	if SFX.impactWrapped or type(luaStandardImpact) ~= "function" or SmartStepSaved then return end
	SFX.impactWrapped = true
	local inner = luaStandardImpact
	luaStandardImpact = function(u, hit, plane)
		SFX.n.impact = SFX.n.impact + 1
		local okP, q = pcall(GetPosition, plane)
		local d = okP and q and math.sqrt((q.x - hit.x) ^ 2 + (q.y - hit.y) ^ 2 + (q.z - hit.z) ^ 2) or -1
		SFXLog(string.format("IMPACT t %.2f missile %s class %s plane %s hit %.0f %.0f %.0f plane at %.0f m", GameTime(), SFXId(u), tostring(u and u.Class and u.Class.ID), SFXId(plane), hit.x, hit.y, hit.z, d))
		local was = SFX.inside
		SFX.inside = "luaStandardImpact"
		local r = { pcall(inner, u, hit, plane) }
		SFX.inside = was
		if not r[1] then error(r[2], 0) end
		return unpack(r, 2)
	end
	SFXLog("impact wrapped")
	if type(luaMslDownPlane) == "function" then   -- samfx data: the AAM (Lua luaAamStep, C++ msl_aam.h DownPlane) and the SAM give the plane its death here
		local down = luaMslDownPlane
		luaMslDownPlane = function(plane)
			local was = SFX.inside
			SFX.inside = (was and was .. "<" or "") .. "luaMslDownPlane"
			local ok, e = pcall(down, plane)
			SFX.inside = was
			if not ok then error(e, 0) end
		end
		SFXLog("luaMslDownPlane wrapped")
	end
end
function SFXPlaneById(id) return thisTable and (thisTable[id] or thisTable[tostring(id)]) end
function SFXTrackPlanes(t)
	for _, s in pairs(Mission.AirSlots or {}) do
		if s.unit and not s.unit.Dead then
			local ok, ids = pcall(GetSquadronPlanes, s.unit)
			for _, id in pairs(ok and ids or {}) do
				local p = SFXPlaneById(id)
				if p and not SFX.tr[tostring(id)] and not p.Dead then SFX.tr[tostring(id)] = { p = p, born = t, cls = p.Class and p.Class.ID } end
			end
		end
	end
end
function SFXMissiles(t)
	local list = {}
	for _, u in pairs(thisTable or {}) do
		if type(u) == "table" and u.SmBorn and u.SmTargetID and not u.Dead and not u.SmKilled and not u.SmSpentSince then table.insert(list, u) end
	end
	for _, u in pairs(SmartShots or {}) do
		if type(u) == "table" and u.SmBorn and u.SmTargetID and not u.Dead and not u.SmSpentSince then table.insert(list, u) end
	end
	local best, bestD
	for _, u in ipairs(list) do
		local okM, mp
		if Ultra and Ultra.ShotPosition and tonumber(u.ID) and tonumber(u.ID) >= 1e7 then
			local okS, x, y, z = pcall(Ultra.ShotPosition, tonumber(u.ID))
			okM, mp = okS and x ~= nil, okS and x and { x = x, y = y, z = z }
		else
			okM, mp = pcall(GetPosition, u)
		end
		local tp = u.SmTargetPlane
		local d = -1
		if okM and mp and tp and not tp.Dead and not SFX.killed[tostring(u.SmTargetID)] and not SFX.failed[tostring(u.SmTargetID)] then
			local okT, q = pcall(GetPosition, tp)
			if okT and q then d = math.sqrt((q.x - mp.x) ^ 2 + (q.y - mp.y) ^ 2 + (q.z - mp.z) ^ 2) end
			local tr = SFX.tr[tostring(u.SmTargetID)]
			if tr and d >= 0 and d < 800 then tr.near = t end
			if d >= 0 and (not bestD or d < bestD) then best, bestD = u, d end
		end
		SFXLog(string.format("M t %.2f missile %s class %s plane %s dist %.0f y %.0f", t, SFXId(u), tostring(u.Class and u.Class.ID or (u.Shot and "shot")), tostring(u.SmTargetID), d, okM and mp and mp.y or -1))
	end
	return best, bestD
end
function SFXCamOn(plane, why, t)
	SFX.cam = { p = plane, id = SFXId(plane), untilT = t + 14 }
	pcall(luaCamOnTargetFree, plane, 180, 90, 8, false, "noupdate", 0.3)
	pcall(EnableInput, true)
	SFXLog(string.format("CAM t %.2f plane %s (%s)", t, SFXId(plane), why))
end
function SFXTick()
	local t = GameTime()
	if t < 15 then return end
	if SFX.t0 and SFX.lastStep and t - SFX.lastStep < 0.1 then return end
	SFX.lastStep = t
	SFXWrapImpact()
	if not SFX.t0 then
		SFX.t0 = t
		local pu = Mission.PlayerUnit or GetSelectedUnit()
		local okP, c = pcall(GetPosition, pu)
		if not okP or not c then SFXLog("no player unit"); SFX.t0 = nil; return end
		SFXLog(string.format("start player %s class %s at %.0f %.0f", tostring(pu and pu.Name), tostring(pu and pu.Class and pu.Class.ID), c.x, c.z))
		for k, cls in ipairs({ 969, 978 }) do
			local ok, e = pcall(SpawnNew, {
				["party"] = PARTY_ALLIED,
				["groupMembers"] = { { ["Type"] = cls, ["Name"] = "SFX SAM " .. k, ["Crew"] = 1, ["Race"] = USA } },
				["area"] = { ["refPos"] = { ["x"] = c.x + (k == 1 and 450 or -450), ["y"] = 0, ["z"] = c.z + 250 }, ["angleRange"] = { 0, DEG(10) } },
				["callback"] = "SFXShipSpawned",
				["excludeRadiusOverride"] = { ["ownHorizontal"] = 120, ["enemyHorizontal"] = 120, ["ownVertical"] = 120, ["enemyVertical"] = 120, ["formationHorizontal"] = 100 },
			})
			SFXLog("spawn SAM ship " .. cls .. ": " .. tostring(ok) .. " " .. tostring(e))
		end
		return
	end
	SFXTrackPlanes(t)
	local best, bestD = SFXMissiles(t)
	for id, tr in pairs(SFX.tr) do
		if tr.gone and not tr.flagAt and tr.p.Dead then   -- the Dead field only (a table field): the plane is out of the game, not alive and unseen
			tr.flagAt = t
			SFXLog(string.format("DEADFLAG t %.2f plane %s %.2f s after the script", t, id, t - tr.deadAt))
		end
		if not tr.deadAt then
			local p = tr.p
			if p.Dead or ((SFX.killed[id] or SFX.failed[id]) and not tr.gone) then
				if not p.Dead then tr.gone = true; SFXLog(string.format("GONE t %.2f plane %s: a script ended it, not read any more", t, id)) end
				tr.deadAt = t
				SFX.n.dead = SFX.n.dead + 1
				local k, f = SFX.killed[id], SFX.failed[id]
				local cause = k and "script Kill" or (f and "script SetFailure" or "engine (life)")
				local fell = tr.zeroY and tr.y and (tr.zeroY - tr.y) or 0
				local kind
				if k and not tr.zeroAt and not f then kind = "VANISH"; SFX.n.vanish = SFX.n.vanish + 1
				elseif tr.zeroAt and t - tr.zeroAt > 1.0 then kind = "FELL"; SFX.n.fell = SFX.n.fell + 1
				else kind = "BROKE"; SFX.n.broke = SFX.n.broke + 1 end
				if not k and not f then SFX.n.engine = SFX.n.engine + 1 end
				SFXLog(string.format("DEAD t %.2f plane %s class %s %s cause %s hp0 %s s before, fell %.0f m, last y %.0f", t, id, tostring(tr.cls), kind, cause,
					tr.zeroAt and string.format("%.1f", t - tr.zeroAt) or "-", fell, tr.y or -1))
				if SFX.cam and SFX.cam.id == id then SFX.cam.untilT = t + 6 end
			else
				local okP, q = pcall(GetPosition, p)
				local okH, hp = pcall(GetHpPercentage, p)
				if okP and q then tr.y = q.y end
				if okH and hp and hp <= 0 and not tr.zeroAt then
					tr.zeroAt, tr.zeroY = t, tr.y
					SFXLog(string.format("HP0 t %.2f plane %s y %.0f", t, id, tr.y or -1))
				end
				if tr.zeroAt or (tr.near and t - tr.near < 1.5) then
					SFXLog(string.format("P t %.2f plane %s hp %.2f y %.0f", t, id, okH and hp or -1, tr.y or -1))
				end
			end
		end
	end
	if not SFX.cam or t >= SFX.cam.untilT then
		if best and bestD and bestD < 2500 and not best.SmTargetPlane.Dead then SFXCamOn(best.SmTargetPlane, "missile " .. SFXId(best) .. " at " .. math.floor(bestD) .. " m", t) end
	end
	if t - SFX.last >= 20 then
		SFX.last = t
		local n = SFX.n
		SFXLog(string.format("SUM t %.0f kills %d failures %d impacts %d dead %d: vanish %d broke %d fell %d (engine %d)", t, n.kill, n.fail, n.impact, n.dead, n.vanish, n.broke, n.fell, n.engine))
	end
end
function SFXShipSpawned(u)
	SFXLog("SAM ship spawned " .. tostring(u and u.Name) .. " class " .. tostring(u and u.Class and u.Class.ID))
	if u then pcall(SetInvincible, u, 0.5) end
end
SFX_old_think = luaUSN_SeaTraining_think
function luaUSN_SeaTraining_think(this, msg)
	if not SFX.tickWrapped and type(luaSmartTick) == "function" then   -- the range's think runs every 3 s; smartweapons.lua's loops several times a second
		SFX.tickWrapped = true
		local inner = luaSmartTick
		luaSmartTick = function(...)
			local ok, e = pcall(SFXTick)
			if not ok then print("SFX ERROR " .. tostring(e)) end
			return inner(...)
		end
	end
	local ok, e = pcall(SFXTick)
	if not ok then print("SFX ERROR " .. tostring(e)) end
	return SFX_old_think(this, msg)
end
