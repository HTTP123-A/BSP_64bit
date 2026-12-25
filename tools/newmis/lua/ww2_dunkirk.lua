--SceneFile="universe\Scenes\missions\newmis\ww2_dunkirk.scn"
-- WW2DUNK: Dunkirk, Operation Dynamo, June 1940 - British side. Plain version of the mission: one raid on the mole, the little ships load, the destroyers
-- take the last groups, all sail home on the middle route. The staged version (tools/missionkit: missions/ww2_dunkirk.json, lua/ww2_dunkirk.own.lua)
-- goes over it: five stages, three routes, checkpoints, quiet watches with a faster clock.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc_dunk.tsv).

NMT = {
	obj_p1 = "Bring at least 4,000 men home",
	obj_p2 = "Bring Royal Daffodil or Lady of Mann home above half hull",
	obj_p3 = "Shoot down at least 12 enemy planes",
	obj_p4 = "Sink at least one submarine",
	obj_p5 = "Choose a route and bring the ships past the safe line",
	obj_s1 = "Bring 5,200 men home",
	obj_s2 = "Bring 6,500 men home",
	obj_s3 = "Stop at the mole and take the last groups aboard",
	obj_s4 = "Sink two submarines",
	obj_s5 = "Bring both personnel ships home above half hull",
	obj_h1 = "Pick up the pilot of the last fighter",
	dlg_s1 = "Two personnel ships are loading at the mole. Stay near them and watch the sky and the sea.",
	dlg_s2 = "Small boats on the horizon! Keep the sea clear until they reach the beach.",
	dlg_s3 = "The little ships are loading. They lie still: keep the planes away from them.",
	dlg_s4 = "Now it is our turn. Stop beside the mole and take the last groups aboard. Leave when you think it is time.",
	dlg_s5 = "All ships are leaving. Sail to one of the three buoys to choose the route home.",
	score_men = "On the beach: #Mission.Beach#   Aboard: #Mission.Aboard#   Home: #Mission.Home#   Lost: #Mission.Lost#",
	score_pass = "Planes shot down: #Mission.Down# of #Mission.DownGoal#   Submarines sunk: #Mission.SubsSunk# of #Mission.SubsGoal#   Personnel ships in good state: #Mission.FerriesFit# of 2",
	dlg_flag = "Your ship is gone. You now command another destroyer.",
	win = "The ships are home. The army is saved to fight again.",
	fail_few = "Too few men can still be brought home.",
	fail_ferries = "Both personnel ships are lost or badly damaged.",
	fail_planes = "The ships are home, but too few enemy planes were shot down.",
	fail_subs = "No submarine was sunk. The way home is not safe for the ships that follow.",
	fail_ships = "All three destroyers are lost. Nobody covers the ships any more.",
}

function luaPrecacheUnits()
	for _, id in ipairs({ 877, 876, 166, 134, 193, 77, 234, 37, 988, 246, 989, 96, 95 }) do PrepareClass(id) end
end

function luaStageInit()
	CreateScript("luaDunkInit")
end

function luaDunkInit(this)
	Mission = this
	this.Name = "Dunkirk"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(10)
	SetWeather("Clear")
	this.Own = { FindEntity("Icarus"), FindEntity("Vanquisher"), FindEntity("Windsor") }
	this.Ferries = { FindEntity("RoyalDaffodil"), FindEntity("LadyOfMann") }
	this.Ships = {}
	for _, u in ipairs(this.Ferries) do table.insert(this.Ships, { u = u, men = 0, cap = 1400, rate = 180 }) end
	for _, u in ipairs(this.Own) do table.insert(this.Ships, { u = u, men = 0, cap = 900, rate = 240, own = true }) end
	this.Raids = {}
	this.Phase = 0
	this.OnBeach = 9000
	this.Beach, this.Aboard, this.Home, this.Lost = 9000, 0, 0, 0
	this.Down, this.DownGoal, this.SubsSunk, this.SubsGoal, this.FerriesFit = 0, 12, 0, 1, 2
	this.Subs = {}

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "DunkMen", ["Text"] = NMT.obj_p1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "DunkFerry", ["Text"] = NMT.obj_p2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 500 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[3] = { ["ID"] = "DunkPlanes", ["Text"] = NMT.obj_p3, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 500 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[4] = { ["ID"] = "DunkSub", ["Text"] = NMT.obj_p4, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 500 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[5] = { ["ID"] = "DunkRoute", ["Text"] = NMT.obj_p5, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "DunkSilver", ["Text"] = NMT.obj_s1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "DunkGold", ["Text"] = NMT.obj_s2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000, ["ScoreFailed"] = 0 },
			[3] = { ["ID"] = "DunkLast", ["Text"] = NMT.obj_s3, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
			[4] = { ["ID"] = "DunkSubs", ["Text"] = NMT.obj_s4, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
			[5] = { ["ID"] = "DunkBoth", ["Text"] = NMT.obj_s5, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {
			[1] = { ["ID"] = "DunkPilot", ["Text"] = NMT.obj_h1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_HIDDEN_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")
	SetThink(this, "luaDunk_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaDunkFadeIn() Blackout(false, "", 1.5) end
function luaDunkSay(k) StartDialog(k, { ["sequence"] = { { ["message"] = NMT[k] } } }) end

function luaDunkSpawn(names)
	local t = {}
	for _, n in ipairs(names) do
		local u = GenerateObject(n)
		if u then table.insert(t, u) end
	end
	return t
end

function luaDunkGo(u, x, z) if not u.Dead then NavigatorMoveToPos(u, { ["x"] = x, ["y"] = 0, ["z"] = z }) end end

-- planes of a raid: each squadron its own target, home when the bombs are gone
function luaDunkRaid(names, targets)
	for i, s in ipairs(luaDunkSpawn(names)) do table.insert(Mission.Raids, { u = s, i = i, targets = targets, n = luaGetSquadronPlaneNum(s) or 3 }) end
end
-- a submarine goes for the ship; it is one of those to sink
function luaDunkSub(name, target)
	local u = luaDunkSpawn({ name })[1]
	if u then table.insert(Mission.Subs, u); NavigatorAttackMove(u, target, {}) end
end
-- what counts for passing: planes shot down (not those that left the map), submarines sunk, personnel ships with half their hull
function luaDunkCounts(this)
	local down, subs, fit = 0, 0, 0
	for _, r in ipairs(this.Raids) do if r.u.Dead and r.u.KillReason ~= "exitzone" then down = down + r.n end end
	for _, u in ipairs(this.Subs) do if u.Dead then subs = subs + 1 end end
	for i = 1, 2 do local s = this.Ships[i]; if not s.u.Dead and (s.home or GetHpPercentage(s.u)) >= 0.5 then fit = fit + 1 end end
	this.Down, this.SubsSunk, this.FerriesFit = down, subs, fit
end
-- the player holds a living destroyer: after every loss the next one
function luaDunkFlag(this)
	local u = GetSelectedUnit()
	if u and not u.Dead then return end
	for _, o in ipairs(this.Own) do
		if not o.Dead then
			SetRoleAvailable(o, EROLF_ALL, PLAYER_ANY)
			SetSelectedUnit(o)
			luaDunkSay("dlg_flag")
			return
		end
	end
end
function luaDunkRaids()
	for _, r in ipairs(Mission.Raids) do
		if not r.u.Dead and not r.away then
			if table.getn(GetPayloads(r.u) or {}) == 0 then r.away = true; PilotRetreat(r.u)
			elseif not r.aim or r.aim.Dead then
				r.aim = nil
				for k = 1, table.getn(r.targets) do
					local x = r.targets[math.mod(r.i + k - 2, table.getn(r.targets)) + 1]
					if not r.aim and not x.Dead then r.aim = x end
				end
				if r.aim then PilotSetTarget(r.u, r.aim) else r.away = true; PilotRetreat(r.u) end
			end
		end
	end
end

function luaDunkPhase(this, n)
	this.Phase = n
	this.PhaseEnd = GameTime() + ({ 300, 900, 300, 360, 1500 })[n]
	luaDunkSay(({ "dlg_s1", "dlg_s2", "dlg_s3", "dlg_s4", "dlg_s5" })[n])
	print(string.format("NEWMIS WW2DUNK phase %d t %.0f", n, GameTime() - this.T0))
	if n == 1 then
		luaObj_Add("primary", 1)
		luaObj_Add("primary", 2)
		luaObj_Add("secondary", 1)
		luaObj_Add("secondary", 2)
		luaObj_Add("secondary", 4)
		luaObj_Add("secondary", 5)
		luaDunkRaid({ "StukaA1", "StukaA2" }, this.Ferries)
		luaObj_Add("primary", 3)
		luaObj_Add("primary", 4)
		luaDunkSub("U62", this.Ferries[2])
	elseif n == 2 then
		this.Little = luaDunkSpawn({ "Fyldea", "Olvina", "Saon", "Sundowner", "MasseyShaw", "NewBritannic", "Elvin", "DorrienRose", "Levenwood" })
		for i, u in ipairs(this.Little) do
			table.insert(this.Ships, { u = u, men = 0, cap = i >= 8 and 600 or i <= 3 and 250 or 80, rate = i >= 8 and 150 or 60 })
			luaDunkGo(u, 10650 + 170 * i, -4650 + 85 * i)
		end
	elseif n == 3 then
		luaDunkRaid({ "StukaB1", "StukaB2" }, this.Little)
	elseif n == 4 then
		luaObj_Add("secondary", 3)
		for _, u in ipairs(this.Ferries) do luaDunkGo(u, 9600, -2600) end
		for i = 2, 3 do luaDunkGo(this.Own[i], 9300 + 330 * (i - 1), -4980) end
		luaDunkRaid({ "StukaD1", "StukaD2" }, this.Own)
	elseif n == 5 then
		luaObj_Completed("secondary", 3)
		luaObj_Add("primary", 5, FindEntity("ExitX"))
		luaDunkSub("U9X", this.Ferries[1])
		for i, s in ipairs(this.Ships) do if s.u ~= GetSelectedUnit() then luaDunkGo(s.u, 7000 + 90 * i, 2300) end end
		luaDunkRaid({ "StukaE1", "StukaE2" }, this.Ferries)
	end
end

function luaDunkMen(this, dt)
	local gate, aboard, sea = FindEntity("ExitX"), 0, 0
	for _, s in ipairs(this.Ships) do
		if s.u.Dead then
			this.Lost = this.Lost + s.men
			s.men = 0
		elseif not s.home then
			local p = GetPosition(s.u)
			local near = p.x > 9300 and p.x < 12500 and p.z < -3900 + (p.x - 11900) * 0.55 + 250
			if this.Phase < 5 and near and (GetEntitySpeed(s.u) or 0) < 2 and (not s.own or this.Phase == 4) then
				local n = math.min(s.rate * dt / 60, this.OnBeach, s.cap - s.men)
				s.men = s.men + n
				this.OnBeach = this.OnBeach - n
			end
			if this.Phase == 5 and luaGetDistance(s.u, gate) < 900 then
				this.Home = this.Home + s.men
				s.men = 0
				s.home = GetHpPercentage(s.u)
			end
		end
		aboard = aboard + s.men
		if s.men >= 1 then sea = sea + 1 end
	end
	this.Beach, this.Aboard, this.AtSea = math.floor(this.OnBeach + 0.5), math.floor(aboard + 0.5), sea
end

function luaDunk_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	local now = GameTime()
	if not this.Started then
		this.Started = true
		this.T0 = now
		this.Last = now
		SetSelectedUnit(FindEntity("Icarus"))
		luaDelay(luaDunkFadeIn, 1.5)
		print("NEWMIS WW2DUNK start")
		return
	end
	if now - this.Last < 0.5 then return end
	if this.Phase == 0 then luaDunkPhase(this, 1) end
	luaDunkMen(this, now - this.Last)
	this.Last = now
	luaDunkRaids()
	if this.Phase < 5 and now >= this.PhaseEnd then luaDunkPhase(this, this.Phase + 1) end
	luaDunkCounts(this)
	luaDunkFlag(this)
	DisplayScores(1, 0, NMT.score_men, NMT.score_pass)
	local alive = 0
	for _, u in ipairs(this.Own) do if not u.Dead then alive = alive + 1 end end
	if alive == 0 then luaDunkEnd(this, false, "destroyers", NMT.fail_ships)
	elseif this.FerriesFit < 1 then luaDunkEnd(this, false, "ferries", NMT.fail_ferries)
	elseif this.Phase == 5 and (this.AtSea == 0 or now >= this.PhaseEnd) then
		this.Home = math.floor(this.Home + this.Aboard + 0.5)
		if this.Home >= 4000 and this.SubsSunk < 1 then luaDunkEnd(this, false, "submarines", NMT.fail_subs)
		elseif this.Home >= 4000 and this.Down < 12 then luaDunkEnd(this, false, "planes", NMT.fail_planes)
		elseif this.Home >= 4000 then luaDunkEnd(this, true, "home", NMT.win) else luaDunkEnd(this, false, "few", NMT.fail_few) end
	end
end

function luaDunkEnd(this, won, why, text)
	this.EndMission = true
	HideScoreDisplay(1, 0)
	local cam = FindEntity("Bastion")
	for _, s in ipairs(this.Ships) do if not s.u.Dead then cam = s.u end end
	print(string.format("NEWMIS WW2DUNK %s %s home %d t=%d", won and "won" or "lost", why, this.Home, GameTime()))
	if won then
		for i = 1, 5 do luaObj_Completed("primary", i) end
		if this.Home >= 5200 then luaObj_Completed("secondary", 1) else luaObj_Failed("secondary", 1) end
		if this.Home >= 6500 then luaObj_Completed("secondary", 2) else luaObj_Failed("secondary", 2) end
		local down = 0
		for _, r in ipairs(this.Raids) do if r.u.Dead and r.u.KillReason ~= "exitzone" then down = down + 1 end end
		if this.SubsSunk >= 2 then luaObj_Completed("secondary", 4) else luaObj_Failed("secondary", 4) end
		if this.FerriesFit == 2 then luaObj_Completed("secondary", 5) else luaObj_Failed("secondary", 5) end
		if table.getn(this.Raids) > 0 and down == table.getn(this.Raids) then					-- the plain version has no pilot in the water: every raider shot down counts
			luaObj_Add("hidden", 1)
			luaObj_Completed("hidden", 1)
		end
		luaMissionCompletedNew(cam, text)
	else
		luaObj_FailedAll(true)
		luaMissionFailedNew(cam, text)
	end
end
