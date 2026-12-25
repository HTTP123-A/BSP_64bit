--SceneFile="universe\Scenes\missions\newmis\ww2_river_plate_spee.scn"
-- NEWMIS (newmis layer, tools/newmis, module r3_rpls.py): Battle of the River Plate, 13 December 1939, Admiral Graf Spee side.
-- One pocket battleship (player) against Commodore Harwood's Exeter, Ajax and Achilles. This is the plain version of the mission, complete
-- without the missionkit layer; tools/missionkit/lua/ww2_river_plate_spee.own.lua is the staged one that layer puts over it.
-- History: Exeter hauled out to the west, the light cruisers to the north-east, so her fire was divided; Exeter was driven off with her guns
-- silenced, Harwood broke off the day action short of shells and shadowed. What-if: she makes for the open sea in the north, not Montevideo.
-- Here: the cruisers hold fire until she is in their range, then each side keeps a band of distance on its own side of her; once, the light
-- cruisers come in with torpedoes. Exeter at ExeterOutAt hull is out of the fight and withdraws south. The light cruisers break off at
-- LightsBreakAt mean hull, when one of them is lost, or LightsBreakT s into the fight; then they only shadow. The way north is open then.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc_rpls.tsv).

NMT = {
	obj1 = "Sink HMS Exeter or drive her out of the fight",
	obj2 = "Admiral Graf Spee must survive",
	obj3 = "Reach the open sea in the north",
	sec1 = "Finish at least 18 km from every British cruiser",
	sec2 = "Finish with at least 50% of Graf Spee's hull intact",
	hid1 = "Sink all three British cruisers",
	score1 = "Admiral Graf Spee hull: #Mission.SpeeHp#%",
	score2 = "HMS Exeter hull: #Mission.ExeterHp#%",
	score3 = "Distance to the open sea: #Mission.SeaKm# km",
	dlg_masts = "Masts off the starboard bow! A cruiser and two destroyers. That must be the escort of a convoy.",
	dlg_cruisers = "Those are no destroyers. Two light cruisers of the Leander class!",
	dlg_exeter_out = "Exeter is turning away on fire. She is out of the fight!",
	dlg_torpedo = "The light cruisers are closing in to fire torpedoes!",
	dlg_north = "Harwood is breaking off and shadowing us. Course north. Montevideo would only be a trap.",
	dlg_shaken = "The cruiser shadowing us has been hit and is dropping back.",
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
	SetDayTime(7)					-- masts sighted at 06:14, fire opened at 06:18
	SetWeather("Clear")

	this.Spee = FindEntity("GrafSpee")
	this.Exeter = FindEntity("Exeter")
	this.Ajax = FindEntity("Ajax")
	this.Achilles = FindEntity("Achilles")
	this.Lights = { this.Ajax, this.Achilles }
	this.RN = { this.Exeter, this.Ajax, this.Achilles }
	this.Sea = FindEntity("OpenSea")

	this.SpeeHp = 100
	this.ExeterHp = 100
	this.SeaKm = 0
	this.SplitT = 150			-- the British split and come on
	this.SplitRange = 11000
	this.ExeterRange = 4700		-- Exeter's guns reach 9.0 km, the light cruisers' 7.1 km, Graf Spee's 11.3 km
	this.LightsRange = 6500
	this.TorpedoAfter = 300		-- one torpedo run of the light cruisers, this long after the split ...
	this.TorpedoFor = 150		-- ... for this long ...
	this.TorpedoRange = 4300	-- ... to this distance
	this.ExeterOutAt = 0.5
	this.LightsBreakAt = 0.7
	this.LightsBreakT = 480
	this.ShadowRange = 8500
	this.HitDrop = 0.08			-- a shadower that loses this much hull drops back to ...
	this.HitRange = 11000		-- ... this distance
	this.ShakeRange = 9000
	this.SeaRange = 1500
	this.TimeLimit = 2700

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "SpeeExeter", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "SpeeAlive", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[3] = { ["ID"] = "SpeeSea", ["Text"] = NMT.obj3, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "SpeeShake", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "SpeeHull", ["Text"] = NMT.sec2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {
			[1] = { ["ID"] = "SpeeAll", ["Text"] = NMT.hid1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_HIDDEN_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_masts", "dlg_cruisers", "dlg_exeter_out", "dlg_torpedo", "dlg_north", "dlg_shaken"}) do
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
function luaPlateSkills(this)
	this.Difficulty = GetDifficulty and GetDifficulty() or 1
	local foe = ({ [0] = SKILL_STUN, [1] = SKILL_SPNORMAL, [2] = SKILL_SPVETERAN })[this.Difficulty] or SKILL_SPNORMAL
	local own = ({ [0] = SKILL_ELITE, [1] = SKILL_SPVETERAN, [2] = SKILL_SPNORMAL })[this.Difficulty] or SKILL_SPVETERAN
	if not this.Spee.Dead then SetSkillLevel(this.Spee, own) end
	for _, u in ipairs(this.RN) do if not u.Dead then SetSkillLevel(u, foe) end end
end

function luaPlateHp(u)
	if u.Dead then return 0 end
	return GetHpPercentage(u)
end

function luaPlateAlive(set)
	local out = {}
	for _, u in ipairs(set) do if not u.Dead then table.insert(out, u) end end
	return out
end

function luaPlateSetup(this)
	luaPlateSkills(this)
	RepairEnable(this.Spee, true)
	TorpedoEnable(this.Spee, true)
	for _, u in ipairs(this.RN) do
		RepairEnable(u, true)
		UnitHoldFire(u)
		TorpedoEnable(u, false)
	end
	JoinFormation(this.Achilles, this.Ajax)
	JoinFormation(this.Exeter, this.Ajax)
	local p = GetPosition(this.Ajax)
	p.x, p.z = 11200, -1000
	NavigatorMoveToPos(this.Ajax, p)
	SetSelectedUnit(this.Spee)
	luaObj_Add("primary", 1, this.Exeter)
	luaObj_Add("primary", 2)
	luaObj_Add("secondary", 2)
	luaDelay(luaPlateFadeIn, 1.5)
	luaDelay(luaPlateStartDialog, 4)
	print("NEWMIS WW2RPLS start")
end

function luaPlateFadeIn() Blackout(false, "", 1.5) end
function luaPlateStartDialog() luaPlateDialog("dlg_masts") end

-- ship u to distance r of t: straight in or out when far off, else along the band on the ship's own side of her (side 1 / -1)
function luaPlateKeep(u, t, r, side)
	local pt, pu = GetPosition(t), GetPosition(u)
	local dx, dz = pu.x - pt.x, pu.z - pt.z
	local d = math.sqrt(dx * dx + dz * dz)
	if d < 1 then dx, dz, d = 0, 1, 1 end
	local a = 65
	if d > r * 1.15 then a = 15 elseif d < r * 0.85 then a = 30 end
	local rad = math.rad(a * side)
	local c, s = math.cos(rad), math.sin(rad)
	local k = (d < r * 0.85) and (r + 1500) / d or r / d
	local x, z = pt.x + (dx * c - dz * s) * k, pt.z + (dx * s + dz * c) * k
	pu.x = math.max(-19000, math.min(19000, x))
	pu.z = math.max(-19000, math.min(19000, z))
	NavigatorMoveToPos(u, pu)
end

function luaPlateBritish(this, t)
	local spee = this.Spee
	if this.Phase == 1 then
		local near = 1e9
		for _, u in ipairs(luaPlateAlive(this.RN)) do near = math.min(near, luaGetDistance(spee, u)) end
		if t < this.SplitT and near > this.SplitRange then return end
		this.Phase = 2
		this.FightT = t
		for _, u in ipairs(luaPlateAlive(this.RN)) do
			if IsInFormation(u) and u ~= this.Ajax then LeaveFormation(u) end
			UnitFreeFire(u)
			SetFireTarget(u, spee)
		end
		luaPlateDialog("dlg_cruisers")
		Music_Control_SetLevel(MUSIC_ACTION)
		print(string.format("NEWMIS WW2RPLS fight t %.0f d %.0f", t, near))
	end
	if not this.ExeterOut and luaPlateHp(this.Exeter) <= this.ExeterOutAt then
		this.ExeterOut = true
		if not this.Exeter.Dead then
			UnitHoldFire(this.Exeter)
			local p = GetPosition(this.Exeter)
			p.x, p.z = 0, -19500
			NavigatorMoveToPos(this.Exeter, p)
			luaPlateDialog("dlg_exeter_out")
		end
		luaObj_Completed("primary", 1, true)
		print(string.format("NEWMIS WW2RPLS exeter out hp %.2f t %.0f", luaPlateHp(this.Exeter), t))
	end
	local lights = luaPlateAlive(this.Lights)
	if this.Phase == 2 then
		local mean = 0
		for _, u in ipairs(lights) do mean = mean + GetHpPercentage(u) / table.getn(lights) end
		if this.ExeterOut and (table.getn(lights) < 2 or mean <= this.LightsBreakAt or t - this.FightT >= this.LightsBreakT) then
			this.Phase = 3
			for _, u in ipairs(lights) do
				u.ShadowHp = GetHpPercentage(u)
				UnitHoldFire(u)
				TorpedoEnable(u, false)
			end
			luaObj_Add("primary", 3, this.Sea)
			luaObj_Add("secondary", 1)
			luaPlateDialog("dlg_north")
			Music_Control_SetLevel(MUSIC_TENSION)
			print(string.format("NEWMIS WW2RPLS shadow t %.0f lights %d", t, table.getn(lights)))
		end
	end
	if t < (this.NextMove or 0) then return end
	this.NextMove = t + 20
	if not this.ExeterOut then luaPlateKeep(this.Exeter, spee, this.ExeterRange, -1) end
	local run = this.Phase == 2 and t - this.FightT >= this.TorpedoAfter and t - this.FightT < this.TorpedoAfter + this.TorpedoFor
	for i, u in ipairs(lights) do
		if this.Phase == 3 then
			if not u.Shaken and GetHpPercentage(u) <= u.ShadowHp - this.HitDrop then u.Shaken = true; luaPlateDialog("dlg_shaken") end
			luaPlateKeep(u, spee, (u.Shaken and this.HitRange or this.ShadowRange) + (i - 1) * 300, 1)
		elseif run then
			luaPlateDialog("dlg_torpedo")
			TorpedoEnable(u, true)
			NavigatorAttackMove(u, spee, {})
			if luaGetDistance(u, spee) < this.TorpedoRange then luaPlateKeep(u, spee, this.LightsRange, 1) end
		else
			TorpedoEnable(u, false)
			luaPlateKeep(u, spee, this.LightsRange + (i - 1) * 300, 1)
		end
	end
end

function luaPlate_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.Phase = 1
		this.T0 = GameTime()
		luaPlateSetup(this)
		return
	end
	local t = GameTime() - this.T0
	if this.Spee.Dead then
		luaPlateEnd(this, false, "sunk", NMT.fail_sunk)
		return
	end
	luaPlateBritish(this, t)
	this.SpeeHp = math.floor(GetHpPercentage(this.Spee) * 100 + 0.5)
	this.ExeterHp = math.floor(luaPlateHp(this.Exeter) * 100 + 0.5)
	this.SeaKm = math.floor(luaGetDistance(this.Spee, this.Sea) / 500 + 0.5)	-- the map shows 1 km per 500 m
	DisplayScores(1, 0, NMT.score1, this.Phase == 3 and NMT.score3 or NMT.score2)
	if t >= (this.NextStatus or 0) then
		this.NextStatus = t + 60
		print(string.format("NEWMIS WW2RPLS m t %.0f phase %d spee %.2f exeter %.2f ajax %.2f achilles %.2f sea %d", t, this.Phase, luaPlateHp(this.Spee),
			luaPlateHp(this.Exeter), luaPlateHp(this.Ajax), luaPlateHp(this.Achilles), this.SeaKm))
	end
	if table.getn(luaPlateAlive(this.RN)) == 0 then
		luaObj_Add("hidden", 1)
		luaObj_Completed("hidden", 1)
		luaPlateEnd(this, true, "all sunk", NMT.win_all)
		return
	end
	if this.Phase == 3 and luaGetDistance(this.Spee, this.Sea) < this.SeaRange then
		luaPlateEnd(this, true, "open sea", NMT.win_sea)
		return
	end
	if t >= this.TimeLimit then luaPlateEnd(this, false, "time", NMT.fail_time) end
end

function luaPlateEnd(this, won, why, text)
	this.EndMission = true
	HideScoreDisplay(1, 0)
	if won then
		local near = 1e9
		for _, u in ipairs(luaPlateAlive(this.RN)) do near = math.min(near, luaGetDistance(this.Spee, u)) end
		luaObj_Completed("primary", 1)
		luaObj_Completed("primary", 2)
		luaObj_Completed("primary", 3)
		if near >= this.ShakeRange then luaObj_Completed("secondary", 1) else luaObj_Failed("secondary", 1) end
		if GetHpPercentage(this.Spee) >= 0.5 then luaObj_Completed("secondary", 2) else luaObj_Failed("secondary", 2) end
		print(string.format("NEWMIS WW2RPLS won %s t=%d", why, GameTime()))
		luaMissionCompletedNew(this.Spee, text)
	else
		luaObj_FailedAll(true)
		print(string.format("NEWMIS WW2RPLS lost %s t=%d", why, GameTime()))
		luaMissionFailedNew(this.Spee, text)
	end
end
