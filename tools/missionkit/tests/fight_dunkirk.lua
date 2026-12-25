-- fight_dunkirk.lua - a rough fight for the offline runs of WW2DUNK (tests/estimate_dunkirk.py puts it behind the bot; never in a package).
-- The mock engine has no guns. Here planes are shot down, bombs, torpedoes and shells hit with the chances of FIGHT below. These chances are ASSUMPTIONS, not
-- measured in the game: the runs show how men, losses and time answer to better or worse play, and that no part of the mission locks up under losses. The balance
-- itself needs flights.
FIGHT = FIGHT or {}
FIGHT.set = {
	aa_near = 1 / 80, aa_far = 1 / 240, near = 2200, far = 4200,	-- planes shot down per second by one destroyer, by distance
	raf = 1 / 100,
	aa_other = 1 / 400,											-- by an armed transport within near
	player = ({ careful = 1.8, average = 1.3, careless = 0.7 })[DNK and DNK.name or "average"] or 1,
	dive_still = 0.32, dive_moves = 0.13, level = 0.10,	-- chance of a hit for each plane that drops
	hurt = { own = 0.30, ferries = 0.24, coasters = 0.32, trawlers = 0.6, boats = 1.0 },
	strafe = 0.006,												-- hull per second of a small ship under fighters
	sub_every = 130, sub_hit = 0.35, sub_hurt = 0.55, sub_kill = 1 / 45, sub_ai = 1 / 400,
	boat_every = 140, boat_hit = 0.25, boat_hurt = 0.55, boat_kill = 1 / 70,
	gun_every = 12, gun_hit = 0.07, gun_hurt = 0.06, gun_range = 5495 }
if FIGHT.harsh then											-- a second world: the enemy hits FIGHT.harsh times as often, the guns bring down as many times fewer
	local F, h = FIGHT.set, FIGHT.harsh
	for _, k in ipairs({ "aa_near", "aa_far", "aa_other", "raf", "sub_kill", "sub_ai", "boat_kill" }) do F[k] = F[k] / h end
	for _, k in ipairs({ "dive_still", "dive_moves", "level", "strafe", "sub_hit", "boat_hit", "gun_hit" }) do F[k] = math.min(0.9, F[k] * h) end
end
FIGHT.t = {}
function FIGHTRnd(p) return random(0, 9999) < p * 10000 end
function FIGHTHurt(u, x, why)
	if not u or u.Dead or not Mission.Ships or not Mission.Ships[u.Name] then return end
	print(string.format("FIGHT hit %s %.2f of %.2f by %s t %.0f", u.Name, x, GetHpPercentage(u), why, MK_Time()))
	if GetHpPercentage(u) - x <= 0.02 then Kill(u) else AddDamage(u, x * u.Class.HP) end
end
function FIGHTShips() local o = {}; for n, s in pairs(Mission.Ships) do local u = MK_Unit(n); if u and not u.Dead then table.insert(o, { u = u, s = s }) end end; table.sort(o, function(a, b) return a.u.Name < b.u.Name end); return o end
function FIGHTTick(dt)
	if not (MKR and MKR.started) or Mission.EndMission then return end
	local F, t, ships, sel = FIGHT.set, MK_Time(), FIGHTShips(), GetSelectedUnit()
	-- aircraft: down, or their bombs fall
	local names = {}; for n, _ in pairs(Mission.Air) do table.insert(names, n) end; table.sort(names)
	for _, n in ipairs(names) do
		local a = Mission.Air[n]; local u = a.u
		for _, x in ipairs(ships) do
			if not u.Dead and not x.u.Dead then
				local d = luaGetDistance(x.u, u)
				local p = x.s.kind == "own" and (d < F.near and F.aa_near or d < F.far and F.aa_far or 0) or (x.s.kind == "ferries" or x.s.kind == "coasters") and d < F.near and F.aa_other or 0
				if p > 0 and x.u == sel then p = p * F.player end
				if FIGHTRnd(p * dt) then KILLPLANE(u, "aa " .. x.u.Name) end
			end
		end
		if not u.Dead then
			local empty = table.getn(GetPayloads(u) or {}) == 0
			local job = DUNK.raids[a.group]
			if job ~= "beach" and job ~= "small" and empty and not FIGHT.t[n] then
				FIGHT.t[n] = true
				local v = a.aim; local s = v and Mission.Ships[v.Name]
				if s and not v.Dead then
					local p = string.sub(a.group, 1, 5) == "Level" and F.level or GetEntitySpeed(v) > 3 and F.dive_moves or F.dive_still
					for i = 1, table.getn(GetSquadronPlanes(u)) do if FIGHTRnd(p) then FIGHTHurt(v, F.hurt[s.kind], n) end end
				end
			elseif (job == "beach" or job == "small") and a.aim and not a.leaves and Mission.Ships[a.aim.Name] and luaGetDistance(u, a.aim) < 600 then
				if FIGHTRnd(dt / 5) then FIGHTHurt(a.aim, F.strafe * 5, n) end
			end
		end
	end
	-- the Hurricanes
	for _, g in ipairs({ "RafRed", "RafLone" }) do for _, r in ipairs(luaDunkGroup(g)) do
		for _, n in ipairs(names) do local a = Mission.Air[n]; if a and not a.u.Dead and luaGetDistance(r, a.u) < 2000 and FIGHTRnd(F.raf * dt) then KILLPLANE(a.u, "raf " .. r.Name) end end
	end end
	-- submarines and torpedo boats
	for _, set in ipairs({ DUNK.subs, DUNK.sboats }) do
		for _, g in ipairs(set) do for _, b in ipairs(luaDunkGroup(g)) do
			local sub = string.sub(g, 1, 3) == "Sub"
			for _, x in ipairs(ships) do
				if x.s.kind == "own" and not b.Dead and not x.u.Dead then
					local d = luaGetDistance(x.u, b); local mine = x.u == sel
					local p = sub and d < (mine and 2700 or 700) and (mine and F.sub_kill * F.player or F.sub_ai) or not sub and d < 3500 and F.boat_kill * (mine and F.player or 0.7) or 0
					if FIGHTRnd(p * dt) then Kill(b) end
				end
			end
			if not b.Dead and b.Aim and not b.Aim.Dead and luaGetDistance(b, b.Aim) < 2700 and t - (FIGHT.t[b.Name] or -999) > (sub and F.sub_every or F.boat_every) then
				FIGHT.t[b.Name] = t
				ShipSetTorpedoStock(b, math.max(0, (GetProperty(b, "TorpedoStock") or 4) - 2))
				if FIGHTRnd(sub and F.sub_hit or F.boat_hit) then FIGHTHurt(b.Aim, (sub and F.sub_hurt or F.boat_hurt) * ((Mission.Ships[b.Aim.Name] or {}).kind == "own" and 1 or 1), b.Name) end
			end
		end end
	end
	-- coast guns
	for i = 1, 3 do
		local c = MK_Unit("CoastGun_" .. i)
		if c and not c.Dead and t - (FIGHT.t[c.Name] or -99) > F.gun_every then
			FIGHT.t[c.Name] = t; local near, bd = nil, F.gun_range
			for _, x in ipairs(ships) do if not x.u.Dead then local d = luaGetDistance(c, x.u); if d < bd then near, bd = x.u, d end end end			-- sunk a moment ago: no place any more
			if near and FIGHTRnd(F.gun_hit) then FIGHTHurt(near, F.gun_hurt * (Mission.Ships[near.Name].kind == "boats" and 6 or 1), c.Name) end
		end
	end
end
FIGHT.inner = luaDunk_think
luaDunk_think = function(this, msg)
	local t = GameTime(); FIGHTTick(math.min(1, t - (FIGHT.last or t))); FIGHT.last = t
	return FIGHT.inner(this, msg)
end
