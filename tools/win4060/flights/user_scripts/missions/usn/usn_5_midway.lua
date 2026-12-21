-- Scripted & Assembled by: Breeze

---- Battle of Midway (USN) ----

DoFile("Scripts/datatables/Inputs.lua")

DoFile("shipnames.lua")

---- PRECACHE ----

function luaPrecacheUnits()
	PrepareClass(87)	-- B1
	PrepareClass(30)	-- B1
	PrepareClass(125); PrepareClass(113); PrepareClass(118); PrepareClass(116); PrepareClass(108); PrepareClass(158); PrepareClass(175); PrepareClass(174); PrepareClass(15); PrepareClass(253); PrepareClass(295); PrepareClass(18); PrepareClass(17); PrepareClass(294); PrepareClass(59); PrepareClass(60); PrepareClass(69); PrepareClass(68); PrepareClass(71); PrepareClass(224); PrepareClass(162)	-- B1
	PrepareClass(983)		-- [SMART] P-700 (Typhoon)
	PrepareClass(994)		-- [SMART] Kalibr (Kilo)
	PrepareClass(995)		-- [SMART] Granat (Akula)
	PrepareClass(996)		-- [SMART] submarine decoy unit (2026-11-29)
	
	PrepareClass(133) -- F2A
	PrepareClass(325) -- SB2U
	PrepareClass(116) -- B17
	
	PrepareClass(150) -- A6M
	PrepareClass(162) -- B5N
	PrepareClass(158) -- D3A
	
	PrepareClass(172) -- Jake
	
end

---- INITS ----

function luaEngineMovieInit()
	
	--Music_Control_SetLevel(MUSIC_TENSION)
	
end

function luaStageInitMulti()
	
	luaLoadControlFunctionNames()
	
end

function luaStageInit()
	
	CreateScript("luaInit")
	
	Scoring_RealPlayTimeRunning(true)
	
	LoadMessageMap("lomp03dlg",1)
	
end

---- MAIN INIT ----

function luaInit(this)
	
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smart weapons, smoke screens (ultra mod)
	this.Name = "USN05"
	this.ScriptFile = "SCRIPTS/missions/USN/usn_5_midway.lua"
	this.HelperLog = false
	this.CustomLog = true
	this.DamageLog = false

	---- PARTY SETTING ----
	
	this.Party = SetParty(this, PARTY_ALLIED)

	---- OBJECTIVES ----

	this.Objectives = {
		["primary"] = {
			[1] = {
				["ID"] = "Plane",
				["Text"] = "Protect the airfields!",
				["Active"] = false,
				["Success"] = nil,
				["Target"] = {},
				["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER,
				["ScoreFailed"] = 0
			},
			[2] = {
				["ID"] = "CV",
				["Text"] = "Sink the designated enemy carriers!",
				["Active"] = false,
				["Success"] = nil,
				["Target"] = {},
				["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER,
				["ScoreFailed"] = 0
			},
			[3] = {
				["ID"] = "Hiryu",
				["Text"] = "Sink the Hiryu!",
				["Active"] = false,
				["Success"] = nil,
				["Target"] = {},
				["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER,
				["ScoreFailed"] = 0
			},
		},
		["secondary"] = {
			[1] = {
				["ID"] = "Shoot",
				["Text"] = "Shoot down 50 planes personally!",
				["Active"] = false,
				["Success"] = nil,
				["Target"] = {},
				["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER,
				["ScoreFailed"] = 0
			},
		},
		["hidden"] = {
			[1] = {
				["ID"] = "Bruh",
				["Text"] = "Enterprise and Hornet cannot get hit!",
				["Active"] = false,
				["Success"] = nil,
				["Target"] = {},
				["ScoreCompleted"] = 1000 * OBJ_HIDDEN_MULTIPLIER,
				["ScoreFailed"] = 0,
			},
		},
		["marker2"] = {
			[1] = {
				["ID"] = "Path_markerz",
				["Text"] = "",
				["Active"] = false,
				["Success"] = nil,
				["Target"] = {},
				["ScoreCompleted"] = 0,
				["ScoreFailed"] = 0
			},
		}
	}
	
	---- DIALOGUES ----
	
	Mission.Dialogues = {
		["INTRO"] = {--
			["sequence"] = {
				{
					["type"] = "pause",
					["time"] = 3,
				},
				{
					["message"] = "idlg01a",
				},
				{
					["message"] = "idlg01a_1",
				},
				{
					["message"] = "idlg01b",
				},
				{
					["message"] = "dlg01a",
				},
			},
		},
		["AKAGI"] = {--
			["sequence"] = {
				{
					["type"] = "pause",
					["time"] = 3,
				},
				{
					["message"] = "dlg03a",
				},
				{
					["message"] = "dlg03c",
				},
			},
		},
		["YORK"] = {--
			["sequence"] = {
				{
					["type"] = "pause",
					["time"] = 3,
				},
				{
					["message"] = "dlg02b",
				},
				{
					["message"] = "dlg01c",
				},
			},
		},
		["HIRYU"] = {--
			["sequence"] = {
				{
					["type"] = "pause",
					["time"] = 3,
				},
				{
					["message"] = "dlg04a",
				},
			},
		},
		["END"] = {--
			["sequence"] = {
				{
					["type"] = "pause",
					["time"] = 3,
				},
				{
					["message"] = "dlg05a",
				},
				{
					["type"] = "pause",
					["time"] = 3,
				},
				{
					["message"] = "dlg06c",
				},
			},
		},
	}
	
	---- DIFFICULTY SETTING ----
	
	Mission.Difficulty = GetDifficulty()
	
	if Mission.Difficulty == 0 then
		Mission.SkillLevel = SKILL_STUN
	elseif Mission.Difficulty == 1 then
		Mission.SkillLevel = SKILL_SPNORMAL
	elseif Mission.Difficulty == 2 then
		Mission.SkillLevel = SKILL_ELITE
	end
	if Mission.Difficulty == 0 then
		Mission.SkillLevelOwn = SKILL_ELITE
	elseif Mission.Difficulty == 1 then
		Mission.SkillLevelOwn = SKILL_SPVETERAN
	elseif Mission.Difficulty == 2 then
		Mission.SkillLevelOwn = SKILL_SPNORMAL
	end
	
	---- SCORING ----
	
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")
	luaObj_FillSingleScores()
	
	---- USN ----
	
	Mission.Airfields = {}
		table.insert(Mission.Airfields, FindEntity("AirFieldEntity 01"))
		table.insert(Mission.Airfields, FindEntity("AirFieldEntity 02"))
		table.insert(Mission.Airfields, FindEntity("AirFieldEntity 03"))
	for idx,unit in pairs(Mission.Airfields) do

		SetAirBaseSlotCount(unit, 4)
		
		AddAirBaseStock(unit, 133, 40)
		AddAirBaseStock(unit, 325, 40)
		AddAirBaseStock(unit, 116, 40)
	
	end
	
	Mission.RadarStation = FindEntity("CommandBuilding Control Tower 01")
	
	Mission.HiddenBigEGrp = {}
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Enterprise"))	
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Hornet"))	
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Pensacola"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Northampton"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("New Orleans"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Minneaopolis"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Vincennes"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Atlanta"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Phelps"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Worden"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Monaghan"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Aylwin"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Balch"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Conyngham"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Benham"))
		table.insert(Mission.HiddenBigEGrp, luaFindHidden("Ellet"))
	
	Mission.BigEGrp = {}
	
	Mission.HiddenYorkGrp = {}
		table.insert(Mission.HiddenYorkGrp, luaFindHidden("Yorktown"))		
		table.insert(Mission.HiddenYorkGrp, luaFindHidden("Astoria"))		
		table.insert(Mission.HiddenYorkGrp, luaFindHidden("Portland"))		
		table.insert(Mission.HiddenYorkGrp, luaFindHidden("Hammann"))		
		table.insert(Mission.HiddenYorkGrp, luaFindHidden("Anderson"))		
		table.insert(Mission.HiddenYorkGrp, luaFindHidden("Gwin"))		
		table.insert(Mission.HiddenYorkGrp, luaFindHidden("Hughes"))		
		table.insert(Mission.HiddenYorkGrp, luaFindHidden("Morris"))		
		table.insert(Mission.HiddenYorkGrp, luaFindHidden("Russell"))	
	
	Mission.YorkGrp = {}
	
	---- IJN ----
	
	Mission.HiddenJpForce = {}
		table.insert(Mission.HiddenJpForce, luaFindHidden("Akagi"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Kaga"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Hiryu"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Soryu"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Kirishima"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Haruna"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Chikuma"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Nagara"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Tone"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Isokaze"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Makigumo"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Yugumo"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Urakaze"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Tanikaze"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Hamakaze"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Kazagumo"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Akigumo"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Maikaze"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Arashi"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Nowaki"))
		table.insert(Mission.HiddenJpForce, luaFindHidden("Hagikaze"))
	
	Mission.JpForce = {}
	
	---- VALUES & VARIABLES ----
	
	Mission.MissionPhase = 0
	
	Mission.AttackWaves = 0
	
	Mission.PhOnePlanes = {}
	
	Mission.MapCenter = {["x"] = 0, ["y"] = 0, ["z"] = 0}
	
	Mission.JapCVHere = false
	
	if Mission.Difficulty == 0 then
		
		Mission.JapAI = 3
		Mission.USAI = 1
		Mission.WingCount = 3
	
	elseif Mission.Difficulty == 1 then
		
		Mission.JapAI = 2
		Mission.USAI = 2
		Mission.WingCount = 4
		
	elseif Mission.Difficulty == 2 then
	
		Mission.JapAI = 1
		Mission.USAI = 3
		Mission.WingCount = 5
		
	end
	
	---- INIT FUNCT. ----
	
	EnableMessages(false)
	
	MissionNarrative("June 4, 1942 - At Midway atoll...")
	
	Blackout(true, "", true)
	
	---- MUSIC SETTING ----
	
	Music_Control_SetLevel(MUSIC_CALM)
	luaCheckMusicSetMinLevel(MUSIC_CALM)
	
	---- THINK ----

    luaInitNewSystems()
    luaCheckObjectives()

    SetThink(this, "lua_Think")
	
	---- TEST ----
	
	--SetSimplifiedReconMultiplier(10.0)
	
	--luaDelay(luaMoveToPh4, 10)
	
	--SetParty(Mission.Henry, PARTY_JAPANESE)
	
	--luaDelay(luaInitThirdEfx, 10)
	
	--SetSelected(FindEntity("Taiho"))
	
	--GenerateObject("Landscape 01")
	
	--luaShowPoint(FindEntity("HarborEntrance"))
	
	--luaShowPath(FindEntity("PHMovingInPathSouth"))
	
	--PrepareClass(2)
	--local ship = GenerateObject("Enterprise")
	
	--[[Mission.Debug = true
	
	if Mission.Debug then
		
		for idx,unit in pairs(Mission.RllyBruh) do
		
			SetInvincible(unit, 0.4)
			
		end
		
		--luaDelay(luaMoveToPh3, 30)
		
	end]]
	
end

---- THINK ----

function lua_Think(this, msg)

	if luaMessageHandler (this, msg) == "killed" then
		
		return
		
	end

	if Mission.EndMission then
	
		return
	
	end
	
	if not Mission.Started then
	
		luaIntroMovie()
		
		Mission.Started = true
		
	end
	
	--luaCheckObjectives()

    ---- TEST ----

    --print("text")
	
	--Mission.TEST = table.getn(luaRemoveDeadsFromTable(Mission.USAttackers))
	--MissionNarrative("#Mission.TEST#")
	
end

---- OBJECTIVE CHECKER ----

function luaCheckObjectives()

	if not Mission.EndMission then
	
		if Mission.MissionPhase > 0 then
		
			if Mission.CanMusicCheck then
			
				local music_selectedUnit = GetSelectedUnit()

				if music_selectedUnit then

					luaCheckMusic(music_selectedUnit)

				end
			
			end
			
			if luaObj_IsActive("secondary", 1) then
			
				local sd = Scoring_GetPlayerShotDown()
				
				if sd >= 50 then
				
					luaObj_Completed("secondary", 1, true)
				
				end
			
			end
			
			if Mission.JapCVHere then

				if table.getn(luaRemoveDeadsFromTable(Mission.JapCV)) > 0 then
			
					for idx,unit in pairs(luaRemoveDeadsFromTable(Mission.JapCV)) do
						
						if unit and not unit.Dead then
							
							local fighters = {
							
								[1] = 150,
							
							}
							local bombers = {
							
								[1] = 158,
								
								[2] = 162,
								
							}
							
							luaAirfieldManager(unit, fighters, bombers, luaRemoveDeadsFromTable(Mission.USCV))
							
						end
					
					end
				
				end

			end
			
		end
		
		if Mission.MissionPhase == 1 then
			
			if luaObj_IsActive("primary", 1) then

				if table.getn(luaRemoveDeadsFromTable(Mission.Airfields)) < 3 then

					luaMissionFailed()
				
				end
			
				if Mission.AttackWaves < 3 then

					local canSpawn = false

					if table.getn(luaRemoveDeadsFromTable(Mission.PhOnePlanes)) == 0 then
					
						canSpawn = true
					
					end

					if canSpawn then

						luaSpawnAFAttackWave()
						
						Mission.AttackWaves = Mission.AttackWaves + 1
						
						canSpawn = false

					end

				elseif Mission.AttackWaves == 3 then

					if table.getn(luaRemoveDeadsFromTable(Mission.PhOnePlanes)) == 0 then
					
						luaObj_Completed("primary", 1, true)
					
						luaPh1FadeOut()
					
					end

				end
			
			end
		
		elseif Mission.MissionPhase == 2 then

			if luaObj_IsActive("primary", 2) then

				if table.getn(luaRemoveDeadsFromTable(Mission.USCV)) < 3 then
				
					luaMissionFailed()
				
				end
			
				if table.getn(luaRemoveDeadsFromTable(Mission.Ph2Trgs)) == 0 then
				
					HideUnitHP()
				
					luaObj_Completed("primary", 2, true)
					
					luaPh2FadeOut()
				
				end
			
			end
		
		elseif Mission.MissionPhase == 3 then

			

		elseif Mission.MissionPhase == 4 then

			if luaObj_IsActive("primary", 3) then

				if Mission.Hiryu.Dead then

					luaObj_Completed("primary", 3, true)
					
					if luaObj_IsActive("hidden", 1) then

						luaObj_Completed("hidden", 1, true)
					
					end
					
					luaPh4FadeOut()
					
					Mission.EndMission = true

				end
			
			end
		
		end
		
		luaDelay(luaCheckObjectives, MissionObjectiveCheckerDelay)
	
	end

end

---- PHASE 1 ----

function luaPh1FadeOut()

	Blackout(true, "luaMoveToPh2", 1)

end

function luaIntroMovie()
	
	luaStartDialog("INTRO")
	
	luaIngameMovie(
	{
		
		{["postype"] = "camera",["position"] = {["pos"] = {["x"]=30,["y"]=6,["z"]=15},["parent"] = FindEntity("AirFieldEntity 01"),},["moveTime"] = 0,["transformtype"] = "keepall"},
	    {["postype"] = "target",["position"] = {["pos"] = {["x"]=30,["y"]=6,["z"]=15},["parent"] = FindEntity("AirFieldEntity 01"),},["moveTime"] = 0,["transformtype"] = "keepall"},
	    {["postype"] = "target",["position"] = {["pos"] = {["x"]=30,["y"]=6,["z"]=15},["parent"] = FindEntity("AirFieldEntity 01"),},["moveTime"] = 0,["transformtype"] = "keepall"},
		{["postype"] = "camera",["position"] = {["pos"] = {["x"]=40,["y"]=6,["z"]=15},["parent"] = FindEntity("AirFieldEntity 01"),},["moveTime"] = 9,["transformtype"] = "keepall"},
		
		{["postype"] = "camera",["position"] = {["pos"] = {["x"]=30,["y"]=18,["z"]=15},["parent"] = FindEntity("Headquarter 01"),},["moveTime"] = 0,["transformtype"] = "keepall"},
	    {["postype"] = "target",["position"] = {["pos"] = {["x"]=30,["y"]=18,["z"]=15},["parent"] = FindEntity("Headquarter 01"),},["moveTime"] = 0,["transformtype"] = "keepall"},
	    {["postype"] = "target",["position"] = {["pos"] = {["x"]=30,["y"]=18,["z"]=15},["parent"] = FindEntity("Headquarter 01"),},["moveTime"] = 0,["transformtype"] = "keepall"},
		{["postype"] = "camera",["position"] = {["pos"] = {["x"]=40,["y"]=18,["z"]=15},["parent"] = FindEntity("Headquarter 01"),},["moveTime"] = 9,["transformtype"] = "keepall"},
		
	}, luaIntroMovieEnd, true)
	
end

function luaIntroMovieEnd()

	Blackout(true, "luaIn", 3)

end

function luaIn()

	Mission.CanMusicCheck = true

	EnableMessages(true)
	
	Mission.MissionPhase = 1
	
	SetSelectedUnit(Mission.RadarStation)
	
	Blackout(false, "", 1)
	
	luaAddFirstObjs()

end

function luaAddFirstObjs()

	luaObj_Add("primary", 1, Mission.Airfields)
	
	luaObj_Add("secondary", 1)

end

---- PHASE 2 ----

function luaPh2FadeOut()

	Mission.YKAttackers = {}

	luaSpawnYKWave()

	Blackout(true, "luaMoveToPh3", 1)

end

function luaMoveToPh2()

	luaSpawnAndJoinGroup(Mission.HiddenBigEGrp, true, Mission.BigEGrp)
	
	luaSpawnAndJoinGroup(Mission.HiddenYorkGrp, true, Mission.YorkGrp)
	
	luaSpawnAndJoinGroup(Mission.HiddenJpForce, false, Mission.JpForce)
	
	Mission.Enterprise = FindEntity("Enterprise")
	
	Mission.Hornet = FindEntity("Hornet")
	
	Mission.Grp1 = {}
		table.insert(Mission.Grp1, Mission.Enterprise)
		table.insert(Mission.Grp1, Mission.Hornet)
	
	Mission.Yorktown = FindEntity("Yorktown")
	
	Mission.Hiryu = FindEntity("Hiryu")
	
	SetInvincible(Mission.Hiryu, 0.5)
	
	Mission.JapCV = {}
		table.insert(Mission.JapCV, FindEntity("Akagi"))
		table.insert(Mission.JapCV, FindEntity("Kaga"))
		table.insert(Mission.JapCV, FindEntity("Hiryu"))
		table.insert(Mission.JapCV, FindEntity("Soryu"))
		
	for idx,unit in pairs(Mission.JapCV) do

		SetForcedReconLevel(unit, 2, PARTY_ALLIED)
	
	end

	Mission.Ph2Trgs = {}
		table.insert(Mission.Ph2Trgs, FindEntity("Akagi"))
		table.insert(Mission.Ph2Trgs, FindEntity("Kaga"))
		table.insert(Mission.Ph2Trgs, FindEntity("Soryu"))
		
	Mission.Ph4Trgs = {}
		table.insert(Mission.Ph4Trgs, FindEntity("Hiryu"))
		
	Mission.JapCVHere = true
	
	Mission.USCV = {}
		table.insert(Mission.USCV, FindEntity("Enterprise"))
		table.insert(Mission.USCV, FindEntity("Hornet"))
		table.insert(Mission.USCV, FindEntity("Yorktown"))
		
	Mission.MissionPhase = 2
	
	Mission.MovieB17 = GenerateObject("MovieB17")
	
	NavigatorMoveToRange(Mission.MovieB17, FindEntity("B17GoTo"))
	
	luaStartDialog("AKAGI")
	
	luaIngameMovie(
	{
	
	  {["postype"] = "cameraandtarget", ["target"] = Mission.MovieB17, ["distance"] = 40, ["theta"] = 24, ["rho"] = -72, ["moveTime"] = 0},
	  {["postype"] = "cameraandtarget", ["target"] = Mission.MovieB17, ["distance"] = 45, ["theta"] = 24, ["rho"] = -85, ["moveTime"] = 12},
	  
	}, luaPh2MovieEnd, true)

end

function luaPh2MovieEnd()

	Kill(Mission.MovieB17, true)
	
	SetSelectedUnit(FindEntity("Enterprise"))

	luaSecObjs()

end

function luaSecObjs()

	luaObj_Add("primary", 2, Mission.Ph2Trgs)
	
	DisplayUnitHP(luaRemoveDeadsFromTable(Mission.Ph2Trgs), "Sink Akagi, Kaga and Soryu!")
	
	luaObj_Add("hidden", 1)
	
	luaHiddenListener()

end

---- PHASE 3 ----

function luaPh3FadeOut()

	Blackout(true, "luaMoveToPh4", 1)

end

function luaMoveToPh3()

	Mission.MissionPhase = 3

	SetInvincible(Mission.Yorktown, 0.2)

	luaStartDialog("YORK")

	luaIngameMovie(
	{
	
	  {["postype"] = "cameraandtarget", ["target"] = Mission.InvincePlane, ["distance"] = 20, ["theta"] = -1, ["rho"] = 2, ["moveTime"] = 0},
	  {["postype"] = "cameraandtarget", ["target"] = Mission.InvincePlane, ["distance"] = 22, ["theta"] = -1, ["rho"] = 12, ["moveTime"] = 6},
	  
	}, luaPh3MovieEnd, true)

end

function luaPh3MovieEnd()

	SetSelectedUnit(Mission.Yorktown)
	
	luaYKHitListener()

end

---- PHASE 4 ----

function luaPh4FadeOut()

	Blackout(true, "luaEndingMovie", 1)

end

function luaMoveToPh4()

	SetShipMaxSpeed(Mission.Yorktown, 0.01)

	SetRoleAvailable(Mission.Yorktown, EROLF_ALL, PLAYER_AI)

	if Mission.InvincePlane ~= nil then

		SetInvincible(Mission.InvincePlane, false)
	
	end
	
	SetInvincible(Mission.Hiryu, false)

	SetAirBaseSlotCount(Mission.Yorktown, 0)

	Mission.HT = {}	
		table.insert(Mission.HT, Mission.Hiryu)

	luaStartDialog("HIRYU")

	Mission.MissionPhase = 4

	luaIngameMovie(
	{
	
	  {["postype"] = "cameraandtarget", ["target"] = Mission.Hiryu, ["distance"] = 200, ["theta"] = 5, ["rho"] = 135, ["moveTime"] = 0},
	  {["postype"] = "cameraandtarget", ["target"] = Mission.Hiryu, ["distance"] = 200, ["theta"] = 5, ["rho"] = 160, ["moveTime"] = 7},
	  
	}, luaPh4MovieEnd, true)

end

function luaPh4MovieEnd()

	SetSelectedUnit(Mission.Enterprise)
	
	luaObj_Add("primary", 3, Mission.HT)

end

function luaEndingMovie()

	Mission.Sub = GenerateObject("I-168")

	local YKPos = GetPosition(Mission.Yorktown)
	
	YKPos.y = -10
	
	YKPos.x = YKPos.x - 600
	
	YKPos.z = YKPos.z + 150
	
	PutTo(Mission.Sub, YKPos)

	NavigatorAttackMove(Mission.Sub, Mission.Yorktown)
	
	EntityTurnToEntity(Mission.Sub, Mission.Yorktown)

	SetSkillLevel(Mission.Sub, SKILL_ELITE)

	luaStartDialog("END")

	luaIngameMovie(
	{
	
	  {["postype"] = "cameraandtarget", ["target"] = Mission.Sub, ["distance"] = 70, ["theta"] = 2, ["rho"] = 0, ["moveTime"] = 0},
	  {["postype"] = "cameraandtarget", ["target"] = Mission.Sub, ["distance"] = 75, ["theta"] = 2, ["rho"] = 9, ["moveTime"] = 3},
	  
	  {["postype"] = "cameraandtarget", ["target"] = Mission.Yorktown, ["distance"] = 220, ["theta"] = -1, ["rho"] = 120, ["moveTime"] = 3},
	  {["postype"] = "cameraandtarget", ["target"] = Mission.Yorktown, ["distance"] = 225, ["theta"] = -1, ["rho"] = 132, ["moveTime"] = 6},
	  
	}, luaMissionComplete, true)

end

---- SPAWNER FUNCTIONS ----

function luaSpawnAFAttackWave()

	local SpawnCoord = {["x"] = -2500, ["y"] = 1200, ["z"] = 2500}
	
	SpawnCoord.x = SpawnCoord.x - luaRnd(1,1000)
	
	SpawnCoord.z = SpawnCoord.z + luaRnd(1,1000)

	SpawnNew({
	["party"] = PARTY_JAPANESE,
	["groupMembers"] = {
		{
			["Type"] = 150,
			["Name"] = "fighter",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 1,
		},
		{
			["Type"] = 158,
			["Name"] = "val1",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 1,
		},
		{
			["Type"] = 158,
			["Name"] = "val2",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 1,
		},
		{
			["Type"] = 158,
			["Name"] = "val3",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 1,
		},
		{
			["Type"] = 162,
			["Name"] = "kate1",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 2,
		},
		{
			["Type"] = 162,
			["Name"] = "kate2",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 2,
		},
		{
			["Type"] = 162,
			["Name"] = "kate3",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 2,
		},
	},
	["area"] = {
		["refPos"] = SpawnCoord,
		["angleRange"] = { DEG(-10),DEG(10)},
		["lookAt"] = Mission.MapCenter,
	},
	["callback"] = "luaPhOneWaveSpawned",
	["excludeRadiusOverride"] = {
		["ownHorizontal"] = 500,
		["enemyHorizontal"] = 500,
		["ownVertical"] = 500,
		["enemyVertical"] = 500,
		["formationHorizontal"] = 500,
	},
	})

end

function luaSpawnYKWave()

	local SpawnCoord = GetPosition(Mission.Yorktown)
	
	SpawnCoord.y = 1200
	
	SpawnCoord.x = SpawnCoord.x - 6000
	
	SpawnNew({
	["party"] = PARTY_JAPANESE,
	["groupMembers"] = {
		{
			["Type"] = 158,
			["Name"] = "val1",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 1,
		},
		{
			["Type"] = 158,
			["Name"] = "val2",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 1,
		},
		{
			["Type"] = 158,
			["Name"] = "val3",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 1,
		},
		{
			["Type"] = 162,
			["Name"] = "kate1",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 2,
		},
		{
			["Type"] = 162,
			["Name"] = "kate2",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 2,
		},
		{
			["Type"] = 162,
			["Name"] = "kate3",
			["Crew"] = Mission.SkillLevel,
			["Race"] = Japan,
			["WingCount"] = Mission.WingCount,
			["Equipment"] = 2,
		},
	},
	["area"] = {
		["refPos"] = SpawnCoord,
		["angleRange"] = { DEG(-10),DEG(10)},
		["lookAt"] = GetPosition(Mission.Yorktown),
	},
	["callback"] = "luaYKWaveSpawned",
	["excludeRadiusOverride"] = {
		["ownHorizontal"] = 500,
		["enemyHorizontal"] = 500,
		["ownVertical"] = 500,
		["enemyVertical"] = 500,
		["formationHorizontal"] = 500,
	},
	})

end

---- SPAWNER CALLBACKS ----

function luaPhOneWaveSpawned(...)

	for idx,unit in ipairs(arg) do
	
		SquadronSetSpeed(unit, 67)
		
		table.insert(Mission.PhOnePlanes, unit)
		
		SetSkillLevel(unit, Mission.SkillLevel)
		
		local trg
		
		if unit.Name == "fighter" then

			trg = Mission.RadarStation

		elseif unit.Name == "val1" then
		
			trg = Mission.Airfields[1]
		
		elseif unit.Name == "val2" then
		
			trg = Mission.Airfields[2]
		
		elseif unit.Name == "val3" then
		
			trg = Mission.Airfields[3]
			
		elseif unit.Name == "kate1" then
		
			trg = Mission.Airfields[1]
		
		elseif unit.Name == "kate2" then
		
			trg = Mission.Airfields[2]
		
		elseif unit.Name == "kate3" then
		
			trg = Mission.Airfields[3]

		end

		PilotSetTarget(unit, trg)
		
		SetForcedReconLevel(unit, 2, PARTY_ALLIED)

	end

end

function luaYKWaveSpawned(...)

	for idx,unit in ipairs(arg) do

		SquadronSetSpeed(unit, 67)
		
		table.insert(Mission.YKAttackers, unit)
		
		SetSkillLevel(unit, Mission.SkillLevel)
	
		PilotSetTarget(unit, Mission.Yorktown)
		
		if idx == 1 then

			Mission.InvincePlane = unit
			
			SetInvincible(unit, true)

		end
	
		if idx == 3 then
			
			SetInvincible(unit, true)

		end
		
		if idx == 5 then
			
			SetInvincible(unit, true)

		end
	
		luaPoint(unit, Mission.Yorktown, 4000, 135, 180)
	
	end

end

---- LISTENERS ----

function luaHiddenListener()

	AddListener("hit", "HiddenListener", {
		["callback"] = "luaHiddenFailed", -- callback fuggveny
		["target"] = {Mission.Grp1}, -- entityk akiken a listener aktiv
		["targetDevice"] = {}, -- device szukites, csak ezeken valo hitet nezunk
		["attacker"] = {}, -- tamado entityk
		["attackType"] = {"TORPEDO", "BOMB", "ROCKET"}, -- BulletClasses.lua-ban a "Type" kulcsnal lathato pl Artillery ("" nelkul)
		["attackerPlayerIndex"] = {}, -- PLAYER_1..PLAYER_32
		["damageCaused"] = {}, -- ket ertek kozotti sebzes szures
		["fireCaused"] = {}, -- ket ertek kozotti tuzsebzes szures
		["leakCaused"] = {}, -- ket ertek kozotti viz damage szures
	})	

end

function luaYKHitListener()

	AddListener("hit", "YKHit", {
		["callback"] = "luaYKHit", -- callback fuggveny
		["target"] = {Mission.Yorktown}, -- entityk akiken a listener aktiv
		["targetDevice"] = {}, -- device szukites, csak ezeken valo hitet nezunk
		["attacker"] = {}, -- tamado entityk
		["attackType"] = {"TORPEDO", "BOMB", "ROCKET"}, -- BulletClasses.lua-ban a "Type" kulcsnal lathato pl Artillery ("" nelkul)
		["attackerPlayerIndex"] = {}, -- PLAYER_1..PLAYER_32
		["damageCaused"] = {}, -- ket ertek kozotti sebzes szures
		["fireCaused"] = {}, -- ket ertek kozotti tuzsebzes szures
		["leakCaused"] = {}, -- ket ertek kozotti viz damage szures
	})	

end

---- LISTENER CALLBACKS ----

function luaHiddenFailed()

	RemoveListener("hit", "HiddenListener")
	
	luaObj_Failed("hidden",1, true)
	
	MissionNarrative("A carrier in task force 16 is hit!")

end

function luaYKHit()

	RemoveListener("hit", "YKHit")
	
	luaIngameMovie(
	{
	
	  {["postype"] = "cameraandtarget", ["target"] = Mission.Yorktown, ["distance"] = 150, ["theta"] = 2, ["rho"] = 45, ["moveTime"] = 0},
	  {["postype"] = "cameraandtarget", ["target"] = Mission.Yorktown, ["distance"] = 154, ["theta"] = 2, ["rho"] = 60, ["moveTime"] = 7},
	  
	}, luaPh3FadeOut, true)

end

---- GROUP SPAWNER ----

function luaSpawnAndJoinGroup(trgTable, isYours, newTable)

	local spawnedTable = {}

	for idx,unit in pairs(trgTable) do
	
		local ship = GenerateObject(unit.Name)
		
		table.insert(spawnedTable, ship)
	
	end

	for idx,unit in pairs(spawnedTable) do
	
		if isYours then

			JoinFormation(unit, spawnedTable[1])
			SetSkillLevel(unit, Mission.SkillLevelOwn)
			luaSetUnlockName(unit)
			NavigatorSetTorpedoEvasion(unit, true)
			NavigatorSetAvoidLandCollision(unit, true)
			
			if Mission.Difficulty == 0 or Mission.Difficulty == 1 then
				
				RepairEnable(unit, true)
			
			elseif Mission.Difficulty == 2 then
				
				RepairEnable(unit, false)
			
			end

		else

			JoinFormation(unit, spawnedTable[1])
			SetSkillLevel(unit, Mission.SkillLevel)
			NavigatorSetTorpedoEvasion(unit, true)
			NavigatorSetAvoidLandCollision(unit, true)
			
			if Mission.Difficulty == 0 then
				
				TorpedoEnable(unit, false)
				RepairEnable(unit, false)
			
			elseif Mission.Difficulty == 1 or Mission.Difficulty == 2 then
				
				TorpedoEnable(unit, true)
				RepairEnable(unit, true)
			
			end

		end
	
		table.insert(newTable, unit)
	
	end

end

---- MISSION ENDERS ----

function luaMissionComplete()
	
	if luaObj_IsActive("primary",1) then
		
		luaObj_Completed("primary",1)
	
	end
	
	if luaObj_IsActive("primary",2) then
		
		luaObj_Completed("primary",2)
	
	end
	
	if luaObj_IsActive("primary",3) then
		
		luaObj_Completed("primary",3)
	
	end
	
	if luaObj_IsActive("secondary",1) then
		
		luaObj_Failed("secondary",1,true)
	
	end
	
	if luaObj_IsActive("hidden",1) then
		
		luaObj_Completed("hidden",1)
	
	end
	
	luaMissionCompletedNew(FindEntity("Yorktown"), "We have turned the tide of the war! - Mission Complete!")
	
end

function luaMissionFailed()
	
	Mission.EndMission = true

	if luaObj_IsActive("primary",1) then
		
		luaObj_Failed("primary",1)
	
	end
	
	if luaObj_IsActive("primary",2) then
		
		luaObj_Failed("primary",2)
	
	end
	
	if luaObj_IsActive("primary",3) then
		
		luaObj_Failed("primary",3)
	
	end
	
	if luaObj_IsActive("secondary",1) then
		
		luaObj_Failed("secondary",1)
	
	end
	
	if luaObj_IsActive("hidden",1) then
		
		luaObj_Failed("hidden",1)
	
	end
	
	luaMissionFailedNew(FindEntity("Headquarter 01"), "Game Over")
	
end

---- SUPPPORT FUNCTIONS ----

function luaPoint(unit, target, spawndistance, minangle, maxangle)
	
	local targetpoint = GetPosition(target)
	
	local unitpoint = { ["x"] = 0, ["y"] = 1200, ["z"] = 0 }
	
	local randomdegree = luaRnd(minangle, maxangle)
	
	local xcoord = spawndistance*(math.cos(DEG(randomdegree)))
	
	local zcoord = spawndistance*(math.sin(DEG(randomdegree)))
	
	unitpoint.x = targetpoint.x + xcoord
	
	unitpoint.z = targetpoint.z + zcoord
	
	PutTo(unit, unitpoint)
	
	EntityTurnToEntity(unit, target)

end

function luaShowPoint(point)
	
	luaObj_Add("marker2",1)
	
	luaObj_AddUnit("marker2",1,GetPosition(point))

end

function luaShowPath(path)
	
	luaObj_Add("marker2",1)
	
	local points = FillPathPoints(path)
	
	for idx, point in pairs(points) do
	
		luaObj_AddUnit("marker2",1,point)
	
	end

end

function luaBlowUp(ship)
	
	local pos = GetPosition(ship)	
	local i = random(1,9)
	
	if i == 1 then
		pos.x = pos.x - 110	
	elseif i == 2 then
		pos.x = pos.x - 80
	elseif i == 3 then
		pos.x = pos.x - 50
	elseif i == 4 then
		pos.x = pos.x  - 20
	elseif i == 5 then
		pos.x = pos.x + 20
	elseif i == 6 then
		pos.x = pos.x + 50
	elseif i == 7 then
		pos.x = pos.x + 80
	elseif i == 8 then
		pos.x = pos.x + 110
	elseif i == 9 then
		pos.x = pos.x + 0
	else
		pos.x = pos.x + 0
	end
	
	Effect("ExplosionBigShip", pos)
	
	ExplodeToParts(ship)
	
end

function luaDistanceCounter(unit, trg, id, obj, txt)
	if unit and trg and not unit.Dead and not trg.Dead then
		local dist = luaMetric(luaGetDistance3D(unit, trg))
		Mission.Measure = GetMeasure()
		Mission.Distance = string.format("%.1f",dist)
		DisplayScores(id,0,obj,txt)

		if dist < luaMetric(1000) then
			Mission.PlayerNear = true
		end
	end
end

function luaMetric(dist)
	local mes = GetMeasure()

	if mes == "globals.mile" then
		return dist / 1852
	elseif mes == "globals.kilometer" then
		return dist / 1000
	end
end

function luaRAD(x)
	return x *  0.0174532925
end

function luaDisplayScore(scoreID, line1, line2)
	DisplayScores(scoreID,0,line1,line2)
end

function luaStartDialog(dialogID, log, ignorePrinted)
	
	if Mission.EndMission then
	
		return
	
	end
	
	if type(dialogID) ~= "string" then
		error("***ERROR: luaStartDialog's param must be a string!", 2)
	end

	if Mission.Dialogues[dialogID] == nil then
		error("***ERROR: luaStartDialog cannot continue, non existing dialog: "..dialogID, 2)
	end

	if Mission.Dialogues[dialogID].printed and not ignorePrinted then
		return
	end

	StartDialog(dialogID, Mission.Dialogues[dialogID])
	Mission.Dialogues[dialogID].printed = true
	Mission.LastDialog = math.floor(GameTime())

	if log then
	end
end

function luaAddPowerup(type)
	
	AddPowerup({
		["classID"] = type,
		["useLimit"] = 1,
	})
	
end

-- TEST ONLY (bundle1 flights 20/12/2026): camera poses in the axes of the unit (x right, y up, z to the nose), jump cuts
function B1Movie(u, P, hold)
	pcall(EnableInput, false); pcall(BlackBars, false)
	local t = 0
	for i, p in ipairs(P) do
		for k, v in ipairs({ "camera", "target" }) do
			local o = (k == 1) and { p[1], p[2], p[3] } or { p[4], p[5], p[6] }
			MovCamNew_AddPosition({ ["postype"] = v, ["position"] = { ["parent"] = u, ["pos"] = o }, ["starttime"] = t, ["blendtime"] = 0, ["transformtype"] = "keepy", ["zoom"] = 1 })
		end
		t = t + hold
	end
end
function B1F(v) if type(v) ~= "table" then return tostring(v) end return string.format("%.1f %.1f %.1f", v.x or 0, v.y or 0, v.z or 0) end
function B1G(f, ...) local ok, v = pcall(f, ...) if ok then return v end return nil end

function luaIntroMovie() luaIntroMovieEnd() end
local B1Init = luaInit
function luaInit(this) B1Init(this); print("B1 cargo hook loaded"); luaDelay(B1Run, 12) end
B1 = { s = 0 }
function B1Spawn(id, party, race, x, y, z, lx, lz, cb, eq, wc)
	local m = { ["Type"] = id, ["Name"] = "B5 "..id.." "..B1.s, ["Crew"] = 1, ["Race"] = race }; if eq then m.WingCount = wc or 1; m.Equipment = eq end
	print("B1 spawn "..id.." race "..tostring(race).." "..tostring(pcall(SpawnNew, { ["party"] = party, ["groupMembers"] = { m }, ["area"] = { ["refPos"] = { x = x, y = y, z = z }, ["angleRange"] = { DEG(0), DEG(360) }, ["lookAt"] = { x = lx, y = y, z = lz } }, ["callback"] = cb,
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 100, ["enemyHorizontal"] = 100, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 50 } })))
end

-- measurement: 8 against 8 at sea, all hits count for smoke and fire but nobody sinks
B1.us = { 15, 253, 295, 18, 17, 294, 295, 18 }; B1.jp = { 59, 60, 69, 68, 71, 69, 224, 224 }; B1.u = {}
function B1Put(id, name, party, race, x, z, lz) print("B1 put "..name.." "..tostring(pcall(SpawnNew, { ["party"] = party, ["groupMembers"] = { { ["Type"] = id, ["Name"] = name, ["Crew"] = 2, ["Race"] = race } }, ["area"] = { ["refPos"] = { x = x, y = 0, z = z }, ["angleRange"] = { DEG(0), DEG(360) }, ["lookAt"] = { x = x + 5000, y = 0, z = z } }, ["callback"] = "B1Up",
	["excludeRadiusOverride"] = { ["ownHorizontal"] = 50, ["enemyHorizontal"] = 50, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 50 } }))) end
function B1Up(unit) local u = FindEntity(unit) or unit; table.insert(B1.u, u); pcall(AddDamage, u, 900); pcall(SetInvincible, u, true); local p = GetPosition(u); pcall(NavigatorMoveToPos, u, { x = p.x + 9000, y = 0, z = p.z }) end
function B1Run() for i = 1, 8 do B1Put(B1.us[i], "MUS"..i, PARTY_ALLIED, 2, 12000 + i * 330, 8000); B1Put(B1.jp[i], "MJP"..i, PARTY_JAPANESE, 1, 12000 + i * 330, 9300) end; luaDelay(B1Go, 30) end
function B1Go() print("B1 fleet "..table.getn(B1.u).." t "..string.format("%.1f", GameTime())); local u
	for _, v in ipairs(B1.u) do local p = GetPosition(v); if not u and p.z < 8600 then u = v end end; B1.c = u
	local P = { {180,45,-300, -300,10,500}, {250,320,-900, -400,0,600}, {60,18,-95, -20,14,0} }
	local t = 0; for i, p in ipairs(P) do for k, v in ipairs({ "camera", "target" }) do local o = (k == 1) and 0 or 3
		MovCamNew_AddPosition({ ["postype"] = v, ["position"] = { ["parent"] = u, ["pos"] = { p[o+1], p[o+2], p[o+3] } }, ["starttime"] = t, ["blendtime"] = 0, ["transformtype"] = "keepy", ["zoom"] = 1 }) end; t = t + 20 end end
