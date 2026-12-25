-- ==== BALANCE flight (test copies only): tools/balance/fly.py appends this to a mission script, with BAL = { id = .., .. } set in front.
-- Auto-play for the Japanese player: every 20 s each own ship goes for the enemy targets of the active objectives, else the nearest enemy; own
-- airfields and carriers launch what BAL.fighters / BAL.bombers list. It gives only orders a player can give, and never changes a unit's strength.
-- BAL: own = {names} only these ships get orders | keep = {names} no orders | stand = m (no closer) | nomove = true (fire only)
--      goto = {name of a unit / nav point, or x=,z=} sail there and shoot on the way (guns free) | pilots = false: leave aircraft alone
--      fighters, bombers = {class ids} | slots = true: launch the loaded slots | dive = m (submarines go under nearer than that) | alt = attack height of level bombers | tick = function(t) extra orders of this mission, once per 20 s
-- Log: "BAL <id> start", every 30 s "BAL t ..", "BAL <id> won|lost t=". ====
function BALOwn() return BAL.us and PARTY_ALLIED or PARTY_JAPANESE end   -- us = true: the bot plays the American side
function BALFoe() return BAL.us and PARTY_JAPANESE or PARTY_ALLIED end
BAL.nextcmd, BAL.nextlog, BAL.seen, BAL.wrapped = 20, 0, {}, {}
local PLANES = { Fighter = 1, DiveBomber = 1, TorpedoBomber = 1, LevelBomber = 1, SmallReconPlane = 1, LargeReconPlane = 1, Kamikaze = 1, ReconPlane = 1 }
local SHIPS = { MotherShip = 1, BattleShip = 1, Cruiser = 1, Destroyer = 1, TorpedoBoat = 1, Submarine = 1, Cargo = 1, LandingShip = 1 }
local function said(what, ok, e) if not ok and not BAL[what] then BAL[what] = true; print("BAL ERROR " .. what .. " " .. tostring(e)) end end
local function try(f, what, ...) if f then said(what, pcall(f, ...)) else said(what, false, "no such function") end end
function BALHas(list, name) for _, n in ipairs(list or {}) do if n == name then return true end end return false end
function BALUp(u) return type(u) == "table" and u.ID ~= nil and not u.Dead end
function BALUnits(party)
	local ships, planes, bases, land = {}, {}, {}, {}
	for _, u in pairs(luaGetOwnUnits(nil, party)) do
		local k = u.Class and u.Class.Type
		if SHIPS[k] then ships[#ships + 1] = u; if k == "MotherShip" then bases[#bases + 1] = u end
		elseif PLANES[k] then planes[#planes + 1] = u
		elseif k == "AirField" then bases[#bases + 1] = u
		else land[#land + 1] = u end
	end
	return ships, planes, bases, land
end
function BALGoals()                                        -- living enemy units among the targets of the active objectives
	local out = {}
	for _, level in ipairs({ "primary", "secondary" }) do
		if #out == 0 then
			for _, o in pairs((Mission.Objectives or {})[level] or {}) do
				if o.Active and o.Success == nil and type(o.Target) == "table" then
					local list = o.Target.ID and { o.Target } or o.Target
					for _, u in pairs(list) do if BALUp(u) and u.Party == BALFoe() then out[#out + 1] = u end end
				end
			end
		end
	end
	return out
end
function BALNearest(u, list, max)
	local best, bd
	for _, f in ipairs(list) do if BALUp(f) then local d = luaGetDistance(u, f); if (not bd or d < bd) and d < (max or 1e9) then best, bd = f, d end end end
	return best, bd
end
function BALOrders(t)
	local ships, planes, bases = BALUnits(BALOwn())
	local foes = BALUnits(BALFoe()); local goals = BALGoals()
	for _, u in ipairs(ships) do
		if (not BAL.own or BALHas(BAL.own, u.Name)) and not BALHas(BAL.keep, u.Name) then
			local trg, d = BALNearest(u, goals); if not trg then trg, d = BALNearest(u, foes) end
			local close, cd = BALNearest(u, foes, 9000)
			if BAL.nomove then try(UnitFreeFire, "UnitFreeFire", u) else try(UnitFreeAttack, "UnitFreeAttack", u) end
			try(ArtilleryEnable, "ArtilleryEnable", u, true); try(TorpedoEnable, "TorpedoEnable", u, true)
			if BAL["goto"] then
				if IsInFormation and IsInFormation(u) and not BAL.keepform then try(LeaveFormation, "LeaveFormation", u) end
				local g = BAL["goto"]; if g[1] then g = FindEntity(g[1]) end
				if g then try(NavigatorMoveToRange, "NavigatorMoveToRange", u, g) end
				if close then try(SetFireTarget, "SetFireTarget", u, close) end
			elseif not BAL.nomove and trg then
				if u.Class.Type == "Submarine" then      -- fast on the surface while far away, periscope depth for the attack
					local deep = (d > (BAL.dive or 8000)) and 0 or 1
					if u.baldeep ~= deep then u.baldeep = deep; try(SetSubmarineDepthLevel, "SetSubmarineDepthLevel", u, deep) end
				end
				if u.Class.Type == "Submarine" and u.baldeep == 0 then try(NavigatorMoveToRange, "NavigatorMoveToRange", u, trg); trg = nil end   -- an attack order dives at once
			end
			if not BAL["goto"] and not BAL.nomove and trg then
				if IsInFormation and IsInFormation(u) then try(LeaveFormation, "LeaveFormation", u) end
				if d > (BAL.stand or 2500) then try(NavigatorAttackMove, "NavigatorAttackMove", u, trg, {}) else try(SetFireTarget, "SetFireTarget", u, trg) end
			elseif close then try(SetFireTarget, "SetFireTarget", u, close) end
		end
	end
	if BAL.pilots ~= false then
		local list = #goals > 0 and goals or foes
		if BAL.slots then                                     -- the loads the mission put into the slots of the base
			for _, b in ipairs(bases) do
				if IsReadyToSendPlanes(b) then
					for i, sl in pairs(GetProperty(b, "slots")) do if sl.squadron == nil then try(LaunchAirBaseSlot, "LaunchAirBaseSlot", b, i, true); break end end
				end
			end
		end
		if BAL.fighters then for _, b in ipairs(bases) do said("base", pcall(luaAirfieldManager, b, BAL.fighters, BAL.bombers, list, BAL.alt, 3)) end end
		for _, p in ipairs(planes) do
			if p.Class.Type ~= "Fighter" and #list > 0 and UnitGetAttackTarget(p) == nil then
				local a = GetProperty(p, "ammoType"); if a and a ~= 0 then said("pilot", pcall(PilotSetTarget, p, (BALNearest(p, list)))) end
			end
		end
	end
	if BAL.tick then said("tickfault", pcall(BAL.tick, t)) end    -- not "tick": BAL.tick itself would count as already reported
end
local function side(party)
	local ships, planes = BALUnits(party); local n, order = {}, { "MotherShip", "BattleShip", "Cruiser", "Destroyer", "TorpedoBoat", "Submarine", "Cargo", "LandingShip" }
	local short, s = { MotherShip = "CV", BattleShip = "BB", Cruiser = "CA", Destroyer = "DD", TorpedoBoat = "PT", Submarine = "SS", Cargo = "Cargo", LandingShip = "LS" }, ""
	BAL.seen[party] = BAL.seen[party] or {}
	for _, u in ipairs(ships) do n[u.Class.Type] = (n[u.Class.Type] or 0) + 1; BAL.seen[party][u.ID] = true end
	for _, k in ipairs(order) do if n[k] then s = s .. " " .. short[k] .. n[k] end end
	local all = 0; for _ in pairs(BAL.seen[party]) do all = all + 1 end
	if party == BALOwn() then                       -- fleet: first ship, its place and speed, and how near the nearest enemy ship is
		local foes, lead = BALUnits(BALFoe()), ships[1]
		if lead then
			local p, _, d = GetPosition(lead), BALNearest(lead, foes); local ok, v = pcall(GetShipSpeed, lead)
			s = s .. string.format(" [%s %.0f,%.0f v%.1f near %.0f]", tostring(lead.Name), p.x, p.z, ok and v or -1, d or -1)
		end
	end
	return string.format("%d/%d%s air%d", #ships, all, s, #planes)
end
function BALState()
	local s = ""
	for _, level in ipairs({ "primary", "secondary", "hidden" }) do
		for i, o in ipairs((Mission.Objectives or {})[level] or {}) do
			s = s .. " " .. string.sub(level, 1, 1) .. i .. "=" .. (o.Success == true and "OK" or o.Success == false and "X" or o.Active and "A" or "-")
		end
	end
	s = s .. " |"                                             -- hull of the first eight targets
	for i, u in ipairs(BALGoals()) do if i <= 8 then local ok, hp = pcall(GetHpPercentage, u); s = s .. string.format(" %s %.0f%%", tostring(u.Name), ok and hp and hp * 100 or -1) end end
	return s
end
function BALTick()
	if BAL.over or not Mission then return end
	local t = GameTime(); if not BAL.t0 then BAL.t0 = t; print("BAL " .. BAL.id .. " start") end
	t = t - BAL.t0
	if t >= BAL.nextcmd then BAL.nextcmd = t + 20; ForceRecon(); said("orders", pcall(BALOrders, t)) end
	if t >= BAL.nextlog then BAL.nextlog = t + 30; print(string.format("BAL t %.0f own %s | foe %s |%s", t, side(BALOwn()), side(BALFoe()), BALState())) end
end
local function ending(name, word)
	local f = _G[name]; if not f then return end
	_G[name] = function(...)
		if not BAL.over then
			pcall(function() print(string.format("BAL t %.0f own %s | foe %s |%s", GameTime() - (BAL.t0 or 0), side(BALOwn()), side(BALFoe()), BALState())) end)
			BAL.over = true; print(string.format("BAL %s %s t=%.0f %s", BAL.id, word, GameTime() - (BAL.t0 or 0), tostring(select(2, ...))))
		end
		return f(...)
	end
end
ending("luaMissionCompletedNew", "won"); ending("luaMissionFailedNew", "lost"); ending("luaMissionCompleted", "won"); ending("luaMissionFailed_", "lost")
for _, n in ipairs({ "LoadCheckpoint", "SaveCheckpoint" }) do      -- with skipTitle there is no profile and both stop the script with a Lua error (hidden flights only)
	local f = _G[n]; if f then _G[n] = function(...) local ok, r = pcall(f, ...); return ok and r or nil end end
end
BAL.SetThink = SetThink
SetThink = function(this, name)
	if type(name) == "string" and _G[name] and not BAL.wrapped[name] then
		BAL.wrapped[name] = true; local inner = _G[name]
		_G[name] = function(a, b) said("think", pcall(BALTick)); return inner(a, b) end
	end
	return BAL.SetThink(this, name)
end
