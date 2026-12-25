--SceneFile="universe\Scenes\missions\newmis\ww2_normandy.scn"
-- WW2NORM: Normandy, Omaha Beach, 6 June 1944 - US side. Plain version of the mission: bombardment, then the landing. The staged version (tools/missionkit:
-- missions/ww2_normandy.json, lua/ww2_normandy.own.lua) goes over it: eight stages, changes of role, columns of vehicles, the attack from the sea at dusk.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc_norm.tsv).

NMT = {
	obj_p1 = "Bring 24 of the 48 landing craft to Omaha Beach and keep 450 men there",
	obj_p2 = "Keep at least three of the five anchored transports afloat",
	obj_p3 = "Stop the three armoured columns: no more than one may reach the beach",
	obj_s1 = "Destroy the six casemates at Pointe du Hoc with ship guns",
	obj_s2 = "Destroy at least 14 of the 18 strongpoints above the beach",
	obj_s3 = "Find the five hidden guns behind Pointe du Hoc and destroy them",
	obj_h1 = "Lose no warship",
	dlg_s1 = "Shell the strongpoints above the beach. Every one left standing will fire at the landing craft.",
	dlg_s2 = "The landing craft are on their way. Cover them.",
	score_craft = "Craft ashore: #Mission.Ashore# (24 needed), men ashore: #Mission.Men#",
	score_posts = "Strongpoints left: #Mission.PostsLeft#, transports: #Mission.TrLeft# of 5",
	win = "The beach is ours.",
	fail_craft = "Too many landing craft are lost. The landing has failed.",
	fail_transports = "Too many transports are lost. The landing is called off.",
}

function luaPrecacheUnits()
	for _, id in ipairs({ 40 }) do PrepareClass(id) end
end

function luaStageInit()
	CreateScript("luaNormInit")
end

function luaNormInit(this)
	Mission = this
	this.Name = "Normandy"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(7)
	SetWeather("Clear")
	this.Posts = {}
	for _, n in ipairs({ "WN73", "WN72", "WN70", "WN66", "WN65", "WN64", "WN62a", "WN62b", "WN61", "WN60", "MG72", "MG71", "MG70", "MG65", "MG62a", "MG62b", "MG61", "MG60" }) do
		table.insert(this.Posts, FindEntity(n))
	end
	this.Transports = { FindEntity("Ancon"), FindEntity("SamuelChase"), FindEntity("Henrico"), FindEntity("CharlesCarroll"), FindEntity("ThomasJefferson") }
	this.Casemates = {}
	for i = 1, 6 do this.Casemates[i] = FindEntity("Hoc_" .. i) end
	this.Craft = {}
	this.Phase, this.Waves, this.NextWave, this.Ashore, this.Men, this.PostsLeft, this.TrLeft = 0, 0, 0, 0, 0, 18, 5

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "NormCraft", ["Text"] = NMT.obj_p1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "NormTransports", ["Text"] = NMT.obj_p2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[3] = { ["ID"] = "NormColumns", ["Text"] = NMT.obj_p3, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "NormHoc", ["Text"] = NMT.obj_s1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "NormPosts", ["Text"] = NMT.obj_s2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
			[3] = { ["ID"] = "NormGuns", ["Text"] = NMT.obj_s3, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {
			[1] = { ["ID"] = "NormShips", ["Text"] = NMT.obj_h1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_HIDDEN_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")
	SetThink(this, "luaNorm_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaNormFadeIn() Blackout(false, "", 1.5) end
function luaNormSay(k) StartDialog(k, { ["sequence"] = { { ["message"] = NMT[k] } } }) end

function luaNormAlive(set)
	local n = 0
	for _, u in ipairs(set) do if u and not u.Dead then n = n + 1 end end
	return n
end

function luaNorm_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	local now = GameTime()
	if this.Phase == 0 then
		this.Phase, this.T0 = 1, now
		SetInvincible(FindEntity("CP_Dog"), true)
		SetInvincible(FindEntity("CP_Easy"), true)
		luaObj_Add("primary", 1)
		luaObj_Add("primary", 2, this.Transports)
		luaObj_Add("secondary", 1, this.Casemates)
		luaObj_Add("secondary", 2, this.Posts)
		SetSelectedUnit(FindEntity("Texas"))
		luaNormSay("dlg_s1")
		luaDelay(luaNormFadeIn, 1.5)
		return
	end
	this.PostsLeft, this.TrLeft = luaNormAlive(this.Posts), luaNormAlive(this.Transports)
	if this.Phase == 1 and (now - this.T0 > 600 or this.PostsLeft <= 4) then
		this.Phase, this.NextWave = 2, now
		luaNormSay("dlg_s2")
	end
	if this.Phase == 2 and this.Waves < 4 and now >= this.NextWave then
		this.Waves, this.NextWave = this.Waves + 1, now + 60
		for i = 1, 12 do
			local u = GenerateObject(string.format("LCVP_%d%02d", this.Waves, i))
			if u then table.insert(this.Craft, u) end
		end
	end
	this.Ashore = 0
	local afloat = 0
	for _, u in ipairs(this.Craft) do
		if u.LandingFinished then this.Ashore = this.Ashore + 1
		elseif not u.Dead then
			afloat = afloat + 1
			if not u.Sent and StartLanding2(u) == 1 then u.Sent = true end
		end
	end
	this.Men = this.Ashore * 30
	DisplayScores(1, 0, NMT.score_craft, NMT.score_posts)
	if luaNormAlive(this.Casemates) == 0 then luaObj_Completed("secondary", 1) end
	if this.PostsLeft <= 4 then luaObj_Completed("secondary", 2) end
	if this.TrLeft < 3 then luaNormEnd(false, NMT.fail_transports)
	elseif this.Ashore + afloat + (4 - this.Waves) * 12 < 24 then luaNormEnd(false, NMT.fail_craft)
	elseif this.Waves == 4 and afloat == 0 then luaNormEnd(true, NMT.win) end
end

function luaNormEnd(won, text)
	Mission.EndMission = true
	HideScoreDisplay(1, 0)
	local cam = FindEntity("Texas")
	if won then
		for i = 1, 3 do luaObj_Completed("primary", i) end
		luaObj_Completed("hidden", 1)
		luaMissionCompletedNew(cam, text)
	else
		luaObj_FailedAll(true)
		luaMissionFailedNew(cam, text)
	end
end
