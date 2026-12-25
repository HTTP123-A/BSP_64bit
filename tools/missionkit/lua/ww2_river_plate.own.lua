--SceneFile="universe\Scenes\missions\newmis\ww2_river_plate.scn"
-- missionkit script of missions/ww2_river_plate.json: Battle of the River Plate, 13 December 1939, Royal Navy side (Exeter, Ajax, Achilles).
-- The stage runtime (runtime/mk_stages.lua) runs the stages, the paths and the texts of the stages; this file does the rest: the start, Graf
-- Spee's guns and course, the objectives, win and loss. Every number comes from the JSON ("rules" -> MK.rules).
-- History: Harwood split his force to divide her fire; she concentrated on Exeter, turned away under smoke at 06:37, and after eighty minutes
-- ran for the River Plate, shadowed by Ajax and Achilles. The end in port is the historical win (she was scuttled on 17 December).
-- Every visible text is in NMT; mk_compile.py puts the lockit keys in (English kept as comments).

NMT = {
	dlg_exeter = "Graf Spee is concentrating her fire on Exeter!",
	dlg_exeter_out = "Exeter is badly hit. Pull her back and let the light cruisers press home.",
	dlg_turn = "She is making smoke and turning away. Keep after her!",
	dlg_contact = "We are losing her! Close the range!",
	score_hull = "Admiral Graf Spee hull: #Mission.SpeeHp#%",
	score_contact = "Nearest cruiser: #Mission.ContactKm# km",
	win_sunk = "Admiral Graf Spee has been sunk!",
	win_port = "Admiral Graf Spee has run into Montevideo. She will never come out to fight again.",
	fail_lost = "Two of your cruisers are lost. Force G can no longer fight.",
	fail_contact = "Contact is lost. Graf Spee has vanished into the South Atlantic.",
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
	LoadMessageMap("mkdlg", 2)	-- the subtitles of this mission; without it the player reads <missionglobals...>
	SetDayTime(7)					-- smoke sighted at 06:14, fire opened at 06:18
	SetWeather("Clear")

	this.Exeter = FindEntity("Exeter")
	this.Ajax = FindEntity("Ajax")
	this.Achilles = FindEntity("Achilles")
	this.RN = { this.Exeter, this.Ajax, this.Achilles }
	this.Spee = FindEntity("GrafSpee")
	this.Port = FindEntity("Montevideo")

	Mission.SpeeRange = 99999
	Mission.SpeeBroken = false
	Mission.SpeeDead = false
	Mission.SpeeHome = false
	Mission.SpeeHp = 100
	Mission.ContactKm = 0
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
	if Mission.SpeeDead then return end			-- "she is running west" makes no sense any more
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
	if side == "Allied" then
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
	return string.format("range %.0f spee %.2f exeter %.2f ajax %.2f achilles %.2f broken %s", Mission.SpeeRange, luaPlateHp(Mission.Spee),
		luaPlateHp(Mission.Exeter), luaPlateHp(Mission.Ajax), luaPlateHp(Mission.Achilles), tostring(Mission.SpeeBroken))
end

-- stage 2: she may fire; the course and the targets are luaPlateSpee's
function luaPlateFight()
	Mission.FightT = GameTime() - Mission.T0
	Mission.NextTarget = 0
	Mission.NextMove = 0
end

-- stage 3: she runs for the River Plate under smoke (path of the stage's order)
function luaPlateRun()
	local s = Mission.Spee
	if s.Dead then return end
	Mission.RunT = GameTime() - Mission.T0
	Mission.NextAnswer = 0
	Mission.RunFrom = luaGetDistance(s, Mission.Port)
	Mission.RunCheck = Mission.RunT + 60
	Mission.LastContact = Mission.RunT
	TorpedoEnable(s, false)
	luaPlateSmoke(s)
	Music_Control_SetLevel(MUSIC_TENSION)
	print(string.format("NEWMIS WW2RPLT run hp %.2f t %.0f", GetHpPercentage(s), Mission.RunT))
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

function luaPlateSmoke(u)
	if luaSmokeV2Drop then
		local ok, e = pcall(luaSmokeV2Drop, u)
		if not ok then print("NEWMIS WW2RPLT no smoke: " .. tostring(e)) end
	end
end

-- course for ship u to stay at distance r from t: out when nearer, in when farther, else along the circle on the side she is on
function luaPlateKeep(u, t, lo, hi)
	local pt, pu = GetPosition(t), GetPosition(u)
	local dx, dz = pu.x - pt.x, pu.z - pt.z
	local d = math.sqrt(dx * dx + dz * dz)
	if d < 1 then dx, dz, d = 0, 1, 1 end
	local a, r = 60, (lo + hi) / 2
	if d < lo then a, r = 25, hi + 1000 elseif d > hi then a = 10 end
	if not u.KeepSide then u.KeepSide = (pu.x > pt.x) and 1 or -1 end
	local rad = math.rad(a * u.KeepSide)
	local c, s = math.cos(rad), math.sin(rad)
	pu.x = math.max(-16000, math.min(16000, pt.x + (dx * c - dz * s) / d * r))
	pu.z = math.max(-16000, math.min(16000, pt.z + (dx * s + dz * c) / d * r))
	NavigatorMoveToPos(u, pu)
end

-- ---------------------------------------------------------------- Graf Spee
function luaPlateTarget()
	local s, R = Mission.Spee, MK.rules
	local near = luaPlateNearest(s, Mission.RN)
	Mission.Shift = not Mission.Shift
	-- she shifts her main battery between Exeter and the nearer light cruiser; a badly hurt Exeter is left alone unless she is the nearest
	if Mission.Shift and not Mission.Exeter.Dead and (GetHpPercentage(Mission.Exeter) > R.exeter_spare_hull or near == Mission.Exeter) then return Mission.Exeter end
	if near == Mission.Exeter then return luaPlateNearest(s, { Mission.Ajax, Mission.Achilles }) or near end
	return near
end

function luaPlateSpee(t)
	local s, R = Mission.Spee, MK.rules
	if s.Dead or not Mission.FightT then return end
	local hp = GetHpPercentage(s)
	if not Mission.Opened then
		if Mission.SpeeRange <= R.fire_open_range or t >= R.fire_open_latest or hp < 0.995 then
			Mission.Opened = true
			UnitFreeFire(s)
			luaPlateSayOnce(NMT.dlg_exeter)
			Music_Control_SetLevel(MUSIC_ACTION)
			print(string.format("NEWMIS WW2RPLT fight t %.0f range %.0f hp %.2f", t, Mission.SpeeRange, hp))
		end
	end
	if not Mission.SpeeBroken then
		if Mission.Opened and t >= Mission.NextTarget then
			Mission.NextTarget = t + R.target_shift_s
			Mission.Target = luaPlateTarget()
			if Mission.Target then SetFireTarget(s, Mission.Target) end
		end
		if not Mission.TurnT and hp <= R.smoke_turn_hull then
			Mission.TurnT = t
			Mission.NextMove = 0
			luaPlateSmoke(s)
			luaPlateSayOnce(NMT.dlg_turn)
			print(string.format("NEWMIS WW2RPLT turn t %.0f hp %.2f", t, hp))
		end
		if hp <= R.break_off_hull then
			Mission.SpeeBroken = true
			-- a short floor under her hull, so that breaking off is not the same moment as sinking (flights of the old version: 65 % to 0 in 75 s)
			SetInvincible(s, R.break_off_floor)
			Mission.FloorT = t
		elseif t >= Mission.NextMove then
			Mission.NextMove = t + 20
			local near, d = luaPlateNearest(s, Mission.RN)
			TorpedoEnable(s, d ~= nil and d <= R.spee_torpedo_range)
			if near then
				if Mission.TurnT and t - Mission.TurnT < R.smoke_turn_s then luaPlateKeep(s, near, R.fire_open_range, R.fire_open_range + 1000)
				else luaPlateKeep(s, near, R.spee_band[1], R.spee_band[2]) end
			end
		end
	end
	if Mission.FloorT and t - Mission.FloorT >= R.break_off_cover_s then
		Mission.FloorT = nil
		SetInvincible(s, false)
	end
	if Mission.RunT then
		if t >= Mission.NextAnswer then
			-- running west she answers only ships that come close (history: one hit on Ajax during the chase)
			Mission.NextAnswer = t + 30
			local near, d = luaPlateNearest(s, Mission.RN)
			if near and d <= R.answer_range then UnitFreeFire(s); SetFireTarget(s, near) else UnitHoldFire(s) end
		end
		if t >= Mission.RunCheck then
			Mission.RunCheck = t + 60
			local d = luaGetDistance(s, Mission.Port)
			if d > Mission.RunFrom - 150 then NavigatorMoveToPos(s, Mission.Port); print(string.format("NEWMIS WW2RPLT course again t %.0f port %.0f", t, d)) end
			Mission.RunFrom = d
		end
	end
end

-- ---------------------------------------------------------------- objectives, win, loss
function luaPlateLost()
	local n = 0
	for _, u in ipairs(Mission.RN) do if u.Dead then n = n + 1 end end
	return n
end

function luaPlateObjectives(t)
	local s, R = Mission.Spee, MK.rules
	local _, near = luaPlateNearest(s, Mission.RN)
	if s.Dead then
		if not Mission.SpeeDead then Mission.DeadT = t; print(string.format("NEWMIS WW2RPLT sunk t %.0f", t)) end
		Mission.SpeeDead = true
	else
		Mission.SpeeRange = near or 99999
		if Mission.SpeeBroken and luaGetDistance(s, Mission.Port) < R.home_range then Mission.SpeeHome = true end
	end
	Mission.SpeeHp = math.floor(luaPlateHp(s) * 100 + 0.5)
	Mission.ContactKm = math.floor(math.min(Mission.SpeeRange, 49500) / 500 + 0.5)	-- the map shows 1 km per 500 m
	DisplayScores(1, 0, NMT.score_hull, NMT.score_contact)

	MK_Tick()

	if Mission.SpeeBroken or Mission.SpeeDead then luaObj_Completed("primary", 1, true) end
	if Mission.Exeter.Dead then luaObj_Failed("secondary", 2)
	elseif luaPlateHp(Mission.Exeter) <= R.exeter_spare_hull then luaPlateSayOnce(NMT.dlg_exeter_out) end

	-- the end of a sunk ship is shown for some seconds; then nothing can turn the win into a loss any more
	if Mission.SpeeDead then
		if t - Mission.DeadT >= R.end_delay_s then luaPlateWon(s, NMT.win_sunk, "sunk") end
		return
	end
	if luaPlateLost() >= 2 then luaPlateLose(NMT.fail_lost, 2, "ships"); return end
	if Mission.SpeeHome then luaPlateWon(s, NMT.win_port, "port"); return end
	if Mission.RunT then
		if Mission.SpeeRange <= R.contact_range then
			Mission.LastContact = t
		elseif t - Mission.LastContact >= R.contact_lost_s then
			luaPlateLose(NMT.fail_contact, 3, "contact"); return
		elseif t - Mission.LastContact >= R.contact_warn_s then
			luaPlateSayOnce(NMT.dlg_contact)
		end
	elseif t >= R.break_off_latest_s then
		luaPlateLose(NMT.fail_time, 1, "time"); return
	end
	if t >= R.mission_limit_s then luaPlateLose(NMT.fail_time, 3, "time") end
end

function luaPlateWon(unit, text, why)
	Mission.EndMission = true
	HideScoreDisplay(1, 0)
	for n = 1, 3 do						-- sunk before the stage that adds an objective: added and done now
		if not luaObj_IsActive("primary", n) then luaObj_Add("primary", n, nil, true) end
		luaObj_Completed("primary", n)
	end
	if Mission.SpeeDead then luaObj_Completed("secondary", 1) else luaObj_Failed("secondary", 1) end
	luaObj_Completed("secondary", 2)			-- already failed when Exeter is lost
	if Mission.SpeeDead and luaPlateLost() == 0 then
		luaObj_Add("hidden", 1)
		luaObj_Completed("hidden", 1)
	else
		luaObj_Failed("hidden", 1)
	end
	MK_End(true)
	print(string.format("NEWMIS WW2RPLT won %s t=%d", why, GameTime()))
	luaMissionCompletedNew(unit, text)
end

function luaPlateLose(text, n, why)
	Mission.EndMission = true
	HideScoreDisplay(1, 0)
	local unit = luaPlateNearest(Mission.Spee, Mission.RN) or Mission.Spee
	if luaObj_IsActive("primary", n) then luaObj_Failed("primary", n) end
	MK_End(false)
	print(string.format("NEWMIS WW2RPLT lost %s t=%d", why, GameTime()))
	luaMissionFailedNew(unit, text)
end

-- ---------------------------------------------------------------- think
function luaPlateSetup(this)
	this.Difficulty = GetDifficulty and GetDifficulty() or 1
	for _, u in ipairs(this.RN) do luaPlateSetupUnit(u, "Allied") end
	luaPlateSetupUnit(this.Spee, "Japanese")
	if not this.Achilles.Dead and not this.Ajax.Dead then JoinFormation(this.Achilles, this.Ajax) end
	luaDelay(luaPlateFadeIn, 1.5)
	print("NEWMIS WW2RPLT start")
	MK_Start()
	-- after the first orders: the runtime gives none to a leader the player has selected
	local u = luaPlateNextUnit()
	if u then SetSelectedUnit(u) end
end
-- the cruiser the player starts with, and goes on with when his own is lost
function luaPlateNextUnit()
	for _, u in ipairs({ Mission.Ajax, Mission.Exeter, Mission.Achilles }) do if not u.Dead then return u end end
	return nil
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
	luaPlateSpee(t)
	luaPlateSayPump(t)
end
