--SceneFile="universe\Scenes\missions\newmis\ww2_cape_esperance.scn"
-- B20.12 NEWMIS3 (newmis layer, tools/newmis, module r3_esper.py): Battle of Cape Esperance, 11-12 October 1942, US side (night).
-- Rear Admiral Scott's Task Force 64 (player: two heavy and two light cruisers, five destroyers in one column) against Rear Admiral Goto's
-- Cruiser Division 6 (Aoba, Furutaka, Kinugasa, destroyers Fubuki and Hatsuyuki), which comes down from the north-west past Savo to shell
-- Henderson Field from off Lunga Point (point Bombard). History: Helena's radar saw the Japanese at ~25 km; Scott crossed their T; Goto took
-- the American ships for his own reinforcement group, ordered recognition signals instead of gunfire and was mortally wounded; Furutaka and
-- Fubuki were sunk, Aoba wrecked; Kinugasa (which with Hatsuyuki had turned the other way and kept fighting) badly damaged Boise; Duncan was
-- lost between both lines.
-- Here: the Japanese hold course and fire, and do not see the American ships, until they are hit or an American ship comes within 1.5 km
-- (lookouts, history ~5 km x 0.31); then each ship needs its own time to react (Goto's confusion: Aoba 100 s, Furutaka 75 s, Fubuki 60 s;
-- Kinugasa 40 s, Hatsuyuki 45 s). After two losses or with Aoba crippled they withdraw to the north-west (Kinugasa 2 minutes later).
-- The player's radar: a Japanese ship within 7.8 km of Helena or Boise (SG radar, 25 km x 0.31) is shown.
-- Balance (auto-play flights, big): R3 (no levers) all five Japanese sunk 3 minutes after the first hit, no US ship below 87 % -> TF 64 one
-- skill level down, Aoba / Kinugasa / Hatsuyuki keep 30 % hull for 6 minutes after the alert (the dark; history: they were hardly hit);
-- R5 (+ Japanese one level up) all five US destroyers lost -> Japanese at the difficulty's level; R6 / R8: won t=536 / 575, three van
-- destroyers lost, US cruisers 59-100 %.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc_esper.tsv).

NMT = {
	obj1 = "Stop the bombardment: no Japanese cruiser may reach the waters off Lunga Point",
	obj2 = "Sink at least two Japanese ships, at least one of them a cruiser",
	sec1 = "Sink Aoba, Admiral Goto's flagship",
	sec2 = "Do not lose a cruiser",
	hid1 = "Do not lose a destroyer",
	score1 = "Japanese ships sunk: #Mission.Sunk# of 5",
	score2 = "Ships lost: #Mission.Lost#",
	dlg_start = "San Francisco to Task Force 64: Japanese ships are coming down from the north-west. Keep the column and wait for the radar reports.",
	dlg_radar = "Helena reports a radar contact to the north-west: several ships, closing fast.",
	dlg_fire = "The first salvoes are hitting! The Japanese do not answer: they take us for their own ships.",
	dlg_seen = "The Japanese have sighted us, but they are flashing recognition signals: they take us for their own ships.",
	dlg_react = "The Japanese are firing back! Watch for their torpedoes.",
	dlg_goto = "Aoba is burning and her guns are silent. The Japanese are turning away to the north-west.",
	dlg_two = "Two Japanese ships are going down. Finish the job before the rest escape.",
	dlg_bombard = "A Japanese cruiser is closing on Lunga Point! Stop her before she shells Henderson Field.",
	win = "Task Force 64 has beaten Goto's cruisers off Cape Esperance. Henderson Field is safe tonight!",
	win_all = "All five Japanese ships sunk: a complete victory off Cape Esperance!",
	fail_bombard = "A Japanese cruiser is shelling Henderson Field. The bombardment has not been stopped.",
	fail_cruisers = "Task Force 64 has lost two cruisers and must withdraw.",
	fail_time = "Time has run out and the Japanese force has not been stopped.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaEsperInit")
end

function luaEsperInit(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "CapeEsperance"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(23)					-- Helena's radar contact 23:25, fire opened 23:46
	SetWeather("Clear")

	this.US = {}
	for _, n in ipairs({"Farenholt", "Duncan", "Laffey", "SanFrancisco", "Boise", "SaltLakeCity", "Helena", "Buchanan", "McCalla"}) do
		table.insert(this.US, FindEntity(n))
	end
	this.Lead = this.US[1]
	this.Flag = this.US[4]
	this.USCruisers = { this.US[4], this.US[5], this.US[6], this.US[7] }
	this.USDestroyers = { this.US[1], this.US[2], this.US[3], this.US[8], this.US[9] }
	this.Radar = { this.US[5], this.US[7] }		-- Boise and Helena carried the new SG search radar
	this.IJN = {}
	this.IJNNames = {"Aoba", "Furutaka", "Kinugasa", "Fubuki", "Hatsuyuki"}
	for i, n in ipairs(this.IJNNames) do
		local u = FindEntity(n)
		u.EsperName = n
		table.insert(this.IJN, u)
	end
	this.Bombard = FindEntity("Bombard")
	this.Withdraw = FindEntity("Withdraw")
	this.Aoba = this.IJN[1]
	this.Kinugasa = this.IJN[3]
	this.IJNCruisers = { this.IJN[1], this.IJN[2], this.IJN[3] }
	-- seconds from the alert to each ship's first shot (Goto's "friendly fire" confusion; Kinugasa and Hatsuyuki turned away on their own)
	this.React = { 90, 60, 25, 50, 30 }
	-- the dark: for Cover s after the alert Aoba, Kinugasa and Hatsuyuki do not drop below Floor hull (flight R3: all five sunk 3 minutes
	-- after the first hit, no American ship below 87 %; history: the American gunfire went mostly to Furutaka and Fubuki, and Kinugasa
	-- and Hatsuyuki, which turned away to port, were hardly hit)
	this.Cover = 360
	this.Floor = 0.3
	this.Covered = { true, false, true, false, true }
	this.SeeRange = 1500
	this.RadarRange = 7800
	this.BombardRange = 2000
	this.WarnRange = 7000
	this.TimeLimit = 30 * 60
	this.Sunk = 0
	this.Lost = 0

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "EsperBombard", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "EsperSink", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "EsperAoba", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "EsperCruisers", ["Text"] = NMT.sec2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {
			[1] = { ["ID"] = "EsperDestroyers", ["Text"] = NMT.hid1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_HIDDEN_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_start", "dlg_radar", "dlg_fire", "dlg_seen", "dlg_react", "dlg_goto", "dlg_two", "dlg_bombard"}) do
		this.Dialogues[k] = { ["sequence"] = { { ["message"] = NMT[k] } } }
	end

	SetThink(this, "luaEsper_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaEsperDialog(id)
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

function luaEsperSetup(this)
	luaNewmisSkills(this, this.US, this.IJN)
	-- TF 64 had trained for night action only briefly: one level below the game's usual "own" level (flight R5 with Cruiser Division 6 one
	-- level up as well: all five US destroyers lost - too hard)
	local down = { [SKILL_ELITE] = SKILL_SPVETERAN, [SKILL_SPVETERAN] = SKILL_SPNORMAL, [SKILL_SPNORMAL] = SKILL_STUN }
	for _, u in ipairs(this.US) do SetSkillLevel(u, down[this.SkillLevelOwn] or this.SkillLevelOwn) end
	-- Task Force 64: one column behind Farenholt on Scott's course to the south-west
	for i, u in ipairs(this.US) do
		RepairEnable(u, true)
		TorpedoEnable(u, true)
		if i > 1 then JoinFormation(u, this.Lead) end
	end
	NavigatorMoveOnPath(this.Lead, FindEntity("ScottRoute"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	-- Goto's force: column behind Aoba, guns trained fore and aft, the American ships unseen in the dark
	this.IJNHp = {}
	for i, u in ipairs(this.IJN) do
		RepairEnable(u, true)
		UnitHoldFire(u)
		TorpedoEnable(u, false)
		this.IJNHp[i] = GetHpPercentage(u)
		if i > 1 then JoinFormation(u, this.Aoba) end
	end
	NavigatorMoveOnPath(this.Aoba, FindEntity("GotoRoute"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	for _, u in ipairs(this.US) do pcall(SetForcedReconLevel, u, 0, PARTY_JAPANESE) end
	SetSelectedUnit(this.Flag)
	luaObj_Add("primary", 1)
	luaObj_Add("primary", 2)
	luaObj_Add("secondary", 1, this.Aoba)
	luaObj_Add("secondary", 2)
	for _, c in ipairs(this.IJNCruisers) do luaObj_AddUnit("primary", 2, c) end
	luaDelay(luaEsperFadeIn, 1.5)
	luaDelay(luaEsperStartDialog, 4)
	print("NEWMIS WW2CESP start")
end

function luaEsperFadeIn() Blackout(false, "", 1.5) end
function luaEsperStartDialog() luaEsperDialog("dlg_start") end

function luaEsperNearest(u, list)
	local best, bd = nil, nil
	for _, j in ipairs(list) do
		if not j.Dead then
			local d = luaGetDistance(u, j)
			if not bd or d < bd then best, bd = j, d end
		end
	end
	return best, bd
end

-- the radar: Japanese ships within RadarRange of Helena or Boise are shown to the player (every 5 s)
function luaEsperRadar(this, t)
	if t < (this.NextRadar or 0) then return end
	this.NextRadar = t + 5
	for _, j in ipairs(this.IJN) do
		if not j.Dead and not j.OnRadar then
			local _, d = luaEsperNearest(j, this.Radar)
			if d and d < this.RadarRange then
				j.OnRadar = true
				pcall(SetForcedReconLevel, j, 2, PARTY_ALLIED)
				if not this.RadarT then
					this.RadarT = t
					luaEsperDialog("dlg_radar")
					print(string.format("NEWMIS WW2CESP radar contact t %.0f d %.0f", t, d))
				end
			end
		end
	end
end

-- Goto's force: hit or an American ship within SeeRange -> alert; each ship opens fire React[i] s after the alert
function luaEsperWatch(this, t)
	if not this.Alert then
		local why = nil
		for i, u in ipairs(this.IJN) do
			if u.Dead or GetHpPercentage(u) < this.IJNHp[i] - 0.001 then why = "hit"; break end
			local _, d = luaEsperNearest(u, this.US)
			if d and d < this.SeeRange then why = "seen"; break end
		end
		if why then
			this.Alert = t
			for i, u in ipairs(this.IJN) do
				u.ReactAt = t + this.React[i]
				if this.Covered[i] then pcall(SetInvincible, u, this.Floor) end
			end
			luaEsperDialog(why == "hit" and "dlg_fire" or "dlg_seen")
			if not this.Action then this.Action = true; Music_Control_SetLevel(MUSIC_ACTION) end
			print(string.format("NEWMIS WW2CESP alert %s t %.0f", why, t))
		end
		return
	end
	if not this.Uncovered and t >= this.Alert + this.Cover then
		this.Uncovered = true
		for i, u in ipairs(this.IJN) do if this.Covered[i] and not u.Dead then pcall(SetInvincible, u, false) end end
		print(string.format("NEWMIS WW2CESP cover off t %.0f", t))
	end
	for _, u in ipairs(this.IJN) do
		if not u.Dead and not u.Fighting and t >= u.ReactAt then
			u.Fighting = true
			if not this.Visible then
				this.Visible = true		-- the gun flashes: from the first Japanese shot on, the American ships can be seen
				for _, a in ipairs(this.US) do if not a.Dead then pcall(ClearForcedReconLevel, a, PARTY_JAPANESE) end end
				luaEsperDialog("dlg_react")
			end
			if IsInFormation and IsInFormation(u) then LeaveFormation(u) end
			SetShipMaxSpeed(u, u.Class.MaxSpeed or 17)
			UnitFreeAttack(u)
			TorpedoEnable(u, true)
			pcall(NavigatorForceTorpedo, u, true)
			local a = luaEsperNearest(u, this.US)
			if a then NavigatorAttackMove(u, a, {}) end
			print(string.format("NEWMIS WW2CESP react %s t %.0f", u.EsperName or "?", t))
		end
	end
	-- withdrawal: two ships lost or Aoba crippled (Goto mortally wounded) -> the rest turn away to the north-west; Kinugasa 2 minutes later
	if not this.WithdrawT then
		local lost = 0
		for _, u in ipairs(this.IJN) do if u.Dead then lost = lost + 1 end end
		if lost >= 2 or this.Aoba.Dead or GetHpPercentage(this.Aoba) < 0.35 then
			this.WithdrawT = t
			luaEsperDialog("dlg_goto")
			print(string.format("NEWMIS WW2CESP withdraw t %.0f lost %d", t, lost))
		end
	end
	if t >= (this.NextOrder or 0) then
		this.NextOrder = t + 30
		for _, u in ipairs(this.IJN) do
			if not u.Dead and u.Fighting then
				local away = this.WithdrawT and (u ~= this.Kinugasa or t >= this.WithdrawT + 120)
				if away then
					if not u.Away then
						u.Away = true
						UnitFreeFire(u)
						SetShipMaxSpeed(u, u.Class.MaxSpeed or 17)
					end
					NavigatorMoveToPos(u, this.Withdraw)
				else
					UnitFreeAttack(u)
					TorpedoEnable(u, true)
					pcall(NavigatorForceTorpedo, u, true)
					local a = luaEsperNearest(u, this.US)
					if a then NavigatorAttackMove(u, a, {}) end
				end
			end
		end
	end
end

function luaEsperHp(list)
	local s = ""
	for _, u in ipairs(list) do s = s .. (u.Dead and "x" or string.format("%d", math.floor(GetHpPercentage(u) * 100 + 0.5))) .. " " end
	return s
end

function luaEsper_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		luaEsperSetup(this)
		return
	end
	local t = GameTime() - this.T0
	luaEsperRadar(this, t)
	luaEsperWatch(this, t)

	local sunk, sunkCA, lost, lostCA, lostDD = 0, 0, 0, 0, 0
	for i, u in ipairs(this.IJN) do if u.Dead then sunk = sunk + 1; if i <= 3 then sunkCA = sunkCA + 1 end end end
	for _, u in ipairs(this.USCruisers) do if u.Dead then lostCA = lostCA + 1 end end
	for _, u in ipairs(this.USDestroyers) do if u.Dead then lostDD = lostDD + 1 end end
	lost = lostCA + lostDD
	if sunk ~= this.Sunk or lost ~= this.Lost then print(string.format("NEWMIS WW2CESP sunk %d (CA %d) lost %d (CA %d) t %.0f", sunk, sunkCA, lost, lostCA, t)) end
	this.Sunk = sunk
	this.Lost = lost
	DisplayScores(1, 0, NMT.score1, NMT.score2)
	if t >= (this.NextStatus or 60) then
		this.NextStatus = t + 60
		print(string.format("NEWMIS WW2CESP m t=%d us %s| ijn %s| alert %s withdraw %s", t, luaEsperHp(this.US), luaEsperHp(this.IJN),
			tostring(this.Alert), tostring(this.WithdrawT)))
	end

	if this.Aoba.Dead and luaObj_GetSuccess("secondary", 1) == nil then luaObj_Completed("secondary", 1) end
	if lostCA >= 1 and luaObj_GetSuccess("secondary", 2) == nil then luaObj_Failed("secondary", 2) end
	if lostDD >= 1 then this.LostDD = true end

	-- the bombardment: a Japanese cruiser off Lunga Point
	for _, c in ipairs(this.IJNCruisers) do
		if not c.Dead then
			local d = luaGetDistance(c, this.Bombard)
			if d < this.WarnRange then luaEsperDialog("dlg_bombard") end
			if d < this.BombardRange then
				luaObj_Failed("primary", 1)
				luaEsperEnd(this, false, "bombard", NMT.fail_bombard)
				return
			end
		end
	end
	if lostCA >= 2 then
		luaEsperEnd(this, false, "cruisers", NMT.fail_cruisers)
		return
	end
	if sunk >= 2 and sunkCA >= 1 and not this.P2At then
		this.P2At = t
		luaObj_Completed("primary", 2, true)
		luaEsperDialog("dlg_two")
	end
	if sunk >= 5 then
		luaEsperEnd(this, true, "all", NMT.win_all)
		return
	end
	if this.P2At and t - this.P2At >= 240 then
		luaEsperEnd(this, true, "beaten", NMT.win)
		return
	end
	if t >= this.TimeLimit then
		if this.P2At then luaEsperEnd(this, true, "time", NMT.win) else luaEsperEnd(this, false, "time", NMT.fail_time) end
	end
end

function luaEsperEnd(this, won, why, text)
	this.EndMission = true
	local unit = this.Flag
	if unit.Dead then for _, u in ipairs(this.US) do if not u.Dead then unit = u; break end end end
	HideScoreDisplay(1, 0)
	if won then
		luaObj_Completed("primary", 1)
		if luaObj_GetSuccess("secondary", 1) == nil then luaObj_Failed("secondary", 1) end
		if luaObj_GetSuccess("secondary", 2) == nil then luaObj_Completed("secondary", 2) end
		if not this.LostDD then
			luaObj_Add("hidden", 1)
			luaObj_Completed("hidden", 1)
		end
		print(string.format("NEWMIS WW2CESP won %s t=%d", why, GameTime()))
		luaMissionCompletedNew(unit, text)
	else
		luaObj_FailedAll(true)
		print(string.format("NEWMIS WW2CESP lost %s t=%d", why, GameTime()))
		luaMissionFailedNew(unit, text)
	end
end
