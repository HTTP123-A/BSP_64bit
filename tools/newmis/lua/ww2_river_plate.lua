--SceneFile="universe\Scenes\missions\newmis\ww2_river_plate.scn"
-- B20.8 NEWMIS (newmis layer, tools/newmis): Battle of the River Plate, 13 December 1939, Royal Navy side.
-- Commodore Harwood's Force G (Exeter, Ajax, Achilles) against the Admiral Graf Spee. As in history the British split to divide her fire;
-- Graf Spee first concentrates on Exeter. Once badly hurt she breaks off and runs west for Montevideo.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc.tsv).

NMT = {
	obj1 = "Damage Admiral Graf Spee until she breaks off the action",
	obj2 = "Keep at least two of your three cruisers afloat",
	sec1 = "Sink Admiral Graf Spee before she reaches the River Plate",
	score1 = "Admiral Graf Spee hull: #Mission.SpeeHp#%",
	score2 = "Distance to Montevideo: #Mission.SpeeKm# km",
	dlg_start = "Enemy in sight: it is a pocket battleship. Exeter, haul out to the west. Ajax and Achilles, follow me to the north-east.",
	dlg_exeter = "Graf Spee is concentrating her fire on Exeter!",
	dlg_run = "Graf Spee has turned away to the west under smoke. She is making for the River Plate!",
	win_sunk = "Admiral Graf Spee has been sunk!",
	win_run = "Admiral Graf Spee has run into Montevideo. She will never come out to fight again.",
	fail_lost = "Two of your cruisers are lost. Force G can no longer fight.",
	fail_time = "Graf Spee has escaped into the South Atlantic.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaPlateInit")
end

function luaPlateInit(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "RiverPlate"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(7)					-- Graf Spee was sighted at 06:14 and opened fire at 06:18
	SetWeather("Clear")

	this.Exeter = FindEntity("Exeter")
	this.Ajax = FindEntity("Ajax")
	this.Achilles = FindEntity("Achilles")
	this.RN = { this.Exeter, this.Ajax, this.Achilles }
	this.Spee = FindEntity("GrafSpee")
	this.Port = FindEntity("Montevideo")
	this.SpeeHp = 100
	this.SpeeKm = 0
	this.TimeLimit = 35 * 60
	this.RunAt = 0.65			-- hull fraction at which she breaks off (history: about 70 hits; the fuel purifier was wrecked, Langsdorff ran early)

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "PlateDamage", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "PlateAfloat", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "PlateSink", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_start", "dlg_exeter", "dlg_run"}) do
		this.Dialogues[k] = { ["sequence"] = { { ["message"] = NMT[k] } } }
	end

	SetThink(this, "luaPlate_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaPlateDialog(id)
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

function luaPlateSetup(this)
	luaNewmisSkills(this, this.RN, { this.Spee })
	for _, u in ipairs(this.RN) do
		RepairEnable(u, true)
		TorpedoEnable(u, true)
		UnitFreeAttack(u)
	end
	JoinFormation(this.Achilles, this.Ajax)
	NavigatorAttackMove(this.Ajax, this.Spee, {})
	UnitFreeAttack(this.Spee)
	TorpedoEnable(this.Spee, true)
	SetFireTarget(this.Spee, this.Exeter)
	NavigatorAttackMove(this.Spee, this.Exeter, {})
	SetSelectedUnit(this.Exeter)
	luaObj_Add("primary", 1, this.Spee)
	luaObj_Add("primary", 2, this.RN, true)
	luaObj_Add("secondary", 1)
	luaDelay(luaPlateFadeIn, 1.5)
	luaDelay(luaPlateStartDialog, 4)
	print("NEWMIS WW2RPLT start")
end

function luaPlateFadeIn() Blackout(false, "", 1.5) end
function luaPlateStartDialog() luaPlateDialog("dlg_start") end

function luaPlateNearestRN(u)
	local best, bd = nil, nil
	for _, r in ipairs(Mission.RN) do
		if not r.Dead then
			local d = luaGetDistance(u, r)
			if not bd or d < bd then best, bd = r, d end
		end
	end
	return best, bd
end

function luaPlate_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		luaPlateSetup(this)
		return
	end
	local t = GameTime() - this.T0

	local lost = 0
	for _, u in ipairs(this.RN) do if u.Dead then lost = lost + 1 end end
	if lost >= 2 then
		luaPlateEnd(this, false, this.Spee, NMT.fail_lost)
		return
	end
	if this.Spee.Dead then
		if not this.Running then luaObj_Completed("primary", 1, true) end
		luaObj_Completed("secondary", 1)
		luaPlateEnd(this, true, this.Spee, NMT.win_sunk)
		return
	end

	local hp = GetHpPercentage(this.Spee)
	this.SpeeHp = math.floor(hp * 100 + 0.5)
	this.SpeeKm = math.floor(luaGetDistance(this.Spee, this.Port) / 500 + 0.5)	-- map shows 1 km per 500 m (scale plan)
	DisplayScores(1, 0, NMT.score1, NMT.score2)

	if not this.Running then
		if t > 60 and not this.Said then this.Said = true; luaPlateDialog("dlg_exeter"); Music_Control_SetLevel(MUSIC_ACTION) end
		-- Harwood's split worked: after the first 2 minutes on Exeter she shifts her main battery between Exeter and the nearest light cruiser
		-- every minute (history: her turrets divided their fire), so no single cruiser takes all of it
		if t >= (this.NextTarget or 120) then
			this.NextTarget = t + 60
			this.Shift = not this.Shift
			local r = luaPlateNearestRN(this.Spee)
			if this.Shift and r == this.Exeter then
				local a, b = this.Ajax, this.Achilles
				if a.Dead then r = b elseif b.Dead then r = a else r = (luaGetDistance(this.Spee, a) < luaGetDistance(this.Spee, b)) and a or b end
			elseif not this.Shift and not this.Exeter.Dead then
				r = this.Exeter
			end
			if r and not r.Dead then SetFireTarget(this.Spee, r); NavigatorAttackMove(this.Spee, r, {}) end
		end
		if hp <= this.RunAt then
			this.Running = true
			this.RunT = t
			luaObj_Completed("primary", 1, true)
			NavigatorMoveToPos(this.Spee, this.Port)
			luaPlateDialog("dlg_run")
			print(string.format("NEWMIS WW2RPLT run hp %.2f t %.0f", hp, t))
		end
	else
		if t >= (this.NextTarget or 0) then
			this.NextTarget = t + 45
			-- running west under smoke: she answers only ships that close within 6 km (history: one hit on Ajax during the chase)
			local r, d = luaPlateNearestRN(this.Spee)
			if r and d < 6000 then UnitFreeFire(this.Spee); SetFireTarget(this.Spee, r) else UnitHoldFire(this.Spee) end
			NavigatorMoveToPos(this.Spee, this.Port)
		end
		if luaGetDistance(this.Spee, this.Port) < 800 then
			luaObj_Failed("secondary", 1)
			luaPlateEnd(this, true, this.Spee, NMT.win_run)
			return
		end
	end
	if t >= this.TimeLimit then
		if this.Running then
			luaObj_Failed("secondary", 1)
			luaPlateEnd(this, true, this.Spee, NMT.win_run)
		else
			luaPlateEnd(this, false, this.Spee, NMT.fail_time)
		end
	end
end

function luaPlateEnd(this, won, unit, text)
	this.EndMission = true
	HideScoreDisplay(1, 0)
	if won then
		luaObj_Completed("primary", 2)
		print("NEWMIS WW2RPLT won")
		luaMissionCompletedNew(unit, text)
	else
		luaObj_FailedAll(true)
		print("NEWMIS WW2RPLT lost")
		luaMissionFailedNew(unit, text)
	end
end
