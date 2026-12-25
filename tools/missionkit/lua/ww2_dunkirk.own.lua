--SceneFile="universe\Scenes\missions\newmis\ww2_dunkirk.scn"
-- missionkit script of missions/ww2_dunkirk.json: Dunkirk, Operation Dynamo, June 1940, British side. Five stages: guard the mole, wait for the little
-- ships (quiet), protect them while they load, take the last groups aboard, bring everybody home on one of three routes (quiet with contacts).
-- The stage runtime (runtime/mk_stages.lua) runs stages, waves, stage texts, the faster clock and the checkpoints; this file does the rest: men (beach /
-- aboard / home / lost), loading, the ships' way in and out, the raids' targets, the routes, objectives, win and loss.
-- Men are never made or forgotten: Beach + aboard + Home + Lost = men_total at every moment (luaDunkSum, checked by tests/test_dunkirk.py).
-- Every number comes from the JSON ("rules" -> MK.rules). Every visible text is in NMT; mk_compile.py puts the lockit keys in.

NMT = {
	dlg_level = "Bombers, high up! They are after the harbour.",
	dlg_stuka = "Stukas! They are diving on the mole!",
	dlg_strafe = "Fighters over the beach! Drive them off!",
	dlg_mole = "The mole is hit. Loading is slow until the gap is bridged.",
	dlg_mole_ok = "The gap in the mole is bridged. Loading at full speed again.",
	dlg_sub = "Periscope to the north! She is after the ships at the mole.",
	dlg_sub_dead = "The submarine is sunk.",
	dlg_sub_away = "The submarine has fired her torpedoes and got away.",
	dlg_sboat = "Torpedo boats from the north-east!",
	dlg_boats_near = "The little ships are one kilometre from the beach and slow. Stay between them and the enemy.",
	dlg_boats = "The first little ships are at the beach and take men aboard. Keep the enemy off them.",
	dlg_raf = "Our fighters are here!",
	dlg_raf_go = "The fighters are short of fuel and turn for home.",
	dlg_raf_lone = "One fighter stays over the beach.",
	dlg_pilot = "The last fighter is out of fuel and down on the water. Look for the rubber boat off the beach.",
	dlg_pilot_ok = "The pilot is aboard.",
	dlg_ferry = "The personnel ships leave the mole and wait at the assembly point.",
	dlg_leave = "All groups that can be taken are aboard.",
	dlg_guns = "Coast guns are firing on the convoy!",
	dlg_few = "Too few men are aboard. The others stay and load on.",
	dlg_flag = "Your ship is gone. You now command another destroyer.",
	dlg_route_x = "Route X: straight across. Most aircraft come here.",
	dlg_route_y = "Route Y: the long way, with fewer aircraft.",
	dlg_route_z = "Route Z: the short way, past the coast guns.",
	dlg_exit = "Torpedo boats and a submarine are waiting at the way out! Go ahead of the ships.",
	dlg_exit_near = "The way out is near, and the enemy there has seen the ships. Here they come!",
	dlg_sub_last = "The ships are home. The submarine is still there: sink her before she gets away.",
	dlg_last = "All the others are home. Bring your own ship past the last buoy.",
	dlg_silver = "5,200 men are home.",
	dlg_gold = "6,500 men are home.",
	nar_lost = "#Mission.LossMen# men are lost with a ship.",
	nar_home = "A ship is safe: #Mission.HomeMen# men home.",
	score_men = "On the beach: #Mission.Beach#   Aboard: #Mission.Aboard#   Home: #Mission.Home#   Lost: #Mission.Lost#",
	score_pass = "Planes shot down: #Mission.Down# of #Mission.DownGoal#   Submarines sunk: #Mission.SubsSunk# of #Mission.SubsGoal#   Personnel ships in good state: #Mission.FerriesFit# of 2",
	score_goal = "Needed at home: 4,000 men, one personnel ship in good state",
	score_boats = "Little ships off the beach: #Mission.BoatsThere# of #Mission.BoatsLeft#",
	score_route = "Ships still at sea: #Mission.AtSea#",
	score_pick = "Sail to a buoy: X north, Y north-east, Z west",
	load_far = "Your ship: #Mission.MyMen# of #Mission.MyCap#, too far from the mole",
	load_fast = "Your ship: #Mission.MyMen# of #Mission.MyCap#, stop to load",
	load_hit = "Your ship: #Mission.MyMen# of #Mission.MyCap#, hit, loading stopped",
	load_on = "Your ship: #Mission.MyMen# of #Mission.MyCap#, loading",
	load_full = "Your ship: #Mission.MyMen# of #Mission.MyCap#, full",
	win = "The ships are home. The army is saved to fight again.",
	fail_few = "Too few men can still be brought home.",
	fail_ships = "All three destroyers are lost. Nobody covers the ships any more.",
	fail_ferries = "Both personnel ships are lost or badly damaged.",
	fail_planes = "The ships are home, but too few enemy planes were shot down.",
	fail_subs = "No submarine was sunk. The way home is not safe for the ships that follow.",
	fail_time = "The evacuation has taken too long.",
}

function luaPrecacheUnits()
	for _, id in ipairs({ 877, 876, 166, 134, 193, 77, 234, 37, 988, 246, 989, 96, 95 }) do PrepareClass(id) end
end

function luaStageInit()
	CreateScript("luaDunkInit")
end

DUNK = {
	own = { "Icarus", "Vanquisher", "Windsor" },
	ferries = { "RoyalDaffodil", "LadyOfMann" },
	coasters = { "DorrienRose", "Levenwood" },
	trawlers = { "Fyldea", "Olvina", "Saon" },
	boats = { "Sundowner", "MasseyShaw", "NewBritannic", "Elvin", "Endeavour", "Letitia", "Resolute", "Tamzine" },
	-- where they lie to load (engine metres); the destroyers' berths are free when the ferries are gone
	slot = {
		RoyalDaffodil = { 9620, -5080 }, LadyOfMann = { 9960, -4990 }, DorrienRose = { 10950, -4330 }, Levenwood = { 11600, -4050 },
		Fyldea = { 10750, -4560 }, Olvina = { 11250, -4250 }, Saon = { 11950, -3930 },
		Sundowner = { 10650, -4780 }, MasseyShaw = { 10840, -4770 }, NewBritannic = { 11030, -4650 }, Elvin = { 11220, -4520 }, Endeavour = { 11410, -4410 },
		Letitia = { 11600, -4330 }, Resolute = { 11790, -4240 }, Tamzine = { 11980, -4090 },
		Icarus = { 9780, -4860 }, Vanquisher = { 9620, -5080 }, Windsor = { 9960, -4990 },
	},
	mole = { { 9927, -5419 }, { 9772, -5139 } },											-- the part of the mole ships can lie at
	beach = { { 10500, -5260 }, { 11100, -4900 }, { 11600, -4560 }, { 12350, -4000 } },
	assembly = { 9600, -2600 },
	border = { 32000, 26000 },																-- half the map, as the scene header has it (D9)
	routes = { X = { { 7700, 2300 } }, Y = { { 12000, -400 }, { 11300, 2900 } }, Z = { { 5000, -2400 } } },	-- Z is the shortest, Y the longest, as in 1940
	raft = { 10700, -3300 },
	raiders_home = { 24000, 12000 },
	-- the raids: what they go for, and how long gun-only squadrons stay
	raids = { LevelA = "town", StukaA = "mole", StrafeA = "beach", StukaB = "still", StrafeB = "beach", LevelB = "assembly", StukaC = "still", StukaD = "mole", StrafeC = "beach",
		LevelC = "assembly", StukaE = "convoy", StukaX = "convoy", StrafeZ = "small" },
	only = { StukaX = "X", SBoatX = "X", SubX = "X", SBoatY = "Y", SubY = "Y", StrafeZ = "Z", SBoatZ = "Z", SubZ = "Z" },			-- waves of one route
	subs = { "SubA", "SubB", "SubX", "SubY", "SubZ" }, sboats = { "SBoatA", "SBoatX", "SBoatY", "SBoatZ" },
	exit = { SubX = true, SubY = true, SubZ = true, SBoatX = true, SBoatY = true, SBoatZ = true },	-- they stand at the way out and wait for the ships
}

function luaDunkInit(this)
	Mission = this
	this.Name = "Dunkirk"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(10)
	SetWeather("Clear")
	this.Difficulty = GetDifficulty and GetDifficulty() or 1

	-- what the conditions of the stages and the score lines read (rules.fields of the JSON)
	Mission.Beach = MK.rules.men_total
	Mission.Aboard = 0
	Mission.Home = 0
	Mission.Lost = 0
	Mission.Down = 0
	Mission.DownGoal = MK.rules.planes_goal
	Mission.SubsSunk = 0
	Mission.SubsGoal = MK.rules.subs_goal
	Mission.FerriesFit = 2
	Mission.SubDown = {}										-- submarines sunk, by name
	Mission.SeaAway = {}										-- raiders that got away and were taken off the map: not sunk
	Mission.BoatsThere = 0
	Mission.BoatsLeft = 13
	Mission.BoatsIn = false
	Mission.LoadDone = false
	Mission.CastOff = false
	Mission.AllHome = false
	Mission.AtSea = 0
	Mission.MyMen = 0
	Mission.MyCap = 0
	Mission.LossMen = 0
	Mission.HomeMen = 0
	this.Men = { beach = MK.rules.men_total, home = 0, lost = 0 }
	this.Ships = {}
	for _, k in ipairs({ "own", "ferries", "coasters", "trawlers", "boats" }) do
		for i, n in ipairs(DUNK[k]) do this.Ships[n] = { name = n, kind = k, i = i, men = 0, cap = (MK.rules.cap_of or {})[n] or MK.rules.cap[k], state = "wait" } end
	end
	this.Air = {}
	this.AirWas = {}										-- squadrons in the air when the game was saved
	this.Leaving = {}										-- raiders at sea on their way home, by name
	this.MoleHits = 0
	this.Route = nil
	this.Waves = {}
	this.SayQueue = {}
	this.Once = {}
	this.NextWork = 0

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = MK_BuildObjectives()
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	SetThink(this, "luaDunk_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

-- ---------------------------------------------------------------- small helpers
function luaDunkBy(t) return t[(Mission.Difficulty or 1) + 1] or t[2] end			-- a rule with one value per difficulty
function luaDunkAlive(u) return u ~= nil and not u.Dead end
function luaDunkUnits(names)
	local t = {}
	for _, n in ipairs(names) do
		local u = MK_Unit(n)
		if luaDunkAlive(u) then table.insert(t, u) end
	end
	return t
end
function luaDunkGroup(g)
	local t = {}
	for _, u in ipairs(MK_GroupUnits(g) or {}) do if luaDunkAlive(u) then table.insert(t, u) end end
	return t
end
function luaDunkXZ(u) local p = GetPosition(u); return p.x, p.z, p.y or 0 end
function luaDunkFar(x, z, q) return math.sqrt((x - q[1]) * (x - q[1]) + (z - q[2]) * (z - q[2])) end
-- distance from a place to a line of points
function luaDunkOff(x, z, line)
	local best = 1e9
	for i = 1, table.getn(line) - 1 do
		local a, b = line[i], line[i + 1]
		local dx, dz = b[1] - a[1], b[2] - a[2]
		local f = ((x - a[1]) * dx + (z - a[2]) * dz) / (dx * dx + dz * dz)
		f = math.max(0, math.min(1, f))
		best = math.min(best, luaDunkFar(x, z, { a[1] + f * dx, a[2] + f * dz }))
	end
	return best
end
function luaDunkGo(u, q) NavigatorMoveToPos(u, { ["x"] = q[1], ["y"] = 0, ["z"] = q[2] }) end
-- the unit the player holds. The game gives it with the map open and in films too; it gives none only when that unit is lost
function luaDunkMine() local u = GetSelectedUnit(); return luaDunkAlive(u) and u or nil end
function luaDunkSelected(u) return luaDunkMine() == u end
function luaDunkEach(f)
	for _, k in ipairs({ "own", "ferries", "coasters", "trawlers", "boats" }) do
		for _, n in ipairs(DUNK[k]) do
			local s = Mission.Ships[n]
			if s.state ~= "wait" and s.state ~= "home" and s.state ~= "lost" then
				local u = MK_Unit(n)
				f(s, luaDunkAlive(u) and u or nil)
			end
		end
	end
end
function luaDunkSum()
	local n = Mission.Men.beach + Mission.Men.home + Mission.Men.lost
	for _, s in pairs(Mission.Ships) do n = n + s.men end
	return n
end

-- ---------------------------------------------------------------- texts: one every 8 s of real time
function luaDunkSay(key) table.insert(Mission.SayQueue, key) end
function luaDunkSayOnce(key)
	if Mission.Once[key] or Mission.Loading then return end
	Mission.Once[key] = true
	luaDunkSay(key)
end
function luaDunkSayNow(key)																-- before all texts that wait, and not 8 s after the last one
	table.insert(Mission.SayQueue, 1, key)
	Mission.NextSay = nil
end
function luaDunkSayPump(t)
	if table.getn(Mission.SayQueue) == 0 or t < (Mission.NextSay or 4) then return end
	Mission.NextSay = t + 8 * (MKR.tc.on and MKR.tc.factor or 1)
	local key = table.remove(Mission.SayQueue, 1)
	StartDialog(key, { ["sequence"] = { { ["message"] = key } } })
end

-- ---------------------------------------------------------------- hooks of the stage runtime
function luaDunkSetupUnit(u, side, group)
	if not luaDunkAlive(u) then return end
	if side == "Allied" then
		SetSkillLevel(u, ({ [0] = SKILL_ELITE, [1] = SKILL_SPVETERAN, [2] = SKILL_SPNORMAL })[Mission.Difficulty] or SKILL_SPVETERAN)
	else
		SetSkillLevel(u, ({ [0] = SKILL_STUN, [1] = SKILL_SPNORMAL, [2] = SKILL_SPVETERAN })[Mission.Difficulty] or SKILL_SPNORMAL)
	end
end

-- which units of a wave come: by difficulty, and the sets of the routes not taken stay away
function luaDunkWaveUnits(group, names)
	local n = table.getn(names)
	local w = MK.rules.strength[group]
	if w then n = luaDunkBy(w) end
	if DUNK.only[group] and DUNK.only[group] ~= Mission.Route then n = 0 end
	local out = {}
	for i = 1, math.min(n, table.getn(names)) do out[i] = names[i] end
	return out
end

function luaDunkWave(group, units, restored)
	local t = MK_Time()
	if not restored then Mission.Waves[group] = t end											-- after a load the time of the first coming stays
	local job = DUNK.raids[group]
	if job then
		for i, s in ipairs(units) do
			local n, was = luaGetSquadronPlaneNum(s), restored and Mission.AirWas[s.Name]
			if was and was.leaves then																-- she had done her work before the save: she does not come a second time
				Scoring_IgnoreEntityKill(s)
				Kill(s, true)
				print(string.format("DUNK raid %s was on her way home when the game was saved", s.Name))
			else
				luaDunkLoose(s)
				n = type(n) == "number" and n > 0 and n or 3
				Mission.Air[s.Name] = { u = s, group = group, i = i, n = was and math.min(was.n, n) or n, t = t }	-- after a load she is whole again: the planes shot down before count once
				SetForcedReconLevel(s, 2, PARTY_ALLIED)
			end
		end
		if string.sub(group, 1, 5) == "Level" then luaDunkSayOnce(NMT.dlg_level)
		elseif string.sub(group, 1, 5) == "Stuka" then luaDunkSayOnce(NMT.dlg_stuka)
		elseif job == "beach" then luaDunkSayOnce(NMT.dlg_strafe) end
	elseif group == "Boats" or group == "Trawlers" or group == "Coasters" then
		for _, u in ipairs(units) do
			luaDunkLoose(u)
			luaDunkCivil(u)
			local s = Mission.Ships[u.Name]
			if s.state == "wait" then s.state = "in" end
		end
	elseif group == "RafRed" or group == "RafLone" then
		local path = MK_Unit("DUN_Raf")
		for _, u in ipairs(units) do
			luaDunkLoose(u)
			SetRoleAvailable(u, EROLF_ALL, PLAYER_AI)
			if group == "RafLone" and Mission.Pilot == "falls" then luaDunkGlide(u)						-- a load while he was on his way down
			else PilotMoveOnPath(u, path, PATH_FM_CIRCLE, PATH_SM_JOIN) end
		end
		luaDunkSayOnce(group == "RafRed" and NMT.dlg_raf or NMT.dlg_raf_lone)
	else
		for _, u in ipairs(units) do
			luaDunkLoose(u)
			RepairEnable(u, false)
			UnitFreeFire(u)
			TorpedoEnable(u, true)
			if MK.rules.torpedoes[group] and not restored then ShipSetTorpedoStock(u, luaDunkBy(MK.rules.torpedoes[group])) end
			NavigatorSetAvoidLandCollision(u, true)
		end
		local sub = string.sub(group, 1, 3) == "Sub"
		if sub and luaObj_IsActive("primary", 4) then for _, u in ipairs(units) do luaObj_AddUnit("primary", 4, u) end end
		if DUNK.exit[group] then
			for _, u in ipairs(units) do NavigatorStop(u) end
			luaDunkSayOnce(NMT.dlg_exit)
		elseif sub then if not restored then luaDunkSay(NMT.dlg_sub) end															-- each of them is told: she is a new enemy
		else luaDunkSayOnce(NMT.dlg_sboat) end
	end
	Mission.NextOrders = 0
	if not restored then print(string.format("DUNK wave %s %d t %.0f", group, table.getn(units), t)) end
end
-- every ship and squadron of this mission has its own orders: the runtime puts a wave in formation, the leader of a formation circles at corners
function luaDunkLoose(u) if IsInFormation(u) then LeaveFormation(u) end end
function luaDunkCivil(u)
	SetRoleAvailable(u, EROLF_ALL, PLAYER_AI)
	RepairEnable(u, false)
	NavigatorSetAvoidLandCollision(u, true)
end

function luaDunkStage(n, what)
	if what ~= "start" then
		if n == 4 then
			if (Mission.OwnLoaded or 0) >= MK.rules.last_groups_min then luaObj_Completed("secondary", 3, true) else luaObj_Failed("secondary", 3) end
			luaDunkSayOnce(NMT.dlg_leave)
		end
		return
	end
	if n == 3 and not Mission.Loading and Mission.MoleHits > 0 then luaDunkSayOnce(NMT.dlg_mole_ok) end
	if n >= 3 then Mission.MoleHits = 0 end
	if n >= 4 then luaDunkHandOver() end
	if n == 5 then
		Mission.RouteBy = MK_Time() + MK.rules.route_wait_s
		for _, r in ipairs({ "X", "Y", "Z" }) do luaObj_AddUnit("primary", 5, MK_Unit("Gate" .. r)) end
	end
	Mission.NextOrders = 0
	Music_Control_SetLevel((n == 2 or n == 5) and MUSIC_TENSION or MUSIC_ACTION)
end

-- the player hunts the submarine that is still needed: that is no quiet time, also while nobody sees her
function luaDunkBusy(n) return n == 5 and Mission.SubWait ~= nil end

function luaDunkStatus()
	return string.format("beach %d aboard %d home %d lost %d sum %.0f down %d boats %d/%d sea %d route %s own %d mole %.2f", Mission.Beach, Mission.Aboard, Mission.Home, Mission.Lost, luaDunkSum(),
		Mission.Down, Mission.BoatsThere, Mission.BoatsLeft, Mission.AtSea, tostring(Mission.Route or "-"), table.getn(luaDunkUnits(DUNK.own)), luaDunkMoleRate())
end

function luaDunkSave()
	local d = { men = Mission.Men, ships = {}, down = Mission.Down, route = Mission.Route, mole = Mission.MoleHits, loaded = Mission.OwnLoaded or 0, once = {},
		pilot = Mission.Pilot or "", came = {}, subs = {}, raiders = {}, air = {}, leaving = {} }
	for n, s in pairs(Mission.Ships) do d.ships[n] = { state = s.state, men = s.men, home = s.home or 0 } end
	for k, _ in pairs(Mission.Once) do table.insert(d.once, k) end
	for g, t in pairs(Mission.Waves) do d.came[g] = t end
	for n, _ in pairs(Mission.SubDown) do table.insert(d.subs, n) end
	for n, _ in pairs(Mission.SeaAway) do table.insert(d.raiders, n) end
	for n, a in pairs(Mission.Air) do d.air[n] = { n = a.n, leaves = a.leaves or false } end
	for n, _ in pairs(Mission.Leaving) do table.insert(d.leaving, n) end
	return d
end
function luaDunkLoad(d, stage)
	Mission.Men = { beach = d.men.beach, home = d.men.home, lost = d.men.lost }
	for n, r in pairs(d.ships) do
		local s = Mission.Ships[n]
		s.state, s.men, s.home = r.state, r.men, r.home
	end
	Mission.Down, Mission.Route, Mission.MoleHits, Mission.OwnLoaded = d.down, d.route, d.mole, d.loaded
	Mission.Pilot = d.pilot ~= "" and d.pilot or nil
	for g, t in pairs(d.came) do Mission.Waves[g] = t end
	for _, k in ipairs(d.once) do Mission.Once[k] = true end
	for _, n in ipairs(d.subs) do Mission.SubDown[n] = true end
	for _, n in ipairs(d.raiders) do Mission.SeaAway[n] = true end
	Mission.AirWas = d.air or {}
	for _, n in ipairs(d.leaving or {}) do Mission.Leaving[n] = true end
	if Mission.Pilot == "down" then luaObj_AddUnit("hidden", 1, luaDunkRaft()) end
	luaDunkCount()
end

-- ---------------------------------------------------------------- men
function luaDunkMoleRate() return math.max(MK.rules.mole_rate_min, 1 - MK.rules.mole_hit_cost * Mission.MoleHits) end

-- men per minute a ship of that kind takes at this place, and why not
function luaDunkRate(s, u)
	local x, z = luaDunkXZ(u)
	local R = MK.rules
	if s.kind ~= "boats" and luaDunkOff(x, z, DUNK.mole) <= R.mole_reach then return R.rate_mole[s.kind] * luaDunkMoleRate(), "mole" end
	if luaDunkOff(x, z, DUNK.beach) <= R.beach_reach then
		if s.kind == "boats" then return R.rate_beach.boats, "beach" end
		return R.rate_beach[s.kind] + R.boat_bonus * Mission.Ferrying, "beach"
	end
	return 0, "far"
end

function luaDunkLose(s, n, why)
	n = math.min(n, s.men)
	s.men = s.men - n
	Mission.Men.lost = Mission.Men.lost + n
end

function luaDunkMen(t, dt)
	local men, R = Mission.Men, MK.rules
	-- the boats that lie off the beach carry men out to the bigger ships
	local ferrying = 0
	luaDunkEach(function(s, u) if u and s.kind == "boats" and s.state == "load" then ferrying = ferrying + 1 end end)
	Mission.Ferrying = ferrying
	luaDunkEach(function(s, u)
		if not u then																	-- sunk: every man she carried is lost
			local n = math.floor(s.men + 0.5)
			luaDunkLose(s, s.men)
			s.state = "lost"
			print(string.format("DUNK sunk %s with %d t %.0f", s.name, n, t))
			if n >= 1 then Mission.LossMen = n; MissionNarrative(NMT.nar_lost) end
			return
		end
		local hp = GetHpPercentage(u)
		if s.hp and hp < s.hp - 0.004 then
			luaDunkLose(s, s.men * math.min(1, (s.hp - hp) * R.hit_men_share))
			s.hit = t + R.hit_stop_s
		end
		s.hp = hp
		local rate, where = luaDunkRate(s, u)
		s.where = where
		if s.men >= s.cap - 0.5 then s.why = "full"
		elseif where == "far" then s.why = "far"
		elseif s.hit and t < s.hit then s.why = "hit"
		elseif (GetEntitySpeed(u) or 0) > R.still_speed then s.why = "fast"
		elseif s.state == "out" or s.state == "route" then s.why = "far"						-- on her way: she does not stop for men any more
		else
			s.why = "on"
			local n = math.min(rate * dt / 60, men.beach, s.cap - s.men)
			s.men = s.men + n
			men.beach = men.beach - n
			if s.kind == "own" then Mission.OwnLoaded = (Mission.OwnLoaded or 0) + n end
		end
	end)
	-- fighters that strafe the beach: men are lost as long as a squadron is low over it
	for _, a in pairs(Mission.Air) do
		if DUNK.raids[a.group] == "beach" and luaDunkAlive(a.u) and not a.leaves then
			local x, z, y = luaDunkXZ(a.u)
			if y < R.strafe_height and luaDunkOff(x, z, DUNK.beach) < R.strafe_reach then
				local n = math.min(luaDunkBy(R.strafe_men_per_s) * dt, men.beach)
				men.beach = men.beach - n
				men.lost = men.lost + n
			end
		end
	end
	luaDunkCount()
end

function luaDunkCount()
	local men, ab, sea, left, there, full = Mission.Men, 0, 0, 0, 0, true
	for _, s in pairs(Mission.Ships) do
		ab = ab + s.men
		if s.state ~= "home" and s.state ~= "lost" then
			if s.men >= 1 then sea = sea + 1 end
			if s.kind == "boats" or s.kind == "trawlers" or s.kind == "coasters" then
				left = left + 1
				if s.state == "load" then there = there + 1 end
				if s.men < s.cap - 0.5 then full = false end
			end
		end
	end
	Mission.Beach, Mission.Aboard, Mission.Home, Mission.Lost = math.floor(men.beach + 0.5), math.floor(ab + 0.5), math.floor(men.home + 0.5), math.floor(men.lost + 0.5)
	Mission.AtSea, Mission.BoatsLeft, Mission.BoatsThere = sea, left, there
	if there > 0 then luaDunkSayOnce(NMT.dlg_boats) end
	Mission.LoadDone = full or men.beach < 1
	if left == 0 or there >= left * MK.rules.boats_in_share then Mission.BoatsIn = true end
end

-- ---------------------------------------------------------------- the way of the ships
function luaDunkHome(s, u, t)
	local n = math.floor(s.men + 0.5)
	Mission.Men.home = Mission.Men.home + s.men
	s.men = 0
	s.home = u and GetHpPercentage(u) or 1
	if n >= 1 then Mission.HomeMen = n; MissionNarrative(NMT.nar_home) end
	print(string.format("DUNK home %s %d t %.0f", s.name, n, t))
	if s.kind == "own" then return end																-- she stays with the ships behind her
	s.state = "home"
	if u then
		if luaDunkSelected(u) then
			local o = luaDunkUnits(DUNK.own)[1]
			if o then SetSelectedUnit(o) end
		end
		if MKR.tc.hull then MKR.tc.hull[u.ID] = nil end										-- she is taken away, not sunk: no contact that stops the faster clock
		Scoring_IgnoreEntityKill(u)
		Kill(u, true)
	end
end

-- a place to go to, given again only when it changes or she has stopped short of it
function luaDunkSend(s, u, q, speed, t)
	local x, z = luaDunkXZ(u)
	local d = luaDunkFar(x, z, q)
	if d < MK.rules.arrive_m then
		-- told to stop as long as she moves, not only after a way of ours: she starts under way, also after a checkpoint, and a stop right after SetShipSpeed is forgotten
		s.to = nil
		if (GetEntitySpeed(u) or 0) > MK.rules.still_speed and t >= (s.stop or 0) then s.stop = t + 5; NavigatorStop(u) end
		return true
	end
	if s.to ~= q or t >= (s.again or 0) then
		s.to = q; s.again = t + 60
		luaDunkGo(u, q)
		SetShipSpeed(u, speed)
	end
	return false
end

-- the last order of the plan again: one that came while the player steered her was skipped
function luaDunkWatch(s)
	s.mine = nil
	local o = MKR.orders[s.name]
	local w = o and MK.stages[o.stage] and (MK.stages[o.stage].orders or {})[o.index]
	if w then MKR.order(w, o.stage, o.index); print(string.format("DUNK %s goes back to her watch t %.0f", s.name, MK_Time())) end
end
function luaDunkShips(t)
	local stage, sp = MK_Stage(), MK.rules.speed
	luaDunkEach(function(s, u)
		if not u then return end
		if s.kind == "own" and luaDunkSelected(u) then
			s.to = nil
			s.mine = true
			s.leg, s.aim = nil, nil																	-- when he leaves her she goes on from where she is then
			if stage == 4 and s.state == "out" then s.state = "load" end								-- full once, then hit: she may load again
			if stage == 5 then s.state = Mission.Route and "route" or "out" end						-- without a route she would lie still when he leaves her
			if s.state == "route" and Mission.Route and s.men > 0 and luaDunkAtExit(u) then luaDunkHome(s, u, t) end
			return
		end
		if s.kind == "own" and stage < 4 then
			if s.mine then luaDunkWatch(s) end														-- the player has left her: back to her watch path
			return
		end
		s.mine = nil
		local row = (s.i - 1) * 260 + (s.kind == "boats" and 0 or s.kind == "own" and -600 or 300)
		if s.state == "in" or s.state == "load" then
			if stage == 5 or (s.kind == "ferries" and stage >= 3) or (stage >= 4 and s.kind ~= "own") or (s.kind == "own" and stage == 4 and s.men >= s.cap - 0.5) then
				s.state = "out"; s.to = nil
				if s.kind == "ferries" then luaDunkSayOnce(NMT.dlg_ferry) end
			else
				s.slot = s.slot or DUNK.slot[s.name]
				if luaDunkSend(s, u, s.slot, sp[s.kind], t) and s.state == "in" then s.state = "load" end
				if s.state == "in" and s.kind == "boats" and not Mission.Once[NMT.dlg_boats_near] then
					local x, z = luaDunkXZ(u)
					if luaDunkFar(x, z, s.slot) < MK.rules.boats_near then luaDunkSayOnce(NMT.dlg_boats_near) end
				end
			end
		end
		if s.state == "out" then
			s.wait = s.wait or { DUNK.assembly[1] + math.mod(row, 1040), DUNK.assembly[2] + (s.kind == "boats" and 300 or s.kind == "own" and -350 or 0) - math.floor(s.i / 5) * 220 }
			luaDunkSend(s, u, s.wait, sp[s.kind], t)
			if stage == 5 and Mission.Route then s.state = "route"; s.leg = 1; s.to = nil; s.aim = nil end
		elseif s.state == "route" and Mission.Route then
			local way = DUNK.routes[Mission.Route]
			s.leg = s.leg or luaDunkLeg(u, way)
			if not s.aim then
				-- side by side, at most 480 m from the middle: a place outside exit_range would never count as home
				local q, side = way[s.leg], (math.mod(s.i - 1, 4) - 1.5) * 220 + (s.kind == "ferries" and -150 or 0)
				s.aim = { q[1] + side, q[2] + (Mission.Route == "Z" and side or 0) * 0.6 }
			end
			local x, z = luaDunkXZ(u)
			if s.leg == table.getn(way) and luaDunkAtExit(u) then
				if s.men > 0 or s.kind ~= "own" then luaDunkHome(s, u, t) end
			elseif s.leg < table.getn(way) and luaDunkFar(x, z, s.aim) < 500 then
				s.leg = s.leg + 1; s.aim = nil; s.to = nil
			else luaDunkSend(s, u, s.aim, s.kind == "own" and sp.escort or s.kind == "ferries" and sp.ferries_home or sp[s.kind], t) end		-- the destroyers sail ahead, the personnel ships stay with the convoy
		end
	end)
	if stage == 5 and Mission.Route then luaDunkLast(t) end
end
-- the last act ends when every ship with men aboard is home. It does not wait for ever for the player's own ship, and it waits a while for a submarine that is still needed
function luaDunkLast(t)
	local left, own = 0, 0
	for n, s in pairs(Mission.Ships) do
		if s.men >= 1 and s.state ~= "home" and s.state ~= "lost" then left = left + 1; if luaDunkSelected(MK_Unit(n)) then own = 1 end end
	end
	if left == 1 and own == 1 then
		luaDunkSayOnce(NMT.dlg_last)
		Mission.OwnLast = Mission.OwnLast or t
		if t - Mission.OwnLast >= MK.rules.own_last_s then left = 0 end							-- she is past the danger: luaDunkObjectives counts her home
	else Mission.OwnLast = nil end
	if left == 0 and Mission.SubsSunk < Mission.SubsGoal and Mission.SubsLeft then
		luaDunkSayOnce(NMT.dlg_sub_last)
		Mission.SubWait = Mission.SubWait or t
		if t - Mission.SubWait < MK.rules.sub_last_s then left = 1 end
	end
	Mission.AllHome = left == 0
end
-- a ship the player leaves on the way goes on from where she is, not from the first corner
function luaDunkLeg(u, way)
	local x, z = luaDunkXZ(u)
	local n = table.getn(way)
	for i = n, 2, -1 do if luaDunkFar(x, z, way[i]) <= luaDunkFar(way[i - 1][1], way[i - 1][2], way[i]) then return i end end
	return 1
end
function luaDunkAtExit(u)
	local way = DUNK.routes[Mission.Route]
	local x, z = luaDunkXZ(u)
	return luaDunkFar(x, z, way[table.getn(way)]) <= MK.rules.exit_range
end

-- from stage 4 on all destroyers are the player's
function luaDunkHandOver()
	if Mission.AllOwn then return end
	Mission.AllOwn = true
	for _, u in ipairs(luaDunkUnits(DUNK.own)) do SetRoleAvailable(u, EROLF_ALL, PLAYER_ANY) end
end
-- the player holds a living destroyer at every moment. The game does not move him: when his ship is lost he has none until the script (or he, on the map) takes the next one.
-- Every loss is answered, not only the first; asked at every tick until the game shows that he holds her
function luaDunkFlag(t)
	local old = Mission.MyShip
	if not luaDunkMine() then
		local o = luaDunkAlive(old) and old or luaDunkUnits(DUNK.own)[1]
		if not o then return end																	-- the last one is gone: luaDunkObjectives ends the mission
		if old and old ~= o then luaDunkHandOver() end
		SetRoleAvailable(o, EROLF_ALL, PLAYER_ANY)												-- the game refuses a unit without this role
		SetSelectedUnit(o)
	end
	local sel = luaDunkMine()
	if not sel or sel == old then return end
	if old and not luaDunkAlive(old) then
		luaDunkHandOver()
		luaDunkSayNow(NMT.dlg_flag)
		print(string.format("DUNK flag %s after %s t %.0f", tostring(sel.Name), tostring(old.Name), t))
	end
	Mission.MyShip = sel
end

function luaDunkCast(t)
	if MK_Stage() ~= 4 then return end
	local loaded, near, mine, room = 0, false, nil, 0
	for _, n in ipairs(DUNK.own) do
		local s, u = Mission.Ships[n], MK_Unit(n)
		if luaDunkAlive(u) then
			local held = luaDunkSelected(u)
			loaded = loaded + s.men
			if s.where ~= "far" then s.was = true end												-- at the mole or the beach in this stage: only from there she can leave
			if held and s.men >= 1 then mine = s end
			-- one that is still on her way in counts too: the stage does not end before the others were at the mole
			if s.men < s.cap - 0.5 and s.state == "load" and (s.where ~= "far" or not held and not s.was) then near = true; room = room + s.cap - s.men end
		end
	end
	-- how long to stay is the player's decision: when the destroyer he steers has men aboard and leaves, the others cast off too
	-- but not with so few men aboard that one hit on the way ends the mission: then they stay as long as they can load (the stage has its time limit)
	if mine and mine.was and mine.where == "far" then
		local few = Mission.Home + Mission.Aboard < MK.rules.bronze * MK.rules.cast_margin
		if near and few and mine.men >= MK.rules.cast_left_men then luaDunkSayOnce(NMT.dlg_few) end
		near = near and few
	end																							-- a full ship at the mole waits for the others only while they have room
	if loaded < MK.rules.last_groups_min or near then Mission.CastFrom = nil
	else Mission.CastFrom = Mission.CastFrom or t end
	local off = Mission.Men.beach < 1 or (Mission.CastFrom ~= nil and t - Mission.CastFrom >= MK.rules.cast_off_s)
	if off and not Mission.CastOff then print(string.format("DUNK cast off with %d aboard and home, room for %.0f at the mole, t %.0f", Mission.Home + Mission.Aboard, room, t)) end
	Mission.CastOff = off
end

function luaDunkRoute(t)
	if MK_Stage() ~= 5 or Mission.Route then return end
	local pick = nil
	local sel = luaDunkMine()
	if luaDunkAlive(sel) and Mission.Ships[sel.Name] then
		for _, r in ipairs({ "X", "Y", "Z" }) do
			local g = MK_Unit("Gate" .. r)
			if g and luaGetDistance(sel, g) < MK.rules.gate_range then pick = r end
		end
	end
	if not pick and t >= (Mission.RouteBy or 0) then pick = "X" end
	if not pick then return end
	Mission.Route = pick
	Mission.NextOrders = 0
	luaDunkSay(({ X = NMT.dlg_route_x, Y = NMT.dlg_route_y, Z = NMT.dlg_route_z })[pick])
	for _, r in ipairs({ "X", "Y", "Z" }) do luaObj_RemoveUnit("primary", 5, MK_Unit("Gate" .. r)) end
	luaObj_AddUnit("primary", 5, MK_Unit("Exit" .. pick))
	print(string.format("DUNK route %s t %.0f", pick, t))
end

-- ---------------------------------------------------------------- the raids
-- the ships a raid of this kind may choose from, best first
function luaDunkPrey(job)
	local a, b = {}, {}
	luaDunkEach(function(s, u)
		if not u then return end
		local x, z = luaDunkXZ(u)
		local good
		if job == "mole" then good = s.kind ~= "boats" and luaDunkOff(x, z, DUNK.mole) < 600
		elseif job == "still" then good = s.kind ~= "boats" and s.state == "load"
		elseif job == "assembly" then good = luaDunkFar(x, z, DUNK.assembly) < 1500
		elseif job == "small" then good = s.kind == "boats" or s.kind == "trawlers"
		else good = s.men >= 1 end
		table.insert(good and a or b, { u = u, v = (s.kind == "boats" and 0 or 1000) + s.men })
	end)
	local list = table.getn(a) > 0 and a or b
	table.sort(list, function(p, q) return p.v > q.v end)
	return list
end
function luaDunkAim(a)
	local job = DUNK.raids[a.group]
	if job == "town" then return MK_Unit("Bastion") end
	if job == "beach" then
		local g = luaDunkUnits({ "BeachGun_1", "BeachGun_2", "BeachGun_3" })
		if table.getn(g) > 0 then return g[math.mod(a.i - 1, table.getn(g)) + 1] end
		job = "small"
	end
	local list = luaDunkPrey(job)
	local n = math.min(table.getn(list), 3)
	if n == 0 then return nil end
	return list[math.mod(a.i - 1, n) + 1].u															-- each squadron its own ship: one raid does not end one ship
end

function luaDunkAir(t)
	local R = MK.rules
	for name, a in pairs(Mission.Air) do
		local u = a.u
		if u.Dead then
			if not a.gone and u.KillReason ~= "exitzone" then Mission.Down = Mission.Down + a.n end		-- the game takes planes that leave the map away as dead: nobody shot them down
			Mission.Air[name] = nil
		else
			local n, was = luaGetSquadronPlaneNum(u), a.n
			if type(n) == "number" and n >= 0 and n < a.n then Mission.Down = Mission.Down + a.n - n; a.n = n end
			if a.leaves then
				local x, z = luaDunkXZ(u)
				if IsInBorderZone(u) or luaDunkFar(x, z, DUNK.slot.LadyOfMann) > R.gone_range then
					a.gone = true
					Kill(u, true)
					Mission.Air[name] = nil
				end
			else
				local job = DUNK.raids[a.group]
				local bombs = job ~= "beach" and job ~= "small"
				local left = bombs and table.getn(GetPayloads(u) or {}) or 0
				-- counted as they fall: a rack is loaded again after 60 s, so planes that drop one after the other are never all empty at one look
				if a.left and left < a.left and a.n == was then a.fell = (a.fell or 0) + a.left - left end
				a.left, a.full = left, math.max(a.full or 0, left)
				local empty = bombs and a.full > 0 and (left == 0 or (a.fell or 0) >= a.full * a.n / 3)
				if empty and job == "mole" and MK_Stage() <= 2 then luaDunkMoleHit() end
				-- the time over the target counts from the moment they are there, not from the start of their flight
				if not a.at and luaDunkAlive(a.aim) and luaGetDistance(u, a.aim) <= R.raid_near then a.at = t; print(string.format("DUNK raid %s over the target %.0f s after the start t %.0f", name, t - a.t, t)) end
				if empty or a.at and t - a.at >= (bombs and R.raid_stay_s or R.strafe_stay_s) or t - a.t >= R.raid_limit_s then
					a.leaves = true
					PilotRetreat(u)
				elseif not luaDunkAlive(a.aim) or a.aim.Name == nil then
					a.aim = luaDunkAim(a)
					if a.aim then PilotSetTarget(u, a.aim) else a.leaves = true; PilotRetreat(u) end
				end
			end
		end
	end
end
function luaDunkMoleHit()
	Mission.MoleHits = Mission.MoleHits + 1
	luaDunkSayOnce(NMT.dlg_mole)
	print(string.format("DUNK mole hit %d rate %.2f", Mission.MoleHits, luaDunkMoleRate()))
end

-- without torpedoes, or after her time, a raider goes home: nobody sinks ship after ship because he was not found. She is taken off the map when no ship is near enough to see it
function luaDunkSeaLeave(g, b, set)
	local x, z = luaDunkXZ(b)
	local near = 1e9
	luaDunkEach(function(s, u) if u then local p, q = luaDunkXZ(u); near = math.min(near, luaDunkFar(p, q, { x, z })) end end)
	if not b.Leaves then
		b.Leaves = true
		if set == DUNK.subs and not Mission.Leaving[b.Name] then luaDunkSay(NMT.dlg_sub_away) end		-- once, not again after a load
		Mission.Leaving[b.Name] = true
		luaDunkGo(b, DUNK.raiders_home)
		print(string.format("DUNK raider %s leaves t %.0f", b.Name, MK_Time()))
	elseif near > MK.rules.sea_gone_range then
		Mission.SeaAway[b.Name] = true
		if set == DUNK.subs and luaObj_IsActive("primary", 4) then luaObj_RemoveUnit("primary", 4, b) end
		Scoring_IgnoreEntityKill(b)
		Kill(b, true)
		print(string.format("DUNK raider %s is away, %.0f m from the next ship t %.0f", b.Name, near, MK_Time()))
	end
end
-- those at the way out wait until a ship is near; their time counts from then
function luaDunkMet(b, t)
	if not b.Met then
		local x, z = luaDunkXZ(b)
		luaDunkEach(function(s, u) if u and not b.Met then local p, q = luaDunkXZ(u); if luaDunkFar(p, q, { x, z }) <= MK.rules.exit_alert then b.Met = t end end end)
		if b.Met then luaDunkSayOnce(NMT.dlg_exit_near) end
	end
	return b.Met
end
function luaDunkSea(t)
	if t < (Mission.NextOrders or 0) then return end
	Mission.NextOrders = t + 10
	for _, set in ipairs({ DUNK.subs, DUNK.sboats }) do
		for _, g in ipairs(set) do
			local stay = MK.rules.sea_stay_s[g]
			for i, b in ipairs(luaDunkGroup(g)) do
				local from = Mission.Waves[g] or t
				if DUNK.exit[g] then from = luaDunkMet(b, t) or t end
				if b.Leaves or Mission.Leaving[b.Name] or t - from >= stay or (GetProperty(b, "TorpedoStock") or 1) == 0 then
					luaDunkSeaLeave(g, b, set)
				elseif DUNK.exit[g] and not b.Met then													-- she lies in wait
				elseif not luaDunkAlive(b.Aim) or t >= (b.AimAgain or 0) then
					local list = luaDunkPrey((g == "SubA" or g == "SubB") and "mole" or g == "SBoatA" and "small" or "convoy")
					local n = math.min(table.getn(list), 3)
					local q = n > 0 and list[math.mod(i - 1, n) + 1].u or nil
					b.AimAgain = t + 120
					if q and q ~= b.Aim then b.Aim = q; NavigatorAttackMove(b, q, {}) end
				end
			end
		end
	end
	if Mission.Route == "Z" and not Mission.Once[NMT.dlg_guns] then
		local near = false
		luaDunkEach(function(s, u) if u then local x = luaDunkXZ(u); if x < 7600 then near = true end end end)
		if near then luaDunkSayOnce(NMT.dlg_guns) end
	end
end

-- submarines sunk, and whether one can still be sunk: she is there, or her wave has yet to come
function luaDunkSubs(t)
	local left, n = false, 0
	for _, g in ipairs(DUNK.subs) do
		local w, only = MKR.waves[g] or {}, DUNK.only[g]
		if not w.spawned and not w.skipped and luaDunkBy(MK.rules.strength[g]) > 0 and (not only or not Mission.Route or only == Mission.Route) then left = true end
		for _, name in ipairs(MK.groups[g].units) do
			local u = MKR.spawned[name]
			if u and u.Dead and u.KillReason ~= "exitzone" and not Mission.SeaAway[name] and not Mission.SubDown[name] then
				Mission.SubDown[name] = true
				luaDunkSay(NMT.dlg_sub_dead)
				print(string.format("DUNK submarine %s sunk t %.0f", name, t))
			elseif u and not u.Dead then left = true end
		end
	end
	for _, _ in pairs(Mission.SubDown) do n = n + 1 end
	Mission.SubsSunk, Mission.SubsLeft = n, left
end
-- personnel ships afloat or home with enough of their hull
function luaDunkFerries()
	local n = 0
	for _, name in ipairs(DUNK.ferries) do
		local s, u = Mission.Ships[name], MK_Unit(name)
		if s.state == "home" and (s.home or 0) >= MK.rules.ferry_hull or s.state ~= "home" and luaDunkAlive(u) and GetHpPercentage(u) >= MK.rules.ferry_hull then n = n + 1 end
	end
	Mission.FerriesFit = n
end

-- the rubber boat comes when the pilot is down, not before
function luaDunkRaft()
	local r = MKR.spawned.Raft or MKR.generate({ "Raft" })[1]
	if r then SetInvincible(r, true) end
	return r
end
function luaDunkGlide(u)
	PilotMoveTo(u, { ["x"] = DUNK.raft[1], ["y"] = 60, ["z"] = DUNK.raft[2] })
	SquadronSetTravelAlt(u, 60)
end
function luaDunkRaf(t)
	local t0 = Mission.Waves.RafRed
	if t0 and t - t0 >= MK.rules.raf_stay_s and not Mission.RafGone then
		Mission.RafGone = true
		for _, u in ipairs(luaDunkGroup("RafRed")) do PilotRetreat(u) end
		luaDunkSayOnce(NMT.dlg_raf_go)
	end
	t0 = Mission.Waves.RafLone
	if t0 and not Mission.Pilot then
		local u = luaDunkGroup("RafLone")[1]
		if not u then
			if MK_Spawned("RafLone") then Mission.Pilot = "down" end								-- shot down or out of fuel, he is in his rubber boat
		elseif t - t0 >= MK.rules.lone_stay_s then
			luaDunkGlide(u)
			Mission.Pilot = "falls"
		end
	elseif Mission.Pilot == "falls" then
		local u = luaDunkGroup("RafLone")[1]
		if not u then Mission.Pilot = "down"
		else
			local x, z = luaDunkXZ(u)
			if luaDunkFar(x, z, DUNK.raft) < 500 or t - t0 >= MK.rules.lone_stay_s + 90 then Kill(u, true); Mission.Pilot = "down" end
		end
	end
	if Mission.Pilot == "down" then
		local raft = luaDunkRaft()
		if not Mission.Once[NMT.dlg_pilot] then
			luaDunkSayOnce(NMT.dlg_pilot)
			luaObj_Add("hidden", 1, raft)
		end
		for _, n in ipairs(DUNK.own) do
			local u = MK_Unit(n)
			if luaDunkAlive(u) and luaDunkAlive(raft) and luaGetDistance(u, raft) <= MK.rules.raft_range and (GetEntitySpeed(u) or 99) <= MK.rules.raft_speed then
				Mission.RaftFrom = Mission.RaftFrom or t
				if t - Mission.RaftFrom >= 5 then
					Mission.Pilot = "aboard"
					luaObj_Completed("hidden", 1)
					Kill(raft, true)
					luaDunkSayOnce(NMT.dlg_pilot_ok)
				end
				return
			end
		end
		Mission.RaftFrom = nil
	end
end

-- ---------------------------------------------------------------- mood: smoke over the town, oil on the water
function luaDunkMood()
	for _, n in ipairs({ "Tank_1", "Tank_2", "Tank_3" }) do
		local u = MK_Unit(n)
		if u then
			local p = GetPosition(u)
			Effect(n == "Tank_1" and "MoreRealGiantSmoke" or "RealGiantSmoke", p)
			Effect("BigFire", p)
		end
	end
	for _, q in ipairs({ { 10124, 8, -5806 }, { 11174, 6, -5242 } }) do Effect("BuildingSmoke", { ["x"] = q[1], ["y"] = q[2], ["z"] = q[3] }) end
	for _, q in ipairs({ { 10400, -4700 }, { 9300, -5300 } }) do Effect("BurningOil", { ["x"] = q[1], ["y"] = 0, ["z"] = q[2] }) end
end

-- ---------------------------------------------------------------- the mission
-- whose units may leave where: the game gives every map the same pattern (each edge in thirds, the sides in turn) and does not read the sides of the scene
-- header; PilotRetreat flies to the nearest zone of the own side. England is in the north and west, their airfields in the east and south
function luaDunkZones()
	for _, k in ipairs({ -1, 0, 1 }) do
		local x, z, out = k * DUNK.border[1] * 2 / 3, k * DUNK.border[2] * 2 / 3, 1000
		SetBorderZoneParty({ ["x"] = x, ["y"] = 0, ["z"] = DUNK.border[2] + out }, PARTY_ALLIED)
		SetBorderZoneParty({ ["x"] = -DUNK.border[1] - out, ["y"] = 0, ["z"] = z }, PARTY_ALLIED)
		SetBorderZoneParty({ ["x"] = x, ["y"] = 0, ["z"] = -DUNK.border[2] - out }, PARTY_JAPANESE)
		SetBorderZoneParty({ ["x"] = DUNK.border[1] + out, ["y"] = 0, ["z"] = z }, PARTY_JAPANESE)
	end
end
function luaDunkFadeIn() Blackout(false, "", 1.5) end

function luaDunkBegin(this)
	this.Loading = MK_HasCheckpoint() ~= nil
	for _, n in ipairs({ "Icarus", "Vanquisher", "Windsor", "RoyalDaffodil", "LadyOfMann" }) do this.Ships[n].state = "load" end
	local loaded = MK_Start()
	-- roles are not in the save: from stage 4 on, or when Icarus was lost before it, every destroyer is the player's
	this.AllOwn = (loaded or 1) >= 4 or not luaDunkAlive(MK_Unit("Icarus"))
	for _, u in ipairs(luaDunkUnits(DUNK.own)) do
		luaDunkSetupUnit(u, "Allied", "Own")
		RepairEnable(u, true)
		UnitFreeFire(u)
		SetRoleAvailable(u, EROLF_ALL, (u.Name == "Icarus" or this.AllOwn) and PLAYER_ANY or PLAYER_AI)
	end
	for _, k in ipairs({ "ferries", "coasters", "trawlers", "boats" }) do for _, u in ipairs(luaDunkUnits(DUNK[k])) do luaDunkCivil(u) end end
	for _, n in ipairs({ "Bastion", "MaloPost" }) do
		local u = MK_Unit(n)
		if u then SetInvincible(u, true) end														-- the men on the beach wear the uniform of the nearest command building
	end
	for i = 1, 10 do
		local u = MK_Unit(string.format("Mole_%02d", i))
		if u then SetInvincible(u, true) end
	end
	this.Loading = false
	luaDunkZones()
	luaDunkMood()
	local sel = luaDunkUnits(DUNK.own)[1]
	if sel then SetSelectedUnit(sel) end
	this.MyShip = luaDunkMine()
	luaDelay(luaDunkFadeIn, 1.5)
	print(string.format("DUNK start difficulty %d checkpoint %s", this.Difficulty, tostring(loaded)))
end

function luaDunk_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		luaDunkBegin(this)
		this.LastMen = GameTime()
		return
	end
	local now = GameTime()
	if now < this.NextWork then return end
	this.NextWork = now + 0.5
	local dt = math.min(now - this.LastMen, 10)
	this.LastMen = now
	local t = MK_Time()
	luaDunkMen(t, dt)
	luaDunkCast(t)
	MK_Tick()
	luaDunkFlag(t)
	luaDunkRoute(t)
	luaDunkShips(t)
	luaDunkAir(t)
	luaDunkSea(t)
	luaDunkSubs(t)
	luaDunkFerries()
	luaDunkRaf(t)
	luaDunkSayPump(t)
	luaDunkScores()
	luaDunkObjectives(t)
end

function luaDunkScores()
	local n = MK_Stage()
	DisplayScores(1, 0, NMT.score_men, NMT.score_pass)											-- what counts for passing is always in sight
	local sel = luaDunkMine()
	local s = sel and Mission.Ships[sel.Name] or nil
	local one = NMT.score_goal
	if n == 2 or n == 3 then one = NMT.score_boats elseif n == 5 then one = Mission.Route and NMT.score_route or NMT.score_pick end
	local two = ""
	if s then
		Mission.MyMen, Mission.MyCap = math.floor(s.men + 0.5), s.cap
		if n >= 3 or s.men >= 1 or s.why == "on" then two = ({ far = NMT.load_far, fast = NMT.load_fast, hit = NMT.load_hit, on = NMT.load_on, full = NMT.load_full })[s.why or "far"] end
		if n == 5 and s.why ~= "full" then two = "" end											-- nobody loads any more
	end
	DisplayScores(2, 0, one, two)
end

-- planes that can still be shot down: those in the air and those of the raids that have yet to come
function luaDunkPlanes()
	local n = 0
	for _, a in pairs(Mission.Air) do if not a.u.Dead then n = n + a.n end end
	for g, _ in pairs(DUNK.raids) do
		local w, only = MKR.waves[g] or {}, DUNK.only[g]
		if not w.spawned and not w.skipped and (not only or not Mission.Route or only == Mission.Route) then n = n + 3 * luaDunkBy(MK.rules.strength[g]) end
	end
	return n
end

-- men that can still come home: those aboard, and those the living ships have room for
function luaDunkHope()
	local room, stage = 0, MK_Stage()
	if stage <= 4 then
		for _, s in pairs(Mission.Ships) do
			-- the personnel ships cast off when stage 3 begins, the little ships when stage 4 begins
			if s.state ~= "home" and s.state ~= "lost" and s.state ~= "out" and s.state ~= "route" and (s.kind == "own" or stage <= 2 or stage == 3 and s.kind ~= "ferries") then room = room + s.cap - s.men end
		end
	end
	return Mission.Home + Mission.Aboard + math.min(room, Mission.Beach)
end

function luaDunkObjectives(t)
	local R = MK.rules
	if Mission.Down >= Mission.DownGoal and luaObj_IsActive("primary", 3) then luaObj_Completed("primary", 3, true) end
	if Mission.SubsSunk >= Mission.SubsGoal and luaObj_IsActive("primary", 4) then luaObj_Completed("primary", 4, true) end
	if Mission.SubsSunk >= 2 and luaObj_IsActive("secondary", 4) then luaObj_Completed("secondary", 4, true) end
	if Mission.Home >= R.bronze and luaObj_IsActive("primary", 1) then luaObj_Completed("primary", 1, true) end
	if Mission.Home >= R.silver and luaObj_IsActive("secondary", 1) then luaObj_Completed("secondary", 1, true); luaDunkSayOnce(NMT.dlg_silver) end
	if Mission.Home >= R.gold and luaObj_IsActive("secondary", 2) then luaObj_Completed("secondary", 2, true); luaDunkSayOnce(NMT.dlg_gold) end
	if MK_StageDone(5) then
		-- time is up: fog hides the ships that are still afloat
		luaDunkEach(function(s, u) if u and s.men > 0 then luaDunkHome(s, u, t) end end)
		luaDunkCount()
		if Mission.Home < R.bronze then luaDunkEnd(false, "few", NMT.fail_few)
		elseif Mission.FerriesFit < R.ferries_wanted then luaDunkEnd(false, "ferries", NMT.fail_ferries)
		elseif Mission.SubsSunk < Mission.SubsGoal then luaDunkEnd(false, "submarines", NMT.fail_subs)
		elseif Mission.Down < Mission.DownGoal then luaDunkEnd(false, "planes", NMT.fail_planes)
		else luaDunkEnd(true, "home", NMT.win) end
	elseif table.getn(luaDunkUnits(DUNK.own)) == 0 then luaDunkEnd(false, "destroyers", NMT.fail_ships)
	elseif luaDunkHope() < R.bronze then luaDunkEnd(false, "few", NMT.fail_few)
	-- what cannot be reached any more ends the mission at once: nobody plays on for half an hour without knowing
	elseif Mission.FerriesFit < R.ferries_wanted then luaDunkEnd(false, "ferries", NMT.fail_ferries)
	elseif Mission.SubsSunk < Mission.SubsGoal and not Mission.SubsLeft then luaDunkEnd(false, "submarines", NMT.fail_subs)
	elseif Mission.Down + luaDunkPlanes() < Mission.DownGoal then luaDunkEnd(false, "planes", NMT.fail_planes)
	elseif t >= R.mission_limit_s then luaDunkEnd(false, "time", NMT.fail_time) end
end

function luaDunkEnd(won, why, text)
	if Mission.EndMission then return end
	Mission.EndMission = true
	HideScoreDisplay(1, 0)
	HideScoreDisplay(2, 0)
	local cam = luaDunkUnits(DUNK.own)[1] or luaDunkUnits(DUNK.ferries)[1] or MK_Unit("Bastion")
	local R = MK.rules
	print(string.format("DUNK end %s %s home %d lost %d beach %d aboard %d down %d subs %d ferries %d medal %s t %.0f", won and "won" or "lost", why, Mission.Home, Mission.Lost, Mission.Beach, Mission.Aboard, Mission.Down, Mission.SubsSunk, Mission.FerriesFit,
		not won and "none" or Mission.Home >= R.gold and "gold" or Mission.Home >= R.silver and "silver" or "bronze", MK_Time()))
	if won then
		MK_End(true)
		for i = 1, 5 do luaObj_Completed("primary", i) end
		if Mission.FerriesFit == 2 then luaObj_Completed("secondary", 5) else luaObj_Failed("secondary", 5) end
		for i = 1, 4 do if luaObj_IsActive("secondary", i) then luaObj_Failed("secondary", i) end end
		if Mission.Pilot ~= "aboard" and luaObj_IsActive("hidden", 1) then luaObj_Failed("hidden", 1) end
		luaMissionCompletedNew(cam, text)
	else
		MK_End(false)
		luaObj_FailedAll(true)
		luaMissionFailedNew(cam, text)
	end
end
