--SceneFile="universe\Scenes\missions\newmis\pw_p02_chumonchin_chan.scn"
-- B20.8 NEWMIS (newmis layer, tools/newmis): Post-War Campaign P02, Battle of Chumonchin Chan, 2 July 1950, US / Royal Navy side.
-- USS Juneau, HMS Jamaica and HMS Black Swan meet North Korean torpedo boats and gunboats escorting ammunition ships along the east coast.
-- The torpedo boats wait under the coast and attack in pairs; the survivors run for the shore. The convoy makes for the harbour.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc.tsv).

NMT = {
	obj1 = "Sink at least 3 of the 4 torpedo boats within 20 minutes",
	obj2 = "USS Juneau and HMS Jamaica must survive",
	sec1 = "Sink at least four of the six ammunition ships before they reach the harbour",
	sec2 = "HMS Black Swan must survive",
	score1 = "Torpedo boats sunk: #Mission.BoatsSunk# of 4",
	score2 = "Ammunition ships sunk: #Mission.AmmoSunk#, in harbour: #Mission.AmmoSafe#",
	dlg_start = "Juneau, Jamaica, Black Swan: bombardment run along the coast. Lookouts, watch the headlands.",
	dlg_boats = "Torpedo boats coming out from under the coast! All guns, engage!",
	dlg_flee = "The torpedo boats are breaking off towards the shore.",
	dlg_convoy = "Ships hugging the coast to the north: an ammunition convoy. Do not let them reach the harbour!",
	win = "The North Korean torpedo boats have been beaten off and the convoy scattered.",
	fail_lost = "A cruiser has been lost to the torpedo boats!",
	fail_time = "The torpedo boats got away. The coast is not safe for the bombardment group.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaP02Init")
end

function luaP02Init(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "P02"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(6)					-- the torpedo boats were sighted at 06:15
	SetWeather("Clear")

	this.Juneau = FindEntity("Juneau")
	this.Jamaica = FindEntity("Jamaica")
	this.BlackSwan = FindEntity("BlackSwan")
	this.UN = { this.Juneau, this.Jamaica, this.BlackSwan }
	this.Boats = { FindEntity("G5_1"), FindEntity("G5_2"), FindEntity("G5_3"), FindEntity("G5_4") }
	this.Gunboats = { FindEntity("Gunboat_1"), FindEntity("Gunboat_2") }
	this.Ammo = {}
	for i = 1, 6 do table.insert(this.Ammo, FindEntity("Ammo_" .. i)) end
	this.Harbour = FindEntity("Harbour")
	this.Flee = FindEntity("BoatsFlee")
	this.BoatsSunk, this.AmmoSunk, this.AmmoSafe = 0, 0, 0
	this.Safe = {}
	this.TimeLimit = 20 * 60

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "P02Boats", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "P02Cruisers", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "P02Ammo", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "P02Swan", ["Text"] = NMT.sec2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 500, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_start", "dlg_boats", "dlg_flee", "dlg_convoy"}) do
		this.Dialogues[k] = { ["sequence"] = { { ["message"] = NMT[k] } } }
	end

	SetThink(this, "luaP02_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaP02Dialog(id)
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

function luaP02Setup(this)
	local foe = {}
	for _, l in ipairs({ this.Boats, this.Gunboats, this.Ammo }) do for _, u in ipairs(l) do foe[#foe + 1] = u end end
	luaNewmisSkills(this, this.UN, foe)
	for _, u in ipairs(this.UN) do
		RepairEnable(u, true)
		UnitFreeAttack(u)
	end
	JoinFormation(this.Jamaica, this.Juneau)
	JoinFormation(this.BlackSwan, this.Juneau)
	NavigatorMoveOnPath(this.Juneau, FindEntity("AlliedRun"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	-- torpedo boats wait under the coast, guns silent (they were not seen until they came out)
	for _, b in ipairs(this.Boats) do
		UnitHoldFire(b)
		TorpedoEnable(b, false)
		NavigatorStop(b)
	end
	for _, b in ipairs(this.Gunboats) do
		TorpedoEnable(b, false)
		UnitFreeAttack(b)
		JoinFormation(b, this.Ammo[1])
	end
	for i, a in ipairs(this.Ammo) do
		UnitHoldFire(a)
		SetShipMaxSpeed(a, 5)
		if i == 1 then NavigatorMoveOnPath(a, FindEntity("ConvoyRoute"), PATH_FM_SIMPLE, PATH_SM_BEGIN) else JoinFormation(a, this.Ammo[1]) end
	end
	SetSelectedUnit(this.Juneau)
	luaObj_Add("primary", 1)
	for _, b in ipairs(this.Boats) do luaObj_AddUnit("primary", 1, b) end
	luaObj_Add("primary", 2, { this.Juneau, this.Jamaica }, true)
	luaObj_Add("secondary", 2, this.BlackSwan, true)
	luaDelay(luaP02FadeIn, 1.5)
	luaDelay(luaP02StartDialog, 4)
	print("NEWMIS PW02 start")
end

function luaP02FadeIn() Blackout(false, "", 1.5) end
function luaP02StartDialog() luaP02Dialog("dlg_start") end

function luaP02Nearest(u, list)
	local best, bd = nil, nil
	for _, r in ipairs(list) do
		if not r.Dead then
			local d = luaGetDistance(u, r)
			if not bd or d < bd then best, bd = r, d end
		end
	end
	return best, bd
end

-- boats attack in pairs: 1+2 first, 3+4 a minute later, at Juneau and Jamaica
function luaP02Boats(this, t)
	local _, d = luaP02Nearest(this.Juneau, this.Boats)
	if not this.BoatsOut and (t >= 45 or (d and d < 3500)) then
		this.BoatsOut = t
		luaP02Dialog("dlg_boats")
		Music_Control_SetLevel(MUSIC_ACTION)
		print(string.format("NEWMIS PW02 boats out t %.0f", t))
	end
	if not this.BoatsOut then return end
	for i, b in ipairs(this.Boats) do
		if not b.Dead and not b.Attacking and t >= this.BoatsOut + ((i <= 2) and 0 or 60) then
			b.Attacking = true
			UnitFreeAttack(b)
			TorpedoEnable(b, true)
			local target = (i % 2 == 1) and this.Juneau or this.Jamaica
			if target.Dead then target = luaP02Nearest(b, this.UN) end
			if target then NavigatorAttackMove(b, target, {}) end
		end
	end
	-- after half of them are gone, or 6 minutes, the rest run for the shore (history: one boat escaped)
	if not this.BoatsFlee and (this.BoatsSunk >= 2 or t >= this.BoatsOut + 360) then
		this.BoatsFlee = true
		for _, b in ipairs(this.Boats) do
			if not b.Dead then UnitFreeFire(b); NavigatorMoveToPos(b, this.Flee) end
		end
		luaP02Dialog("dlg_flee")
	end
end

function luaP02Convoy(this, t)
	if not this.ConvoySeen then
		local _, d = luaP02Nearest(this.Juneau, this.Ammo)
		if t >= 300 or (d and d < 5000) then
			this.ConvoySeen = true
			luaObj_Add("secondary", 1)
			for _, a in ipairs(this.Ammo) do if not a.Dead then luaObj_AddUnit("secondary", 1, a) end end
			luaP02Dialog("dlg_convoy")
		end
	end
	for i, a in ipairs(this.Ammo) do
		if not a.Dead and not this.Safe[i] and luaGetDistance(a, this.Harbour) < 450 then
			this.Safe[i] = true
			this.AmmoSafe = this.AmmoSafe + 1
			if IsInFormation and IsInFormation(a) then LeaveFormation(a) end
			NavigatorStop(a)
			SetInvincible(a, true)			-- under the harbour's guns, out of the fight
			print(string.format("NEWMIS PW02 ammo %d in harbour t %.0f", i, t))
		end
		-- if the leader is sunk the next one leads the convoy on
		if not a.Dead and not this.Safe[i] and i > 1 and this.Ammo[1].Dead and not a.Led then
			local lead = nil
			for _, x in ipairs(this.Ammo) do if not x.Dead and not x.Led and x ~= a then lead = x; break end end
			a.Led = true
			NavigatorMoveToPos(a, this.Harbour)
		end
	end
end

function luaP02_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		luaP02Setup(this)
		return
	end
	local t = GameTime() - this.T0

	local bs, as = 0, 0
	for _, b in ipairs(this.Boats) do if b.Dead then bs = bs + 1 end end
	for _, a in ipairs(this.Ammo) do if a.Dead then as = as + 1 end end
	if bs ~= this.BoatsSunk or as ~= this.AmmoSunk then print(string.format("NEWMIS PW02 boats %d ammo %d safe %d t %.0f", bs, as, this.AmmoSafe, t)) end
	this.BoatsSunk, this.AmmoSunk = bs, as
	luaP02Boats(this, t)
	luaP02Convoy(this, t)
	DisplayScores(1, 0, NMT.score1, NMT.score2)

	if this.Juneau.Dead or this.Jamaica.Dead then
		luaP02End(this, false, this.Juneau.Dead and this.Juneau or this.Jamaica, NMT.fail_lost)
		return
	end
	if this.BlackSwan.Dead and luaObj_GetSuccess("secondary", 2) == nil then luaObj_Failed("secondary", 2) end
	if this.ConvoySeen and luaObj_GetSuccess("secondary", 1) == nil then
		if as >= 4 then luaObj_Completed("secondary", 1) elseif this.AmmoSafe >= 3 then luaObj_Failed("secondary", 1) end
	end
	if bs >= 3 and luaObj_GetSuccess("primary", 1) == nil then luaObj_Completed("primary", 1, true); this.BoatsDoneAt = t end
	-- done: the boats are beaten and the convoy is settled (every ammunition ship sunk or in harbour), or 3 minutes after the boats
	if this.BoatsDoneAt and (as + this.AmmoSafe >= 6 or t - this.BoatsDoneAt >= 180 and luaObj_GetSuccess("secondary", 1) ~= nil) then
		luaP02End(this, true, this.Juneau, NMT.win)
		return
	end
	if t >= this.TimeLimit then
		if this.BoatsDoneAt then luaP02End(this, true, this.Juneau, NMT.win) else luaP02End(this, false, this.Juneau, NMT.fail_time) end
	end
end

function luaP02End(this, won, unit, text)
	this.EndMission = true
	HideScoreDisplay(1, 0)
	if won then
		luaObj_Completed("primary", 2)
		if luaObj_GetSuccess("secondary", 2) == nil then luaObj_Completed("secondary", 2) end
		if luaObj_IsActive("secondary", 1) and luaObj_GetSuccess("secondary", 1) == nil then
			if this.AmmoSunk >= 4 then luaObj_Completed("secondary", 1) else luaObj_Failed("secondary", 1) end
		end
		print("NEWMIS PW02 won")
		luaMissionCompletedNew(unit, text)
	else
		luaObj_FailedAll(true)
		print("NEWMIS PW02 lost")
		luaMissionFailedNew(unit, text)
	end
end
