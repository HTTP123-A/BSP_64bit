-- ==== MSLVIS flight tail (test package only): every missile type from its launchers, watched by a camera whose place is known, so that a judge can say
-- whether the missile is seen. Behind bsm_03_running_the_palawan_passage.lua (open sea south of Palawan). A line MSLVIS_SCN = "each" | "eight" | "twenty" |
-- "probe" stands before it, and optionally MSLVIS_HOUR = 0 .. 24 (how far units see; the light stays that of the scene), MSLVIS_ONLY = "harpoon,kh55" (those jobs of `each` only).
--   each    the types one after another: camera beside the launcher (stage A), 60 .. 450 m behind the missile (B), then from the ship until the end (C)
--   eight   8 launches in one second from ships and planes            twenty  20 launches at once          (camera at the ship, C)
--   probe   which way of firing works for which plane (PlaneForceRelease, SquadronForceRelease, GunForceFire, GunForceFireWithAngle), pictures not looked at
-- Lines (guest64.log), read by mslvis_judge.py and mslvis_pix.py; t = GameTime, the clock of the picture names:
--   MSLVIS clock <GameTime at the first tick>
--   MSLVIS job <key> t <s> launcher <kind> class <id> slot <n> want <vehicle class>     MSLVIS fire <key> t <s> way <how> <ok>     MSLVIS over <key> t <s> seen <n>
--   MSLVIS new <shot> vehicle <class> job <key> t <s>                                  a missile seen for the first time
--   MSLVIS pos <shot> t <s> x y z                                                      each tick, for every missile in the air
--   MSLVIS gone <shot> t <s>
--   MSLVIS cam t <s> <x y z> rot <x y z> zoom <z> stage <A|B|C|->                      the camera in force at the tick, before the script moves it
--   MSLVIS ERROR ... ====
MSLVIS = { said = {}, last = -1, shots = {}, units = {}, job = 0, n = 0, queue = {}, queueAt = 0 }
MSLVIS_BACK = { 60, 120, 200, 300, 450 }   -- metres behind the missile in stage B
MSLVIS_SEA = { x = -913, z = -15600 }   -- the border: x +-5000, z +-17500; own ships beyond it are taken out of the game at once
-- key, launcher, unit class, slot (ship) or load (plane), wanted vehicle class of the missile, target, party
MSLVIS_JOBS = {
	{ "harpoon", "ship", 969, 4, 970, "ship" }, { "tomahawk", "ship", 969, 6, 972, "ship" }, { "standard", "ship", 969, 5, 973, "plane" },
	{ "p1000", "ship", 977, 4, 980, "ship" }, { "s300f", "ship", 977, 5, 997, "plane" }, { "yj18", "ship", 979, 4, 981, "ship" }, { "p700", "ship", 982, 5, 983, "ship" },
	{ "agm109", "plane", 1024, 7, 1000, "ship" }, { "kh55", "plane", 1028, 5, 1001, "ship" }, { "agm109low85", "plane", 1030, 5, 1013, "ship" }, { "agm109low58", "plane", 1006, 5, 1014, "ship" },
	{ "aim9", "plane", 1027, 1, 1010, "plane" }, { "aim120", "plane", 1027, 6, 1029, "plane" }, { "aim54", "plane", 1025, 1, 1026, "plane" },
	{ "kalibr", "sub", 987, 0, 994, "ship" }, { "granat", "sub", 986, 0, 995, "ship" }, { "p700sub", "sub", 974, 0, 983, "ship" },
	{ "lsmr", "ship", 12, 10, 0, "ship" }, { "hvar", "plane", 1952, 1, 0, "ship" }, { "tinytim", "plane", 16, 1, 0, "ship" },
	{ "r33", "plane", 1028, 1, 1011, "plane" },   -- last: its hit on the Mavis stops the game in 3 of 4 flights (game::observers::tellEach, 25.12), old and new program
}
MSLVIS_ENTITY = { [994] = true, [995] = true, [983] = true, [1026] = true, [970] = true, [972] = true, [973] = true, [980] = true, [981] = true, [997] = true, [1000] = true, [1001] = true,
	[1010] = true, [1011] = true, [1013] = true, [1014] = true, [1015] = true, [1029] = true }   -- a missile that is still a plane of the game, not a shot
if PrepareClass then
	for id in pairs(MSLVIS_ENTITY) do pcall(PrepareClass, id) end
	local done = {}
	for _, j in ipairs(MSLVIS_JOBS) do if not done[j[3]] then done[j[3]] = true; pcall(PrepareClass, j[3]) end end
end

function MSLVISSay(s) print("MSLVIS " .. s) end
function MSLVISTry(what, f, ...)
	local r = { pcall(f, ...) }
	if not r[1] and not MSLVIS.said[what] then MSLVIS.said[what] = true; MSLVISSay("ERROR " .. what .. ": " .. tostring(r[2])) end
	return r[1], r[2]
end
function MSLVISPut(u, p, to)
	if not u or u.Dead then return end
	MSLVISTry("PutTo", PutTo, u, p)
	if to then MSLVISTry("Turn", EntityTurnToPosition, u, to, true) end
end
-- ---- units
function luaMSLVISUp(unit)
	local u = FindEntity(unit) or unit
	local name = type(u) == "table" and tostring(u.Name) or tostring(unit)
	local _, _, key = string.find(name, "MV_(%w+)")
	if not key then return end
	MSLVIS.units[key] = u
	pcall(SetInvincible, u, 0.9); pcall(UnitHoldFire, u)
	if luaGetType(u) ~= "plane" then pcall(NavigatorStop, u) end
	MSLVISSay("unit " .. key .. " id " .. tostring(u.ID) .. " class " .. tostring(u.Class and u.Class.ID) .. " type " .. tostring(u.Type))
end
function MSLVISSpawn(key, class, party, x, y, z, to, load)
	local m = { ["Type"] = class, ["Name"] = "MV_" .. key, ["Crew"] = 1, ["Race"] = party == PARTY_JAPANESE and Japan or USA }
	if load then m.WingCount = 1; m.Equipment = load end
	local ok, e = pcall(SpawnNew, {
		["party"] = party, ["groupMembers"] = { m },
		["area"] = { ["refPos"] = { ["x"] = x, ["y"] = y, ["z"] = z }, ["angleRange"] = { 0, DEG(360) }, ["lookAt"] = { ["x"] = to.x, ["y"] = y, ["z"] = to.z } },
		["callback"] = "luaMSLVISUp",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 10, ["enemyHorizontal"] = 10, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 10 },
	})
	if not ok then MSLVISSay("ERROR spawn " .. key .. ": " .. tostring(e)) end
end
-- ---- the missiles in the air: the shots of the engine's list, and the missiles that are still planes
function MSLVISList()
	local list = {}
	if Ultra and Ultra.GetMissilesInFlight then
		for _, e in ipairs(Ultra.GetMissilesInFlight()) do list["s" .. string.format("%.0f", e.ID)] = { x = e.x, y = e.y, z = e.z, v = e.Class.ID } end
	end
	for _, u in pairs(thisTable or {}) do
		if type(u) == "table" and not u.Shot and u.ID and u.Class and MSLVIS_ENTITY[u.Class.ID] and not u.Dead and u.Type ~= "PLANESQUADRON" then
			local ok, p = pcall(GetPosition, u)
			if ok and p then list["e" .. tostring(u.ID)] = { x = p.x, y = p.y, z = p.z, v = u.Class.ID } end
		end
	end
	return list
end
function MSLVISWatch(t)
	local list = MSLVISList()
	for id, s in pairs(list) do
		local o = MSLVIS.shots[id]
		if not o then
			o = { born = t, v = s.v, job = MSLVIS.job }
			MSLVIS.shots[id] = o; MSLVIS.n = MSLVIS.n + 1
			MSLVISSay(string.format("new %s vehicle %d job %s t %.2f", id, s.v, MSLVIS.key or "-", t))
		end
		if o.x and t > o.t then local d = t - o.t; o.vx, o.vy, o.vz = (s.x - o.x) / d, (s.y - o.y) / d, (s.z - o.z) / d end
		o.x, o.y, o.z, o.t = s.x, s.y, s.z, t
		MSLVISSay(string.format("pos %s t %.2f %.1f %.1f %.1f", id, t, s.x, s.y, s.z))
	end
	for id, o in pairs(MSLVIS.shots) do
		if not o.gone and not list[id] then o.gone = t; MSLVISSay(string.format("gone %s t %.2f", id, t)) end
	end
end
-- ---- the camera
function MSLVISCam(p, q)   -- stands in p and looks at q (world places), at once
	EnableInput(false)
	MovCamNew_AddPosition({ ["postype"] = "camera", ["position"] = { ["pos"] = { ["x"] = p.x, ["y"] = p.y, ["z"] = p.z } }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepnone", ["smoothtime"] = 0 })
	MovCamNew_AddPosition({ ["postype"] = "target", ["position"] = { ["pos"] = { ["x"] = q.x, ["y"] = q.y, ["z"] = q.z } }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepnone", ["smoothtime"] = 0 })
	MSLVIS.at, MSLVIS.to = p, q
	EnableInput(true)
end
function MSLVISCamLine(t)
	local ok, c = pcall(GetCameraState)
	if ok and c and c.Position then
		local r = c.Rotation or {}
		MSLVISSay(string.format("cam t %.2f %.2f %.2f %.2f rot %.3f %.3f %.3f zoom %.4f stage %s", t, c.Position.x, c.Position.y, c.Position.z, r.x or -1, r.y or -1, r.z or -1, c.Zoom or -1, MSLVIS.stage or "-"))
	else MSLVISTry("GetCameraState", GetCameraState) end
end
function MSLVISOff(p, q, s)   -- degrees between the camera's axis and the place s
	local ax, ay, az, bx, by, bz = q.x - p.x, q.y - p.y, q.z - p.z, s.x - p.x, s.y - p.y, s.z - p.z
	local l = math.sqrt(ax * ax + ay * ay + az * az) * math.sqrt(bx * bx + by * by + bz * bz)
	return l > 0 and math.deg(math.acos(math.max(-1, math.min(1, (ax * bx + ay * by + az * bz) / l)))) or 0
end
function MSLVISMine()   -- the missile the camera follows: the first one of this job that is of the wanted kind
	local J = MSLVIS.J
	if J.mine and J.mine.gone and J.mine.gone - J.mine.born < 2 and (J.tries or 0) < 8 and J.kind == "plane" then J.mine = nil; J.seen = nil; J.fireAt = MSLVIS.last + 1 end   -- burst at once, without a target: once more
	if J.mine then return not J.mine.gone and J.mine or nil end
	local best
	for _, o in pairs(MSLVIS.shots) do if not o.gone and o.job == MSLVIS.job and o.v == J.want and (not best or o.born < best.born) then best = o end end
	J.mine = best
	return best
end
function MSLVISFollow(t)
	local J = MSLVIS.J; if not J then return end
	local o = MSLVISMine()
	local u = MSLVIS.units[J.key]
	local plane = J.kind == "plane"
	if not o then   -- before the launch: beside the launcher; a plane is accompanied
		if plane and u and not u.Dead and not J.over then
			local ok, p = pcall(GetPosition, u)
			if ok and p then
				if J.pp and t > J.pt then J.vx, J.vz = (p.x - J.pp.x) / (t - J.pt), (p.z - J.pp.z) / (t - J.pt) end
				J.pp, J.pt = p, t
				MSLVIS.stage = "A"
				MSLVISCam({ x = p.x + J.sx * 45, y = p.y + 6, z = p.z + J.sz * 45 }, { x = p.x + J.fx * 8, y = p.y, z = p.z + J.fz * 8 })
			end
		end
		return
	end
	local age = t - o.born
	local s = { x = o.x, y = o.y, z = o.z }
	if o.vx then s = { x = o.x + o.vx * 0.12, y = o.y + o.vy * 0.12, z = o.z + o.vz * 0.12 } end   -- where it is in the middle of the time until the next tick
	if age < (plane and 1.6 or 3.0) or not o.vx then   -- A: beside the launcher
		MSLVIS.stage = "A"
		if plane then MSLVISCam({ x = s.x + J.sx * 60 + J.fx * 25, y = s.y + 8, z = s.z + J.sz * 60 + J.fz * 25 }, s)
		elseif MSLVISOff(MSLVIS.at, MSLVIS.to, s) > 14 then MSLVISCam(MSLVIS.at, s) end
	elseif age < (plane and 1.6 or 3.0) + (J.short and 3 or 5) then   -- B: behind it, one second at each distance: from where on is the model no longer drawn?
		MSLVIS.stage = "B"
		local back = MSLVIS_BACK[math.floor(age - (plane and 1.6 or 3.0)) + 1] or 450
		local v = math.max(1, math.sqrt(o.vx * o.vx + o.vy * o.vy + o.vz * o.vz))
		MSLVISCam({ x = o.x - o.vx / v * back, y = math.max(6, o.y - o.vy / v * back + back * 0.18), z = o.z - o.vz / v * back }, { x = o.x + o.vx / v * 60, y = o.y + o.vy / v * 60, z = o.z + o.vz / v * 60 })
	else   -- C: from the launch place; turned only when the missile leaves the middle of the picture, so that most pictures have a camera at rest
		if MSLVIS.stage ~= "C" then
			MSLVIS.stage = "C"
			J.eye = plane and { x = J.x0, y = J.y0 + 20, z = J.z0 } or { x = (J.ax or MSLVIS_SEA.x) + J.sx * 60, y = 38, z = (J.az or MSLVIS_SEA.z) + J.sz * 60 }
			MSLVISCam(J.eye, s)
		elseif MSLVISOff(MSLVIS.at, MSLVIS.to, s) > 5 then MSLVISCam(J.eye, s) end
	end
end
-- ---- the jobs
function MSLVISTargets(kind, x, z, fx, fz)
	local d = kind == "plane" and 4500 or 7500
	local tx, tz = x + fx * d, z + fz * d
	if kind == "plane" then
		if not MSLVIS.mavis or MSLVIS.mavis.Dead then
			local ok, w = pcall(GenerateObject, "H6K Mavis")
			if ok and w then MSLVIS.mavis = w; pcall(SetInvincible, w, 0.9) else MSLVISSay("ERROR no target plane " .. tostring(w)) end
		end
		MSLVISPut(MSLVIS.mavis, { ["x"] = tx, ["y"] = 700, ["z"] = tz }, { ["x"] = tx + fx * 9000, ["y"] = 700, ["z"] = tz + fz * 9000 })
		return MSLVIS.mavis
	end
	MSLVISPut(MSLVIS.cargo, { ["x"] = tx, ["y"] = 0, ["z"] = tz })
	if MSLVIS.mavis and not MSLVIS.mavis.Dead then MSLVISPut(MSLVIS.mavis, { ["x"] = 6000, ["y"] = 500, ["z"] = 11000 }) end
	return MSLVIS.cargo
end
-- A ship's first forced shot of an anti-ship missile only ASKS for room among the targets (gun_fire.h shipHolds, missile_flight.cpp shipHasRoom);
-- the answer comes a step later and holds for 0.5 s: the shot is ordered again every 0.3 s until the missile is there
MSLVIS.press = {}
function MSLVISCount(slot, class)   -- the missiles seen so far of the kind this launcher fires
	local want, n = 0, 0
	for _, j in ipairs(MSLVIS_JOBS) do if j[2] == "ship" and j[3] == class and j[4] == slot then want = j[5] end end
	for _, o in pairs(MSLVIS.shots) do if o.v == want then n = n + 1 end end
	return n
end
function MSLVISPress(t)
	for key, p in pairs(MSLVIS.press) do
		if t > p.last or MSLVISCount(p.slot, p.class) > p.n then MSLVIS.press[key] = nil
		elseif t >= p.at then p.at = t + 0.3; pcall(GunForceFireWithAngle, p.gun, p.turn, p.up) end
	end
end
function MSLVISPlaneOf(u) return u and u.Type == "PLANESQUADRON" and GetSquadronPlane(u, 0) or u end
-- fires once; the way that works for a kind of launcher was found with the scenario probe
function MSLVISFire(key, kind, class, slot, u, target, way)
	if not u or u.Dead then MSLVISSay("ERROR " .. key .. ": no launcher"); return end
	local ok, r
	if kind == "ship" then
		pcall(SetFireTarget, u, target)
		local p, q = GetPosition(u), GetPosition(target)
		local yaw = math.atan2(q.x - p.x, q.z - p.z)
		local gun = GetGun(u, slot)
		local n = MSLVIS.J and MSLVIS.J.tries or 1
		if not MSLVIS.said["guns" .. class] then   -- the launchers of this class, once
			MSLVIS.said["guns" .. class] = true
			local s = ""
			for i = 1, 40 do local ok1, g = pcall(GetGun, u, i); if ok1 and g then s = s .. " " .. i .. ":" .. tostring(g.Class and g.Class.ID or g.ID) end end
			MSLVISSay("guns of " .. class .. s)
		end
		-- the angles as the scripts' own salvos give them (luaSmartAutoShot): tubes abeam, cells 0, 0; the rockets of the LSM(R) at the target
		local tube = SmartAuto.tubes and SmartAuto.tubes[class] and SmartAuto.tubes[class][slot]
		local turn, up = 0, 0
		if tube then turn, up = (math.rad(GetRotation(u).y) + math.pi) % (2 * math.pi) - math.pi, math.tan(math.rad(tube)) end
		if class == 12 then turn, up = (yaw - math.pi / 2 + math.pi) % (2 * math.pi) - math.pi, 0.6 end
		if n == 2 then way = "GunForceFire"; ok, r = pcall(GunForceFire, gun)
		else
			if n == 3 then pcall(UnitFreeFire, u) end
			way = string.format("GunForceFireWithAngle_%.2f_%.2f%s", turn, up, n == 3 and "_free" or ""); ok, r = pcall(GunForceFireWithAngle, gun, turn, up)
			MSLVIS.press[key] = { gun = gun, turn = turn, up = up, at = GameTime() + 0.3, last = GameTime() + 4, n = MSLVISCount(slot, class), slot = slot, class = class }
		end
	elseif kind == "sub" then
		way = "luaSubSpawnMissile"
		u.SubMag = u.SubMag or SmartSub[class].magazine
		u.SmartQueue = { target }; u.SmartQueueUntil = GameTime() + 20
		ok, r = pcall(luaSubSpawnMissile, u, SmartSub[class])
	else
		if way == "PlaneForceRelease" then ok, r = pcall(PlaneForceRelease, MSLVISPlaneOf(u))
		elseif way == "GunForceFire" then ok, r = pcall(function() return GunForceFire(GetGun(MSLVISPlaneOf(u), 50)) end)
		elseif way == "GunForceFireWithAngle" then ok, r = pcall(function() return GunForceFireWithAngle(GetGun(MSLVISPlaneOf(u), 50), 0, 0) end)
		else way = "SquadronForceRelease"; ok, r = pcall(SquadronForceRelease, u) end
	end
	MSLVISSay(string.format("fire %s t %.2f way %s %s %s", key, GameTime(), way, tostring(ok), tostring(r)))
end
function MSLVISPlaces(k)   -- the launch direction of job k: east and west in turn, a little north or south, so that old smoke is not in the way
	local deg = ({ 90, 270, 110, 250, 75, 285 })[(k - 1) % 6 + 1]
	local a = math.rad(deg)
	return math.sin(a), math.cos(a)
end
function MSLVISOnly(key) return not MSLVIS_ONLY or string.find("," .. MSLVIS_ONLY .. ",", "," .. key .. ",", 1, true) end
function MSLVISStart(t)
	pcall(Blackout, false, "", 1); pcall(BlackBars, false); pcall(EnableMessages, true)
	SmartAuto.enabled = false   -- only this script fires; the SAMs of a ship stay silent by UnitHoldFire (luaSmartHoldFire)
	MSLVIS.me = FindEntity("Kane"); MSLVIS.cargo = FindEntity("Hayo Maru")
	if not MSLVIS.me or not MSLVIS.cargo then MSLVISSay("ERROR no Kane or no Hayo Maru"); return end
	pcall(SetInvincible, MSLVIS.me, 0.9); pcall(SetInvincible, MSLVIS.cargo, 0.9); pcall(SetSelectedUnit, MSLVIS.me)
	pcall(NavigatorStop, MSLVIS.cargo); pcall(UnitHoldFire, MSLVIS.cargo); pcall(UnitHoldFire, MSLVIS.me); pcall(NavigatorStop, MSLVIS.me)
	pcall(SetSimplifiedReconMultiplier, 1)
	MSLVISTry("reload", SetDeviceReloadTimeMul, 0.02)   -- a new ship's cruise missile launchers begin with their 120 s of loading
	MSLVISPut(MSLVIS.me, { ["x"] = MSLVIS_SEA.x + 500, ["y"] = 0, ["z"] = MSLVIS_SEA.z - 1400 })
	if MSLVIS_HOUR then MSLVISTry("SetDayTime", SetDayTime, MSLVIS_HOUR) end
	local okD, h = pcall(GetDayTime); MSLVISSay(string.format("clock %.2f hour %s", t, tostring(okD and h)))
	MSLVIS.first = t; MSLVIS.nextAt = t + 18
end
function MSLVISJob(t)   -- each: one job after another
	local J = MSLVIS.J
	if J then
		local u = MSLVIS.units[J.key]
		if not J.fired then   -- a unit comes some seconds after its order
			if u and not J.fireAt then J.fireAt = t + 3; if J.target and J.kind == "plane" then MSLVISTry("PilotSetTarget", PilotSetTarget, u, J.target) end end
			if not J.fireAt and t > J.born + 20 then J.fireAt = t end
		end
		if J.kind ~= "plane" and J.fireAt and not J.eyeSet and t > J.fireAt - 1 then   -- beside the launcher, where the ship really lies
			J.eyeSet = true
			local ok, p = pcall(GetPosition, u)
			if ok and p then
				local okG, g = pcall(function() return GetPosition(GetGun(u, J.slot)) end)
				if okG and type(g) == "table" and g.x and math.abs(g.x - p.x) + math.abs(g.z - p.z) < 200 then p = g end
				J.ax, J.az = p.x, p.z
				MSLVISCam({ x = p.x + J.sx * 110, y = 28, z = p.z + J.sz * 110 }, { x = p.x, y = 36, z = p.z })
			end
		end
		if J.fireAt and t >= J.fireAt and (J.tries or 0) < (J.kind == "plane" and 8 or 3) and not J.mine and not J.over then
			J.fired = J.fired or t; J.last = t; J.tries = (J.tries or 0) + 1; J.fireAt = t + (J.kind == "plane" and 1.5 or 5)   -- once more when nothing of the wanted kind left
			if J.kind == "plane" then
				pcall(PilotSetTarget, u, J.target); pcall(SetFireTarget, u, J.target); pcall(SetFireTarget, MSLVISPlaneOf(u), J.target)
				local ok, p = pcall(GetPosition, u); if ok and p then J.x0, J.y0, J.z0 = p.x, p.y, p.z end
			end
			MSLVISFire(J.key, J.kind, J.class, J.slot, u, J.target, J.way)
		end
		local o = MSLVISMine()
		if o then J.seen = true end
		if (J.fired and t > (J.seen and J.fired + 48 or J.last + 7)) or (J.seen and not o) then
			if not J.over then
				J.over = t; MSLVISSay(string.format("over %s t %.2f seen %s", J.key, t, tostring(J.seen or false)))
				for id, s in pairs(MSLVIS.shots) do if not s.gone and Ultra and Ultra.ShotKill and string.sub(id, 1, 1) == "s" then pcall(Ultra.ShotKill, tonumber(string.sub(id, 2))) end end
				if J.kind == "plane" then MSLVISPut(u, { ["x"] = 9000, ["y"] = 900, ["z"] = 11000 }); pcall(Kill, u)   -- a bomber let go goes on releasing
				else MSLVISPut(u, { ["x"] = 0, ["y"] = 0, ["z"] = -26000 }) end   -- beyond the border: out of the game without a wreck
			elseif t > J.over + 1.5 then MSLVIS.J = nil end
		end
		return
	end
	if t < MSLVIS.nextAt then return end
	repeat MSLVIS.job = MSLVIS.job + 1; J = MSLVIS_JOBS[MSLVIS.job] until not J or MSLVISOnly(J[1])
	if not J then if not MSLVIS.done then MSLVIS.done = true; MSLVISSay(string.format("done t %.2f missiles %d", t, MSLVIS.n)) end; MSLVIS.job = 99; return end
	local fx, fz = MSLVISPlaces(MSLVIS.job)
	J = { key = J[1], kind = J[2], class = J[3], slot = J[4], want = J[5], born = t, fx = fx, fz = fz, sx = fx > 0 and fz or -fz, sz = -math.abs(fx), short = J[6] == "plane" and J[2] == "plane" }
	MSLVIS.J, MSLVIS.key = J, J.key
	MSLVISSay(string.format("job %s t %.2f launcher %s class %d slot %d want %d", J.key, t, J.kind, J.class, J.slot, J.want))
	local S = MSLVIS_SEA
	J.target = MSLVISTargets(MSLVIS_JOBS[MSLVIS.job][6], S.x, S.z, fx, fz)
	if J.kind == "plane" then
		MSLVISSpawn(J.key, J.class, PARTY_ALLIED, S.x - fx * 700, 700, S.z - fz * 700, { x = S.x + fx * 9000, z = S.z + fz * 9000 }, J.slot)
	else
		MSLVISSpawn(J.key, J.class, PARTY_ALLIED, S.x, J.kind == "sub" and -3 or 0, S.z, { x = S.x + fx * 9000, z = S.z + fz * 9000 })
		MSLVIS.stage = "A"
		MSLVISCam({ x = S.x + J.sx * 170 - fx * 20, y = 30, z = S.z + J.sz * 170 - fz * 20 }, { x = S.x + fx * 25, y = 45, z = S.z + fz * 25 })
	end
end
-- ---- probe: every plane, every way
MSLVIS_WAYS = { "PlaneForceRelease", "SquadronForceRelease", "GunForceFire", "GunForceFireWithAngle" }
function MSLVISProbe(t)
	local P = MSLVIS.P
	if not P then
		P = { list = {}, i = 0 }; MSLVIS.P = P
		for _, j in ipairs(MSLVIS_JOBS) do if j[2] == "plane" then table.insert(P.list, j) end end
	end
	if P.step and P.step <= 4 then
		if not MSLVIS.units[P.key] and t < P.born + 15 then P.at = t + 2.5; MSLVIS.nextAt = t + 14; return end
		if t >= P.at then
			local j = P.list[P.i]; MSLVIS.key = j[1] .. "_" .. MSLVIS_WAYS[P.step]
			if P.step == 1 then pcall(PilotSetTarget, MSLVIS.units[P.key], P.target) end
			MSLVISFire(MSLVIS.key, "plane", j[3], j[4], MSLVIS.units[P.key], P.target, MSLVIS_WAYS[P.step]); P.step = P.step + 1; P.at = t + 2.5
		end
		return
	end
	if t < MSLVIS.nextAt then return end
	P.i = P.i + 1; local j = P.list[P.i]; if not j then return end
	local fx, fz = MSLVISPlaces(P.i); local S = MSLVIS_SEA
	P.key = "p" .. P.i; P.target = MSLVISTargets(j[6], S.x, S.z, fx, fz)
	MSLVISSpawn(P.key, j[3], PARTY_ALLIED, S.x, 700, S.z, { x = S.x + fx * 9000, z = S.z + fz * 9000 }, j[4])
	P.born = t; P.step, P.at = 1, t + 3; MSLVIS.nextAt = t + 13
end
-- ---- eight / twenty: many at once, all to the east, the camera 700 m behind the ships
MSLVIS_MANY = {   -- ships: key, class, metres to the side; its launchers (slot, wanted vehicle)
	ships = { { "m1", 969, -500, { { 4, 970 }, { 6, 972 } } }, { "m2", 977, -170, { { 4, 980 } } }, { "m3", 979, 170, { { 4, 981 } } }, { "m4", 982, 500, { { 5, 983 } } } },
	planes = { { "n1", 1024, -330, 7, 1000 }, { "n2", 1028, 0, 5, 1001 }, { "n3", 1027, 330, 6, 1029 } },
}
function MSLVISMany(t)
	local M = MSLVIS.M
	local S = MSLVIS_SEA
	if not M then
		M = { fireAt = t + 25, planesAt = t + 17, fired = 0, last = {} }; MSLVIS.M = M
		for i, s in ipairs(MSLVIS_MANY.ships) do table.insert(MSLVIS.queue, { s[1], s[2], PARTY_ALLIED, S.x, 0, S.z + s[3], { x = S.x + 9000, z = S.z + s[3] } }) end
	end
	if not M.cam and t > 10 then M.cam = true; MSLVIS.stage = "C"; MSLVISCam({ x = S.x - 700, y = 60, z = S.z }, { x = S.x + 700, y = 130, z = S.z }) end
	if M.planesAt and t >= M.planesAt then
		M.planesAt = nil; M.target = MSLVISTargets("ship", S.x, S.z, 1, 0)
		-- a ship holds what its target does not need (salvo plan), so the 20 come from the planes: a B-1B lets 8 go
		if MSLVIS_SCN == "twenty" then for i, z in ipairs({ -900, -650, 650, 900 }) do table.insert(MSLVIS_MANY.planes, { "b" .. i, 1030, z, 5, 1013 }) end end
		for _, s in ipairs(MSLVIS_MANY.planes) do MSLVISSpawn(s[1], s[2], PARTY_ALLIED, S.x - 900, 350, S.z + s[3], { x = S.x + 9000, z = S.z + s[3] }, s[4]) end
	end
	if t < M.fireAt then return end
	local want = MSLVIS_SCN == "twenty" and 20 or 8
	if not M.ordered then
		M.ordered = true
		for _, s in ipairs(MSLVIS_MANY.planes) do
			local u = MSLVIS.units[s[1]]; if u then pcall(PilotSetTarget, u, M.target); MSLVISFire("agm", "plane", s[2], s[4], u, M.target) end
		end
	end
	if want > 8 and MSLVIS.n < want + 4 and t < M.fireAt + 25 and t > (M.again or 0) then
		M.again = t + 1
		for _, s in ipairs(MSLVIS_MANY.planes) do local u = MSLVIS.units[s[1]]; if u and not u.Dead then pcall(SquadronForceRelease, u) end end
	end
	if MSLVIS.n < want and t < M.fireAt + 25 then
		for _, s in ipairs(MSLVIS_MANY.ships) do
			for _, g in ipairs(s[4]) do
				local k = s[1] .. "_" .. g[1]
				if MSLVIS.n < want and (not M.last[k] or t > M.last[k] + 1.6) and not (want == 8 and M.last[k]) then M.last[k] = t; MSLVISFire(k, "ship", s[2], g[1], MSLVIS.units[s[1]], M.target) end
			end
		end
	end
	if not M.done and t > M.fireAt + 3 then
		local n = 0
		for _, o in pairs(MSLVIS.shots) do if not o.gone then n = n + 1 end end
		if n > (M.most or 0) then M.most = n; MSLVISSay(string.format("air %d t %.2f", n, t)) end
		if n == 0 or t > M.fireAt + 45 then M.done = true; MSLVISSay(string.format("done t %.2f missiles %d", t, MSLVIS.n)) end
	end
end
function MSLVISTick()
	local t = GameTime()
	if t < 3 or t == MSLVIS.last then return end
	MSLVIS.last = t
	if not MSLVIS.first then if not SmartAuto then return end; MSLVISStart(t); return end
	if MSLVIS.queue[1] and t >= MSLVIS.queueAt then MSLVIS.queueAt = t + 0.9; MSLVISSpawn(unpack(table.remove(MSLVIS.queue, 1))) end   -- the engine makes one group after the other
	if t > 12 and not MSLVIS.told then
		MSLVIS.told = true
		local ok, sel = pcall(GetSelectedUnit)
		MSLVISSay("loops " .. tostring(SmartScripts and table.getn(SmartScripts)) .. " selected " .. tostring(ok and sel and sel.Name) .. " listener " .. tostring(IsListenerActive("input", "SmartInputListener")))
	end
	if MSLVIS.done or (MSLVIS.M and MSLVIS.M.done) then return end   -- GetCameraState at the end of the mission reads a camera that is gone (guest fault in script::getCameraState)
	MSLVISCamLine(t)
	MSLVISWatch(t)
	MSLVISPress(t)
	if MSLVIS_SCN == "probe" then MSLVISProbe(t) elseif MSLVIS_SCN == "each" then MSLVISJob(t); MSLVISFollow(t) else MSLVISMany(t) end
end
function MSLVISRun() local ok, e = pcall(MSLVISTick); if not ok and not MSLVIS.said[tostring(e)] then MSLVIS.said[tostring(e)] = true; MSLVISSay("ERROR " .. tostring(e)) end end
-- the mission's own think stays off: no film, no waves, no end. smartweapons.lua's loops run up to every 0.05 s when keys have been pressed at different
-- moments (mslvis_input.txt does that): the tick hangs there
function lua_Think(this, msg)
	if not MSLVIS.wrapped and type(luaSmartTick) == "function" then
		MSLVIS.wrapped = true
		local inner = luaSmartTick
		luaSmartTick = function(...) MSLVISRun(); return inner(...) end
	end
	MSLVISRun()
end
