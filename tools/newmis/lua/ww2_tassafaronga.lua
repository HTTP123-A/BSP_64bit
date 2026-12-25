--SceneFile="universe\Scenes\missions\newmis\ww2_tassafaronga.scn"
-- B20.11 NEWMIS2 (newmis layer, tools/newmis): Battle of Tassafaronga, 30 November 1942, Japanese side (night).
-- Rear Admiral Tanaka's eight destroyers (player) run down the Guadalcanal coast to drop supply drums off Tassafaronga. Task Force 67
-- (five cruisers, six destroyers) comes in from the east. History: the Americans saw the Japanese first on radar but took four minutes
-- to open fire; their torpedoes all missed; their gunfire sank Takanami, the ship nearest to them; the Japanese turned, fired about
-- 44 Type 93 torpedoes from the dark and hit Minneapolis, New Orleans, Pensacola and Northampton (Northampton sank).
-- Here: TF 67 holds fire until its radar range (7 km, 23 km x 0.31) and then needs 4 minutes (history: Wright's hesitation), or until
-- it is hit (45 s); then 4 minutes on Takanami only; its destroyers' torpedoes do not run (history: all missed). A cruiser counts as out
-- of action when sunk or below half hull. Balance (flights R2-R5: the destroyers died in 100 s of gun duel, no torpedo hit): no flagship
-- loss rule, 4 of 8 must survive; crews Elite vs Rookie; TF 67 does not evade torpedoes and only sees Takanami and ships within 2 km
-- (forced recon), and gives attack orders only against those (ng2_balance: before, the orders named the nearest destroyer, seen or not:
-- 4 of 6 flights lost, up to four destroyers sunk in 100 s from about 3 km; after: 8 of 9 won); TF 67 skill normal; until 5 min into the fight the unseen destroyers keep 35 % hull (SetInvincible floor, not Takanami);
-- the Japanese destroyers are told to use torpedoes once the fight starts.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc.tsv).

NMT = {
	obj1 = "Sink or cripple (below half hull) at least two of the five US cruisers within 35 minutes",
	obj2 = "Keep at least four of your eight destroyers afloat",
	sec1 = "Sink at least one American cruiser",
	sec2 = "Do not lose more than one destroyer",
	score1 = "Cruisers out of action: #Mission.KO# of 5",
	score2 = "Destroyers lost: #Mission.Lost#",
	dlg_start = "Naganami to all ships: we unload the drums off Tassafaronga. If the enemy appears, drop the drums and attack. Torpedoes first.",
	dlg_radar = "Enemy ships to the east! Their cruisers are turning onto a course parallel to ours.",
	dlg_fire = "The enemy has opened fire! Takanami is under heavy fire. All ships, turn and launch torpedoes!",
	dlg_hit = "Torpedo hits on an enemy cruiser! She is burning.",
	dlg_two = "Two enemy cruisers are out of action. Finish your attack and withdraw to the north-west.",
	win = "Tanaka's destroyers have beaten off Task Force 67 off Tassafaronga!",
	win_all = "All five American cruisers out of action: a complete victory off Tassafaronga!",
	fail_lost = "Most of the destroyer squadron has been lost. The run to Guadalcanal has failed.",
	fail_time = "Time has run out and the American cruisers are still fighting. The squadron must withdraw before aircraft from Henderson Field find it.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaTassaInit")
end

function luaTassaInit(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "Tassafaronga"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_JAPANESE)
	SetDayTime(23)					-- the first radar contact was at 23:06
	SetWeather("Clear")

	this.IJN = {}
	for _, n in ipairs({"Naganami", "Makinami", "Oyashio", "Kuroshio", "Kagero", "Kawakaze", "Suzukaze", "Takanami"}) do
		table.insert(this.IJN, FindEntity(n))
	end
	this.Naganami = this.IJN[1]
	this.Takanami = this.IJN[8]
	this.Cruisers = { FindEntity("Minneapolis"), FindEntity("NewOrleans"), FindEntity("Pensacola"), FindEntity("Honolulu"), FindEntity("Northampton") }
	this.US = {}
	for _, n in ipairs({"Fletcher", "Perkins", "Maury", "Drayton", "Minneapolis", "NewOrleans", "Pensacola", "Honolulu", "Northampton", "Lamson", "Lardner"}) do
		table.insert(this.US, FindEntity(n))
	end
	this.USLead = this.US[1]
	this.USCruisers = {}
	for i = 5, 9 do table.insert(this.USCruisers, this.US[i]) end
	this.USVan = { this.US[1], this.US[2], this.US[3], this.US[4] }
	this.USRear = { this.US[10], this.US[11] }
	this.KO = 0
	this.Lost = 0
	this.RadarRange = 7000
	this.React = 240
	this.Focus = 240
	this.TimeLimit = 35 * 60

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "TassaCruisers", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "TassaAfloat", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "TassaSink", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "TassaLosses", ["Text"] = NMT.sec2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_start", "dlg_radar", "dlg_fire", "dlg_hit", "dlg_two"}) do
		this.Dialogues[k] = { ["sequence"] = { { ["message"] = NMT[k] } } }
	end

	SetThink(this, "luaTassa_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaTassaDialog(id)
	if Mission.Dialogues[id] and not Mission.Dialogues[id].printed then
		StartDialog(id, Mission.Dialogues[id])
		Mission.Dialogues[id].printed = true
	end
end

function luaTassaSetup(this)
	for i, u in ipairs(this.IJN) do
		RepairEnable(u, true)
		TorpedoEnable(u, true)
		if i > 1 then JoinFormation(u, this.Naganami) end
	end
	NavigatorMoveOnPath(this.Naganami, FindEntity("TanakaRoute"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	this.USHp = {}
	for i, u in ipairs(this.US) do
		RepairEnable(u, true)
		UnitHoldFire(u)
		TorpedoEnable(u, false)
		NavigatorSetTorpedoEvasion(u, false)	-- history: nobody in TF 67 saw the torpedo tracks coming
		pcall(SetSkillLevel, u, SKILL_SPNORMAL)
		this.USHp[i] = GetHpPercentage(u)
		if i > 1 then JoinFormation(u, this.USLead) end
	end
	NavigatorMoveOnPath(this.USLead, FindEntity("TF67Route"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	SetSelectedUnit(this.Naganami)
	luaObj_Add("primary", 1)
	luaObj_Add("primary", 2)
	luaObj_Add("secondary", 1)
	luaObj_Add("secondary", 2)
	for _, c in ipairs(this.Cruisers) do luaObj_AddUnit("primary", 1, c) end
	luaDelay(luaTassaFadeIn, 1.5)
	luaDelay(luaTassaStartDialog, 4)
	print("NEWMIS WW2TASS start")
end

function luaTassaFadeIn() Blackout(false, "", 1.5) end
function luaTassaStartDialog() luaTassaDialog("dlg_start") end

function luaTassaNearestIJN(u, seen)			-- seen: only those TF 67 sees (luaTassaNight)
	local best, bd = nil, nil
	for _, j in ipairs(Mission.IJN) do
		if not j.Dead and (j.Seen or not seen) then
			local d = luaGetDistance(u, j)
			if not bd or d < bd then best, bd = j, d end
		end
	end
	return best, bd
end

function luaTassaOut(c)
	return c.Dead or GetHpPercentage(c) < 0.5
end

-- TF 67: radar contact -> fire after React s (hit: after 20 s); then every 30 s each ship attacks the nearest Japanese destroyer
function luaTassaWatch(this, t)
	if not this.Alert then
		for i, u in ipairs(this.US) do
			if not u.Dead then
				local _, d = luaTassaNearestIJN(u)
				local hit = GetHpPercentage(u) < this.USHp[i] - 0.001
				if hit or (d and d < this.RadarRange) then
					this.Alert = true
					this.FireAt = t + (hit and 90 or this.React)
					print(string.format("NEWMIS WW2TASS alert t %.0f %s", t, hit and "hit" or "radar"))
					luaTassaDialog("dlg_radar")
					break
				end
			end
		end
	end
	if this.Alert and not this.Fighting then
		local hitNow = false
		for i, u in ipairs(this.US) do if not u.Dead and GetHpPercentage(u) < this.USHp[i] - 0.001 then hitNow = true end end
		if hitNow and this.FireAt > t + 90 then this.FireAt = t + 90 end
		if t >= this.FireAt then
			this.Fighting = true
			this.FightT = t
			local lead = nil
			for _, u in ipairs(this.USCruisers) do
				if not u.Dead then
					if IsInFormation and IsInFormation(u) then LeaveFormation(u) end
					SetShipMaxSpeed(u, u.Class.MaxSpeed or 16)
					UnitFreeFire(u)
					if not lead then lead = u; NavigatorMoveOnPath(u, FindEntity("TF67Route"), PATH_FM_SIMPLE, PATH_SM_JOIN) else JoinFormation(u, lead) end
				end
			end
			-- history: the van destroyers fired their torpedoes (all missed) and cleared off to the north-west; the rear two turned away
			-- confused. Here they hold fire and leave for 8 minutes, then come back into the fight
			for _, set in ipairs({ { this.USVan, "VanAway" }, { this.USRear, "RearAway" } }) do
				for _, u in ipairs(set[1]) do
					if not u.Dead then
						if IsInFormation and IsInFormation(u) then LeaveFormation(u) end
						SetShipMaxSpeed(u, u.Class.MaxSpeed or 16)
						UnitHoldFire(u)
						NavigatorMoveToPos(u, FindEntity(set[2]))
					end
				end
			end
			-- history: the cruisers' first salvoes went to the nearest Japanese ship, Takanami
			if not this.Takanami.Dead then
				for _, c in ipairs(this.Cruisers) do if not c.Dead then SetFireTarget(c, this.Takanami) end end
			end
			luaTassaDialog("dlg_fire")
			Music_Control_SetLevel(MUSIC_ACTION)
			print(string.format("NEWMIS WW2TASS fight t %.0f", t))
		end
	end
	-- history: for the first minutes nearly all the American gunfire went to Takanami, the ship nearest to them and the only one firing
	-- her guns; the others launched torpedoes unseen. Here: 4 minutes on Takanami (every 15 s), the ships keep their course
	if this.Fighting and t < this.FightT + this.Focus and not this.Takanami.Dead then
		if t >= (this.NextFocus or 0) then
			this.NextFocus = t + 15
			for _, u in ipairs(this.USCruisers) do if not u.Dead then SetFireTarget(u, this.Takanami) end end
		end
		return
	end
	if this.Fighting and t >= (this.NextOrder or 0) then
		this.NextOrder = t + 30
		local back = t >= this.FightT + 480
		for _, u in ipairs(this.US) do
			local dd = false
			for _, v in ipairs(this.USVan) do if v == u then dd = true end end
			for _, v in ipairs(this.USRear) do if v == u then dd = true end end
			if not u.Dead and (back or not dd) then
				if luaTassaOut(u) and GetHpPercentage(u) < 0.5 then
					-- a crippled cruiser stops fighting and limps towards Tulagi (history: three bows blown off)
					UnitHoldFire(u)
					SetShipMaxSpeed(u, 3)
				else
					-- history: after the first minutes the American ships had no targets left and their fire died away. A ship attacks what
					-- TF 67 sees; without that a cruiser keeps the course of the force, a destroyer comes back towards the last gun flashes
					local j = luaTassaNearestIJN(u, true)
					if j then
						if IsInFormation and IsInFormation(u) then LeaveFormation(u) end
						u.Hunting = true
						UnitFreeAttack(u)
						NavigatorAttackMove(u, j, {})
					else
						UnitFreeFire(u)
						j = dd and luaTassaNearestIJN(u)
						if j then NavigatorMoveToPos(u, GetPosition(j))
						elseif u.Hunting then NavigatorMoveOnPath(u, FindEntity("TF67Route"), PATH_FM_SIMPLE, PATH_SM_JOIN) end
						u.Hunting = false
					end
				end
			end
		end
	end
end

-- Tanaka's order "torpedoes first": from the radar contact on, every 30 s each Japanese destroyer is told to use its torpedoes
-- (flights R4/R5: left to themselves the destroyers fought with guns at 5 km and no torpedo hit)
function luaTassaTorpedoes(this, t)
	if not this.Fighting or t < (this.NextTorp or 0) then return end
	this.NextTorp = t + 30
	for _, u in ipairs(this.IJN) do
		if not u.Dead then
			TorpedoEnable(u, true)
			pcall(NavigatorForceTorpedo, u, true)
		end
	end
end

-- the night: TF 67 sees on its gun directors only Takanami (she fired her guns, history) and any destroyer that comes within 2 km;
-- the rest are radar blips it cannot shoot at (history: almost every American shell went to Takanami). Every 10 s.
function luaTassaNight(this, t)
	if t < (this.NextNight or 0) then return end
	this.NextNight = t + 10
	-- the dark: until 5 minutes into the fight the destroyers TF 67 cannot see do not drop below 35 % hull (flights R4-R6: three to
	-- five destroyers lost in the first 90 s; history: only Takanami was hit). Takanami is not covered.
	local cover = not this.Fighting or t < this.FightT + 300
	if cover ~= this.Cover then
		this.Cover = cover
		for _, u in ipairs(this.IJN) do
			if not u.Dead and u ~= this.Takanami then pcall(SetInvincible, u, cover and 0.35 or false) end
		end
		print(string.format("NEWMIS WW2TASS night cover %s t %.0f", tostring(cover), t))
	end
	for _, u in ipairs(this.IJN) do
		if not u.Dead then
			local near = false
			for _, a in ipairs(this.US) do if not a.Dead and luaGetDistance(u, a) < 2000 then near = true; break end end
			local seen = near or (u == this.Takanami and this.Fighting)
			if seen ~= u.Seen then
				u.Seen = seen
				pcall(SetForcedReconLevel, u, seen and 2 or 0, PARTY_ALLIED)
			end
		end
	end
end

function luaTassa_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		luaTassaSetup(this)
		return
	end
	local t = GameTime() - this.T0
	luaTassaWatch(this, t)
	luaTassaTorpedoes(this, t)
	luaTassaNight(this, t)

	local ko, sunk, lost = 0, 0, 0
	for _, c in ipairs(this.Cruisers) do
		if luaTassaOut(c) then ko = ko + 1 end
		if c.Dead then sunk = sunk + 1 end
	end
	for _, u in ipairs(this.IJN) do if u.Dead then lost = lost + 1 end end
	if ko ~= this.KO then print(string.format("NEWMIS WW2TASS ko %d sunk %d t %.0f", ko, sunk, t)); if ko > this.KO then luaTassaDialog("dlg_hit") end end
	this.KO = ko
	this.Lost = lost
	DisplayScores(1, 0, NMT.score1, NMT.score2)

	if sunk >= 1 and luaObj_GetSuccess("secondary", 1) == nil then luaObj_Completed("secondary", 1) end
	if lost >= 2 and luaObj_GetSuccess("secondary", 2) == nil then luaObj_Failed("secondary", 2) end
	if lost >= 5 then
		luaTassaEnd(this, false, this.Naganami, NMT.fail_lost)
		return
	end
	if ko >= 2 and not this.TwoAt then
		this.TwoAt = t
		luaObj_Completed("primary", 1, true)
		luaTassaDialog("dlg_two")
	end
	if ko >= 5 then
		luaTassaEnd(this, true, this.Naganami, NMT.win_all)
		return
	end
	if this.TwoAt and t - this.TwoAt >= 240 then
		luaTassaEnd(this, true, this.Naganami, NMT.win)
		return
	end
	if t >= this.TimeLimit then
		if this.TwoAt then luaTassaEnd(this, true, this.Naganami, NMT.win) else luaTassaEnd(this, false, this.Naganami, NMT.fail_time) end
	end
end

function luaTassaEnd(this, won, unit, text)
	this.EndMission = true
	if unit.Dead then for _, u in ipairs(this.IJN) do if not u.Dead then unit = u; break end end end
	HideScoreDisplay(1, 0)
	if won then
		luaObj_Completed("primary", 2)
		if luaObj_GetSuccess("secondary", 1) == nil then luaObj_Failed("secondary", 1) end
		if luaObj_GetSuccess("secondary", 2) == nil then luaObj_Completed("secondary", 2) end
		print("NEWMIS WW2TASS won " .. tostring(this.KO))
		luaMissionCompletedNew(unit, text)
	else
		luaObj_FailedAll(true)
		print("NEWMIS WW2TASS lost " .. tostring(this.KO))
		luaMissionFailedNew(unit, text)
	end
end
