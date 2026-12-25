--SceneFile="universe\Scenes\missions\newmis\pw_p04_wolmido.scn"
-- B20.11 NEWMIS2 (newmis layer, tools/newmis): Post-War Campaign P04 "Sitting Ducks", Wolmi-do, 13 September 1950, US / Royal Navy side.
-- Two days before the Inchon landing six US destroyers steam up Flying Fish Channel and anchor close off Wolmi-do as bait: the North Korean
-- guns must give themselves away so that the destroyers and the cruisers further out (Toledo, Rochester, HMS Jamaica, HMS Kenya) can
-- knock them out. History: the batteries held fire until the destroyers opened fire, then hit Collett (nine times), Gurke and
-- Lyman K. Swenson; no ship was lost. Here: the batteries hold fire until a destroyer comes within 2 km of the water off Wolmi-do or a gun is hit;
-- the cruisers fire from stations in sight of the guns (B20.11 PW04, tools/newmis/missions.py).
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc.tsv).

NMT = {
	obj1 = "Silence at least six of the eight shore batteries",
	obj2 = "Do not lose more than one destroyer",
	sec1 = "Silence all eight shore batteries",
	sec2 = "Lose no ship",
	score1 = "Batteries silenced: #Mission.Silenced# of 8",
	score2 = "Ships lost: #Mission.Lost#",
	dlg_start = "Destroyers, follow Mansfield up the channel and anchor off Wolmi-do. Cruisers, stand by to fire on every gun that shows itself.",
	dlg_reveal = "Gun flashes on Wolmi-do and on the shore! The batteries have opened fire. All ships, return fire!",
	dlg_hit = "Collett is hit! Damage control parties to the engine room.",
	dlg_six = "Most of the batteries are silent. Finish off the last guns.",
	win = "The Wolmi-do batteries are silenced. The Marines can land on the morning tide of 15 September.",
	fail_lost = "Two destroyers have been lost. The bombardment group must pull back down the channel.",
	fail_time = "The tide is falling and the batteries are still firing. The bombardment has failed.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaP04Init")
end

function luaP04Init(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "Wolmido"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(13)					-- the destroyers anchored at about 12:45
	SetWeather("Clear")

	this.DD = {}
	for _, n in ipairs({"Mansfield", "DeHaven", "Swenson", "Collett", "Gurke", "Henderson"}) do table.insert(this.DD, FindEntity(n)) end
	this.CA = {}
	for _, n in ipairs({"Toledo", "Rochester", "Jamaica", "Kenya"}) do table.insert(this.CA, FindEntity(n)) end
	this.Ships = {}
	for _, u in ipairs(this.DD) do table.insert(this.Ships, u) end
	for _, u in ipairs(this.CA) do table.insert(this.Ships, u) end
	this.Lead = this.DD[1]
	this.Collett = this.DD[4]
	this.Bat = {}
	for i = 1, 8 do table.insert(this.Bat, FindEntity("Battery_" .. i)) end
	this.WolmiDo = FindEntity("WolmiDo")
	this.Anchorage = FindEntity("Anchorage")
	this.Silenced = 0
	this.Lost = 0
	this.RevealRange = 2000			-- a destroyer within 2 km of the water off Wolmi-do (B20.11 PW04, the new anchorage)
	this.TimeLimit = 35 * 60

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "P04Batteries", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "P04Destroyers", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "P04All", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "P04NoLoss", ["Text"] = NMT.sec2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_start", "dlg_reveal", "dlg_hit", "dlg_six"}) do
		this.Dialogues[k] = { ["sequence"] = { { ["message"] = NMT[k] } } }
	end

	SetThink(this, "luaP04_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaP04Dialog(id)
	if Mission.Dialogues[id] and not Mission.Dialogues[id].printed then
		StartDialog(id, Mission.Dialogues[id])
		Mission.Dialogues[id].printed = true
	end
end

function luaP04Setup(this)
	for i, u in ipairs(this.DD) do
		RepairEnable(u, true)
		TorpedoEnable(u, false)
		UnitFreeFire(u)			-- fire at will, keep the ordered course (free attack steered R2 ships at the guns and aground)
		pcall(ArtilleryEnable, u, true)	-- shore targets (flights R3/R4: with fire at will alone the ships ignored the guns on land)
		if i > 1 then JoinFormation(u, this.Lead) end
	end
	NavigatorMoveOnPath(this.Lead, FindEntity("DDRun"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	for _, u in ipairs(this.CA) do
		RepairEnable(u, true)
		TorpedoEnable(u, false)
		UnitFreeFire(u)			-- fire at will, keep the ordered course (free attack steered R2 ships at the guns and aground)
		pcall(ArtilleryEnable, u, true)
	end
	-- B20.11 PW04: each cruiser to its own firing station in sight of the guns (flights D1-D4, batteries still under the ground: only the cruisers' main guns engaged a
	-- shore battery, and only one they can see; from the old cruiser line they saw two of eight)
	for i, u in ipairs(this.CA) do NavigatorMoveToPos(u, FindEntity("CruiserStation" .. i)) end
	this.BatHp = {}
	for i, b in ipairs(this.Bat) do
		pcall(UnitHoldFire, b)
		this.BatHp[i] = luaP04Hp(b)
	end
	this.CollettHp = GetHpPercentage(this.Collett)
	SetSelectedUnit(this.Lead)
	luaObj_Add("primary", 1)
	luaObj_Add("primary", 2, this.DD, true)
	luaObj_Add("secondary", 1)
	luaObj_Add("secondary", 2)
	for _, b in ipairs(this.Bat) do luaObj_AddUnit("primary", 1, b) end
	luaDelay(luaP04FadeIn, 1.5)
	luaDelay(luaP04StartDialog, 4)
	print("NEWMIS PW04 start")
end

function luaP04FadeIn() Blackout(false, "", 1.5) end
function luaP04StartDialog() luaP04Dialog("dlg_start") end

function luaP04Hp(b)			-- a battery's hull fraction (pcall: LandFort)
	local ok, hp = pcall(GetHpPercentage, b)
	if ok and hp then return hp end
	return b.Dead and 0 or 1
end

function luaP04Down(b)
	if b.Dead then return true end
	if luaP04Hp(b) <= 0.01 then
		pcall(Kill, b, true)	-- a wrecked battery is killed outright, so the ships' fire moves on (flight R5: it stayed the target at 0 %)
		return true
	end
	return false
end

function luaP04Reveal(this, t)
	if this.Revealed then return end
	local why = nil
	for i, b in ipairs(this.Bat) do
		if luaP04Down(b) or luaP04Hp(b) < this.BatHp[i] - 0.001 then why = "hit" end
	end
	for _, u in ipairs(this.DD) do
		if not u.Dead and luaGetDistance(u, this.WolmiDo) < this.RevealRange then why = why or "range" end
	end
	if why then
		this.Revealed = true
		-- a gun that fires gives itself away: every battery is spotted for the Allied party from now on (flight R3: unspotted guns on land
		-- were never engaged - 1 of 8 silenced in 35 minutes)
		for _, b in ipairs(this.Bat) do
			if not luaP04Down(b) then pcall(UnitFreeFire, b); pcall(SetForcedReconLevel, b, 2, PARTY_ALLIED) end
		end
		luaP04Dialog("dlg_reveal")
		Music_Control_SetLevel(MUSIC_ACTION)
		print(string.format("NEWMIS PW04 reveal t %.0f %s", t, why))
	end
end

function luaP04_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		luaP04Setup(this)
		return
	end
	local t = GameTime() - this.T0
	luaP04Reveal(this, t)
	-- the destroyers anchor off Wolmi-do (flight R4: the leader ran on at full speed after the last path point)
	if not this.Anchored and not this.Lead.Dead and luaGetDistance(this.Lead, this.Anchorage) < 400 then
		this.Anchored = true
		NavigatorStop(this.Lead)
		-- the others leave the line for their own berths in the basin (flight R2: the column trailed back into the narrows and blocked the cruisers)
		for i = 2, 6 do
			local u = this.DD[i]
			if not u.Dead then
				pcall(LeaveFormation, u)
				NavigatorMoveToPos(u, FindEntity("DDStation" .. i))
			end
		end
		print(string.format("NEWMIS PW04 anchored t %.0f", t))
	end
	for i, u in ipairs(this.CA) do			-- stop on station
		if not u.Dead and not u.OnStation and luaGetDistance(u, FindEntity("CruiserStation" .. i)) < 300 then
			u.OnStation = true
			NavigatorStop(u)
			print(string.format("NEWMIS PW04 %s on station t %.0f", u.Name, t))
		end
	end
	if t >= (this.NextLog or 60) then
		this.NextLog = t + 60
		local s = ""
		for _, b in ipairs(this.Bat) do s = s .. string.format(" %.0f", luaP04Hp(b) * 100) end
		print(string.format("NEWMIS PW04 t %.0f lead to anchorage %.0f m, batteries%%%s", t, luaGetDistance(this.Lead, this.Anchorage), s))
	end
	if this.Revealed and not this.Collett.Dead and GetHpPercentage(this.Collett) < this.CollettHp - 0.05 then luaP04Dialog("dlg_hit") end

	local down, lostDD, lost = 0, 0, 0
	for _, b in ipairs(this.Bat) do if luaP04Down(b) then down = down + 1 end end
	for _, u in ipairs(this.DD) do if u.Dead then lostDD = lostDD + 1 end end
	for _, u in ipairs(this.Ships) do if u.Dead then lost = lost + 1 end end
	if down ~= this.Silenced then print(string.format("NEWMIS PW04 silenced %d t %.0f", down, t)) end
	this.Silenced = down
	this.Lost = lost
	DisplayScores(1, 0, NMT.score1, NMT.score2)

	if lost >= 1 and luaObj_GetSuccess("secondary", 2) == nil then luaObj_Failed("secondary", 2) end
	if lostDD >= 2 then
		luaP04End(this, false, this.Lead, NMT.fail_lost)
		return
	end
	if down >= 6 and not this.SixAt then
		this.SixAt = t
		luaObj_Completed("primary", 1, true)
		luaP04Dialog("dlg_six")
	end
	if down >= 8 then
		luaObj_Completed("secondary", 1)
		luaP04End(this, true, this.Lead, NMT.win)
		return
	end
	if this.SixAt and t - this.SixAt >= 300 then
		luaP04End(this, true, this.Lead, NMT.win)
		return
	end
	if t >= this.TimeLimit then
		if this.SixAt then luaP04End(this, true, this.Lead, NMT.win) else luaP04End(this, false, this.Lead, NMT.fail_time) end
	end
end

function luaP04End(this, won, unit, text)
	this.EndMission = true
	HideScoreDisplay(1, 0)
	if won then
		luaObj_Completed("primary", 2)
		if luaObj_GetSuccess("secondary", 1) == nil then luaObj_Failed("secondary", 1) end
		if luaObj_GetSuccess("secondary", 2) == nil then luaObj_Completed("secondary", 2) end
		print("NEWMIS PW04 won " .. tostring(this.Silenced))
		luaMissionCompletedNew(unit, text)
	else
		luaObj_FailedAll(true)
		print("NEWMIS PW04 lost " .. tostring(this.Silenced))
		luaMissionFailedNew(unit, text)
	end
end
