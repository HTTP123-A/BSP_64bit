--SceneFile="universe\Scenes\missions\newmis\ww2_java_sea.scn"
-- B20.12 NEWMIS3 (newmis layer, tools/newmis, module r3_java.py): Battle of the Java Sea, 27 February 1942, Japanese side (day).
-- Rear Admiral Takagi's force (player: Nachi, Haguro, Jintsu + 4 destroyers, Naka + 6 destroyers) stands between Doorman's Combined Striking
-- Force (De Ruyter, Exeter, Houston, Perth, Java, 9 destroyers) and the invasion convoy (4 transports, north, AI). History: gunfire opened at
-- 16:16 at ~25 km; at 17:08 Haguro's 8-inch shell hit Exeter's boiler room, she turned away and the cruisers behind followed her (no common
-- signals): the Allied line fell into confusion; Kortenaer was torpedoed, Electra sunk by gunfire covering Exeter; the US destroyers made a
-- long-range torpedo attack and went home; Doorman turned north again and again for the convoy; in the night Nachi and Haguro torpedoed
-- De Ruyter and Java. Here (one engagement, <= 24 min):
--  * the Allies steam for the convoy in one formation and hold fire until they see the Japanese (cruisers 9 km, destroyers 5 km) or are
--    hit, then need React s (four navies, no common signals) before they open fire; they do not evade torpedoes (history: Kortenaer)
--  * Exeter's boiler room: when she drops below 88 % hull she slows to 10 knots and turns for Surabaya with Witte de With; Houston, Perth
--    and Java follow her out of the line for Confuse s, De Ruyter a minute later; the British destroyers counter-attack for 4 minutes
--  * then Doorman re-forms and makes for the convoy again; the US destroyers make a torpedo attack, then go home
--  * an Allied cruiser within 8.5 km of a transport fires on it; a transport sunk = mission lost
--  * win: two Allied cruisers sunk and 150 s more with the convoy intact (or all five sunk); lost: a transport sunk, Nachi and Haguro
--    both sunk, 10 of the 14 warships sunk, or no two cruisers sunk after 20 minutes ("night")
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc_java.tsv).

NMT = {
	obj1 = "Sink at least two of the five Allied cruisers",
	obj2 = "Protect the invasion convoy: no transport may be sunk",
	sec1 = "Sink HNLMS De Ruyter and HNLMS Java",
	sec2 = "Do not lose a cruiser",
	hid1 = "Sink HMS Exeter before she can limp back to Surabaya",
	score1 = "Allied cruisers sunk: #Mission.Sunk# of 5",
	score2 = "Transports afloat: #Mission.Afloat# of 4",
	dlg_start = "Nachi to all ships: enemy cruisers to the south-east, steering for the convoy. Close in and engage. The transports must not be touched.",
	dlg_fire = "Enemy in sight: five cruisers in line ahead with destroyers! All ships, open fire!",
	dlg_exeter = "A hit on the second cruiser in their line! She is losing speed and turning away. The ships behind her are following her: their line is breaking up!",
	dlg_dd = "Enemy destroyers are breaking out of their line to attack us!",
	dlg_regroup = "The enemy cruisers have re-formed and are turning north for the convoy again. Stop them: torpedoes!",
	dlg_convoy = "Enemy cruisers are firing on the convoy!",
	dlg_two = "Two enemy cruisers sunk! The Allied force is falling apart.",
	win = "The Allied striking force is broken. The convoy can land its troops on Java.",
	win_all = "All five Allied cruisers sunk: a complete victory in the Java Sea!",
	fail_convoy = "Enemy cruisers have sunk a transport of the invasion convoy. The landing on Java has to be put off.",
	fail_cruisers = "Nachi and Haguro have both been sunk. The force can no longer protect the convoy.",
	fail_force = "Ten of our fourteen warships have been sunk. The force is broken and can no longer protect the convoy.",
	fail_time = "Night has fallen and the Allied cruisers are still fighting. In the dark they will reach the convoy.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaJavaInit")
end

function luaJavaInit(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "JavaSea"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_JAPANESE)
	SetDayTime(16)					-- the gun action opened at 16:16
	SetWeather("Clear")

	this.IJN = {}
	for _, n in ipairs({"Nachi", "Haguro", "Jintsu", "Yukikaze", "Tokitsukaze", "Amatsukaze", "Hatsukaze",
	                    "Naka", "Asagumo", "Minegumo", "Murasame", "Samidare", "Harusame", "Yudachi"}) do
		table.insert(this.IJN, FindEntity(n))
	end
	this.Nachi = this.IJN[1]
	this.Haguro = this.IJN[2]
	this.Jintsu = this.IJN[3]
	this.Naka = this.IJN[8]
	this.IJNCruisers = { this.Nachi, this.Haguro, this.Jintsu, this.Naka }
	this.Convoy = { FindEntity("Transport1"), FindEntity("Transport2"), FindEntity("Transport3"), FindEntity("Transport4") }
	this.DeRuyter = FindEntity("DeRuyter")
	this.Exeter = FindEntity("Exeter")
	this.Houston = FindEntity("Houston")
	this.Perth = FindEntity("Perth")
	this.Java = FindEntity("Java")
	this.Cruisers = { this.DeRuyter, this.Exeter, this.Houston, this.Perth, this.Java }
	this.BritishDD = { FindEntity("Electra"), FindEntity("Encounter"), FindEntity("Jupiter") }
	this.Kortenaer = FindEntity("Kortenaer")
	this.WitteDeWith = FindEntity("WitteDeWith")
	this.USDD = { FindEntity("Edwards"), FindEntity("Alden"), FindEntity("Ford"), FindEntity("PaulJones") }
	this.ABDA = { this.DeRuyter, this.Exeter, this.Houston, this.Perth, this.Java, this.BritishDD[1], this.BritishDD[2], this.BritishDD[3],
	              this.Kortenaer, this.WitteDeWith, this.USDD[1], this.USDD[2], this.USDD[3], this.USDD[4] }
	this.Surabaya = FindEntity("Surabaya")
	this.Sunk = 0
	this.Afloat = 4
	this.Phase = "approach"
	this.React = 40				-- s from first sight to the first Allied salvo (no common signals)
	this.Confuse = 150			-- s the cruisers behind Exeter follow her out of the line
	this.Counter = 240			-- s of the British destroyers' counter-attack
	this.USAttack = 180			-- s of the US destroyers' torpedo attack before they go home
	this.ConvoyRange = 8500		-- an Allied cruiser this close to a transport fires on it
	this.MaxLost = 10			-- flights R4P (no auto-play) / R6C (chasing the destroyers) lost 10 ships, the normal auto-play 5-7
	this.TimeLimit = 20 * 60		-- 16:16 + the compressed afternoon: after 20 minutes "night" falls

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "JavaCruisers", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "JavaConvoy", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "JavaDutch", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "JavaNoLoss", ["Text"] = NMT.sec2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {
			[1] = { ["ID"] = "JavaExeter", ["Text"] = NMT.hid1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_HIDDEN_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_start", "dlg_fire", "dlg_exeter", "dlg_dd", "dlg_regroup", "dlg_convoy", "dlg_two"}) do
		this.Dialogues[k] = { ["sequence"] = { { ["message"] = NMT[k] } } }
	end

	SetThink(this, "luaJava_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaJavaDialog(id)
	if Mission.Dialogues[id] and not Mission.Dialogues[id].printed then
		StartDialog(id, Mission.Dialogues[id])
		Mission.Dialogues[id].printed = true
	end
end

function luaJavaLeave(u)
	if IsInFormation and IsInFormation(u) then LeaveFormation(u) end
end

function luaJavaSetup(this)
	for _, u in ipairs(this.IJN) do
		RepairEnable(u, true)
		TorpedoEnable(u, true)
	end
	-- three groups: the heavy cruisers, Destroyer Squadron 2 (Jintsu), Destroyer Squadron 4 (Naka)
	JoinFormation(this.Haguro, this.Nachi)
	for i = 4, 7 do JoinFormation(this.IJN[i], this.Jintsu) end
	for i = 9, 14 do JoinFormation(this.IJN[i], this.Naka) end
	NavigatorMoveOnPath(this.Nachi, FindEntity("TakagiRoute"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	NavigatorMoveOnPath(this.Jintsu, FindEntity("DesRon2Route"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	NavigatorMoveOnPath(this.Naka, FindEntity("DesRon4Route"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	for i, u in ipairs(this.Convoy) do
		UnitHoldFire(u)
		SetShipMaxSpeed(u, 3)			-- the convoy keeps well to the north at about 6 knots
		if i > 1 then JoinFormation(u, this.Convoy[1]) end
	end
	NavigatorMoveOnPath(this.Convoy[1], FindEntity("ConvoyRoute"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	this.Hp = {}
	for i, u in ipairs(this.ABDA) do
		RepairEnable(u, true)
		UnitHoldFire(u)
		TorpedoEnable(u, i > 5)			-- the destroyers' torpedoes; the cruisers fought with their guns
		NavigatorSetTorpedoEvasion(u, false)	-- history: nobody saw the Type 93 tracks coming (Kortenaer)
		pcall(SetSkillLevel, u, SKILL_SPNORMAL)
		this.Hp[i] = GetHpPercentage(u)
		if i > 1 then JoinFormation(u, this.DeRuyter) end
	end
	NavigatorMoveOnPath(this.DeRuyter, FindEntity("AlliedRoute"), PATH_FM_SIMPLE, PATH_SM_BEGIN)
	this.Lead = this.DeRuyter
	SetSelectedUnit(this.Nachi)
	luaObj_Add("primary", 1)
	luaObj_Add("primary", 2)
	luaObj_Add("secondary", 1)
	luaObj_Add("secondary", 2)
	for _, c in ipairs(this.Cruisers) do luaObj_AddUnit("primary", 1, c) end
	for _, c in ipairs(this.Convoy) do luaObj_AddUnit("primary", 2, c) end
	luaDelay(luaJavaFadeIn, 1.5)
	luaDelay(luaJavaStartDialog, 4)
	print("NEWMIS WW2JAVA start")
end

function luaJavaFadeIn() Blackout(false, "", 1.5) end
function luaJavaStartDialog() luaJavaDialog("dlg_start") end

function luaJavaNearest(u, list)
	local best, bd = nil, nil
	for _, j in ipairs(list) do
		if not j.Dead then
			local d = luaGetDistance(u, j)
			if not bd or d < bd then best, bd = j, d end
		end
	end
	return best, bd
end

-- the line re-forms on the first cruiser still fit to fight: it takes the route, every other ship not detached follows it
function luaJavaReform(this, route)
	local lead = nil
	for _, c in ipairs({ this.DeRuyter, this.Houston, this.Perth, this.Java, this.Exeter }) do
		if not c.Dead and not c.Detached then
			luaJavaLeave(c)
			SetShipMaxSpeed(c, c.Class and c.Class.MaxSpeed or 16)
			if not lead then lead = c; NavigatorMoveOnPath(c, FindEntity(route), PATH_FM_SIMPLE, PATH_SM_JOIN) else JoinFormation(c, lead) end
		end
	end
	this.Lead = lead
	if not lead then return end
	for i = 6, #this.ABDA do
		local u = this.ABDA[i]
		if not u.Dead and not u.Detached then luaJavaLeave(u); JoinFormation(u, lead) end
	end
end

-- the Combined Striking Force: sight -> fire after React s; Exeter's boiler room -> confusion; re-form and make for the convoy
function luaJavaAllied(this, t)
	if this.Phase == "approach" then
		if t < (this.NextLook or 0) then return end
		this.NextLook = t + 5
		for i, u in ipairs(this.ABDA) do
			if not u.Dead then
				local _, d = luaJavaNearest(u, this.IJN)
				local hit = GetHpPercentage(u) < this.Hp[i] - 0.001
				local sight = (i <= 5) and 9000 or 5000
				if hit or (d and d < sight) then
					this.Phase = "alert"
					this.FireAt = t + (hit and 15 or this.React)
					print(string.format("NEWMIS WW2JAVA alert t=%d %s %s", t, u.Name or "?", hit and "hit" or "sight"))
					break
				end
			end
		end
		return
	end
	if this.Phase == "alert" then
		if t < this.FireAt then return end
		this.Phase = "fight"
		this.FightT = t
		for _, u in ipairs(this.ABDA) do if not u.Dead then UnitFreeFire(u) end end
		luaJavaDialog("dlg_fire")
		Music_Control_SetLevel(MUSIC_ACTION)
		print(string.format("NEWMIS WW2JAVA fire t=%d", t))
		return
	end
	-- Exeter's boiler room (history: Haguro's 8-inch shell, 17:08)
	local ex = this.Exeter
	if not this.Crippled and not ex.Dead and GetHpPercentage(ex) < 0.88 then
		this.Crippled = true
		this.Phase = "confusion"
		this.ConfT = t
		ex.Detached = true
		luaJavaLeave(ex)
		SetShipMaxSpeed(ex, 5)
		NavigatorMoveToPos(ex, this.Surabaya)
		if not this.WitteDeWith.Dead then this.WitteDeWith.Detached = true; luaJavaLeave(this.WitteDeWith); JoinFormation(this.WitteDeWith, ex) end
		for _, u in ipairs({ this.Houston, this.Perth, this.Java }) do
			if not u.Dead then luaJavaLeave(u); NavigatorMoveToPos(u, this.Surabaya) end
		end
		for _, u in ipairs(this.BritishDD) do
			if not u.Dead then u.Detached = true; luaJavaLeave(u); UnitFreeAttack(u); TorpedoEnable(u, true) end
		end
		luaJavaDialog("dlg_exeter")
		print(string.format("NEWMIS WW2JAVA exeter boiler hit t=%d", t))
	end
	if this.Crippled and not ex.Dead and not this.ExeterSafe and luaGetDistance(ex, this.Surabaya) < 2000 then
		this.ExeterSafe = true
		print(string.format("NEWMIS WW2JAVA exeter reached Surabaya t=%d", t))
	end
	if this.Phase == "confusion" then
		if t - this.ConfT >= 60 and not this.DRTurned and not this.DeRuyter.Dead then
			this.DRTurned = true
			luaJavaLeave(this.DeRuyter)
			NavigatorMoveToPos(this.DeRuyter, this.Surabaya)
		end
		if t - this.ConfT >= 20 then luaJavaDialog("dlg_dd") end
		if t - this.ConfT >= this.Confuse then
			this.Phase = "regroup"
			this.RegT = t
			-- the US destroyers go in with torpedoes; Doorman re-forms on the first cruiser still fit to fight and turns north for the convoy
			for _, u in ipairs(this.USDD) do
				if not u.Dead then u.Detached = true; luaJavaLeave(u); UnitFreeAttack(u); TorpedoEnable(u, true) end
			end
			luaJavaReform(this, "NorthRoute")
			luaJavaDialog("dlg_regroup")
			print(string.format("NEWMIS WW2JAVA regroup t=%d lead %s", t, this.Lead and this.Lead.Name or "-"))
		end
	end
	if t < (this.NextOrder or 0) then return end
	this.NextOrder = t + 20
	-- British destroyers: counter-attack (Electra, Encounter, Jupiter came out of the smoke), then back to the cruisers
	if this.Crippled then
		for _, u in ipairs(this.BritishDD) do
			if not u.Dead then
				if t - this.ConfT < this.Counter then
					local j = luaJavaNearest(u, this.IJN)
					if j then NavigatorAttackMove(u, j, {}) end
				elseif not u.Back and this.Lead and not this.Lead.Dead then
					u.Back = true
					u.Detached = false
					UnitFreeFire(u)
					luaJavaLeave(u)
					JoinFormation(u, this.Lead)
				end
			end
		end
	end
	-- US destroyers: a torpedo attack on the Japanese cruisers, then home (fuel and torpedoes gone)
	if this.Phase == "regroup" then
		for _, u in ipairs(this.USDD) do
			if not u.Dead then
				if t - this.RegT < this.USAttack then
					local j = luaJavaNearest(u, this.IJNCruisers)
					if j then NavigatorAttackMove(u, j, {}) end
				elseif not u.Home then
					u.Home = true
					UnitHoldFire(u)
					NavigatorMoveToPos(u, this.Surabaya)
				end
			end
		end
	end
	-- a new lead when the old one is sunk (the line follows the next cruiser)
	if (this.Phase == "fight" or this.Phase == "regroup") and this.Lead and this.Lead.Dead then
		luaJavaReform(this, this.Phase == "fight" and "AlliedRoute" or "NorthRoute")
		print(string.format("NEWMIS WW2JAVA new lead t=%d %s", t, this.Lead and this.Lead.Name or "-"))
	end
	-- the convoy: a cruiser within ConvoyRange fires on the nearest transport
	for _, c in ipairs(this.Cruisers) do
		if not c.Dead and not (c == ex and this.Crippled) then
			local tr, d = luaJavaNearest(c, this.Convoy)
			if tr and d < this.ConvoyRange then
				SetFireTarget(c, tr)
				if not this.ConvoyFire then
					this.ConvoyFire = true
					luaJavaDialog("dlg_convoy")
					print(string.format("NEWMIS WW2JAVA convoy under fire t=%d %s d %d", t, c.Name or "?", d))
				end
			end
		end
	end
end

-- Takagi's torpedo-trained crews: from the first salvo on, every 30 s each Japanese ship is told to use its torpedoes
function luaJavaTorpedoes(this, t)
	if not this.ForceTorp or not this.FightT or t < (this.NextTorp or 0) then return end
	this.NextTorp = t + 30
	for _, u in ipairs(this.IJN) do
		if not u.Dead then
			TorpedoEnable(u, true)
			pcall(NavigatorForceTorpedo, u, true)
		end
	end
end

-- flight log: every loss with the distance to the nearest enemy and the nearest friend; every 30 s the hulls of the cruisers
function luaJavaLog(this, t)
	for _, set in ipairs({ { this.IJN, this.ABDA }, { this.ABDA, this.IJN }, { this.Convoy, this.ABDA } }) do
		for _, u in ipairs(set[1]) do
			if u.Dead and not u.Logged then
				u.Logged = true
				print(string.format("NEWMIS WW2JAVA loss t=%d %s", t, u.Name or "?"))
			end
		end
	end
	if t < (this.NextHull or 0) then return end
	this.NextHull = t + 30
	local a, b = "", ""
	for _, c in ipairs(this.IJNCruisers) do a = a .. string.format(" %.2f", c.Dead and 0 or GetHpPercentage(c)) end
	for _, c in ipairs(this.Cruisers) do b = b .. string.format(" %.2f", c.Dead and 0 or GetHpPercentage(c)) end
	local d = nil
	for _, u in ipairs(this.IJN) do if not u.Dead then _, d = luaJavaNearest(u, this.ABDA); break end end
	print(string.format("NEWMIS WW2JAVA hull t=%d ijn%s abda%s d %d", t, a, b, d or -1))
end

function luaJava_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		luaJavaSetup(this)
		return
	end
	local t = GameTime() - this.T0
	luaJavaAllied(this, t)
	luaJavaTorpedoes(this, t)
	luaJavaLog(this, t)

	local sunk, afloat, lostCA, lost, alive = 0, 0, 0, 0, 0
	for _, c in ipairs(this.Cruisers) do if c.Dead then sunk = sunk + 1 end end
	for _, c in ipairs(this.Convoy) do if not c.Dead then afloat = afloat + 1 end end
	for _, c in ipairs(this.IJNCruisers) do if c.Dead then lostCA = lostCA + 1 end end
	for _, u in ipairs(this.IJN) do if u.Dead then lost = lost + 1 end end
	for _, u in ipairs(this.ABDA) do if not u.Dead then alive = alive + 1 end end
	if sunk ~= this.Sunk then print(string.format("NEWMIS WW2JAVA cruisers sunk %d t=%d", sunk, t)) end
	this.Sunk = sunk
	this.Afloat = afloat
	DisplayScores(1, 0, NMT.score1, NMT.score2)
	if t >= (this.NextStatus or 0) then
		this.NextStatus = t + 60
		print(string.format("NEWMIS WW2JAVA m t=%d phase %s ijn lost %d (ca %d) abda %d/14 ca sunk %d convoy %d exeter %.2f", t, this.Phase,
			lost, lostCA, alive, sunk, afloat, this.Exeter.Dead and 0 or GetHpPercentage(this.Exeter)))
	end

	-- hidden: Exeter sunk before she is back at Surabaya
	if this.Exeter.Dead and not this.ExeterSafe and not this.HiddenDone then
		this.HiddenDone = true
		luaObj_Add("hidden", 1)
		luaObj_Completed("hidden", 1)
		print(string.format("NEWMIS WW2JAVA hidden exeter sunk t=%d", t))
	end
	if this.DeRuyter.Dead and this.Java.Dead and luaObj_GetSuccess("secondary", 1) == nil then luaObj_Completed("secondary", 1) end
	if lostCA >= 1 and luaObj_GetSuccess("secondary", 2) == nil then luaObj_Failed("secondary", 2) end

	if afloat < 4 then
		luaJavaEnd(this, false, "convoy", NMT.fail_convoy)
		return
	end
	if this.Nachi.Dead and this.Haguro.Dead then
		luaJavaEnd(this, false, "heavy_cruisers", NMT.fail_cruisers)
		return
	end
	if lost >= this.MaxLost then
		luaJavaEnd(this, false, "force", NMT.fail_force)
		return
	end
	if sunk >= 2 and not this.TwoAt then
		this.TwoAt = t
		luaObj_Completed("primary", 1, true)
		luaJavaDialog("dlg_two")
	end
	if sunk >= 5 then
		luaJavaEnd(this, true, "all_cruisers", NMT.win_all)
		return
	end
	if this.TwoAt and t - this.TwoAt >= 150 then
		luaJavaEnd(this, true, "cruisers", NMT.win)
		return
	end
	if t >= this.TimeLimit then
		if this.TwoAt then luaJavaEnd(this, true, "cruisers", NMT.win) else luaJavaEnd(this, false, "time", NMT.fail_time) end
	end
end

function luaJavaEnd(this, won, reason, text)
	this.EndMission = true
	local unit = this.Nachi
	if unit.Dead then for _, u in ipairs(this.IJN) do if not u.Dead then unit = u; break end end end
	HideScoreDisplay(1, 0)
	if won then
		luaObj_Completed("primary", 2)
		if luaObj_GetSuccess("secondary", 1) == nil then luaObj_Failed("secondary", 1) end
		if luaObj_GetSuccess("secondary", 2) == nil then luaObj_Completed("secondary", 2) end
		print(string.format("NEWMIS WW2JAVA won %s t=%d", reason, math.floor(GameTime())))
		luaMissionCompletedNew(unit, text)
	else
		luaObj_FailedAll(true)
		print(string.format("NEWMIS WW2JAVA lost %s t=%d", reason, math.floor(GameTime())))
		luaMissionFailedNew(unit, text)
	end
end
