-- ==== FLAPS flight (test runs only; flaps_fly.sh appends it to a carrier mission's own script): every phase of a carrier plane's flaps and
-- dive brakes in one flight, the camera 13..16 m from the plane.
--   deck    : FL.deck[1..n] leave the deck of FL.cv by LaunchAirBaseSlot(cv, slot) WITHOUT its third argument: with "true" the squadron starts in the
--             air at 1700 m (that is why CP_ARR_C4 had no deck take-off). Camera behind the lead plane: ready, roll
--   lift    : it has left the deck (take-off flaps); cruise: 20 s later (gear up, flaps in)
--   dive k  : FL.dive[k] is spawned 1500 m high, 3 km from its own target ship (spawned 4 km beside the carrier), old style (steep) bombing (new = true: the bombing of the missions)
--   level k : the same plane after its pull-out: panels closed again
--   late    : the deck plane again, more than 75 s after its take-off, in level flight: flaps must be in (a plane with fixed wheels too)
--   land    : the deck squadrons come back, camera on the lead plane of the first, then of the second (gear that folds + fixed gear): approach, wheels, on deck
-- Unit names must not hold "flap": the model's root node carries them (the package before ng2_flaps took it for a part).
-- Lines: "FLAPS t <clock> phase <p> unit <name> class <id> y <m> dy <m/s> dist <m from the carrier> tgt <m from the target>" every second.
FL = %CONFIG%
FL.st = "wait"; FL.sq = {}; FL.n = 0; FL.log = 0
local FLPre = luaPrecacheUnits
function luaPrecacheUnits()
	for _, c in ipairs(FL.classes) do PrepareClass(c) end
	FLPre()
end
function FLSay(s) print("FLAPS t " .. string.format("%.1f", GameTime()) .. " " .. s) end
function FLUnit(u)
	if type(u) == "table" then return u end
	if u == nil then return nil end
	local ok, f = pcall(function() return thisTable[tostring(u)] end)
	if ok and type(f) == "table" then return f end
	return nil
end
function FLLead(sq)                                             -- the first living plane of a squadron
	if not sq or sq.Dead then return nil end
	local ok, ps = pcall(GetSquadronPlanes, sq)
	if not ok or type(ps) ~= "table" then return nil end
	for _, p in pairs(ps) do
		local u = FLUnit(p)
		if u and not u.Dead then return u end
	end
end
function FLCam(u, c)
	EnableInput(false)
	MovCamNew_AddPosition({ ["postype"] = "cameraandtarget", ["position"] = { ["parent"] = u, ["polar"] = { c[1], c[2], c[3] } },
		["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepy", ["smoothtime"] = 0 })
end
FL.cams = {
	deck  = { { 13, 3, 180 }, { 12, 6, 215 } },
	lift  = { { 13, -4, 180 }, { 13, -8, 205 }, { 13, 0, 95 } },
	cruise = { { 13, -4, 180 }, { 13, -14, 200 } },
	dive  = { { 13, 5, 92 }, { 13, 30, 175 }, { 13, -25, 200 } },
	level = { { 13, -14, 200 }, { 13, 5, 92 }, { 13, 20, 175 } },
	late  = { { 13, -4, 180 }, { 13, -14, 200 }, { 13, 3, 95 } },
	land  = { { 13, -4, 180 }, { 13, -12, 205 }, { 13, 3, 95 } },
}
function FLPlace(k)                                             -- a place on the free side of the carrier, 4 km out, turned by k * 40 degrees
	local p = GetPosition(FL.carrier); local a = math.rad((FL.side or 90) + k * 40)
	return { x = p.x + 4000 * math.sin(a), y = 0, z = p.z + 4000 * math.cos(a) }, a
end
function FLSpawnTarget(k)
	local p, a = FLPlace(k)
	FL.k = k; FL.target = nil
	local ok, e = pcall(SpawnNew, { ["party"] = FL.foe, ["groupMembers"] = { { ["Type"] = FL.dive[k].ship, ["Name"] = "Aim ship " .. k, ["Crew"] = 0, ["Race"] = FL.dive[k].shipRace } },
		["area"] = { ["refPos"] = p, ["angleRange"] = { DEG(0), DEG(0) }, ["lookAt"] = { x = p.x + 5000, y = 0, z = p.z } }, ["callback"] = "luaFLTarget",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 100, ["enemyHorizontal"] = 100, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 100 } })
	FLSay("target asked " .. k .. " " .. tostring(ok) .. " " .. tostring(e))
end
function luaFLTarget(u)
	u = FLUnit(u); if not u then return end
	FL.target = u; pcall(SetInvincible, u, 0.6); pcall(NavigatorStop, u); FLSay("target there " .. tostring(u.Name))
	local d = FL.dive[FL.k]; local p, a = GetPosition(u), select(2, FLPlace(FL.k))
	local from = { x = p.x + 3000 * math.sin(a), y = 1500, z = p.z + 3000 * math.cos(a) }
	local ok, e = pcall(SpawnNew, { ["party"] = FL.own, ["groupMembers"] = { { ["Type"] = d.cls, ["Name"] = "Bomber " .. FL.k, ["Crew"] = d.crew or 3, ["Race"] = d.race, ["WingCount"] = 3, ["Equipment"] = 1 } },
		["area"] = { ["refPos"] = from, ["angleRange"] = { DEG(0), DEG(0) }, ["lookAt"] = { x = p.x, y = 1500, z = p.z } }, ["callback"] = "luaFLDiver",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 50, ["enemyHorizontal"] = 50, ["ownVertical"] = 50, ["enemyVertical"] = 50, ["formationHorizontal"] = 100 } })
	FLSay("diver asked " .. FL.k .. " " .. tostring(ok) .. " " .. tostring(e))
end
function luaFLDiver(u)
	u = FLUnit(u); if not u then return end
	FL.diver = u; FL.dived = nil; FL.out = 0
	pcall(SetInvincible, u, 0.5); pcall(SquadronSetOldStyleBombing, u, not FL.dive[FL.k].new)
	local ok, e = pcall(PilotSetTarget, u, FL.target)
	FLSay("diver there " .. tostring(u.Name) .. " " .. tostring(u.Class and u.Class.ID) .. " " .. tostring(ok) .. " " .. tostring(e))
	FLGo("dive")
end
function FLGo(p) FL.phase = p; FL.at = GameTime(); FL.camN = 0; FL.camAt = -99; FLSay("PHASE " .. p) end
function FLLaunch()
	local cv = FL.carrier
	pcall(SetInvincible, cv, 0.5)
	pcall(SetAirBaseSlotCount, cv, 8)
	local i = 0
	FL.slot = {}
	for k, c in ipairs(FL.deck) do
		local st, ok
		repeat i = i + 1; ok, st = pcall(GetAirBaseSlotStatus, cv, i) until i >= 8 or (ok and st ~= 2 and st ~= 3)      -- not in the air, not on its way up
		FL.slot[k] = i
		pcall(AddAirBaseStock, cv, c, 10); pcall(SetAirBaseSlot, cv, i, c, 3, 1); pcall(SetAirBaseSlotReady, cv, i)
		local ok3, sq = pcall(LaunchAirBaseSlot, cv, i)
		local ok2, st2 = pcall(GetAirBaseSlotStatus, cv, i)
		FLSay(string.format("launch slot %d (status %s) class %d: %s %s, status %s", i, tostring(st), c, tostring(ok3), tostring(type(sq) == "table" and sq.Name or sq), tostring(st2)))
		FL.sq[k] = type(sq) == "table" and sq or nil
		if FL.sq[k] then pcall(SetInvincible, sq, 0.5) end                              -- the mission's fighters must not shoot the lander down
	end
end
function FLSlots()
	local ok, sl = pcall(GetProperty, FL.carrier, "slots")
	if not ok or type(sl) ~= "table" then return end
	for i in ipairs(FL.deck) do
		local k = FL.slot[i]
		if not FL.sq[i] and sl[k] and sl[k].squadron then local s = FLUnit(sl[k].squadron); if s then FL.sq[i] = s; pcall(SetInvincible, s, 0.5); FLSay("slot " .. i .. " squadron " .. tostring(s.Name)) end end
	end
end
function FLTick()
	local t = GameTime()
	if FL.st == "wait" then
		if t < FL.start then return end
		FL.carrier = FindEntity(FL.cv)
		if not FL.carrier or FL.carrier.Dead then FLSay("NO CARRIER " .. FL.cv); FL.st = "off"; return end
		FL.st = "on"; FLLaunch(); FLGo("deck"); return
	end
	if FL.st ~= "on" then return end
	FLSlots()
	local sq = (FL.phase == "dive" or FL.phase == "level") and FL.diver or FL.phase == "land" and FL.sq[FL.lander or 1] or FL.sq[1]
	local u = FLLead(sq); local y, dy = -1, 0
	if u then
		y = GetPosition(u).y; dy = FL.lastU == u and FL.lastY and t > FL.lastT and (y - FL.lastY) / (t - FL.lastT) or 0
		FL.lastU, FL.lastY, FL.lastT = u, y, t
	end
	local held = t - FL.at
	if FL.phase == "deck" then
		if u and not FL.deckY and y > 10 and math.abs(dy) < 0.3 and held > 3 then FL.deckY = y end
		if FL.deckY and u and math.abs(y - FL.deckY) > 2 then FL.liftAt = t; FLGo("lift") elseif held > 120 then FLSay("NO TAKE-OFF"); FL.liftAt = t; FL.k = 0; FLGo("spawn") end
	elseif FL.phase == "lift" then if held > 18 then FLGo("cruise") end
	elseif FL.phase == "cruise" then if held > 10 then FL.k = 0; FLGo("spawn") end
	elseif FL.phase == "spawn" then
		if FL.asked ~= FL.k + 1 then
			if FL.dive[FL.k + 1] then FL.asked = FL.k + 1; FLSpawnTarget(FL.k + 1)
			else FLGo("late") end
		elseif held > 30 then FLSay("NO DIVER " .. FL.k); FLGo("spawn") end
	elseif FL.phase == "dive" then
		if held > 6 and dy < -35 then FL.dived = true; FL.out = 0 elseif FL.dived and dy > -10 then FL.out = FL.out + 1 end
		if FL.dived and FL.out >= 2 then FLGo("level")
		elseif not u or held > 170 then FLSay("DIVE OVER " .. tostring(u and "no dive" or "plane lost")); FLGo("spawn") end
	elseif FL.phase == "level" then if not u or held > 15 then FLGo("spawn") end
	elseif FL.phase == "late" then
		if not u or (t > FL.liftAt + 80 and held > 15) then
			for _, s in pairs(FL.sq) do if not s.Dead then local ok, e = pcall(PilotLand, s, FL.carrier); FLSay("land " .. tostring(s.Name) .. " " .. tostring(ok) .. " " .. tostring(e)) end end
			FL.lander = 1; FLGo("land")
		end
	elseif FL.phase == "land" then
		if u and y < 40 and math.abs(dy) < 0.5 and y > 5 then FL.down = (FL.down or 0) + 1 end
		if (not u or (FL.down or 0) > 8) and FL.lander < #FL.deck and held > 10 then FLSay("lander " .. FL.lander .. (u and " down" or " gone")); FL.lander = FL.lander + 1; FL.down = 0; FLGo("land") end
	end
	local set = FL.cams[FL.phase]
	if u and set and t - FL.camAt >= 4 then FL.camN = FL.camN + 1; FL.camAt = t; local c = set[(FL.camN - 1) % #set + 1]; local ok, e = pcall(FLCam, u, c); if not ok then FLSay("CAM " .. tostring(e)) end end
	FLSay(string.format("phase %s unit %s class %s y %.0f dy %.1f dist %.0f tgt %.0f", FL.phase, tostring(sq and sq.Name), tostring(u and u.Class and u.Class.ID), y, dy, u and FL.carrier and luaGetDistance(u, FL.carrier) or -1, u and FL.target and not FL.target.Dead and luaGetDistance(u, FL.target) or -1))
end
function luaFLLoop()
	local ok, e = pcall(FLTick)
	if not ok then FLSay("ERROR " .. tostring(e)) end
	luaDelay(luaFLLoop, 1)
end
local FLOld = _G[FL.think]
_G[FL.think] = function(this, msg)
	if not FL.hooked then FL.hooked = true; print("FLAPS hook loaded"); luaDelay(luaFLLoop, 1) end
	return FLOld(this, msg)
end
