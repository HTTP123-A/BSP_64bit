--SceneFile="universe\Scenes\missions\newmis\ww2_okinawa.scn"
-- WW2OKIN: Okinawa, Operation Iceberg, 1 April 1945 - US side, on the stock Okinawa map (97 x 61 km). Plain version of the mission: three battles one after
-- the other. The staged version (tools/missionkit: missions/ww2_okinawa.json, lua/ww2_okinawa.own.lua) goes over it: five stages, quiet searches with a
-- faster clock, checkpoints, effects of what was destroyed.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc_okin.tsv).

NMT = {
	obj_p1 = "Destroy at least five of the eight outer positions: batteries and lookout posts",
	obj_p2 = "Keep at least three of the five transports afloat",
	obj_p3 = "Keep at least two of the three carriers afloat",
	obj_p4 = "Knock out at least four of the eight installations: airfields, fuel tanks, boat yards",
	obj_p5 = "Find the Yamato force",
	obj_p6 = "Take or destroy the Japanese headquarters",
	obj_p7 = "Sink Yamato",
	obj_s1 = "Sink the Japanese submarines",
	obj_s2 = "Destroy both airfields",
	obj_s3 = "Destroy all four fuel tanks",
	obj_h1 = "Sink every ship of the Yamato force",
	dlg_s1 = "The guns on the south-west coast must go first. Stay beyond their range and let the battleships do the work.",
	dlg_s2 = "Submarines are waiting on the transports' way north. Destroyers to the front, slow down and listen.",
	dlg_s3 = "Now the airfields, the fuel tanks and the boat yards. What you destroy here will be missing from the last battle.",
	dlg_s4 = "Yamato has left the Inland Sea. Search to the north with scout planes. Threadfin is on watch there.",
	dlg_s5 = "Yamato force sighted! Stop her before she reaches the transports, and take the headquarters.",
	score_outer = "Outer positions left: #Mission.OuterLeft#",
	score_inst = "Installations destroyed: #Mission.InstDead# of 8",
	score_yamato = "Yamato hull: #Mission.YamHp#%",
	win = "The headquarters of Okinawa has fallen and Yamato is on the bottom of the sea.",
	fail_transports = "Too many transports are lost. The landing is called off.",
	fail_carriers = "Too many carriers are lost. The fleet must withdraw.",
	fail_time = "The landing has taken too long. The fleet must withdraw.",
}

function luaPrecacheUnits()
	for _, id in ipairs({ 81, 255, 71, 14, 276, 289, 43, 150, 45, 46, 103 }) do PrepareClass(id) end
end

function luaStageInit()
	CreateScript("luaOkinInit")
end

function luaOkinFind(pre, n)
	local t = {}
	for i = 1, n do t[i] = FindEntity(pre .. i) end
	return t
end

function luaOkinInit(this)
	Mission = this
	this.Name = "Okinawa"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(8)
	SetWeather("Clear")
	this.Carriers = { FindEntity("Hornet"), FindEntity("Bennington"), FindEntity("BelleauWood") }
	this.Transports = { FindEntity("Sarasota"), FindEntity("Sherburne"), FindEntity("Clinton"), FindEntity("Burleigh"), FindEntity("CharlesCarroll") }
	this.Outer = luaOkinFind("Battery_", 6)
	table.insert(this.Outer, FindEntity("Lookout_1"))
	table.insert(this.Outer, FindEntity("Lookout_2"))
	this.Installations = luaOkinFind("Depot_", 4)
	for _, n in ipairs({ FindEntity("AirField01"), FindEntity("AirField02"), FindEntity("Shipyard01"), FindEntity("Shipyard02") }) do table.insert(this.Installations, n) end
	this.HQ = FindEntity("CommandStation_South")
	this.Force = {}
	this.Subs = {}
	this.Phase = 0
	this.OuterLeft, this.InstDead, this.YamHp = 8, 0, 100
	this.TimeLimit = 4800

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "OkinOuter", ["Text"] = NMT.obj_p1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "OkinTransports", ["Text"] = NMT.obj_p2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[3] = { ["ID"] = "OkinCarriers", ["Text"] = NMT.obj_p3, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[4] = { ["ID"] = "OkinInstall", ["Text"] = NMT.obj_p4, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[5] = { ["ID"] = "OkinFind", ["Text"] = NMT.obj_p5, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 500 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[6] = { ["ID"] = "OkinHQ", ["Text"] = NMT.obj_p6, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[7] = { ["ID"] = "OkinYamato", ["Text"] = NMT.obj_p7, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "OkinSubs", ["Text"] = NMT.obj_s1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "OkinFields", ["Text"] = NMT.obj_s2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
			[3] = { ["ID"] = "OkinFuel", ["Text"] = NMT.obj_s3, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {
			[1] = { ["ID"] = "OkinForce", ["Text"] = NMT.obj_h1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_HIDDEN_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")
	SetThink(this, "luaOkin_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaOkinFadeIn() Blackout(false, "", 1.5) end
function luaOkinSay(k) StartDialog(k, { ["sequence"] = { { ["message"] = NMT[k] } } }) end

function luaOkinAlive(set)
	local n = 0
	for _, u in ipairs(set) do if u and not u.Dead then n = n + 1 end end
	return n
end

-- a base is out when it is destroyed or no longer Japanese (a destroyed command building turns neutral)
function luaOkinOut(b) return b.Dead or b.Party ~= PARTY_JAPANESE end
function luaOkinOutCount(set)
	local n = 0
	for _, b in ipairs(set) do if luaOkinOut(b) then n = n + 1 end end
	return n
end

function luaOkinSpawn(names)
	local t = {}
	for _, n in ipairs(names) do
		local u = GenerateObject(n)
		if u then SetSkillLevel(u, Mission.Foe); table.insert(t, u) end
	end
	return t
end

function luaOkinPhase(this, n)
	this.Phase = n
	luaOkinSay(({ "dlg_s1", "dlg_s2", "dlg_s3", "dlg_s4", "dlg_s5" })[n])
	print(string.format("NEWMIS WW2OKIN phase %d t %.0f", n, GameTime() - this.T0))
	if n == 1 then
		luaObj_Add("primary", 1)
		luaObj_Add("primary", 2)
		luaObj_Add("primary", 3)
	elseif n == 2 then
		luaObj_Completed("primary", 1)
		luaObj_Add("secondary", 1)
		this.Subs = luaOkinSpawn({ "I44", "I47", "I53" })
		for i, s in ipairs(this.Subs) do
			local tr = this.Transports[i]
			if not tr.Dead then NavigatorAttackMove(s, tr, {}) end
		end
		this.PhaseEnd = GameTime() + 600
	elseif n == 3 then
		luaObj_Add("primary", 4)
		luaObj_Add("secondary", 2)
		luaObj_Add("secondary", 3)
	elseif n == 4 then
		luaObj_Completed("primary", 4)
		luaObj_Add("primary", 5)
		this.Force = luaOkinSpawn({ "Yamato", "Yahagi", "Fuyutsuki", "Suzutsuki", "Isokaze", "Hamakaze" })
		this.Yamato = this.Force[1]
		for i = 2, table.getn(this.Force) do JoinFormation(this.Force[i], this.Yamato) end
		NavigatorMoveOnPath(this.Yamato, FindEntity("OKI_YamatoMid"), PATH_FM_SIMPLE, PATH_SM_JOIN)
		this.PhaseEnd = GameTime() + 420
	elseif n == 5 then
		luaObj_Completed("primary", 5)
		luaObj_Add("primary", 6, this.HQ)
		luaObj_Add("primary", 7, this.Yamato)
		Music_Control_SetLevel(MUSIC_ACTION)
	end
end

function luaOkin_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		this.Difficulty = GetDifficulty and GetDifficulty() or 1
		this.Foe = ({ [0] = SKILL_STUN, [1] = SKILL_SPNORMAL, [2] = SKILL_SPVETERAN })[this.Difficulty] or SKILL_SPNORMAL
		SetSelectedUnit(FindEntity("Tennessee"))
		luaDelay(luaOkinFadeIn, 1.5)
		print("NEWMIS WW2OKIN start")
		return
	end
	local t = GameTime() - this.T0
	if this.Phase == 0 then luaOkinPhase(this, 1) end
	this.OuterLeft = luaOkinAlive(this.Outer)
	this.InstDead = luaOkinOutCount(this.Installations)
	if this.Yamato then this.YamHp = this.Yamato.Dead and 0 or math.floor(GetHpPercentage(this.Yamato) * 100 + 0.5) end
	if this.Phase == 1 and this.OuterLeft <= 3 then luaOkinPhase(this, 2)
	elseif this.Phase == 2 and (GameTime() >= this.PhaseEnd or luaOkinAlive(this.Subs) == 0) then luaOkinPhase(this, 3)
	elseif this.Phase == 3 and this.InstDead >= 4 then luaOkinPhase(this, 4)
	elseif this.Phase == 4 and (GameTime() >= this.PhaseEnd or this.Yamato.Dead) then luaOkinPhase(this, 5) end
	DisplayScores(1, 0, this.Phase <= 2 and NMT.score_outer or NMT.score_inst, this.Phase == 5 and NMT.score_yamato or "")
	if t >= (this.NextStatus or 0) then
		this.NextStatus = t + 60
		print(string.format("NEWMIS WW2OKIN m t %.0f phase %d outer %d inst %d yamato %d", t, this.Phase, this.OuterLeft, this.InstDead, this.YamHp))
	end
	if luaOkinAlive(this.Transports) < 3 then luaOkinEnd(this, false, "transports", NMT.fail_transports)
	elseif luaOkinAlive(this.Carriers) < 2 then luaOkinEnd(this, false, "carriers", NMT.fail_carriers)
	elseif this.Phase == 5 and luaOkinOut(this.HQ) and this.Yamato.Dead then luaOkinEnd(this, true, "all", NMT.win)
	elseif t >= this.TimeLimit then luaOkinEnd(this, false, "time", NMT.fail_time) end
end

function luaOkinEnd(this, won, why, text)
	this.EndMission = true
	HideScoreDisplay(1, 0)
	local cam = FindEntity("Tennessee")
	for _, set in ipairs({ this.Transports, this.Carriers }) do for _, u in ipairs(set) do if (not cam or cam.Dead) and not u.Dead then cam = u end end end
	if won then
		for i = 2, 7 do luaObj_Completed("primary", i) end
		if luaOkinAlive(this.Subs) == 0 then luaObj_Completed("secondary", 1) else luaObj_Failed("secondary", 1) end
		if luaOkinOut(this.Installations[5]) and luaOkinOut(this.Installations[6]) then luaObj_Completed("secondary", 2) else luaObj_Failed("secondary", 2) end
		if luaOkinOut(this.Installations[1]) and luaOkinOut(this.Installations[2]) and luaOkinOut(this.Installations[3]) and luaOkinOut(this.Installations[4]) then luaObj_Completed("secondary", 3) else luaObj_Failed("secondary", 3) end
		if luaOkinAlive(this.Force) == 0 then
			luaObj_Add("hidden", 1)
			luaObj_Completed("hidden", 1)
		end
		print(string.format("NEWMIS WW2OKIN won %s t=%d", why, GameTime()))
		luaMissionCompletedNew(cam, text)
	else
		luaObj_FailedAll(true)
		print(string.format("NEWMIS WW2OKIN lost %s t=%d", why, GameTime()))
		luaMissionFailedNew(cam, text)
	end
end
