--SceneFile="universe\Scenes\missions\newmis\ww2_savo_island.scn"
-- B20.8 NEWMIS (newmis layer, tools/newmis): Battle of Savo Island, 9 August 1942, Japanese side.
-- Mikawa's force (player) against the Allied screen west of Guadalcanal. The Allied groups do not know the Japanese are coming: they
-- patrol slowly with guns trained fore and aft until they see a Japanese ship close by, are hit, or a picket raises the alarm; then
-- they need a short time to man their guns (history: Canberra was hit before she fired; the northern group was attacked ~7 minutes later).
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc.tsv).

NMT = {
	obj1 = "Sink at least 3 of 5 Allied heavy cruisers in 40 minutes",
	obj2 = "Chokai must survive",
	sec1 = "Do not lose a cruiser",
	sec2 = "Sink all 5 heavy cruisers within 4 minutes of the third",
	score1 = "Allied heavy cruisers sunk: #Mission.Sunk# of 5",
	score2 = "Minutes to dawn: #Mission.Left#",
	dlg_start = "All ships, this is Chokai. We go in at full speed. Do not fire until the enemy is in sight.",
	dlg_picket = "A picket destroyer has seen us! The whole enemy screen will be warned.",
	dlg_south = "The southern enemy group is turning towards us!",
	dlg_north = "The northern enemy group is awake. They are coming round Savo.",
	dlg_three = "Three enemy cruisers are going down. Finish the rest, then we withdraw before dawn.",
	win = "Mikawa's cruisers have destroyed the Allied screen off Savo Island!",
	win_all = "All five Allied heavy cruisers sunk: a complete victory off Savo Island!",
	fail_chokai = "Chokai has been sunk!",
	fail_dawn = "Dawn is breaking: American carrier aircraft will find the force. The attack has failed.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaSavoInit")
end

function luaSavoInit(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "Savo"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_JAPANESE)
	SetDayTime(1)					-- the first shots were fired at 01:43
	SetWeather("Clear")

	this.IJN = {}
	for _, n in ipairs({"Chokai", "Aoba", "Kako", "Kinugasa", "Furutaka", "Tenryu", "Yubari", "Yunagi"}) do
		table.insert(this.IJN, FindEntity(n))
	end
	this.IJNCruisers = {}
	for i = 1, 7 do table.insert(this.IJNCruisers, this.IJN[i]) end
	this.Chokai = this.IJN[1]
	this.Cruisers = { FindEntity("Canberra"), FindEntity("Chicago"), FindEntity("Vincennes"), FindEntity("Quincy"), FindEntity("Astoria") }
	-- seeRange 1700 m = 5.5 km of history: the ships off Savo saw nothing until flares and shells fell on them from 4 to 7 km. It must stay below the
	-- distance from which Mikawa's lookouts let their guns speak at night (about 2300 m, [realism] night_fire), else the surprise is gone.
	-- react: seconds from the alarm to the first shot. Canberra was a wreck before her main guns spoke and Chicago hardly found a target: the southern group needs 75 s
	this.Groups = {
		{ name = "south", units = { FindEntity("Canberra"), FindEntity("Chicago"), FindEntity("Bagley"), FindEntity("Patterson") },
		  path = "SouthPatrol", seeRange = 1700, react = 75 },
		{ name = "north", units = { FindEntity("Vincennes"), FindEntity("Quincy"), FindEntity("Astoria"), FindEntity("Helm"), FindEntity("Wilson") },
		  path = "NorthPatrol", seeRange = 1700, react = 45 },
		{ name = "blue", units = { FindEntity("Blue") }, path = "BluePatrol", seeRange = 1500, react = 20, picket = true },
		{ name = "talbot", units = { FindEntity("RalphTalbot") }, path = "TalbotPatrol", seeRange = 1500, react = 20, picket = true },
	}
	this.Sunk = 0
	this.Left = 40
	this.TimeLimit = 40 * 60

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "SavoCruisers", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "SavoChokai", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "SavoNoLoss", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "SavoAllFive", ["Text"] = NMT.sec2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_start", "dlg_picket", "dlg_south", "dlg_north", "dlg_three"}) do
		this.Dialogues[k] = { ["sequence"] = { { ["message"] = NMT[k] } } }
	end

	SetThink(this, "luaSavo_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaSavoDialog(id)
	if Mission.Dialogues[id] and not Mission.Dialogues[id].printed then
		StartDialog(id, Mission.Dialogues[id])
		Mission.Dialogues[id].printed = true
	end
end

-- skill levels by difficulty, as the game's own missions (enemy: STUN / SPNORMAL / SPVETERAN, own: ELITE / SPVETERAN / SPNORMAL)
function luaNewmisSkills(this, own, foe)
	this.Difficulty = GetDifficulty and GetDifficulty() or 1
	this.SkillLevel = ({ [0] = SKILL_STUN, [1] = SKILL_SPNORMAL, [2] = SKILL_SPVETERAN })[this.Difficulty] or SKILL_SPNORMAL
	this.SkillLevelOwn = ({ [0] = SKILL_ELITE, [1] = SKILL_SPVETERAN, [2] = SKILL_SPNORMAL })[this.Difficulty] or SKILL_SPVETERAN
	for _, u in ipairs(own) do if not u.Dead then SetSkillLevel(u, this.SkillLevelOwn) end end
	for _, u in ipairs(foe) do if not u.Dead then SetSkillLevel(u, this.SkillLevel) end end
end

function luaSavoSetup(this)
	-- the Japanese were trained for night fighting (one level up, as the game's "own" levels); the Allied crews, at Condition II after two
	-- days at action stations, fight at the lowest level until they have been in action 5 minutes, then at the difficulty's level
	local foe = {}
	for _, g in ipairs(this.Groups) do for _, u in ipairs(g.units) do foe[#foe + 1] = u end end
	luaNewmisSkills(this, this.IJN, foe)
	for _, u in ipairs(foe) do SetSkillLevel(u, SKILL_STUN) end
	-- Japanese column: every ship follows Chokai; Chokai runs the historical route if the player does not steer
	for i, u in ipairs(this.IJN) do
		RepairEnable(u, true)
		TorpedoEnable(u, true)
		if i > 1 then JoinFormation(u, this.Chokai) end
	end
	NavigatorMoveOnPath(this.Chokai, FindEntity("IJNRoute"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	-- Allied groups: slow patrol, guns not manned
	for _, g in ipairs(this.Groups) do
		g.hp = {}
		for i, u in ipairs(g.units) do
			UnitHoldFire(u)
			TorpedoEnable(u, false)
			SetShipMaxSpeed(u, 6)
			g.hp[i] = GetHpPercentage(u)
			if i == 1 then NavigatorMoveOnPath(u, FindEntity(g.path), PATH_FM_CIRCLE, PATH_SM_JOIN) else JoinFormation(u, g.units[1]) end
		end
	end
	SetSelectedUnit(this.Chokai)
	luaObj_Add("primary", 1)
	luaObj_Add("primary", 2, this.Chokai, true)
	luaObj_Add("secondary", 1)
	luaObj_Add("secondary", 2)
	for _, c in ipairs(this.Cruisers) do luaObj_AddUnit("primary", 1, c) end
	luaDelay(luaSavoFadeIn, 1.5)
	luaDelay(luaSavoStartDialog, 4)
	print("NEWMIS WW2SAVO start")
end

function luaSavoFadeIn() Blackout(false, "", 1.5) end
function luaSavoStartDialog() luaSavoDialog("dlg_start") end

function luaSavoNearestIJN(u)
	local best, bd = nil, nil
	for _, j in ipairs(Mission.IJN) do
		if not j.Dead then
			local d = luaGetDistance(u, j)
			if not bd or d < bd then best, bd = j, d end
		end
	end
	return best, bd
end

-- a group sees the Japanese (a ship within its range) or is hit: it reacts after g.react seconds
function luaSavoWatch(this, t)
	for _, g in ipairs(this.Groups) do
		if not g.alert then
			for i, u in ipairs(g.units) do
				if not u.Dead then
					local _, d = luaSavoNearestIJN(u)
					if (d and d < g.seeRange) or GetHpPercentage(u) < g.hp[i] - 0.001 then
						luaSavoAlert(this, g, t, g.react)
						break
					end
				else
					luaSavoAlert(this, g, t, 5)
					break
				end
			end
		end
	end
	-- one group fighting warns the pickets; the northern group gets NO warning (history: Chicago never warned Vincennes' group, which was
	-- caught by surprise ten minutes later): it wakes only when it sees the Japanese or is hit, so they can be beaten one group at a time
	for _, g in ipairs(this.Groups) do
		if g.alert and not g.told then
			g.told = true
			for _, o in ipairs(this.Groups) do
				if not o.alert and o.name ~= "north" then luaSavoAlert(this, o, t, (g.picket and 60) or 90) end
			end
		end
	end
	for _, g in ipairs(this.Groups) do
		if g.alert and not g.fighting and t >= g.fightAt then luaSavoFight(this, g) end
		-- the first 5 minutes of a fight the Allied ships hold their course and only shoot back (history: Condition II, half the crews asleep,
		-- no orders from the absent Crutchley, ships blinded by the Japanese floatplanes' flares); then they turn on the nearest Japanese ship
		if g.fighting and t >= (g.nextOrder or (g.fightT + 300)) then
			g.nextOrder = t + 30
			for _, u in ipairs(g.units) do if not u.Dead then UnitFreeAttack(u); if not g.awake then SetSkillLevel(u, this.SkillLevel) end end end
			g.awake = true
			for _, u in ipairs(g.units) do
				if not u.Dead then
					local j = luaSavoNearestIJN(u)
					if IsInFormation and IsInFormation(u) then LeaveFormation(u) end
					if j then NavigatorAttackMove(u, j, {}) end
				end
			end
		end
	end
end

function luaSavoAlert(this, g, t, delay)
	if g.alert then return end
	g.alert = true
	g.fightAt = t + delay
	print(string.format("NEWMIS WW2SAVO alert %s t %.0f react %d", g.name, t, delay))
	if g.picket then luaSavoDialog("dlg_picket") end
end

function luaSavoFight(this, g)
	g.fighting = true
	g.fightT = GameTime() - this.T0
	for _, u in ipairs(g.units) do
		if not u.Dead then
			SetShipMaxSpeed(u, u.Class.MaxSpeed or 16)
			UnitFreeFire(u)
			TorpedoEnable(u, true)
		end
	end
	if g.name == "south" then luaSavoDialog("dlg_south") elseif g.name == "north" then luaSavoDialog("dlg_north") end
	if not this.Action then this.Action = true; Music_Control_SetLevel(MUSIC_ACTION) end
	print(string.format("NEWMIS WW2SAVO fight %s", g.name))
end

function luaSavo_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		luaSavoSetup(this)
		return
	end
	local t = GameTime() - this.T0
	luaSavoWatch(this, t)

	local sunk = 0
	for _, c in ipairs(this.Cruisers) do if c.Dead then sunk = sunk + 1 end end
	if sunk ~= this.Sunk then print(string.format("NEWMIS WW2SAVO sunk %d t %.0f", sunk, t)) end
	this.Sunk = sunk
	this.Left = math.max(0, math.ceil((this.TimeLimit - t) / 60))
	DisplayScores(1, 0, NMT.score1, NMT.score2)

	for _, u in ipairs(this.IJNCruisers) do
		if u.Dead and luaObj_GetSuccess("secondary", 1) == nil then luaObj_Failed("secondary", 1) end
	end
	if this.Chokai.Dead then
		luaSavoEnd(this, false, this.Chokai, NMT.fail_chokai)
		return
	end
	if sunk >= 3 and not this.ThreeAt then
		this.ThreeAt = t
		luaObj_Completed("primary", 1, true)
		luaSavoDialog("dlg_three")
	end
	if sunk >= 5 then
		luaObj_Completed("secondary", 2)
		luaSavoEnd(this, true, this.Chokai, NMT.win_all)
		return
	end
	if this.ThreeAt and t - this.ThreeAt >= 240 then
		luaSavoEnd(this, true, this.Chokai, NMT.win)
		return
	end
	if t >= this.TimeLimit then
		if this.ThreeAt then luaSavoEnd(this, true, this.Chokai, NMT.win) else luaSavoEnd(this, false, this.Chokai, NMT.fail_dawn) end
	end
end

function luaSavoEnd(this, won, unit, text)
	this.EndMission = true
	HideScoreDisplay(1, 0)
	if won then
		luaObj_Completed("primary", 2)
		if luaObj_GetSuccess("secondary", 1) == nil then luaObj_Completed("secondary", 1) end
		if luaObj_GetSuccess("secondary", 2) == nil then luaObj_Failed("secondary", 2) end
		print("NEWMIS WW2SAVO won " .. tostring(this.Sunk))
		luaMissionCompletedNew(unit, text)
	else
		luaObj_FailedAll(true)
		print("NEWMIS WW2SAVO lost " .. tostring(this.Sunk))
		luaMissionFailedNew(unit, text)
	end
end
