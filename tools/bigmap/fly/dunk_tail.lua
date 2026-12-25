-- ==== WW2DUNK's part of the flight tail (test package only): tail.py puts it behind okin_tail.lua, which keeps the log lines, the pictures and the judge's measures.
-- Plays HMS Icarus (when she is lost, the next destroyer) by ORDERS only, from what a player sees: his ships, the recon list, the counters on the screen.
--   careful   looks every 5 s; hunts a submarine found within 5 km; stands off the ships it guards on the enemy's side; takes the last groups until full, but leaves with six
--             tenths aboard when dive bombers come near; picks the pilot up; route Y (long, no aircraft waves of its own), stays with the slowest ships
--   average   looks every 15 s; hunts within 3 km; stays at the mole until full; route X; stays with the middle of the convoy
--   careless  looks every 40 s; no hunting, mostly far from the ships; stays at the mole until the time is up; route Z past the coast guns, sails ahead alone
--   (win = average, so that a40_fly.sh ID RUN without a mode judges a plain flight)
-- Lines: DNK style <s> | DNK does <what> stage <n> t <s> (on a change) | DNK men beach <n> aboard <n> home <n> lost <n> own <n> little <n> down <n> t <s> (every 30 s)
--        OKT holds <unit|none> party <n> player <n> t <s>: the ship the MISSION gave the player, read once before this bot selects one itself (judge rule R14) ====
DNK = { last = -99, said = "", men = -99,
	style = ({ careful = { look = 5, hunt = 5000, leave = 0.97, flee = 4500, route = "Y", pilot = true, with = "last", idle = 0 },
		careless = { look = 40, hunt = 0, leave = 9, flee = 0, route = "Z", pilot = false, with = "none", idle = 2600 } })[OKT.mode]
		or { look = 15, hunt = 3000, leave = 1, flee = 0, route = "X", pilot = false, with = "middle", idle = 700 } }
DNK.name = (OKT.mode == "careful" or OKT.mode == "careless") and OKT.mode or "average"
OKTShips = function() end                                    -- the general tail gives no orders here: the mission steers everything but the player's ship
OKTLand = function() end
OKTBases = function() end
OKTCatapults = function() end
OKTLook = function() OKT.want, OKT.tries = DNKShip(), 0 end   -- the player holds the ship he fights with
function DNKUp(n) local u = MK_Unit(n); return u and not u.Dead and u or nil end
function DNKShip()
	for _, n in ipairs({ "Icarus", "Vanquisher", "Windsor" }) do local u = DNKUp(n); if u then return u end end
end
function DNKDo(what, t) if what ~= DNK.said then DNK.said = what; print(string.format("DNK does %s stage %d t %.0f", what, OKT.stage, t)) end end
function DNKTo(u, x, z, near)
	local p = GetPosition(u); local d = math.sqrt((p.x - x) * (p.x - x) + (p.z - z) * (p.z - z))
	if d <= near then pcall(NavigatorStop, u); return true end
	pcall(NavigatorMoveToPos, u, { x = x, y = 0, z = z }); pcall(SetShipSpeed, u, d > 700 and 30 or d > 250 and 8 or 4)
	return false
end
-- the enemy's planes the side has seen, nearest first
function DNKPlane(u, r) return OKTNearest(u, OKTRecon(Mission.Party, "enemy", OKT.AIR), r) end
function DNKDive(u, r)
	local d = OKTRecon(Mission.Party, "enemy", { "divebomber" })
	return OKTNearest(u, d, r)
end
-- the convoy: the ships at sea with men aboard (the counter names their number; the map shows them)
function DNKConvoy(which)
	local list = {}
	for n, s in pairs(Mission.Ships) do local v = DNKUp(n); if v and s.men >= 1 and v ~= DNKShip() and s.state ~= "home" then table.insert(list, v) end end
	if table.getn(list) == 0 then return nil end
	local e = MK_Unit("Exit" .. (Mission.Route or "X"))
	table.sort(list, function(a, b) return OKTDist(a, e) < OKTDist(b, e) end)
	return list[which == "last" and table.getn(list) or math.ceil(table.getn(list) / 2)]
end
function DNKPlay(t)
	local u, s = DNKShip(), DNK.style
	if not u then return end
	if u ~= DNK.ship then DNK.ship = u; OKT.want, OKT.tries = u, 0; print("DNK ship " .. u.Name) end
	pcall(UnitFreeAttack, u); pcall(RepairEnable, u, true)
	local me, n = Mission.Ships[u.Name], OKT.stage
	local air = DNKPlane(u, OKT.gun[u.Name] or 4500)
	if air then pcall(SetFireTarget, u, air) end
	-- submarines and torpedo boats first: they do not go away by themselves
	if s.hunt > 0 and n ~= 4 then
		local sub = OKTNearest(u, OKTRecon(Mission.Party, "enemy", { "submarine" }), s.hunt)
		local boat = OKTNearest(u, OKTRecon(Mission.Party, "enemy", { "torpedoboat" }), s.hunt * 1.5)
		-- the submarine that is still needed has a marker on the map: a player who reads his tasks goes for her at the way out, and does not leave before she is sunk
		if not sub and n == 5 and Mission.Route and Mission.SubsSunk < Mission.SubsGoal then
			for _, g in ipairs(DUNK.subs) do for _, x in ipairs(luaDunkGroup(g)) do if OKTDist(u, x) < (Mission.SubWait and 20000 or s.hunt) then sub = sub or x end end end
		end
		local f = sub or boat
		if f then DNKDo("hunt " .. f.Name, t); pcall(TorpedoEnable, u, true); pcall(NavigatorAttackMove, u, f, {}); return end
	end
	if s.pilot and Mission.Pilot == "down" and n ~= 4 and not air then DNKDo("pilot", t); DNKTo(u, 10700, -3300, 110); return end
	local q = ({ { 9650, -4350 }, { 10100, -2900 }, { 11300, -3700 } })[n]
	if n == 1 or n == 2 or n == 3 then DNKDo("guard", t); DNKTo(u, q[1] - s.idle, q[2] + s.idle * 0.5, 250)
	elseif n == 4 then
		local part = me.men / me.cap
		if not DNK.gone and (part >= s.leave or part >= 0.995 or (s.flee > 0 and part >= 0.6 and DNKDive(u, s.flee))) then DNK.gone = true end
		if DNK.gone and DNK.name ~= "careless" then DNKDo("leave with " .. math.floor(me.men), t); DNKTo(u, 9500, -3000, 250)
		else DNKDo("load", t); DNKTo(u, 9780, -4860, 90) end
	elseif n == 5 then
		if not Mission.Route then
			local g = GetPosition(MK_Unit("Gate" .. s.route)); DNKDo("gate " .. s.route, t); DNKTo(u, g.x, g.z, 150)
		else
			local c = s.with ~= "none" and DNKConvoy(s.with) or nil
			local e = GetPosition(MK_Unit("Exit" .. Mission.Route))
			local wait = false; for g, _ in pairs(DUNK.exit) do if table.getn(luaDunkGroup(g)) > 0 then wait = true end end
			if wait and s.with ~= "none" then			-- "Go ahead of the ships": he does what the message says, until the way out is clear
				local p = GetPosition(u); local d = math.max(1, OKTDist(u, e)); DNKDo("ahead", t)
				DNKTo(u, d > 2200 and e.x or p.x, d > 2200 and e.z or p.z, 200)
			elseif c then DNKDo("escort", t); local p = GetPosition(c); DNKTo(u, p.x + 350, p.z + 250, 200)
			else DNKDo("home", t); DNKTo(u, e.x, e.z, 200) end
		end
	end
end
DNK.pos = OKTPos
OKTPos = function(t)
	if not DNK.held then                                         -- OKTTick calls this before its own OKTSelect, which would hide a mission that gives the player nothing
		DNK.held = true; local ok, s = pcall(GetSelectedUnit); if not ok or not s or s.Dead then s = nil end
		print(string.format("OKT holds %s party %s player %s t %.0f", s and tostring(s.Name) or "none", s and tostring(s.Party) or "-", tostring(Mission.Party), t))
	end
	DNK.pos(t)
	if t - DNK.men >= 30 then
		DNK.men = t; local own, little = 0, 0
		for n, s in pairs(Mission.Ships) do if DNKUp(n) then if s.kind == "own" then own = own + 1 else little = little + 1 end end end
		print(string.format("DNK men beach %d aboard %d home %d lost %d own %d little %d down %d t %.0f", Mission.Beach, Mission.Aboard, Mission.Home, Mission.Lost, own, little, Mission.Down, t))
	end
	if t - DNK.last >= DNK.style.look and not Mission.EndMission and (OKT.mode ~= "soak" and OKT.mode ~= "loss" and OKT.mode ~= "help") then
		if DNK.last < 0 then print("DNK style " .. DNK.name) end
		DNK.last = t; DNKPlay(t)
	end
end
