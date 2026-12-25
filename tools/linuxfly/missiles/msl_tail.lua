-- ==== MSLX flight tail (test package only): BSM03 "Running the Palawan Passage" as the Perry, the orders of the owner's game of 25.12 (04:04-04:36).
-- Behind bsm_03_running_the_palawan_passage.lua; the scene's Kane is made a Perry by msl_scene.py (Type PerryUltra). A line MSLX_SCN = "orders" | "arm" | "armh" | "crew" | "deck" stands before.
--   orders  the player's own trigger (keys 5 / 6 and the left button come from msl_input.txt / the Windows steps), the target is given by the order this script
--           names in the log ("MSLX order"); the ship's crew keeps its launchers as in the game (free fire): that is part of the fault
--     S1  30 s Harpoon at Hayo Maru, 6 km off; two PT boats 2.5 km off, on both sides of the line          fire at 38, 52
--     S2  75 s Harpoon at a flying boat 4 km off; the PT boats stay                                        fire at 83
--     S3 105 s no aircraft in the game's reach; SM-1 with a PT boat as the ordered target                  fire at 113, 121
--     S4 140 s SM-1 at a flying boat behind the 391 m hill (ship -4685 -2552, 1800 m before the top)       fire at 148, 162
--     S5 185 s Harpoon at Hayo Maru, 5 km off at 0 / 60 / 120 / 180 / 270 degrees from the bow             fire at 191, 206, 221, 236, 251
--   arm     no player's trigger: a camera at the bow, the launcher fired by script at the same five bearings (pictures of the arm)
--   deck    no trigger: the fore deck round the launcher from close by, four views in peace (12-32 s) and again with two enemy boats near (40-60 s)
--   crew    no trigger, no missile group chosen: what the ship's own crew fires its SM-1 at. 20 s two enemy boats 2.5 km off and nothing in the air;
--           45 s a flying boat 4 km off beside them; 80 s the ship behind the 391 m hill, the flying boat on the other side, again at 100 and 120 s
-- Lines (print -> guest64.log on Linux, engine.log on Windows), read by msl_judge.py:
--   MSLX member <id> of <squadron id>          MSLX unit <id> <kind> <class> <name>       MSLX stage <s> t <clock>      MSLX order <s> id <id> kind <kind> bearing <deg from the bow> dist <m> name <name>
--   MSLX has <s> t <clock> id <id>             the attack target the ship has after the order (UnitGetAttackTarget)
--   MSLX hp <id> t <clock> <0..1>                 the health of the ordered target, when it changes
--   MSLX pos <shot> t x y z tgt <id> d <m> ship x y z heading <deg>        every tick of a missile in the air            MSLX ERROR ... ====
MSLX = { said = {}, seen = {}, step = 1, last = -1, dir = 0 }
MSLX_HILL = { ship = { x = -4685, z = -2552 }, plane = { x = -2423, y = 250, z = -4815 }, top = { x = -3412, z = -3825 } }
MSLX_SEA = { x = -913, z = -15680 }
MSLX_BEAR = { 0, 60, 120, 180, 270 }
if PrepareClass then pcall(PrepareClass, 985) end

function MSLXSay(s) print("MSLX " .. s) end
function MSLXTry(what, f, ...)
	local ok, e = pcall(f, ...)
	if not ok and not MSLX.said[what] then MSLX.said[what] = true; MSLXSay("ERROR " .. what .. ": " .. tostring(e)) end
	return ok and e or nil
end
function MSLXKind(u)
	if u.Type == "PLANESQUADRON" then return "plane" end
	local ok, k = pcall(luaGetType, u)
	return ok and k or "other"
end
function MSLXUnits()   -- every unit once, with the number the engine's missile lines use
	for id, u in pairs(thisTable or {}) do
		if type(u) == "table" and u.Class and u.ID and not MSLX.seen[u.ID] then
			MSLX.seen[u.ID] = true
			MSLXSay("unit " .. tostring(u.ID) .. " " .. MSLXKind(u) .. " " .. tostring(u.Class.ID) .. " " .. tostring(u.Name))
			if u.Type == "PLANESQUADRON" then   -- a missile flies at one plane of the squadron
				local ok, l = pcall(GetSquadronPlanes, u)
				for _, w in pairs(ok and type(l) == "table" and l or {}) do
					if type(w) == "table" and w.ID then MSLXSay("member " .. tostring(w.ID) .. " of " .. tostring(u.ID)) end
				end
			end
		end
	end
end
function MSLXHeading() return math.rad(GetRotation(MSLX.me).y) end
-- a place d metres off, deg from the bow (clockwise)
function MSLXAt(deg, d, y)
	local p, a = GetPosition(MSLX.me), MSLXHeading() + math.rad(deg)
	return { ["x"] = p.x + math.sin(a) * d, ["y"] = y or 0, ["z"] = p.z + math.cos(a) * d }
end
function MSLXPut(u, p, to)
	if not u or u.Dead then return end
	MSLXTry("PutTo", PutTo, u, p)
	if to then MSLXTry("Turn", EntityTurnToPosition, u, to, true) end
end
function MSLXOrder(s, u)
	if not u or u.Dead then MSLXSay("ERROR " .. s .. ": the target is not there"); return end
	local p, q = GetPosition(MSLX.me), GetPosition(u)
	local b = (math.deg(math.atan2(q.x - p.x, q.z - p.z) - MSLXHeading()) + 540) % 360 - 180
	MSLXTry("SetFireTarget", SetFireTarget, MSLX.me, u)
	MSLX.ordered = u
	MSLXSay(string.format("order %s id %s kind %s bearing %.0f dist %.0f name %s", s, tostring(u.ID), MSLXKind(u), b, math.sqrt((q.x - p.x) ^ 2 + (q.z - p.z) ^ 2), tostring(u.Name)))
	MSLX.hasAt, MSLX.hasOf = GameTime() + 2, s   -- the order goes by message: the ship has it a moment later
end
function MSLXStart()
	pcall(Blackout, false, "", 1); pcall(BlackBars, false); pcall(EnableMessages, true)
	MSLX.me = FindEntity("Kane"); MSLX.cargo = FindEntity("Hayo Maru")
	MSLX.pt = { FindEntity("Gyoraitei No. 113"), FindEntity("Gyoraitei No. 114") }
	if not MSLX.me then MSLXSay("ERROR no Kane"); return end
	MSLXSay("player " .. tostring(MSLX.me.ID) .. " class " .. tostring(MSLX.me.Class and MSLX.me.Class.ID))
	pcall(SetInvincible, MSLX.me, 0.9); pcall(SetSelectedUnit, MSLX.me); pcall(EnableInput, true)
	pcall(SetSimplifiedReconMultiplier, 1)
	-- the others hold their fire and lie still: only the shots of the Perry are looked at
	for _, u in ipairs({ MSLX.cargo, MSLX.pt[1], MSLX.pt[2] }) do pcall(NavigatorStop, u); pcall(UnitHoldFire, u); pcall(SetInvincible, u, 0.9) end
	pcall(SetInvincible, MSLX.cargo, 0.5)   -- room for the loss of more than one hit
end
function MSLXPlane()
	if not MSLX.plane or MSLX.plane.Dead then
		local ok, w = pcall(GenerateObject, "H6K Mavis")
		if ok and w then MSLX.plane = w; pcall(SetInvincible, w, 0.9) else MSLXSay("ERROR no plane: " .. tostring(w)) end
	end
	return MSLX.plane
end
function MSLXAway(u) if u and not u.Dead then MSLXPut(u, { ["x"] = 3500, ["y"] = MSLXKind(u) == "plane" and 400 or 0, ["z"] = 9000 }) end end
function MSLXBoats()   -- a boat that was sunk is made again (the mission's own hidden boat)
	for i = 1, 2 do
		if not MSLX.pt[i] or MSLX.pt[i].Dead then
			local ok, w = pcall(GenerateObject, "Gyoraitei No. 112")
			if ok and w then MSLX.pt[i] = w; pcall(NavigatorStop, w); pcall(UnitHoldFire, w); pcall(SetInvincible, w, 0.9) else MSLXSay("ERROR no boat: " .. tostring(w)) end
		end
	end
	MSLXPut(MSLX.pt[1], MSLXAt(28, 2500)); MSLXPut(MSLX.pt[2], MSLXAt(52, 2500))
end
function MSLXBearing(k)
	return function()
		MSLXPut(MSLX.cargo, MSLXAt(MSLX_BEAR[k], 5000)); MSLXOrder("S5_" .. MSLX_BEAR[k], MSLX.cargo)
	end
end
function MSLXCam()   -- the launcher from the port bow, 40 m off
	local u = MSLX.me
	EnableInput(false)
	MovCamNew_AddPosition({ ["postype"] = "camera", ["position"] = { ["parent"] = u, ["pos"] = { ["x"] = -13, ["y"] = 13, ["z"] = 53 } }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall" })
	MovCamNew_AddPosition({ ["postype"] = "target", ["position"] = { ["parent"] = u, ["pos"] = { ["x"] = 0, ["y"] = 9.5, ["z"] = 38 } }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall" })
	EnableInput(true)
end
MSLX_VIEWS = { { "port", -10, 12, 50 }, { "starboard", 11, 11, 46 }, { "ahead", 0.5, 10, 56 }, { "above", 1, 26, 40 } }
function MSLXLook(k)   -- the launcher stands at 0, 7, 37.8 on the deck at 6.0 m
	return function()
		local v = MSLX_VIEWS[k]
		EnableInput(false)
		MovCamNew_AddPosition({ ["postype"] = "camera", ["position"] = { ["parent"] = MSLX.me, ["pos"] = { ["x"] = v[2], ["y"] = v[3], ["z"] = v[4] } }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall" })
		MovCamNew_AddPosition({ ["postype"] = "target", ["position"] = { ["parent"] = MSLX.me, ["pos"] = { ["x"] = 0, ["y"] = 7, ["z"] = 38 } }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall" })
		EnableInput(true)
	end
end
-- the launcher of the SM-1 (platform 5, device 695) sent off by script: world yaw counts from +X towards -Z, the pitch is the tangent (smartweapons.lua)
function MSLXArm(k)
	return function()
		local deg = MSLX_BEAR[k]
		MSLXPut(MSLX.cargo, MSLXAt(deg, 5000))
		local plane = MSLXPlane(); MSLXPut(plane, MSLXAt(deg, 3500, 700), MSLXAt(deg, 9000, 700)); MSLXOrder("A_" .. deg, plane)
		MSLX.armAt, MSLX.armYaw = GameTime() + 3, (MSLXHeading() + math.rad(deg) - math.pi / 2 + math.pi) % (2 * math.pi) - math.pi
	end
end
MSLX_STEPS = {
	deck = {
		{ 12, "D_port", MSLXLook(1) }, { 17, "D_starboard", MSLXLook(2) }, { 22, "D_ahead", MSLXLook(3) }, { 27, "D_above", MSLXLook(4) },
		{ 32, "D_boats", function() MSLXBoats(); MSLXOrder("D", MSLX.pt[1]) end },
		{ 40, "D_port2", MSLXLook(1) }, { 45, "D_starboard2", MSLXLook(2) }, { 50, "D_ahead2", MSLXLook(3) }, { 55, "D_above2", MSLXLook(4) },
	},
	crew = {
		{ 20, "C_boats", function() MSLXBoats() end },
		{ 45, "C_air", function() MSLXBoats(); local w = MSLXPlane(); MSLXPut(w, MSLXAt(20, 4000, 400), MSLXAt(20, 9000, 400)) end },
		{ 80, "C_hill", function()
			for _, u in ipairs(MSLX.pt) do MSLXAway(u) end
			MSLXPut(MSLX.me, { ["x"] = MSLX_HILL.ship.x, ["y"] = 0, ["z"] = MSLX_HILL.ship.z }, { ["x"] = MSLX_HILL.top.x, ["y"] = 0, ["z"] = MSLX_HILL.top.z })
			MSLXHide()
		end },
		{ 100, "C_hill2", function() MSLXHide() end }, { 120, "C_hill3", function() MSLXHide() end },
	},
	orders = {
		{ 30, "S1", function() MSLXBoats(); MSLXPut(MSLX.cargo, MSLXAt(40, 6000)); MSLXOrder("S1", MSLX.cargo) end },
		{ 62, "S1b", function() MSLXBoats(); MSLXPut(MSLX.cargo, MSLXAt(40, 6000)); MSLXOrder("S1", MSLX.cargo) end },
		{ 75, "S2", function() MSLXBoats(); MSLXAway(MSLX.cargo); local w = MSLXPlane(); MSLXPut(w, MSLXAt(20, 4000, 400), MSLXAt(20, 9000, 400)); MSLXOrder("S2", w) end },
		{ 105, "S3", function() MSLXAway(MSLX.plane); MSLXBoats(); MSLXOrder("S3", MSLX.pt[1]) end },
		{ 140, "S4", function()
			for _, u in ipairs(MSLX.pt) do MSLXAway(u) end
			MSLXPut(MSLX.me, { ["x"] = MSLX_HILL.ship.x, ["y"] = 0, ["z"] = MSLX_HILL.ship.z }, { ["x"] = MSLX_HILL.top.x, ["y"] = 0, ["z"] = MSLX_HILL.top.z })
		end },
		{ 145, "S4a", function() MSLXBehind() end }, { 159, "S4b", function() MSLXBehind() end },
		{ 180, "S5", function() MSLXAway(MSLX.plane); MSLXPut(MSLX.me, { ["x"] = MSLX_SEA.x, ["y"] = 0, ["z"] = MSLX_SEA.z }) end },
		{ 189, "S5_0", MSLXBearing(1) }, { 214, "S5_60", MSLXBearing(2) }, { 239, "S5_120", MSLXBearing(3) }, { 264, "S5_180", MSLXBearing(4) }, { 289, "S5_270", MSLXBearing(5) },
	},
	arm = {
		{ 25, "A", function() for _, u in ipairs(MSLX.pt) do MSLXAway(u) end MSLXCam() end },
		{ 30, "A_0", MSLXArm(1) }, { 50, "A_60", MSLXArm(2) }, { 70, "A_120", MSLXArm(3) }, { 90, "A_180", MSLXArm(4) }, { 110, "A_270", MSLXArm(5) }, { 130, "A_rate", function() MSLXArm(1)(); MSLX.rateTo = 178 end },
	},
}
-- the Harpoon launcher (platform 4, device 676), which fires through the same arm. The trigger is the player's (msl_input_armh.txt): his crew launches none. The camera
-- of the pictures takes his keys away, so it comes 0.4 s after the press and goes again
MSLX_LONG = true   -- 40 s apart: each Harpoon reaches its target before the target is moved on; false: 25 s and the rate at the end
MSLX_STEPS.armh = { { 23, "H", function() MSLXAway(MSLX.pt[1]); MSLXAway(MSLX.pt[2]) end } }
function MSLXCamOff() MSLXTry("camera off", function() SetSelectedUnit(MSLX.me); ForceSelectUnit(); BlackBars(false); EnableInput(true) end) end
for k, at in ipairs(MSLX_LONG and { 30, 70, 110, 150, 190 } or { 30, 55, 80, 105, 130, 155 }) do
	local deg = k < 6 and MSLX_BEAR[k] or 60
	table.insert(MSLX_STEPS.armh, { at, "H_" .. deg, function() MSLXPut(MSLX.cargo, MSLXAt(deg, 5000)); MSLXOrder("H_" .. deg, MSLX.cargo) end })
	if k < 6 then
		table.insert(MSLX_STEPS.armh, { at + 4.7, "H_cam", MSLXCam }); table.insert(MSLX_STEPS.armh, { at + 25.4, "H_camoff", MSLXCamOff })
	end
end
function MSLXHide()   -- the flying boat behind the hill
	local w = MSLXPlane(); local h = MSLX_HILL
	MSLXPut(w, { ["x"] = h.plane.x, ["y"] = h.plane.y, ["z"] = h.plane.z }, { ["x"] = h.plane.x + 3000, ["y"] = h.plane.y, ["z"] = h.plane.z - 1000 })
	return w
end
function MSLXBehind() MSLXOrder("S4", MSLXHide()) end
-- the missiles in the air: the engine's list, else the guidance's own tables (SmartShots; those start 0.85 s after the launch)
function MSLXShots(t)
	local list = {}
	if Ultra and Ultra.GetMissilesInFlight then
		for _, e in ipairs(Ultra.GetMissilesInFlight()) do list["s" .. string.format("%.0f", e.ID)] = { x = e.x, y = e.y, z = e.z, tgt = e.Target } end
	else
		for k, s in pairs(SmartShots or {}) do local p = s.MslPos or s.SmPrev; if p then list[k] = { x = p.x, y = p.y, z = p.z, tgt = s.MslTarget or s.SmTargetGroup } end end
	end
	local p, h
	for k, s in pairs(list) do
		p = p or GetPosition(MSLX.me); h = h or GetRotation(MSLX.me).y
		local d, id = -1, "0"
		if s.tgt and s.tgt.ID then
			id = tostring(s.tgt.ID)
			if not s.tgt.Dead then local ok, q = pcall(GetPosition, s.tgt); if ok and q then d = math.sqrt((q.x - s.x) ^ 2 + (q.y - s.y) ^ 2 + (q.z - s.z) ^ 2) end end
		end
		MSLXSay(string.format("pos %s t %.2f %.1f %.1f %.1f tgt %s d %.0f ship %.1f %.1f %.1f heading %.1f", k, t, s.x, s.y, s.z, id, d, p.x, p.y, p.z, h))
	end
end
function MSLXTick()
	local t = GameTime()
	if t < 3 or t == MSLX.last then return end
	MSLX.last = t
	if not MSLX.me then MSLXStart(); if not MSLX.me then return end end
	MSLXUnits()
	local s = (MSLX_STEPS[MSLX_SCN] or {})[MSLX.step]
	if s and t >= s[1] then MSLX.step = MSLX.step + 1; MSLXSay(string.format("stage %s t %.1f", s[2], t)); MSLXTry("stage " .. s[2], s[3]) end
	if MSLX.armAt and t >= MSLX.armAt then
		-- three times within a second: the ship's fire control answers the first question later (missile_flight.cpp shipHasRoom); an order that runs is not given twice
		MSLX.armN = (MSLX.armN or 0) + 1
		if MSLX.armN < 3 then MSLX.armAt = t + 0.4 else MSLX.armAt, MSLX.armN = nil, 0 end
		if MSLX.rateTo then   -- the rate: the trigger again and again, the launcher takes it when it can; a flying boat that fell is made again
			MSLX.armAt = t < MSLX.rateTo and t + 0.5 or nil
			if MSLX.armGun ~= 4 and MSLX.plane and MSLX.plane.Dead then local w = MSLXPlane(); MSLXPut(w, MSLXAt(0, 3500, 700), MSLXAt(0, 9000, 700)); MSLXOrder("A_rate", w) end
		end
		local gun = GetGun(MSLX.me, MSLX.armGun or 5)
		local ok, r = pcall(GunForceFireWithAngle, gun, MSLX.armYaw, math.tan(math.rad(45)))
		if not MSLX.rateTo then MSLXSay(string.format("force t %.1f %s %s", t, tostring(ok), tostring(r))) end
	end
	if MSLX.hasAt and t >= MSLX.hasAt then
		MSLX.hasAt = nil
		local ok, h = pcall(UnitGetAttackTarget, MSLX.me)
		MSLXSay(string.format("has %s t %.1f id %s", MSLX.hasOf, t, ok and h and tostring(h.ID) or "none"))
	end
	local o = MSLX.ordered
	if o and not o.Dead then
		local ok, h = pcall(GetHpPercentage, o)
		if ok and type(h) == "number" and (MSLX.hpOf ~= o or math.abs(h - MSLX.hp) > 0.002) then MSLX.hpOf, MSLX.hp = o, h; MSLXSay(string.format("hp %s t %.2f %.3f", tostring(o.ID), t, h)) end
	end
	MSLXShots(t)
end
function MSLXRun() local ok, e = pcall(MSLXTick); if not ok and not MSLX.said[tostring(e)] then MSLX.said[tostring(e)] = true; MSLXSay("ERROR " .. tostring(e)) end end
-- the mission's own think stays off: no film, no waves, no end of the mission. smartweapons.lua's loop runs several times a second: the tick hangs there too
function lua_Think(this, msg)
	if not MSLX.wrapped and type(luaSmartTick) == "function" then
		MSLX.wrapped = true
		local inner = luaSmartTick
		luaSmartTick = function(...) MSLXRun(); return inner(...) end
	end
	MSLXRun()
end
