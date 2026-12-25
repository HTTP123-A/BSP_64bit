-- ==== CREW flight tail (test package only): the men on deck and at the guns ([crew], own/ships/crew_places.h). Behind IJN04 (ijn_4_java.lua).
-- A line CREW_SCN = "peace|alarm|sink|cost" stands before this file. The ships stand in the scene (crew_scene.py: SpawnNew from luaInit ended in a guest
-- fault, and later than the mission load a class gets no crew): five US ships and five IJN ships 14 km apart, holding fire. Errors: CREW ERROR.
--   peace  close cameras along the decks of all ships
--   alarm  at 40 s an IJN destroyer 4.5 km off and torpedo planes come at the US ships; at 100 s they are taken away (stand-down)
--   sink   enemies near; 32 s: every second gun of Northampton and Atlanta is destroyed; 95 .. 125 s: Atlanta is held bow up, stern under water; killed at 145 s
--   cost   20 destroyers in one view at battle stations, the camera stands still ====
CREW = { u = {}, cam = 0, camAt = -99, said = {}, step = 0 }
CREW_US = { { 23, "Fletcher" }, { 19, "Northampton" }, { 253, "North Carolina" }, { 256, "Essex" }, { 17, "Atlanta" } }
CREW_JP = { { 276, "Kagero" }, { 69, "Takao" }, { 254, "Nagato" }, { 257, "Zuikaku" }, { 70, "Kuma" } }
CREW_DECK = { [23] = 4, [276] = 4, [19] = 6, [69] = 6, [17] = 5, [70] = 5, [253] = 8, [254] = 8, [256] = 16, [257] = 14 }
CREW_HALF = { [23] = 45, [276] = 45, [19] = 70, [69] = 75, [17] = 65, [70] = 60, [253] = 85, [254] = 85, [256] = 95, [257] = 95 }
for _, l in ipairs({ CREW_US, CREW_JP }) do for _, c in ipairs(l) do PrepareClass(c[1]) end end
PrepareClass(25)   -- Clemson

function CREWSay(s) print("CREW " .. s) end
function CREWStart()
	pcall(Blackout, false, "", 1); pcall(BlackBars, false); pcall(SetWeather, "Clear"); pcall(SetDayTime, 10)
	local function take(ent, key)
		local u = FindEntity(ent); if not u then CREWSay("ERROR no ship " .. ent); return end
		CREW.u[key] = u; CREW.n = (CREW.n or 0) + 1; pcall(UnitHoldFire, u); pcall(NavigatorStop, u)
		if CREW_SCN == "cost" or CREW_SCN == "peace" then pcall(SetInvincible, u, true) end
		if CREW_SCN == "cost" then      -- all straight on in formation: the same picture in every run (SetShipSpeed makes the ships vanish)
			pcall(NavigatorSetAvoidShipCollision, u, false)
			pcall(NavigatorMoveToPos, u, { ["x"] = GetPosition(u).x, ["y"] = 0, ["z"] = GetPosition(u).z + 9000 })
		end
		local p = GetPosition(u); CREWSay(string.format("ship %s class %s at %.0f %.0f %.0f", key, tostring(u.Class and u.Class.ID), p.x, p.y, p.z))
	end
	if CREW_SCN == "cost" then for i = 1, 20 do take("CrewC" .. i, "C" .. i) end; return end
	for i, c in ipairs(CREW_US) do take("CrewUS" .. i, "US " .. c[2]) end
	for i, c in ipairs(CREW_JP) do take("CrewJP" .. i, "JP " .. c[2]) end
end
-- camera and target in the frame of the ship: x to starboard, y up, z ahead
function CREWView(u, c, g, what)
	if not u or u.Dead == nil then return end
	EnableInput(false)
	MovCamNew_AddPosition({ ["postype"] = "camera", ["position"] = { ["parent"] = u, ["pos"] = { ["x"] = c[1], ["y"] = c[2], ["z"] = c[3] } }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall" })
	MovCamNew_AddPosition({ ["postype"] = "target", ["position"] = { ["parent"] = u, ["pos"] = { ["x"] = g[1], ["y"] = g[2], ["z"] = g[3] } }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall" })
	EnableInput(true)
	CREWSay(string.format("cam t %.1f %s %s", GameTime(), tostring(u.Name), what))
end
function CREWDeck(u, part, side)
	local id = u.Class and u.Class.ID or 23; local h = CREW_DECK[id] or 6; local l = (CREW_HALF[id] or 60) * ({ 0.55, 0.05, -0.5 })[part]
	CREWView(u, { side * (h * 1.2 + 24), h + 11, l - 16 }, { 0, h + 1, l + 4 }, "part " .. part .. " side " .. side)
end
function CREWOnce(key) if CREW.said[key] then return false end CREW.said[key] = true; return true end
function CREWCycle(list, every, t)
	if t - CREW.camAt < every then return end
	CREW.camAt = t
	local n = CREW.cam; CREW.cam = n + 1
	local u = CREW.u[list[math.floor(n / 3) % #list + 1]]
	if u and not u.Dead then CREWDeck(u, n % 3 + 1, math.floor(n / 3 / #list) % 2 == 0 and 1 or -1) end
end
function CREWNames(pre, l) local o = {}; for _, c in ipairs(l) do o[#o + 1] = pre .. " " .. c[2] end; return o end
function CREWTick()
	local t = GameTime()
	if t < 3 then return end
	if CREWOnce("start") then CREWStart(); CREWSay("ships " .. tostring(CREW.n)) end
	if CREW_SCN == "cost" then
		if CREWOnce("cam") then CREWView(CREW.u["C3"], { 40, 100, -210 }, { 0, 0, 130 }, "all 20") end
		if t >= 50 and CREWOnce("where") then for _, i in ipairs({ 1, 5, 16, 20 }) do local p = GetPosition(CREW.u["C" .. i]); if p then CREWSay(string.format("C%d at %.0f %.0f", i, p.x, p.z)) end end end
		return
	end
	local us, jp = CREWNames("US", CREW_US), CREWNames("JP", CREW_JP)
	if CREW_SCN == "peace" then
		local all = {}; for i = 1, #us do all[#all + 1] = us[i]; all[#all + 1] = jp[i] end
		CREWCycle(all, 5, t); return
	end
	if CREW_SCN == "alarm" then
		local dd = CREW.u["JP Kagero"]
		if t >= 40 and dd and CREWOnce("foe") then
			local ok, e = pcall(PutRelTo, dd, CREW.u["US Northampton"], { ["x"] = 4500, ["y"] = 0, ["z"] = 500 }); CREWSay("alarm t " .. t .. " " .. tostring(ok) .. tostring(e or ""))
			for _, n in ipairs(us) do pcall(UnitFreeAttack, CREW.u[n]) end
			local p = GetPosition(CREW.u["US Northampton"])
			-- the torpedo planes of the mission's own scene (SpawnNew gave no planes here)
			for i, n in ipairs({ "JillSpawn1", "JillSpawn2", "JillSpawn3" }) do
				local w = FindEntity(n); local how = "found"
				if not w then local okg, g = pcall(GenerateObject, n); w = okg and g or nil; how = "made" end
				if w then
					local ok1 = pcall(PutTo, w, { ["x"] = p.x - 300 + 300 * i, ["y"] = 350, ["z"] = p.z + 3500 }); pcall(EntityTurnToPosition, w, { ["x"] = p.x, ["y"] = 350, ["z"] = p.z }, true)
					local ok2 = pcall(PilotSetTarget, w, CREW.u[us[i + 1]]); CREWSay("plane " .. n .. " " .. how .. " " .. tostring(ok1) .. " " .. tostring(ok2)); CREW.val = CREW.val or w
				else CREWSay("ERROR no plane " .. n) end
			end
		end
		if CREW.val and not CREW.val.Dead and t - (CREW.valSaid or 0) >= 6 then
			CREW.valSaid = t; local p, q = GetPosition(CREW.val), GetPosition(CREW.u["US North Carolina"])
			if p and q then CREWSay(string.format("planes t %.0f %.0f m off, %.0f m high, hp %.2f", t, math.sqrt((p.x - q.x) ^ 2 + (p.z - q.z) ^ 2), p.y, GetHpPercentage(CREW.val) or -1)) end
		end
		if CREW.val and CREW.val.Dead and CREWOnce("valdead") then CREWSay("planes dead t " .. t) end
		if t >= 100 and CREWOnce("away") then
			if CREW.val and not CREW.val.Dead then pcall(Kill, CREW.val, true) end
			if dd and not dd.Dead then local ok, e = pcall(PutRelTo, dd, CREW.u["JP Takao"], { ["x"] = -400, ["y"] = 0, ["z"] = 0 }); CREWSay("away t " .. t .. " " .. tostring(ok) .. tostring(e or "")) end
			for _, n in ipairs(us) do pcall(UnitHoldFire, CREW.u[n]) end
		end
		-- 38 .. 62 s: one view of Fletcher and Northampton (the men run); else round the US ships
		if t >= 36 and t < 62 then if CREWOnce("run") then CREWDeck(CREW.u["US Northampton"], 2, 1) end else CREWCycle(us, 5, t) end
		return
	end
	if CREW_SCN == "sink" then
		local v, n = CREW.u["US Atlanta"], CREW.u["US Northampton"]
		if t >= 12 and CREWOnce("foe") then          -- two enemies that hold their fire: battle stations
			for i, f in ipairs({ CREW.u["JP Nagato"], CREW.u["JP Takao"] }) do pcall(PutRelTo, f, v, { ["x"] = 4000 + 500 * i, ["y"] = 0, ["z"] = 300 }) end
		end
		if t >= 32 and CREWOnce("guns") then         -- every second gun of both is destroyed (by shells it was a matter of luck: none in two flights of five)
			for _, u in ipairs({ n, v }) do
				local c = 0
				for i = 1, 40, 2 do
					local ok, gun = pcall(GetGun, u, i)
					if ok and gun and pcall(AddDamage, gun, 1000000) then pcall(RepairEnable, gun, false); c = c + 1 end
				end
				CREWSay("guns destroyed on " .. tostring(u.Name) .. ": " .. c)
			end
		end
		-- a dead ship is no ship of [crew] any more and flooding (AddWaterLoad) does not list a live one: so she is turned bow up, stern under water, while she lives
		if t >= 95 and t < 125 and not v.Dead then
			local p = GetPosition(v); local ok, e = pcall(EntityTurnToPosition, v, { ["x"] = p.x, ["y"] = p.y + 900, ["z"] = p.z + 300 }, true)
			CREWSay(string.format("tilt t %.0f %s y %.1f", t, tostring(ok) .. tostring(e or ""), p.y))
		end
		if v.Dead and CREWOnce("dead") then CREWSay("dead t " .. t) end
		if t >= 145 and not v.Dead and CREWOnce("kill") then pcall(SetInvincible, v, false); pcall(AddDamage, v, 10 * (v.Class.HP or 100000)); CREWSay("kill t " .. t) end
		if t < 90 then CREWCycle({ "US Northampton", "US Atlanta" }, 3, t)
		elseif t - CREW.camAt >= 12 then CREW.camAt = t; CREWView(v, { -45, 32, -50 }, { 0, 6, 5 }, "sinking") end
		return
	end
end
-- the mission's own think stays off: no intro film (letter box, film scratches), no waves, no end of the mission
function lua_Think(this, msg)
	local ok, e = pcall(CREWTick); if not ok and CREWOnce("err" .. tostring(e)) then print("CREW ERROR " .. tostring(e)) end
end
