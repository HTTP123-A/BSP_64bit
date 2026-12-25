-- ==== KATE flight (test package only, carrier4 24.12): JM07 (prcpijn_midway.lua). Level bombers (attack_ctl kLevelClasses, own row 7EE8F0, PilotBomb) bomb level,
-- torpedo Kates launch, a Val still dives. After the intro (phase 1, at the latest clock 110 s) a US heavy cruiser per lane is put in open sea 15 km south of the
-- Kido Butai (guns off, cannot sink) and 3 planes fly at each from the south at 1200 m:
--   lane bombA B5N bombs, PilotSetTarget (the game's own order choice 7EEC50) | bombB B5N bombs, PilotBomb (script order) | jill B6N bombs | mavis H6K bombs
--   lane torp B5N torpedo, PilotSetTarget | lane val D3A bomb, PilotSetTarget (control: dives)
-- Every 2 s one line per squadron: "KAT t .. <lane> cmd <order> y .. angle .. ammo .. dist ..". The real pitch / task / release: attack_trace=1 lines
-- "ATTACK ..." in guest64.log. Judge: kate_judge.py (it reads the "KAT lane" lines). Runner: KATE.sh ====
for _, c in ipairs({ 19, 158, 162, 163, 174 }) do pcall(PrepareClass, c) end
KAT = { step = 0, last = 0, cam = 0, camAt = 0, z = 18000, alt = 1200, lanes = {
	{ key = "bombA", cls = 162, eq = 2, x = -34000, far = 6000, order = "set" },
	{ key = "bombB", cls = 162, eq = 2, x = -30500, far = 7000, order = "bomb" },
	{ key = "jill",  cls = 163, eq = 2, x = -27000, far = 7000, order = "set" },
	{ key = "mavis", cls = 174, eq = 2, x = -23500, far = 7000, order = "set" },
	{ key = "val",   cls = 158, eq = 1, x = -20000, far = 9000, order = "set" },
	{ key = "torp",  cls = 162, eq = 1, x = -16500, far = 12000, order = "set" },
} }
function KATSpawned(...)
	for _, u in ipairs(arg) do
		local n = tostring(u and u.Name)
		for _, l in ipairs(KAT.lanes) do
			if n == "KAT ship " .. l.key then
				l.ship = u
				pcall(SetInvincible, u, 0.5); pcall(AAEnable, u, false); pcall(ArtilleryEnable, u, false); pcall(SetForcedReconLevel, u, 2, PARTY_JAPANESE)
			elseif n == "KAT " .. l.key then
				l.sq = u
				pcall(SetInvincible, u, 0.6)
			end
		end
		local p = u and GetPosition(u)
		print(string.format("KAT spawned %s at %s", n, p and string.format("%.0f %.0f %.0f", p.x, p.y, p.z) or "-"))
	end
end
local function spawn(party, race, name, typ, count, eq, x, y, z)
	local m = { ["Type"] = typ, ["Name"] = name, ["Crew"] = 2, ["Race"] = race }
	if count then m["WingCount"] = count; m["Equipment"] = eq end
	local ok, e = pcall(SpawnNew, { ["party"] = party, ["groupMembers"] = { m }, ["callback"] = "KATSpawned",
		["area"] = { ["refPos"] = { ["x"] = x, ["y"] = y, ["z"] = z }, ["angleRange"] = { DEG(-5), DEG(5) }, ["lookAt"] = { ["x"] = x, ["y"] = y, ["z"] = z + 20000 } },
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 50, ["enemyHorizontal"] = 200, ["ownVertical"] = 75, ["enemyVertical"] = 150, ["formationHorizontal"] = 100 } })
	if not ok then print("KAT ERROR spawn " .. name .. ": " .. tostring(e)) end
end
function KATTick()
	local t = GameTime()
	if KAT.step == 0 then
		if t < 20 or (Mission.MissionPhase ~= 1 and t < 110) then return end
		KAT.step = 1; KAT.t0 = t
		for _, l in ipairs(KAT.lanes) do
			print(string.format("KAT lane %s class %d equipment %d x %.0f z %.0f planes 3 order %s", l.key, l.cls, l.eq, l.x, KAT.z - l.far, l.order))
			spawn(PARTY_ALLIED, USA, "KAT ship " .. l.key, 19, nil, nil, l.x, 0, KAT.z)
		end
		return
	end
	if KAT.step == 1 and t >= KAT.t0 + 4 then
		KAT.step = 2
		for _, l in ipairs(KAT.lanes) do spawn(PARTY_JAPANESE, JAPAN, "KAT " .. l.key, l.cls, 3, l.eq, l.x, KAT.alt, KAT.z - l.far) end
		return
	end
	if KAT.step == 2 and t >= KAT.t0 + 8 then
		KAT.step = 3
		for _, l in ipairs(KAT.lanes) do
			if l.sq and l.ship then
				local ok, e
				if l.order == "bomb" then ok, e = pcall(PilotBomb, l.sq, l.ship) else ok, e = pcall(PilotSetTarget, l.sq, l.ship) end
				print(string.format("KAT order %s %s: %s %s", l.key, l.order, tostring(ok), tostring(e)))
			else print("KAT ERROR lane " .. l.key .. " has no " .. (l.sq and "ship" or "squadron")) end
		end
	end
	if KAT.step < 3 then return end
	if t - KAT.last >= 2 then
		KAT.last = t
		for _, l in ipairs(KAT.lanes) do
			if l.sq and not l.sq.Dead then
				local p = GetPosition(l.sq)
				local okC, cmd = pcall(GetProperty, l.sq, "unitcommand"); local okA, am = pcall(GetProperty, l.sq, "ammoType")
				local angle = 0
				if l.p then local dx, dz = p.x - l.p.x, p.z - l.p.z; local h = math.sqrt(dx * dx + dz * dz); if h > 1 then angle = math.deg(math.atan((p.y - l.p.y) / h)) end end
				l.p = { x = p.x, y = p.y, z = p.z }
				l.ammo = okA and am or nil
				local dist = -1
				if l.ship and not l.ship.Dead then local okD, d = pcall(luaGetDistance, l.sq, l.ship); if okD and d then dist = d end end
				l.dist = dist
				print(string.format("KAT t %.1f %s cmd %s y %.0f angle %.1f ammo %s dist %.0f", t, l.key, tostring(okC and cmd), p.y, angle, tostring(am), dist))
			end
		end
	end
	if t - KAT.camAt >= 3 then   -- the camera beside one squadron: the first Kates to their release, then the Vals, then the torpedo Kates
		KAT.camAt = t; KAT.cam = KAT.cam + 1
		local pick
		for _, i in ipairs({ 1, 5, 6 }) do
			local l = KAT.lanes[i]
			if not pick and l.sq and not l.sq.Dead and not l.camDone then
				if l.ammo == 0 then l.after = (l.after or 0) + 1; if l.after > 4 then l.camDone = true end end
				pick = l
			end
		end
		if pick then pcall(luaCamOnTargetFree, pick.sq, 4, 90, 45, false, "noupdate", 1); pcall(EnableInput, true) end
	end
end
KAT_old_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(KATTick)
	if not ok and KAT.said ~= tostring(e) then KAT.said = tostring(e); print("KAT ERROR " .. tostring(e)) end
	return KAT_old_think(this, msg)
end
