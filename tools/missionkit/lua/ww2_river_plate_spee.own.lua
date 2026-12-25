--SceneFile="universe\Scenes\missions\newmis\ww2_river_plate_spee.scn"
-- missionkit script of missions/ww2_river_plate_spee.json: Battle of the River Plate, 13 December 1939, Admiral Graf Spee (player) against
-- Exeter, Ajax and Achilles. The stage runtime (runtime/mk_stages.lua) runs the stages, the paths and the texts of the stages; this file does
-- the rest: the start, the three British captains, the objectives, win and loss. Every number comes from the JSON ("rules" -> MK.rules).
-- History: Exeter closed from the west and was silenced, the light cruisers worked round to the north-east, came in with torpedoes, then
-- broke off the day action short of shells and shadowed. What-if: Graf Spee makes for the open sea in the north instead of Montevideo.
-- Every visible text is in NMT; mk_compile.py puts the lockit keys in (English kept as comments).

NMT = {
	dlg_exeter_out = "Exeter is turning away on fire. She is out of the fight!",
	dlg_torpedo = "The light cruisers are closing in to fire torpedoes!",
	dlg_shaken = "The cruiser shadowing us has been hit and is dropping back.",
	score_hull = "Admiral Graf Spee hull: #Mission.SpeeHp#%",
	score_exeter = "HMS Exeter hull: #Mission.ExeterHp#%",
	score_sea = "Distance to the open sea: #Mission.SeaKm# km",
	win_sea = "Admiral Graf Spee is free. The hunt for her begins again.",
	win_all = "All three British cruisers have been sunk. The South Atlantic is open.",
	fail_sunk = "Admiral Graf Spee has been lost.",
	fail_time = "British reinforcements have closed the way to the Atlantic.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaPlateInit")
end

function luaPlateInit(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "RiverPlateSpee"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_JAPANESE)
	LoadMessageMap("mkdlg", 3)	-- the subtitles of this mission; without it the player reads <missionglobals...>
	SetDayTime(7)					-- masts sighted at 06:14, fire opened at 06:18
	SetWeather("Clear")

	this.Spee = FindEntity("GrafSpee")
	this.Exeter = FindEntity("Exeter")
	this.Ajax = FindEntity("Ajax")
	this.Achilles = FindEntity("Achilles")
	this.Lights = { this.Ajax, this.Achilles }
	this.RN = { this.Exeter, this.Ajax, this.Achilles }
	this.Sea = FindEntity("OpenSea")

	Mission.SpeeRange = 99999
	Mission.ExeterOut = false
	Mission.LightsBroken = false
	Mission.SpeeAtSea = false
	Mission.AllSunk = false
	Mission.SpeeHp = 100
	Mission.ExeterHp = 100
	Mission.SeaKm = 0
	this.SayQueue = {}

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = MK_BuildObjectives()
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	SetThink(this, "luaPlate_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

-- ---------------------------------------------------------------- hooks of the stage runtime
-- one text every 8 s: two texts of the same moment are not shown on top of each other
function luaPlateSay(key)
	if Mission.AllSunk then return end
	table.insert(Mission.SayQueue, key)
end

function luaPlateSayPump(t)
	if table.getn(Mission.SayQueue) == 0 or t < (Mission.NextSay or 4) then return end
	Mission.NextSay = t + 8
	local key = table.remove(Mission.SayQueue, 1)
	StartDialog(key, { ["sequence"] = { { ["message"] = key } } })
end

function luaPlateSayOnce(key)
	MKR.say(key)
end

-- skill levels by difficulty, as the game's own missions (enemy: STUN / SPNORMAL / SPVETERAN, own: ELITE / SPVETERAN / SPNORMAL)
function luaPlateSetupUnit(u, side)
	if not u or u.Dead then return end
	RepairEnable(u, true)
	if side == "Japanese" then
		SetSkillLevel(u, ({ [0] = SKILL_ELITE, [1] = SKILL_SPVETERAN, [2] = SKILL_SPNORMAL })[Mission.Difficulty] or SKILL_SPVETERAN)
		TorpedoEnable(u, true)
		UnitFreeFire(u)
	else
		SetSkillLevel(u, ({ [0] = SKILL_STUN, [1] = SKILL_SPNORMAL, [2] = SKILL_SPVETERAN })[Mission.Difficulty] or SKILL_SPNORMAL)
		TorpedoEnable(u, false)
		UnitHoldFire(u)
	end
end

function luaPlateStatus()
	return string.format("range %.0f spee %.2f exeter %.2f ajax %.2f achilles %.2f out %s sea %d", Mission.SpeeRange, luaPlateHp(Mission.Spee),
		luaPlateHp(Mission.Exeter), luaPlateHp(Mission.Ajax), luaPlateHp(Mission.Achilles), tostring(Mission.ExeterOut), Mission.SeaKm)
end

-- stage 2: the British open fire; after the first minute on the paths of the stage each captain keeps his own distance (luaPlateBritish)
function luaPlateFight()
	Mission.FightT = GameTime() - Mission.T0
	Mission.NextMove = Mission.FightT + 60
	for _, u in ipairs(Mission.RN) do
		if not u.Dead then UnitFreeFire(u); SetFireTarget(u, Mission.Spee) end
	end
	Music_Control_SetLevel(MUSIC_ACTION)
	print(string.format("NEWMIS WW2RPLS fight t %.0f range %.0f", Mission.FightT, Mission.SpeeRange))
end

-- stage 3: Harwood breaks off the day action and shadows
function luaPlateShadow()
	Mission.ShadowT = GameTime() - Mission.T0
	Mission.NextMove = 0
	for _, u in ipairs(Mission.Lights) do
		if not u.Dead then
			if IsInFormation(u) then LeaveFormation(u) end
			u.ShadowHp = GetHpPercentage(u)
			TorpedoEnable(u, false)
			UnitHoldFire(u)
		end
	end
	if not Mission.AllSunk then luaObj_AddUnit("primary", 3, Mission.Sea) end
	Music_Control_SetLevel(MUSIC_TENSION)
	print(string.format("NEWMIS WW2RPLS shadow t %.0f spee %.2f", Mission.ShadowT, luaPlateHp(Mission.Spee)))
end

-- ---------------------------------------------------------------- helpers
function luaPlateHp(u)
	if not u or u.Dead then return 0 end
	return GetHpPercentage(u)
end

function luaPlateNearest(u, set)
	local best, bd = nil, nil
	if u.Dead then return nil, nil end								-- a unit that is gone has no place: asked for one the script breaks off
	for _, r in ipairs(set) do
		if not r.Dead then
			local d = luaGetDistance(u, r)
			if not bd or d < bd then best, bd = r, d end
		end
	end
	return best, bd
end

-- course for ship u to stay at distance r from t: out when nearer, in when farther, else along the circle (side 1 / -1: which way round)
function luaPlateKeep(u, t, lo, hi, side)
	local pt, pu = GetPosition(t), GetPosition(u)
	local dx, dz = pu.x - pt.x, pu.z - pt.z
	local d = math.sqrt(dx * dx + dz * dz)
	if d < 1 then dx, dz, d = 0, 1, 1 end
	local a, r = 60, (lo + hi) / 2
	if d < lo then a, r = 25, hi + 1000 elseif d > hi then a = 10 end
	local rad = math.rad(a * side)
	local c, s = math.cos(rad), math.sin(rad)
	pu.x = math.max(-18500, math.min(18500, pt.x + (dx * c - dz * s) / d * r))
	pu.z = math.max(-18500, math.min(18500, pt.z + (dx * s + dz * c) / d * r))
	NavigatorMoveToPos(u, pu)
end

-- ---------------------------------------------------------------- the British
function luaPlateLights()
	local out = {}
	for _, u in ipairs(Mission.Lights) do if not u.Dead then table.insert(out, u) end end
	return out
end

function luaPlateBritish(t)
	local s, R = Mission.Spee, MK.rules
	if s.Dead or not Mission.FightT or t < Mission.NextMove then return end
	Mission.NextMove = t + 20
	-- Exeter comes on to a shorter range than is good for her (history), the light cruisers go round the other way near the edge of their range
	if not Mission.ExeterOut then luaPlateKeep(Mission.Exeter, s, R.exeter_band[1], R.exeter_band[2], -1) end
	local ft = t - Mission.FightT
	local run = not Mission.ShadowT and ft >= R.torpedo_run_after_s and ft < R.torpedo_run_after_s + R.torpedo_run_s
	for i, u in ipairs(luaPlateLights()) do
		local off = (i - 1) * 300
		if Mission.ShadowT then
			if not u.Shaken and GetHpPercentage(u) <= u.ShadowHp - R.shadow_hit_drop then
				u.Shaken = true
				luaPlateSayOnce(NMT.dlg_shaken)
				print(string.format("NEWMIS WW2RPLS shaken %s t %.0f", tostring(u.Name), t))
			end
			local r = (u.Shaken and R.shadow_hit_range or R.shadow_range) + off
			luaPlateKeep(u, s, r - 500, r + 500, 1)
		else
			if IsInFormation(u) then LeaveFormation(u) end
			TorpedoEnable(u, run)
			if run then
				luaPlateSayOnce(NMT.dlg_torpedo)
				luaPlateKeep(u, s, R.torpedo_run_range - 500, R.torpedo_run_range + 500, 1)
				if NavigatorForceTorpedo and luaGetDistance(u, s) <= R.torpedo_run_range + 500 then pcall(NavigatorForceTorpedo, u, true) end
			else
				luaPlateKeep(u, s, R.lights_band[1] + off, R.lights_band[2] + off, 1)
			end
		end
	end
end

function luaPlateExeterOut(t)
	Mission.ExeterOut = true
	local e = Mission.Exeter
	print(string.format("NEWMIS WW2RPLS exeter out hp %.2f t %.0f", luaPlateHp(e), t))
	if e.Dead then return end
	UnitHoldFire(e)
	luaPlateSayOnce(NMT.dlg_exeter_out)
	NavigatorMoveOnPath(e, FindEntity("RP_ExeterOut"), PATH_FM_SIMPLE, PATH_SM_JOIN)
end

-- ---------------------------------------------------------------- objectives, win, loss
function luaPlateObjectives(t)
	local s, e, R = Mission.Spee, Mission.Exeter, MK.rules
	if s.Dead then luaPlateLose(NMT.fail_sunk, "sunk"); return end
	local _, near = luaPlateNearest(s, Mission.RN)
	local lights = luaPlateLights()
	Mission.SpeeRange = near or 99999
	if not near and not Mission.AllSunk then Mission.AllSunk = true; Mission.SunkT = t end
	if Mission.FightT and not Mission.ExeterOut and luaPlateHp(e) <= R.exeter_out_hull then luaPlateExeterOut(t) end
	if not Mission.LightsBroken then
		local sum = 0
		for _, u in ipairs(lights) do sum = sum + GetHpPercentage(u) end
		local late = Mission.FightT and t - Mission.FightT >= R.lights_break_latest_s		-- short of shells
		if late or table.getn(lights) < 2 or sum / 2 <= R.lights_break_hull then Mission.LightsBroken = true end
	end
	if Mission.ShadowT and Mission.ExeterOut and luaGetDistance(s, Mission.Sea) < R.sea_range then Mission.SpeeAtSea = true end
	Mission.SpeeHp = math.floor(luaPlateHp(s) * 100 + 0.5)
	Mission.ExeterHp = math.floor(luaPlateHp(e) * 100 + 0.5)
	Mission.SeaKm = math.floor(luaGetDistance(s, Mission.Sea) / 500 + 0.5)		-- the map shows 1 km per 500 m
	DisplayScores(1, 0, NMT.score_hull, Mission.ShadowT and NMT.score_sea or NMT.score_exeter)

	MK_Tick()

	if Mission.ExeterOut then luaObj_Completed("primary", 1, true) end
	if Mission.AllSunk then
		if t - Mission.SunkT >= R.end_delay_s then luaPlateWon(NMT.win_all, "all sunk") end
		return
	end
	if Mission.SpeeAtSea then luaPlateWon(NMT.win_sea, "open sea"); return end
	if t >= R.mission_limit_s then luaPlateLose(NMT.fail_time, "time") end
end

function luaPlateWon(text, why)
	local R = MK.rules
	Mission.EndMission = true
	HideScoreDisplay(1, 0)
	for n = 1, 3 do						-- all three sunk before a stage added an objective: added and done now
		if not luaObj_IsActive("primary", n) then luaObj_Add("primary", n, nil, true) end
		luaObj_Completed("primary", n)
	end
	if Mission.SpeeRange >= R.shake_range then luaObj_Completed("secondary", 1) else luaObj_Failed("secondary", 1) end
	if GetHpPercentage(Mission.Spee) >= 0.5 then luaObj_Completed("secondary", 2) else luaObj_Failed("secondary", 2) end
	if Mission.AllSunk then
		luaObj_Add("hidden", 1)
		luaObj_Completed("hidden", 1)
	else
		luaObj_Failed("hidden", 1)
	end
	MK_End(true)
	print(string.format("NEWMIS WW2RPLS won %s t=%d", why, GameTime()))
	luaMissionCompletedNew(Mission.Spee, text)
end

function luaPlateLose(text, why)
	Mission.EndMission = true
	HideScoreDisplay(1, 0)
	luaObj_Failed("primary", 2)
	MK_End(false)
	print(string.format("NEWMIS WW2RPLS lost %s t=%d", why, GameTime()))
	luaMissionFailedNew(Mission.Spee, text)
end

-- ---------------------------------------------------------------- think
function luaPlateSetup(this)
	this.Difficulty = GetDifficulty and GetDifficulty() or 1
	luaPlateSetupUnit(this.Spee, "Japanese")
	for _, u in ipairs(this.RN) do luaPlateSetupUnit(u, "Allied") end
	if not this.Achilles.Dead and not this.Ajax.Dead then JoinFormation(this.Achilles, this.Ajax) end
	if not this.Spee.Dead then SetSelectedUnit(this.Spee) end
	luaDelay(luaPlateFadeIn, 1.5)
	print("NEWMIS WW2RPLS start")
	MK_Start()
end

function luaPlateFadeIn() Blackout(false, "", 1.5) end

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
	luaPlateObjectives(t)
	if this.EndMission then return end
	luaPlateBritish(t)
	luaPlateSayPump(t)
end
