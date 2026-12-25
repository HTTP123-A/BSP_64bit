--SceneFile="universe\Scenes\missions\newmis\ww2_truk.scn"
-- WW2TRUK: Truk, Operation Hailstone, February 1944 - US side. Plain version of the mission: three strikes on the lagoon. The staged version (tools/missionkit:
-- missions/ww2_truk.json, lua/ww2_truk.own.lua) goes over it: seven stages, the submarine, the hunt at the North Pass, the rafts, the night, the general attack.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc_truk.tsv).

NMT = {
	obj_p1 = "Sink 12 of the 24 Japanese ships (patrol boats do not count)",
	obj_p2 = "Put at least two of the three airfields out of action",
	obj_p3 = "Keep at least three of the four carriers afloat",
	obj_s1 = "Burn all four fuel tanks",
	obj_s2 = "Destroy the submarine base",
	obj_h1 = "Sink the destroyer Nowaki",
	dlg_s1 = "The strike planes are over the lagoon. Hit the airfields and sink the ships.",
	dlg_run = "Katori and her convoy are running from Truk. Sink them.",
	score_ships = "Ships sunk: #Mission.Sunk# (12 needed), airfields out: #Mission.FieldsOut# of 3 (2 needed)",
	score_cv = "Carriers: #Mission.CvLeft# of 4",
	win = "Truk is finished as a base.",
	fail_carriers = "Too many carriers are lost. The task force must withdraw.",
	fail_time = "Time is up, and the base at Truk still works.",
}

function luaPrecacheUnits()
	for _, id in ipairs({ 26, 38, 113, 150, 964, 276, 224, 77 }) do PrepareClass(id) end
end

function luaStageInit()
	CreateScript("luaTrukInit")
end

function luaTrukInit(this)
	Mission = this
	this.Name = "Truk"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(9)
	SetWeather("Clear")
	this.Ships = {}
	for _, n in ipairs({ "AikokuMaru", "FujikawaMaru", "RioDeJaneiroMaru", "SanFranciscoMaru", "NippoMaru", "HeianMaru", "ShinkokuMaru", "HokiMaru", "KiyosumiMaru", "YamagiriMaru", "Fumizuki", "Tachikaze",
		"UnkaiMaru", "HanakawaMaru", "ShotanMaru", "FujisanMaru", "MomokawaMaru" }) do
		table.insert(this.Ships, FindEntity(n))
	end
	this.Fields = { FindEntity("Field_Param"), FindEntity("Field_Eten"), FindEntity("Field_Moen") }
	this.Tanks = { FindEntity("Tank_1"), FindEntity("Tank_2"), FindEntity("Tank_3"), FindEntity("Tank_4") }
	this.Carriers = { FindEntity("Enterprise"), FindEntity("Essex"), FindEntity("Intrepid"), FindEntity("Cabot") }
	this.Phase, this.Waves, this.NextWave, this.Sunk, this.FieldsOut, this.CvLeft = 0, 0, 0, 0, 0, 4

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "TrukShips", ["Text"] = NMT.obj_p1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "TrukFields", ["Text"] = NMT.obj_p2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[3] = { ["ID"] = "TrukCarriers", ["Text"] = NMT.obj_p3, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "TrukFuel", ["Text"] = NMT.obj_s1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "TrukSubBase", ["Text"] = NMT.obj_s2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {
			[1] = { ["ID"] = "TrukNowaki", ["Text"] = NMT.obj_h1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_HIDDEN_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")
	SetThink(this, "luaTruk_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_ACTION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaTrukFadeIn() Blackout(false, "", 1.5) end
function luaTrukSay(k) StartDialog(k, { ["sequence"] = { { ["message"] = NMT[k] } } }) end
function luaTrukOut(u) return not u or u.Dead or false end
function luaTrukCount(set)
	local n = 0
	for _, u in ipairs(set) do if not luaTrukOut(u) then n = n + 1 end end
	return n
end

-- a strike: dive bombers, bombers, torpedo planes and fighters come from the carriers' side
function luaTrukStrike(w)
	local came = {}
	for _, k in ipairs({ "Dive_", "Bomb_", "Torp_", "Cover_" }) do
		local u = GenerateObject(k .. w)
		if u then table.insert(came, u) end
	end
	local left = {}
	for _, s in ipairs({ Mission.Fields, Mission.Ships }) do for _, u in ipairs(s) do if not luaTrukOut(u) then table.insert(left, u) end end end
	for i, u in ipairs(came) do
		local n = table.getn(left)
		if n > 0 then PilotSetTarget(u, left[math.mod(i * 5 + w, n) + 1]) end
	end
	return came[1]
end

function luaTruk_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	local now = GameTime()
	if this.Phase == 0 then
		this.Phase, this.T0 = 1, now
		luaObj_Add("primary", 1, this.Ships)
		luaObj_Add("primary", 2, this.Fields)
		luaObj_Add("primary", 3, this.Carriers)
		luaObj_Add("secondary", 1, this.Tanks)
		luaObj_Add("secondary", 2, { FindEntity("Shipyard Entity CB3") })
		SetSelectedUnit(FindEntity("Enterprise"))
		luaTrukSay("dlg_s1")
		luaDelay(luaTrukFadeIn, 1.5)
		return
	end
	if this.Waves < 3 and now >= this.NextWave then
		this.Waves, this.NextWave = this.Waves + 1, now + 240
		local u = luaTrukStrike(this.Waves)
		if this.Waves == 1 and u then SetSelectedUnit(u) end
		if this.Waves == 2 then
			luaTrukSay("dlg_run")
			this.Convoy = {}
			for _, n in ipairs({ "Katori", "Maikaze", "Nowaki", "AkagiMaru", "ShonanMaru", "Agano", "Oite" }) do
				local s = GenerateObject(n)
				if s then table.insert(this.Ships, s); table.insert(this.Convoy, s); NavigatorMoveToPos(s, GetPosition(FindEntity("NorthPass"))) end
			end
			luaObj_Add("hidden", 1)
		end
	end
	this.Sunk = table.getn(this.Ships) - luaTrukCount(this.Ships)
	this.FieldsOut = 3 - luaTrukCount(this.Fields)
	this.CvLeft = luaTrukCount(this.Carriers)
	DisplayScores(1, 0, NMT.score_ships, NMT.score_cv)
	if luaTrukCount(this.Tanks) == 0 then luaObj_Completed("secondary", 1) end
	if luaTrukOut(FindEntity("Shipyard Entity CB3")) then luaObj_Completed("secondary", 2) end
	if this.Convoy and this.Convoy[3] and this.Convoy[3].Dead then luaObj_Completed("hidden", 1) end
	if this.CvLeft < 3 then luaTrukEnd(false, NMT.fail_carriers)
	elseif this.Sunk >= 12 and this.FieldsOut >= 2 then luaTrukEnd(true, NMT.win)
	elseif now - this.T0 > 2400 then luaTrukEnd(false, NMT.fail_time) end
end

function luaTrukEnd(won, text)
	Mission.EndMission = true
	HideScoreDisplay(1, 0)
	local cam = FindEntity("Enterprise")
	if won then
		for i = 1, 3 do luaObj_Completed("primary", i) end
		luaMissionCompletedNew(cam, text)
	else
		luaObj_FailedAll(true)
		luaMissionFailedNew(cam, text)
	end
end
