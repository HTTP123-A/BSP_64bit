-- ==== GA flight tail (test package only): BSM03, five ships side by side (ga_scene.py), each with a cargo ship and a flying boat that go round it, one bearing
-- after the other, so that every gun is asked for every bearing. The crews fire by themselves (the player steers Kane, far off). A line GA_CAM = "<name>" | nil before.
-- Lines read by ga_judge.py: "GA ship <id> class <class> <name>"; the rounds are the engine's own lines (attack_trace=1). ====
GA = { said = {}, last = -1, k = 0, names = { "Perry", "Fletcher", "Iowa", "Baltimore", "Yamato" }, u = {} }
GA_HIGH = { 40, 100, 250, 60, 500 }
if PrepareClass then for _, c in ipairs({ 985, 23, 15, 295, 255 }) do pcall(PrepareClass, c) end end
function GASay(s) print("GA " .. s) end
function GATry(what, f, ...)
	local ok, e = pcall(f, ...)
	if not ok and not GA.said[what] then GA.said[what] = true; GASay("ERROR " .. what .. ": " .. tostring(e)) end
	return ok and e or nil
end
function GAAt(me, deg, d, y)
	local p, a = GetPosition(me), math.rad(GetRotation(me).y + deg)
	return { ["x"] = p.x + math.sin(a) * d, ["y"] = y or 0, ["z"] = p.z + math.cos(a) * d }
end
function GAStart()
	pcall(Blackout, false, "", 1); pcall(BlackBars, false); pcall(EnableMessages, true)
	local kane = FindEntity("Kane"); if kane then pcall(SetInvincible, kane, 0.9); pcall(SetSelectedUnit, kane); pcall(UnitHoldFire, kane) end
	for _, n in ipairs(GA.names) do
		local me, c = FindEntity("GA " .. n), FindEntity("GT " .. n)
		if me then
			GA.u[n] = { me = me, cargo = c }
			pcall(SetInvincible, me, 0.9); pcall(NavigatorStop, me); GATry("free", UnitFreeFire, me)
			if c then pcall(NavigatorStop, c); pcall(UnitHoldFire, c); pcall(SetInvincible, c, 0.9) end
			GASay(string.format("ship %s class %s %s", tostring(me.ID), tostring(me.Class and me.Class.ID), n))
		else GASay("ERROR no ship " .. n) end
	end
	local v = VehicleClass and VehicleClass[985]; v = v and v.Platforms and v.Platforms[1] and v.Platforms[1].Windows   -- which table the game has loaded
	GASay("windows of the Perry's gun: " .. tostring(type(v) == "table" and #v or v))
	pcall(SetSimplifiedReconMultiplier, 1); pcall(EnableInput, true)
	GA.on = true
end
function GAStep(k)   -- the cargo ship clockwise, the flying boat on the other side
	for i, n in ipairs(GA.names) do local s = GA.u[n]; if s and not s.me.Dead then
		local b = (k * 15 + i * 30) % 360
		if s.cargo and not s.cargo.Dead then
			local p = GAAt(s.me, b, 950); GATry("PutTo", PutTo, s.cargo, p); pcall(NavigatorStop, s.cargo); GATry("target", SetFireTarget, s.me, s.cargo)
		end
		if not s.plane or s.plane.Dead then s.plane = GATry("spawn", GenerateObject, "GP " .. n); if s.plane then pcall(SetInvincible, s.plane, 0.9) end end
		if s.plane then
			local y = GA_HIGH[k % 5 + 1]
			GATry("PutTo", PutTo, s.plane, GAAt(s.me, b + 170, 750, y)); GATry("Turn", EntityTurnToPosition, s.plane, GAAt(s.me, b + 250, 1200, y), true)
		end
	end end
	GASay(string.format("step %d t %.1f", k, GameTime()))
end
function GACam()
	local s = GA_CAM and GA.u[GA_CAM]; if not s then return end
	EnableInput(false)
	MovCamNew_AddPosition({ ["postype"] = "camera", ["position"] = { ["parent"] = s.me, ["pos"] = GA_CAMPOS }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall" })
	MovCamNew_AddPosition({ ["postype"] = "target", ["position"] = { ["parent"] = s.me, ["pos"] = GA_CAMTO }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall" })
	EnableInput(true)
end
function GATick()
	local t = GameTime()
	if t < 3 or t == GA.last then return end
	GA.last = t
	if not GA.on then GAStart(); return end
	if t >= 12 + GA.k * 10 then GAStep(GA.k); if GA.k == 0 then GATry("cam", GACam) end; GA.k = GA.k + 1 end
end
function GARun() local ok, e = pcall(GATick); if not ok and not GA.said[tostring(e)] then GA.said[tostring(e)] = true; GASay("ERROR " .. tostring(e)) end end
-- the mission's own think stays off: no film, no waves, no end of the mission
function lua_Think(this, msg) GARun() end
