-- ==== MARX flight tail (test package only): usn_1_marshall as the owner played it 25.12 05:01: he steers SaltLakeCity, weapon 6 (SAM, type 973).
-- The mission's own film and phase 1 run as they are; from phase 1 on: SaltLakeCity is selected, the Mavis planes circle in reach and cannot be lost, one
-- of them is the ordered target. At t0 + 190 he goes to Northampton. Lines "MARX ..." and the engine's own lines are read by mar_judge.py. ====
MARX = { said = {}, last = -1, nput = 0 }
function MARXSay(s) print("MARX " .. s) end
function MARXTry(what, f, ...)
	local ok, e = pcall(f, ...)
	if not ok and not MARX.said[what] then MARX.said[what] = true; MARXSay("ERROR " .. what .. ": " .. tostring(e)) end
	return ok and e or nil
end
function MARXPut(k, w, me)   -- plane k 3.5 km off, 500 m up, flying across
	local p, a = GetPosition(me), math.rad(GetRotation(me).y + 40 + k * 55)
	MARXTry("PutTo", PutTo, w, { x = p.x + math.sin(a) * (MARX.far or 3500), y = 500, z = p.z + math.cos(a) * (MARX.far or 3500) })
	MARXTry("Turn", EntityTurnToPosition, w, { x = p.x + math.sin(a + 1.2) * (MARX.far or 3500) * 1.7, y = 500, z = p.z + math.cos(a + 1.2) * (MARX.far or 3500) * 1.7 }, true)
end
function MARXTick()
	local t = GameTime()
	if t == MARX.last or not Mission or Mission.MissionPhase ~= 1 then return end
	MARX.last = t
	local me = FindEntity("SaltLakeCity"); if not me or me.Dead then return end
	if not MARX.t0 then
		if not MARX.wait then MARX.wait = t + 3 end
		if t < MARX.wait then return end
		MARX.t0 = t; luaCheckObjectives = function() end; luaPh1FadeOut = function() MARXSay("PH1 over, held") end; MARXTry("select", SetSelectedUnit, me); MARXSay(string.format("T0 %.1f ship %s class %s", t, tostring(me.ID), tostring(me.Class and me.Class.ID)))
		for _, u in pairs(Mission.BmdGroup) do pcall(SetInvincible, u, 0.9) end
		pcall(EnableInput, true)
	end
	-- rule a) (25.12): from t0 + 182 every aircraft 14 km off (the reach of the Standard is 6.5 km), first his order stands, from t0 + 197 he has none
	if not MARX.farSaid and t >= MARX.t0 + 182 then MARX.farSaid = true; MARX.far = 14000; MARX.nput = 0; MARX.farAt = t; MARXSay(string.format("FARSET %.1f", t)) end
	if MARX.farAt and not MARX.noOrder and t >= MARX.t0 + 197 then MARX.noOrder = true; MARXTry("no order", SetFireTarget, me, nil); MARXSay(string.format("NOORDER %.1f now %s", t, tostring(GetFireTarget(me)))) end
	if MARX.farAt and MARX.nfar ~= math.floor(t / 2) then MARX.nfar = math.floor(t / 2); local p, near = GetPosition(me), 1e9
		for k, w in pairs(Mission.MavisGang) do if w and not w.Dead then local q = GetPosition(w); if q then near = math.min(near, math.sqrt((q.x-p.x)^2+(q.z-p.z)^2)) end end end
		MARXSay(string.format("NEAREST %.0f at %.1f", near, t)) end
	if t >= (MARX.farAt or MARX.t0) + MARX.nput * 20 then
		MARX.nput = MARX.nput + 1
		for k = 1, 5 do local w = Mission.MavisGang[k]; if not w or w.Dead then MARX.nell = (MARX.nell or 0) % 6 + 1; Mission.MavisGang[k] = MARXTry("spawn", GenerateObject, "Nell" .. MARX.nell) or w end end
		for k, w in pairs(Mission.MavisGang) do if w and not w.Dead then pcall(SetInvincible, w, 0.9); MARXPut(k, w, me); MARX.plane = MARX.plane and not MARX.plane.Dead and MARX.plane or w end end
		if MARX.plane and not MARX.noOrder then MARXTry("SetFireTarget", SetFireTarget, me, MARX.plane); MARXSay(string.format("order t %.1f plane %s", t, tostring(MARX.plane.ID)))
		for k, w in pairs(Mission.MavisGang) do if w then local q, p = GetPosition(w), GetPosition(me); MARXSay(string.format("plane %s dead %s %.0f m off, %.0f up", tostring(w.ID), tostring(w.Dead), q and math.sqrt((q.x-p.x)^2+(q.z-p.z)^2) or -1, q and q.y or -1)) end end end
	end
	if not MARX.left and t >= MARX.t0 + 222 then
		MARX.left = true; MARX.far = nil; for k, w in pairs(Mission.MavisGang) do if w and not w.Dead then MARXPut(k, w, me) end end; local o = FindEntity("Northampton"); MARXTry("leave", SetSelectedUnit, o); MARXSay(string.format("LEFT %.1f to %s", t, tostring(o and o.ID)))
	end
end
if type(luaSmartTick) == "function" then local inner = luaSmartTick; luaSmartTick = function(...) local ok, e = pcall(MARXTick); if not ok and not MARX.said[tostring(e)] then MARX.said[tostring(e)] = true; MARXSay("ERROR " .. tostring(e)) end; return inner(...) end end
MARX.think = lua_Think
function lua_Think(this, msg) local ok, e = pcall(MARXTick); if not ok and not MARX.said[tostring(e)] then MARX.said[tostring(e)] = true; MARXSay("ERROR " .. tostring(e)) end; if not MARX.t0 then return MARX.think(this, msg) end end
