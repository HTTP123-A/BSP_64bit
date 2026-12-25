-- ==== SAMFX_AAM flight (test package only, after msl_plane_tail.lua): does an air-to-air missile kill leave a wreck? (SAMFX 23.12)
-- BSM01 + the MSL_PLANE F-15 (AIM-9 + AIM-120C). From mission clock 30 s a flight of 3 Japanese bombers is put 1.6-2.4 km ahead of the F-15
-- at its height, again whenever all are down; the steps of SAMFX_AAM.sh select the AAM (6) and fire (click) every few seconds.
-- Lines (engine.log): "SFXA KILL|FAIL t .. plane .. class .. by <luaAamStep|luaMslDownPlane|...>" for every Kill / SetFailure on a plane,
-- "SFXA DEAD t .. plane .. BROKE|VANISH" when a target is gone (BROKE = SetFailure first: the plane's own death), "SFXA SUM ..." every 20 s.
SFXA = { tr = {}, n = { kill = 0, fail = 0, aam = 0, broke = 0, vanish = 0 }, wave = 0, last = 0, lastWave = -100 }
function SFXAWhere()
	if SFXA.inside then return SFXA.inside end
	if not debug or not debug.traceback then return "?" end
	local tb = debug.traceback("", 3) or ""
	for fn in string.gmatch(tb, "function '([%w_]+)'") do
		if fn ~= "SFXAWhere" and fn ~= "pcall" and fn ~= "Kill" and fn ~= "SetFailure" then return fn end
	end
	return "?"
end
function SFXAPlane(u) return type(u) == "table" and u.Class and (u.Type == "FIGHTER" or u.Type == "BOMBER" or u.Type == "TORPEDOBOMBER" or u.Type == "DIVEBOMBER" or u.Type == "PLANE" or u.Type == "SEAPLANE" or SFXA.tr[tostring(u.ID)]) end
SFXA_Kill = Kill
function Kill(u, ...)
	if SFXAPlane(u) then
		local by = SFXAWhere(); SFXA.n.kill = SFXA.n.kill + 1
		if string.find(by, "Aam") or string.find(by, "luaMslDownPlane") then SFXA.n.aam = SFXA.n.aam + 1 end
		print(string.format("SFXA KILL t %.2f plane %s class %s type %s by %s", GameTime(), tostring(u.ID), tostring(u.Class.ID), tostring(u.Type), by))
		local r = SFXA.tr[tostring(u.ID)]; if r and not r.how then r.how = "Kill" end
	end
	return SFXA_Kill(u, ...)
end
SFXA_SetFailure = SetFailure
function SetFailure(u, kind, ...)
	if SFXAPlane(u) then
		local by = SFXAWhere(); SFXA.n.fail = SFXA.n.fail + 1
		if string.find(by, "Aam") or string.find(by, "luaMslDownPlane") then SFXA.n.aam = SFXA.n.aam + 1 end
		print(string.format("SFXA FAIL t %.2f plane %s class %s %s by %s", GameTime(), tostring(u.ID), tostring(u.Class.ID), tostring(kind), by))
		local r = SFXA.tr[tostring(u.ID)]; if r and not r.how then r.how = "SetFailure" end
	end
	return SFXA_SetFailure(u, kind, ...)
end
function SFXAWrap()
	if SFXA.wrapped or type(luaMslDownPlane) ~= "function" then return end
	SFXA.wrapped = true
	local down = luaMslDownPlane
	luaMslDownPlane = function(plane)
		local was = SFXA.inside; SFXA.inside = "luaMslDownPlane"
		local ok, e = pcall(down, plane); SFXA.inside = was
		if not ok then error(e, 0) end
	end
	print("SFXA luaMslDownPlane wrapped")
end
function luaSFXASpawned(u)
	if type(u) ~= "table" then return end
	local list = u.Type == "PLANESQUADRON" and GetSquadronPlanes and ({ pcall(GetSquadronPlanes, u) })[2] or { u }
	for _, p in pairs(type(list) == "table" and list or { u }) do
		if type(p) == "table" and p.ID then SFXA.tr[tostring(p.ID)] = { u = p, born = GameTime() } end
	end
	print("SFXA targets spawned " .. tostring(u.Name) .. " type " .. tostring(u.Type))
end
function SFXATick()
	local t = GameTime()
	SFXAWrap()
	local F = MSLP and MSLP.plane
	if not F or F.Dead then return end
	local okQ, q = pcall(GetPosition, F)
	if t < 30 then SFXA.prev = okQ and q or nil return end
	local alive = 0
	for id, r in pairs(SFXA.tr) do
		if not r.gone then
			if r.u.Dead or r.how then
				r.gone = true
				local kind = r.how == "SetFailure" and "BROKE" or (r.how == "Kill" and "VANISH" or "OTHER")
				if kind == "BROKE" then SFXA.n.broke = SFXA.n.broke + 1 elseif kind == "VANISH" then SFXA.n.vanish = SFXA.n.vanish + 1 end
				print(string.format("SFXA DEAD t %.2f plane %s %s (%s)", t, id, kind, tostring(r.how or "engine")))
			else
				alive = alive + 1
			end
		end
	end
	if alive == 0 and t - SFXA.lastWave > 8 then
		SFXA.lastWave = t; SFXA.wave = SFXA.wave + 1
		local okP, p = pcall(GetPosition, F)
		if okP and p and SFXA.prev then
			local fx, fz = p.x - SFXA.prev.x, p.z - SFXA.prev.z   -- the F-15's course: where it went since the last tick
			local l = math.sqrt(fx * fx + fz * fz)
			if l > 1 then fx, fz = fx / l, fz / l else fx, fz = 0, 1 end
			local d = 1600 + 200 * math.mod(SFXA.wave, 4)
			local ok, e = pcall(SpawnNew, {
				["party"] = PARTY_JAPANESE,
				["groupMembers"] = { { ["Type"] = 150, ["Name"] = "SFXA target " .. SFXA.wave, ["Crew"] = 1, ["Race"] = Japan, ["WingCount"] = 3 } },
				["area"] = { ["refPos"] = { ["x"] = p.x + fx * d, ["y"] = p.y, ["z"] = p.z + fz * d }, ["angleRange"] = { 0, DEG(5) } },
				["callback"] = "luaSFXASpawned",
			})
			print(string.format("SFXA wave %d at %.0f m ahead (%.0f %.0f %.0f): %s %s", SFXA.wave, d, p.x + fx * d, p.y, p.z + fz * d, tostring(ok), tostring(e)))
		end
	end
	if okQ and q and (not SFXA.prevT or t - SFXA.prevT >= 0.5) then SFXA.prev, SFXA.prevT = q, t end
	if t - SFXA.last >= 20 then
		SFXA.last = t
		local n = SFXA.n
		print(string.format("SFXA SUM t %.0f kills %d failures %d by-aam %d broke %d vanish %d waves %d", t, n.kill, n.fail, n.aam, n.broke, n.vanish, SFXA.wave))
	end
end
SFXA_old_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(SFXATick)
	if not ok then print("SFXA ERROR " .. tostring(e)) end
	return SFXA_old_think(this, msg)
end
