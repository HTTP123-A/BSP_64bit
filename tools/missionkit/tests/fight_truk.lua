-- fight_truk.lua - a rough fight for the offline runs of WW2TRUK (tests/estimate_truk.py puts it behind the bot; never in a package).
-- The mock engine has no guns. Here bombs, torpedoes and shells hit with the chances of FIGHT.set. These chances are ASSUMPTIONS, not measured in the game: the runs show how the
-- mission answers to better or worse play and to the order of the targets, and that nothing locks up under losses. The balance itself needs flights.
-- Hull and damage in the points of the game (inventory of the job: class tables of the realism layer); an empty rack is loaded again after
-- its reload time, in the air, as the engine does it (own/weapons/racks/racks.cpp, reload).
FIGHT = FIGHT or {}
FIGHT.set = {
	hull = { [87] = 2400, [85] = 2400, [224] = 4000, [362] = 2300, [75] = 1900, [352] = 1900, [71] = 6000, [964] = 6000, [276] = 2900, [77] = 800, [81] = 1500, [30] = 1500,
		[15] = 11000, [256] = 8000, [957] = 12000, [298] = 5000, [23] = 3000, [294] = 7000, [17] = 5000 },
	hangar = 5500, tank = 300, damage = { dive = 690, bomb = 500, torpedo = 1500, hellcat = 200 },
	hit = { dive = 0.45, bomb = 0.33, torpedo = 0.42, hellcat = 0.35 }, moves = 0.6, night = 0.8,								-- chance of a hit per plane that drops; share of it against a ship that moves, in the dark
	player = ({ careful = 1.35, average = 1.0, careless = 0.65, passive = 0.4 })[MKT.mode],											-- what the player's own hand is worth
	aa = 1 / 260, aa_range = 1800, zero = 1 / 45, hellcat = 1 / 28, air_range = 1500,											-- planes shot down per second by one gun, one Zero squadron, one Hellcat squadron
	fleet_aa = 1 / 45, fleet_range = 2500, own_aa = 1 / 40, scout_aa = 1 / 60,												-- by the ships round the carriers, by the player's ship
	kate_hit = 0.16, kate_damage = 1100, guns = { [15] = 28, [294] = 12, [23] = 6, [964] = 5, [276] = 6, [224] = 1 }, gun_range = { [15] = 10000, [294] = 7000, [23] = 4500, [964] = 5000, [276] = 5000, [224] = 4000 },
	sub_range = 1400, sub_every = 70, sub_fish = 4, sub_hit = 0.38, sub_damage = 1700, chaser = 1 / 260, boat_every = 90, boat_hit = 0.22, boat_kill = 1 / 130 }
if FIGHT.harsh then local F, h = FIGHT.set, FIGHT.harsh; for k, v in pairs(F.hit) do F.hit[k] = v / h end; F.zero, F.aa, F.kate_hit, F.sub_hit = F.zero * h, F.aa * h, F.kate_hit * h, F.sub_hit / h; F.fleet_aa = F.fleet_aa / h end
FIGHT.fell, FIGHT.next = {}, {}
FIGHT.reload = 75
function GetPayloads(u)
	local o, n = {}, u.Name
	if n and (string.find(n, "^Kate") or string.find(n, "^Dive") or string.find(n, "^Bomb") or string.find(n, "^Torp") or string.find(n, "^Night") or string.find(n, "^Dawn")) and not (FIGHT.fell[n] and MK_Time() < FIGHT.fell[n] + FIGHT.reload) then
		for i = 1, table.getn(GetSquadronPlanes(u)) do o[i] = 1 end
	end
	return o
end
function FIGHTDrops(u, a) return a and not a.Dead and table.getn(GetPayloads(u)) > 0 and luaGetDistance(u, a) < 350 end
function FIGHTRnd(p) return random(0, 9999) < p * 10000 end
function FIGHTHull(u) local n = u.Name; return string.find(n, "^Hangar") and FIGHT.set.hangar or string.find(n, "^Shipyard") and FIGHT.set.hangar or string.find(n, "^Tank") and FIGHT.set.tank or FIGHT.set.hull[u.Class.ID] or 2500 end
function FIGHTHurt(u, points, why)
	if not u or u.Dead then return end
	local x = points / FIGHTHull(u)
	if GetHpPercentage(u) - x <= 0.06 then print(string.format("FIGHT kills %s by %s t %.0f", u.Name, why, MK_Time())); Kill(u) else AddDamage(u, x * u.Class.HP) end
end
function FIGHTPlanes(list, u, range) local n = 0; for _, x in ipairs(list) do if not x.Dead and not u.Dead and luaGetDistance(x, u) < range then n = n + 1 end end; return n end
function FIGHTTick(dt)
	if not (MKR and MKR.started) or Mission.EndMission or dt <= 0 then return end
	local F, t, n, sel = FIGHT.set, MK_Time(), MK_Stage(), GetSelectedUnit()
	local function hand(u) return u == sel and F.player or 1 end
	local zeros, flak, mine = luaTrukZeros(), luaTrukLiving(TRUK.flak), {}
	for _, s in ipairs({ TRUK.sweep, TRUK.strikes[1], TRUK.strikes[2], TRUK.strikes[3], TRUK.night, TRUK.dawn }) do for _, u in ipairs(luaTrukLiving(s)) do table.insert(mine, u) end end
	local cats = {}; for _, u in ipairs(mine) do if luaTrukJobOf(u.Name) == "fighter" then table.insert(cats, u) end end
	for _, z in ipairs(zeros) do
		local p = 0; for _, c in ipairs(cats) do if not c.Dead and luaGetDistance(c, z) < F.air_range then p = p + F.hellcat * hand(c) end end
		if FIGHTRnd(p * dt) then KILLPLANE(z, "hellcat") end
	end
	for _, u in ipairs(mine) do
		if FIGHTRnd((FIGHTPlanes(zeros, u, F.air_range) * F.zero + FIGHTPlanes(flak, u, F.aa_range) * F.aa) * dt) then KILLPLANE(u, "over Truk") end
		local a, kind = u.Aim, ({ torpedo = "torpedo", fighter = "hellcat" })[luaTrukJobOf(u.Name)] or (u.Class.ID == 38 and "dive" or "bomb")
		if u == sel then a = BOT and BOT.at end
		if kind ~= "hellcat" and not u.Dead and FIGHTDrops(u, a) then
			FIGHT.fell[u.Name] = t
			print(string.format("FIGHT %s drops on %s hull %.2f t %.0f", u.Name, a.Name, GetHpPercentage(a), t))
			local p = F.hit[kind] * hand(u) * (GetEntitySpeed(a) > 2 and F.moves or 1) * (Mission.LightNow == "night" and F.night or 1)
			for i = 1, table.getn(GetSquadronPlanes(u)) do if FIGHTRnd(p) then FIGHTHurt(a, F.damage[kind], u.Name) end end
		end
	end
	-- Skate, and the boats that look for her
	local s = MK_Unit("Skate")
	if s and not s.Dead and n == 1 then
		for _, x in ipairs({ "Agano", "Oite" }) do
			local a = MK_Unit(x)
			if a and not a.Dead and luaGetDistance(s, a) < F.sub_range and t >= (FIGHT.next.Skate or 0) and BOT and BOT.n > 1 then
				FIGHT.next.Skate = t + F.sub_every
				for i = 1, F.sub_fish do if FIGHTRnd(F.sub_hit * F.player) then FIGHTHurt(a, F.sub_damage, "Skate") end end
			end
		end
		for _, c in ipairs(luaTrukLiving(TRUK.chasers)) do if c.Hunts and luaGetDistance(c, s) < 600 and FIGHTRnd(F.chaser * dt) then FIGHTHurt(s, 700, c.Name) end end
	end
	-- ships against ships (stage 4)
	if n == 4 then
		local a, b = luaTrukTaskGroup(), {}
		for _, x in ipairs({ TRUK.katori, TRUK.runners }) do for _, u in ipairs(luaTrukLiving(x)) do if not Mission.Escaped[u.Name] then table.insert(b, u) end end end
		for _, w in ipairs({ { a, b }, { b, a } }) do for _, u in ipairs(w[1]) do if not u.Dead then
			local e, d = luaTrukNearest(u, w[2])
			if e and F.guns[u.Class.ID] and d < F.gun_range[u.Class.ID] then FIGHTHurt(e, F.guns[u.Class.ID] * hand(u) * dt * (0.5 + random(0, 1000) / 1000) * (1.3 - d / F.gun_range[u.Class.ID]), u.Name) end
		end end end
	end
	-- the scout and the torpedo planes
	local cv = luaTrukLiving(TRUK.carriers)
	for _, x in ipairs(luaTrukLiving({ "Snooper", "Kate_1", "Kate_2", "Kate_3", "Kate_4", "Kate_5" })) do
		if not Mission.Home[x.Name] then
			local _, d = luaTrukNearest(x, cv)
			local p = d < F.fleet_range and (x.Name == "Snooper" and F.scout_aa / 2 or F.fleet_aa) or 0
			if sel and not luaTrukIsPlane(sel) and luaGetDistance(sel, x) < F.fleet_range then p = p + (x.Name == "Snooper" and F.scout_aa or F.own_aa) * F.player end
			if FIGHTRnd(p * dt) then KILLPLANE(x, "flak") end
			if not x.Dead and x.Name ~= "Snooper" and FIGHTDrops(x, x.Aim) then
				FIGHT.fell[x.Name] = t
				for i = 1, table.getn(GetSquadronPlanes(x)) do if FIGHTRnd(F.kate_hit) then FIGHTHurt(x.Aim, F.kate_damage, x.Name) end end
			end
		end
	end
	-- submarines on the way east
	for _, b in ipairs(luaTrukLiving(TRUK.iboats)) do
		for _, d in ipairs(luaTrukLiving(TRUK.screen)) do if not b.Dead and luaGetDistance(b, d) < 1200 and FIGHTRnd(F.boat_kill * dt) then Kill(b) end end
		if not b.Dead and b.Aim and not b.Aim.Dead and luaGetDistance(b, b.Aim) < 2700 and t >= (FIGHT.next[b.Name] or 0) then
			FIGHT.next[b.Name] = t + F.boat_every
			for i = 1, 4 do if FIGHTRnd(F.boat_hit) then FIGHTHurt(b.Aim, 1500, b.Name) end end
		end
	end
end
FIGHT.inner = luaTruk_think
luaTruk_think = function(this, msg)
	local t = GameTime(); FIGHTTick(math.min(1, t - (FIGHT.last or t))); FIGHT.last = t
	return FIGHT.inner(this, msg)
end
