--SceneFile="universe\Scenes\missions\newmis\ww2_normandy.scn"
-- missionkit script of missions/ww2_normandy.json: Omaha Beach and Pointe du Hoc, 6 June 1944, US side. Eight stages: bombers, ship guns, fighter-bombers,
-- the landing, the search for the moved guns (quiet), the counter-attack, dusk (quiet), the attack from the sea. The stage runtime (runtime/mk_stages.lua)
-- runs stages, waves, courses, stage texts, the faster clock and the checkpoints; this file does the rest: the change of role on one key, orders of what the
-- player does not steer, landing craft, men ashore, columns with their clock, the search, dusk, win and loss. Every number of the balance is in the JSON
-- ("rules" -> MK.rules). Every visible text is in NMT; mk_compile.py puts the lockit keys in (English kept as comments).

NMT = {
	offer = "Press #Mission.KeyName# to take over #Mission.OfferName#",
	taken = "You command #Mission.OfferName#",
	ready = "The screen is in place. Press #Mission.KeyName# to go on",
	dlg_s2b = "Small groups of German planes are about. Shoot them down: they will be missing from the counter-attack.",
	dlg_s4b = "Every strongpoint still standing fires at the landing craft now.",
	dlg_drop = "Bombs away. Turn for home.",
	dlg_hoc = "Pointe du Hoc is silent. The Rangers report empty casemates: the guns were moved inland.",
	dlg_wave = "The next wave is heading for the beach.",
	dlg_half = "Half of the needed landing craft are ashore.",
	dlg_enough = "Enough landing craft are ashore. Bring in the rest.",
	dlg_free = "The beach is silent. The last craft land unhindered.",
	dlg_lane = "Nothing in this lane. Look at the next marker.",
	dlg_found = "There they are, under the hedge! Destroy the five guns.",
	dlg_rangers = "The Rangers have found the guns. They are marked now.",
	dlg_fire = "The guns in the lane open fire on the beach!",
	dlg_col = "An armoured column is rolling towards the beach! Flares mark it. Stop it with bombs, or with ship guns on the last slope.",
	dlg_colgone = "The column is destroyed.",
	dlg_reach = "A column has broken through to the beach. Many men are lost.",
	dlg_stuck = "A column is stuck on its road. It will not reach the beach.",
	dlg_planes = "German planes from inland!",
	dlg_night = "Bombers and torpedo boats are coming for the anchored ships!",
	dlg_uboat = "A periscope! There is a submarine near the anchorage.",
	score_main = "Craft ashore: #Mission.Ashore# (24 needed), men: #Mission.Men# (450 needed), transports: #Mission.TrLeft# of 5",
	score_bomb = "Strongpoints left: #Mission.PostsLeft# of 18",
	score_ship = "Casemates left: #Mission.HocLeft# of 6, strongpoints: #Mission.PostsLeft# of 18, air groups shot down: #Mission.RaidersShot#",
	score_hour = "Concrete strongpoints left: #Mission.EndsLeft# of 2, all strongpoints: #Mission.PostsLeft# of 18. Landing in #Mission.TimeLeft# s",
	score_land = "Craft on the way: #Mission.Afloat#, lost: #Mission.Lost#, strongpoints firing: #Mission.PostsLeft#",
	score_lane = "Lanes left to search: #Mission.LanesLeft#",
	score_guns = "Hidden guns left: #Mission.GunsLeft# of 5",
	score_col = "Column #Mission.ColName#: #Mission.ColLeft# vehicles, #Mission.ColTime# s to the beach. Columns through: #Mission.ColReached#",
	score_nocol = "No column in sight. Columns through: #Mission.ColReached#, hidden guns left: #Mission.GunsLeft#",
	score_dusk = "Destroyers on the screen: #Mission.Screen# of #Mission.ScreenGoal#",
	score_sea = "Torpedo boats and submarine: #Mission.SeaLeft#, bombers: #Mission.AirLeft#. Hold out for #Mission.TimeLeft# s",
	win = "Omaha Beach is ours, and the fleet lies safe off the coast.",
	fail_craft = "Too few landing craft are left. The landing has failed.",
	fail_men = "Too few men are left on the beach. The landing has failed.",
	fail_transports = "Three transports are lost. The landing is called off.",
	fail_fleet = "The last warship is lost. Nobody covers the landing any more.",
	fail_columns = "Two armoured columns have reached the beach. The beach is lost.",
}

NORM = {
	transports = { "Ancon", "SamuelChase", "Henrico", "CharlesCarroll", "ThomasJefferson" },
	gunline = { "Texas", "Arkansas", "Glasgow", "Montcalm", "GeorgesLeygues" },
	destroyers = { "Frankford", "McCook", "Carmick", "Doyle", "Satterlee", "Talybont" },
	guns = { "WN73", "WN72", "WN70", "WN66", "WN65", "WN64", "WN62a", "WN62b", "WN61", "WN60" },
	mgs = { "MG72", "MG71", "MG70", "MG65", "MG62a", "MG62b", "MG61", "MG60" },
	ends = { "WN72", "WN61" },
	-- strongpoints the computer's own ships and planes may take before the landing, the first n of them by difficulty; the others stay for the player
	helpers = { "WN64", "WN70", "MG65", "MG70", "WN65", "WN66" },
	strafe = { "MG71", "MG62a", "MG60", "MG72" },											-- what the fighters may strafe before the landing, the first n of them by difficulty
	hoc = { "Hoc_1", "Hoc_2", "Hoc_3", "Hoc_4", "Hoc_5", "Hoc_6" },
	flak = { "Flak_1", "Flak_2", "Flak_3", "Flak_4", "Flak_Hoc1", "Flak_Hoc2" },
	bombers = { "Baker1", "Baker2", "Baker3" },
	fighters = { "P38_1", "P38_2", "P38_3" },
	wing = { "P47_1", "P47_2" },
	scouts = { "Scout_1", "Scout_2" },
	strikes = { "Strike_1", "Strike_2", "Strike_3" },
	raiders = { "Raider_1", "Raider_2", "Raider_3", "Raider_4", "Raider_5" },
	counters = { "Counter_1", "Counter_2", "Counter_3", "Counter_4" },
	night = { "Night_1", "Night_2", "Night_3", "Night_4" },
	boats = { "SBoot_11", "SBoot_12", "SBoot_13", "SBoot_21", "SBoot_22", "SBoot_23", "UBoot" },
	inland = { "Inland_1", "Inland_2", "Inland_3" },
	border = { 28000, 23000 },																-- half the map
	lanes = { "A", "B", "C" },
	columns = { Column1 = { "Column_1", "Colleville", 1 }, Column2 = { "Column_2", "Vierville", 2 }, Column3 = { "Column_3", "Saint-Laurent", 3 } },
	-- the last stage of each wave (the raiders need four minutes to the ships: they are sent home when the landing is over): after a load they are sent away again when their stage is over
	stage = { Raider1 = 4, Raider2 = 4, Raider3 = 4, Raider4 = 4, Raider5 = 4, Lightnings = 3, Thunderbolts = 3, Scouts = 5, Strike1 = 6, Strike2 = 6, Strike3 = 6, Counter1 = 6, Counter2 = 6,
		Counter3 = 6, Counter4 = 6, Column1 = 6, Column2 = 6, Column3 = 6, Rockets = 7, LCVP1 = 4, LCVP2 = 4, LCVP3 = 4, LCVP4 = 4 },
	names = { Baker1 = "a B-17 squadron", Baker2 = "a B-17 squadron", Baker3 = "a B-17 squadron", P47_1 = "a P-47 squadron", P47_2 = "a P-47 squadron", Texas = "USS Texas", Arkansas = "USS Arkansas", Glasgow = "HMS Glasgow", Montcalm = "FFS Montcalm",
		GeorgesLeygues = "FFS Georges Leygues", Frankford = "USS Frankford", McCook = "USS McCook", Carmick = "USS Carmick", Doyle = "USS Doyle", Satterlee = "USS Satterlee", Talybont = "HMS Talybont" },
}

function luaPrecacheUnits()
	for _, id in ipairs({ 40, 12, 116, 993, 230, 193, 77 }) do PrepareClass(id) end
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
	this.Difficulty = GetDifficulty and GetDifficulty() or 1

	-- what the conditions of the stages and the score lines read (rules.fields of the JSON)
	Mission.PostsLeft = 18
	Mission.HocLeft = 6
	Mission.EndsLeft = 2
	Mission.RaidersShot = 0
	Mission.BombersDone = false
	Mission.LandingOver = false
	Mission.Found = false
	Mission.LanesLeft = 3
	Mission.GunsLeft = 5
	Mission.CounterOver = false
	Mission.Ready = false
	Mission.SeaClear = false
	Mission.Ashore = 0
	Mission.Afloat = 0
	Mission.Lost = 0
	Mission.Men = 0
	Mission.TrLeft = 5
	Mission.ColReached = 0
	Mission.ColName = ""
	Mission.ColLeft = 0
	Mission.ColTime = 0
	Mission.Screen = 0
	Mission.ScreenGoal = 4
	Mission.SeaLeft = 0
	Mission.AirLeft = 0
	Mission.TimeLeft = 0
	Mission.OfferName = ""
	luaNormKeyFind()
	this.MenLost = 0										-- whole and parts; Mission.Men is what the player sees
	this.LaneShare = 1										-- changed by the effect "hoc"
	this.Craft = {}										-- name -> { s = "go" | "ashore" | "lost", t = came, ... }
	this.Free = {}										-- craft that sail on alone, already counted
	this.Cols = {}
	this.Removed = {}										-- taken away by the script: not shot down
	this.Shot = {}
	this.Home = {}
	this.Dropped = {}
	this.Lane = NORM.lanes[random(1, 3)]
	this.LaneDone = {}
	this.SayQueue = {}
	this.Once = {}
	this.NextWork = 0

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = MK_BuildObjectives()
	this.Objectives["marker2"] = { [1] = { ["ID"] = "NormMarks", ["Text"] = "", ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 0, ["ScoreFailed"] = 0 } }
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	SetThink(this, "luaNorm_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

-- ---------------------------------------------------------------- small helpers
function luaNormBy(t) return t[(Mission.Difficulty or 1) + 1] or t[2] end			-- a rule with one value per difficulty
function luaNormLiving(names)
	local t = {}
	for _, n in ipairs(names) do
		local u = MK_Unit(n)
		if u and not u.Dead then table.insert(t, u) end
	end
	return t
end
function luaNormCount(names) return table.getn(luaNormLiving(names)) end
function luaNormPosts() local t = {}; for _, s in ipairs({ NORM.guns, NORM.mgs }) do for _, n in ipairs(s) do table.insert(t, n) end end; return t end
function luaNormFirst(names, n) local t = {}; for i = 1, math.min(n, table.getn(names)) do t[i] = names[i] end; return t end
function luaNormHas(names, n) for _, x in ipairs(names) do if x == n then return true end end return false end
function luaNormSelected() local u = GetSelectedUnit(); if u and not u.Dead then return u end return nil end
-- the units the player may still take: living, and not on their way home. The transports are not his
function luaNormUsable(names)
	local t = {}
	for _, u in ipairs(luaNormLiving(names)) do if not Mission.Home[u.Name] then table.insert(t, u) end end
	return t
end
function luaNormAnyUsable()
	for _, s in ipairs({ NORM.destroyers, NORM.gunline, NORM.bombers, NORM.fighters, NORM.scouts, NORM.strikes, NORM.wing }) do
		local u = luaNormUsable(s)[1]
		if u then return u end
	end
	return nil
end
function luaNormNearest(u, list)
	local best, bd = nil, 1e9
	for _, x in ipairs(list) do
		if not x.Dead then
			local d = luaGetDistance(u, x)
			if d < bd then best, bd = x, d end
		end
	end
	return best, bd
end
function luaNormIsPlane(u) return u.Class ~= nil and MKR.kind(u) == "plane" end
function luaNormEvery(name, t, s)													-- true at most once every s seconds
	Mission.Clock = Mission.Clock or {}
	if t < (Mission.Clock[name] or -1) then return false end
	Mission.Clock[name] = t + s
	return true
end

-- away without a wreck: not counted as a loss or a kill. Never the unit the player sits in: that one goes when the player has left it
function luaNormRemove(u)
	if not u or u.Dead then return end
	if u == luaNormSelected() then Mission.Home[u.Name] = 0; return end
	Mission.Removed[u.Name] = true
	if MKR.tc.hull then MKR.tc.hull[u.ID] = nil end											-- taken away by the script: no hit that stops the faster clock
	Kill(u, true)
end
-- planes that are done fly off and are taken away a minute later, but not before the eyes of the player: at the latest three minutes later
function luaNormSendHome(names)
	for _, u in ipairs(luaNormLiving(names)) do
		if not Mission.Home[u.Name] then
			Mission.Home[u.Name] = MK_Time() + 60
			if u ~= luaNormSelected() then PilotRetreat(u) end
		end
	end
end
function luaNormHomePump(t)
	for n, at in pairs(Mission.Home) do
		local u = MK_Unit(n)
		if not u or u.Dead then Mission.Home[n] = nil
		elseif t >= at and u ~= luaNormSelected() then
			local sel = luaNormSelected()
			if t >= at + 120 or not sel or luaGetDistance(sel, u) > 3500 then Mission.Home[n] = nil; luaNormRemove(u) end
		end
	end
end

-- ---------------------------------------------------------------- texts
-- one text every 8 s of real time: two texts of the same moment are not shown on top of each other
function luaNormSay(key) table.insert(Mission.SayQueue, key) end
function luaNormSayOnce(key)
	if Mission.Once[key] or Mission.Loading then return end
	Mission.Once[key] = true
	luaNormSay(key)
end
function luaNormSayPump(t)
	if table.getn(Mission.SayQueue) == 0 or t < (Mission.NextSay or 4) then return end
	Mission.NextSay = t + 8 * (MKR.tc.on and MKR.tc.factor or 1)
	local key = table.remove(Mission.SayQueue, 1)
	StartDialog(key, { ["sequence"] = { { ["message"] = key } } })
end

-- ---------------------------------------------------------------- the change of role: offered by a text, taken with one key, never forced while the player's unit lives
-- the key: IC_MENU_SELECT ("Confirm" in the options, Enter at first). The game hands an input listener every press of an action of the group IG_ALWAYS, also outside films and
-- menus. IC_ENDMOVIEPLAY is in that group too, but Space belongs to it as well, and Space clears the target in play: a role would be taken over by accident
function luaNormKeyFind()
	Mission.Key, Mission.KeyName = IC_MENU_SELECT, "Enter"
	if X360COMP then Mission.Key, Mission.KeyName = IC_SM_JUMP_IN, ICON_Y or "Y"; return end
	local keys = GetConfiguredInput and GetConfiguredInput(IC_MENU_SELECT)
	if type(keys) ~= "table" or type(keys[1]) ~= "string" then return end
	luaSetNarrativeParam(IC_MENU_SELECT, 77)												-- the key the player has chosen, in the words of the game's own hints
	if Control and type(Control.NarrativeParam77) == "string" then Mission.KeyName = Control.NarrativeParam77 end
end
function luaNormKeyOn(fn)
	if Mission.KeyOn then RemoveListener("input", "NormKey") end
	Mission.KeyOn = fn
	AddListener("input", "NormKey", { ["callback"] = fn, ["inputID"] = { Mission.Key }, ["inputValue"] = {} })
end
function luaNormKeyOff()
	if Mission.KeyOn then RemoveListener("input", "NormKey") end
	Mission.KeyOn = nil
end
function luaNormName(u) return NORM.names[u.Name] or "a P-38 squadron" end

function luaNormOffer(names)
	Mission.Pool = names
	Mission.Offer = nil
	luaNormKeyOff()
	local u, sel = luaNormUsable(names)[1], luaNormSelected()
	if not u or (sel and luaNormHas(names, sel.Name)) then return end
	Mission.Offer = { names = names, n = 0, next = MK_Time() }
	luaNormKeyOn("luaNormTake")
	print(string.format("NORM offer %s t %.0f", u.Name, MK_Time()))
end
-- every tick: which unit the player holds. The game answers nil only when there is none: the last one is lost. An open map, a film or a computer at the wheel do not change the
-- answer. A lost unit is replaced in this same tick, without a key and without the dark screen: first the units of this stage, then a destroyer, a big ship, a plane
function luaNormHolds(t)
	local sel, my = luaNormSelected(), Mission.My
	if sel then
		if my and my ~= sel and not my.Dead then luaNormLeft(my) end
		sel.Mine, sel.Aim, sel.Wait = true, nil, nil										-- when the player leaves it, it gets fresh orders
		Mission.My = sel
		return
	end
	if my and not my.Dead then luaNormGive(my); return end									-- it lives: the player gets it back, no words about it
	local o, j = Mission.Offer, Mission.Jump
	Mission.Jump = { names = o and o.names or j and j.names or Mission.Pool or NORM.destroyers, left = my and my.Name }
	Mission.Offer = nil
	luaNormKeyOff()
	print(string.format("NORM the player's unit %s is lost t %.0f", tostring(my and my.Name), t))
	luaNormJump()
end
function luaNormLeft(u)																	-- what was left behind gets its orders now
	u.Aim = nil
	Mission.NextOrders = 0
	if Mission.Home[u.Name] and luaNormIsPlane(u) then PilotRetreat(u) end					-- its stage is over: it flies home, also when he took the next unit on the map
end
function luaNormGive(u)																	-- the game lets nobody take a unit that is not open to the player
	SetRoleAvailable(u, EROLF_ALL, PLAYER_ANY)
	SetSelectedUnit(u)
end
function luaNormOfferPump(t)
	local o, sel = Mission.Offer, luaNormSelected()
	if Mission.Cut and GameTime() - Mission.Cut > 5 * (MKR.tc.on and MKR.tc.factor or 1) then print("NORM the dark screen did not answer"); luaNormDark() end
	if Mission.Jump or not sel then return end
	if not o then luaNormReadyKey(t); return end
	local u = luaNormUsable(o.names)[1]
	if not u or (sel and luaNormHas(o.names, sel.Name)) then Mission.Offer = nil; luaNormKeyOff(); return end		-- nobody left, or taken over by the map or the unit keys
	if o.n < 3 and t >= o.next then
		o.n = o.n + 1; o.next = t + 40 * (MKR.tc.on and MKR.tc.factor or 1)
		Mission.OfferName = luaNormName(u)
		MissionNarrative(NMT.offer)
	end
end
function luaNormTake()
	luaNormKeyOff()																-- first of all: a held key comes again
	local o = Mission.Offer
	Mission.Offer = nil
	if not o or Mission.EndMission or Mission.Jump then return end
	local sel = luaNormSelected()
	Mission.Jump = { names = o.names, left = sel and sel.Name }
	luaNormCut()
end
-- the game keeps one waiting function for the dark screen, a second Blackout throws the first one away: so the change of role and the dusk share this one
function luaNormCut()
	if Mission.Cut then return end
	Mission.Cut = GameTime()
	Blackout(true, "luaNormDark", 0.7)
end
function luaNormDark()
	if not Mission.Cut then return end
	Mission.Cut = nil
	if Mission.DuskDue then luaNormDusk() end
	luaNormJump()
	Blackout(false, "", 0.7)
end
function luaNormJump()
	local j = Mission.Jump
	Mission.Jump, Mission.JumpT = nil, MK_Time()
	if j and not Mission.EndMission then
		local u = luaNormUsable(j.names)[1] or luaNormAnyUsable()							-- she may have been lost in this second
		if u then
			luaNormGive(u)
			Mission.My = u; u.Mine, u.Aim, u.Wait = true, nil, nil
			Mission.OfferName = luaNormName(u)
			MissionNarrative(NMT.taken)
			print(string.format("NORM role %s left %s t %.0f", u.Name, tostring(j.left), MK_Time()))
		end
		local left = j.left and MK_Unit(j.left)
		if left and not left.Dead and left ~= u then luaNormLeft(left) end
	end
end
-- stage 7: Enter ends the wait, but only when the screen stands. The key comes on 8 s after a change of role at the soonest: a key held down comes again and again
function luaNormReadyKey(t)
	if MK_Stage() ~= 7 or Mission.Offer or Mission.Jump or Mission.KeyOn or Mission.Ready or t - (Mission.JumpT or -99) < 8 or Mission.ScreenGoal == 0 or Mission.Screen < Mission.ScreenGoal then return end
	luaNormKeyOn("luaNormReady")
	luaNormSayOnce(NMT.ready)
end
function luaNormReady()
	luaNormKeyOff()
	if MK_Stage() ~= 7 then return end
	Mission.Ready = true
	print(string.format("NORM ready with %d destroyers on the screen t %.0f", Mission.Screen, MK_Time()))
end

-- ---------------------------------------------------------------- hooks of the stage runtime
-- skill levels by difficulty, as the game's own missions (enemy: STUN / SPNORMAL / SPVETERAN, own: ELITE / SPVETERAN / SPNORMAL)
function luaNormSetupUnit(u, side, group)
	if not u or u.Dead then return end
	if group and string.sub(group, 1, 6) == "Column" then return end					-- a column has no crew that shoots
	if side == "Allied" then SetSkillLevel(u, ({ [0] = SKILL_ELITE, [1] = SKILL_SPVETERAN, [2] = SKILL_SPNORMAL })[Mission.Difficulty] or SKILL_SPVETERAN)
	else SetSkillLevel(u, ({ [0] = SKILL_STUN, [1] = SKILL_SPNORMAL, [2] = SKILL_SPVETERAN })[Mission.Difficulty] or SKILL_SPNORMAL) end
	if group and string.sub(group, 1, 4) == "Lane" then
		ArtilleryEnable(u, false)
		AddUntouchableUnit(u)
		SetForcedReconLevel(u, 0, PARTY_ALLIED)
	elseif luaNormIsPlane(u) then
		if side ~= "Allied" then SetForcedReconLevel(u, 2, PARTY_ALLIED) end			-- called out by the air watch: on the map from the start
	elseif MKR.kind(u) then
		UnitFreeFire(u)
		if side ~= "Allied" then TorpedoEnable(u, true); RepairEnable(u, false) end
	end
end

-- which units of a wave come
function luaNormWaveUnits(group, names)
	local n, kind, i = table.getn(names), string.gsub(group, "%d", ""), tonumber(string.sub(group, -1))
	if string.sub(group, 1, 4) == "Lane" then if group ~= "Lane" .. Mission.Lane then n = 0 end
	elseif kind == "Raider" then if i > luaNormBy(MK.rules.raiders) then n = 0 end
	elseif kind == "Counter" then
		local many = luaNormBy(MK.rules.counters)
		if Mission.RaidersShot >= luaNormBy(MK.rules.raiders_shot_for_less) then many = many - 1 end		-- shot down in the morning, missing in the afternoon
		if i > many then n = 0 end
	elseif kind == "Night" then if i > luaNormBy(MK.rules.night) then n = 0 end
	elseif kind == "Boats" then n = luaNormBy(MK.rules.boats) end
	return luaNormFirst(names, n)
end

function luaNormWave(group, units, restored)
	local over = restored and NORM.stage[group] and NORM.stage[group] < (Mission.LoadStage or 0)
	if over and string.sub(group, 1, 4) == "LCVP" and Mission.LoadStage <= 6 then				-- those that landed unhindered are still under way, and counted
		for i, u in ipairs(units) do
			if i > 1 then LeaveFormation(u) end
			SetRoleAvailable(u, EROLF_ALL, PLAYER_AI)
			Mission.Free[u.Name] = true
			StartLanding2(u)
		end
		return
	end
	if over then for _, u in ipairs(units) do luaNormRemove(u) end return end
	local kind = string.gsub(group, "%d", "")
	if kind == "LCVP" then
		for i, u in ipairs(units) do
			if i > 1 then LeaveFormation(u) end											-- each craft has a landing place of its own
			SetRoleAvailable(u, EROLF_ALL, PLAYER_AI)
			Mission.Craft[u.Name] = { s = "go", t = MK_Time(), next = 0 }
		end
		if group ~= "LCVP1" then luaNormSayOnce(NMT.dlg_wave) end
	elseif group == "Rockets" then
		for i, u in ipairs(units) do if i > 1 then LeaveFormation(u) end; SetRoleAvailable(u, EROLF_ALL, PLAYER_AI) end
	elseif group == "Lightnings" then
		for i, u in ipairs(units) do if i > 1 then LeaveFormation(u) end end
		luaNormOffer(NORM.fighters)
	elseif group == "Thunderbolts" then
		for i, u in ipairs(units) do if i > 1 then LeaveFormation(u) end end
	elseif group == "Scouts" then
		for i, u in ipairs(units) do if i > 1 then LeaveFormation(u) end end
		luaNormOffer(NORM.scouts)
	elseif kind == "Strike" then
		for _, u in ipairs(units) do luaNormOffer({ u.Name }) end
	elseif kind == "Raider" or kind == "Counter" then
		if kind == "Counter" then luaNormSayOnce(NMT.dlg_planes) end
	elseif kind == "Column" then luaNormColumnStart(group, units[1])
	elseif kind == "Night" or kind == "Boats" then
		for i, u in ipairs(units) do if i > 1 then LeaveFormation(u) end end
		luaNormSayOnce(NMT.dlg_night)
	elseif restored and group == "Lane" .. Mission.Lane and Mission.Found then luaNormReveal()
	elseif group == "UBoat" then
		for _, u in ipairs(units) do SetSubmarineDepthLevel(u, 1) end
	end
	Mission.NextOrders = 0
end

function luaNormStage(n, what)
	if what ~= "start" then
		if n == 3 then
			if Mission.EndsLeft == 0 then luaObj_Completed("secondary", 4) else luaObj_Failed("secondary", 4) end
		elseif n == 4 then luaNormBeachClear()
		elseif n == 5 and not Mission.Found then luaNormFound(NMT.dlg_rangers)
		elseif n == 6 then luaNormColumnsAway(); for f, _ in pairs(Mission.Free) do luaNormRemove(MK_Unit(f)) end; if Mission.ColReached <= MK.rules.columns_max then luaObj_Completed("primary", 3, true) end
		elseif n == 7 then if Mission.ScreenGoal > 0 and Mission.Screen >= Mission.ScreenGoal then luaObj_Completed("secondary", 5) else luaObj_Failed("secondary", 5) end end
		return
	end
	Mission.StageT0 = MK_Time()
	Mission.NextOrders = 0
	Mission.Offer = nil
	luaNormKeyOff()
	Music_Control_SetLevel((n == 5 or n == 7) and MUSIC_TENSION or MUSIC_ACTION)
	if n == 1 then
		Mission.Pool = NORM.bombers
		luaNormLiberators()
	elseif n == 2 then
		luaNormSendHome(NORM.bombers)
		for _, b in ipairs(NORM.bombers) do luaNormDropOff(b) end
		if Mission.B24 then for _, u in ipairs(Mission.B24) do if not u.Dead then Kill(u, true) end end; Mission.B24 = nil end
		luaNormOffer(NORM.gunline)
		luaNormSay(NMT.dlg_s2b)
	elseif n == 4 then
		luaNormSendHome(NORM.fighters); luaNormSendHome(NORM.wing)
		luaNormPostsFire(true)
		luaNormOffer(NORM.destroyers)
		if luaNormCount(luaNormPosts()) > 0 then luaNormSay(NMT.dlg_s4b) end
	elseif n == 5 then
		luaNormSendHome(NORM.raiders)
		for _, k in ipairs(NORM.lanes) do luaNormMark("Lane_" .. k, true) end
	elseif n == 6 then
		luaNormSendHome(NORM.scouts)
		Mission.LaneFire = luaNormCount(luaNormLaneGuns()) > 0
		for _, u in ipairs(luaNormLiving(luaNormLaneGuns())) do ArtilleryEnable(u, true) end
		if Mission.LaneFire then luaNormSay(NMT.dlg_fire) end
		if not luaNormSelected() or luaNormIsPlane(luaNormSelected()) then luaNormOffer(NORM.destroyers) end
	elseif n == 7 then
		luaNormSendHome(NORM.counters); luaNormSendHome(NORM.strikes)
		luaNormPostsFire(false)																-- the beach is taken by the evening: what still stands there is cut off and silent
		for _, u in ipairs(luaNormLiving(luaNormLaneGuns())) do ArtilleryEnable(u, false) end
		for _, u in ipairs(luaNormLiving({ "Rocket_1", "Rocket_2", "Rocket_3" })) do Mission.Home[u.Name] = MK_Time() + 5 end		-- their work is done: away in the dark
		for _, s in ipairs(luaNormLiving(NORM.destroyers)) do								-- the targets of the day are done with: a target of the script keeps a ship from choosing its own
			if s ~= luaNormSelected() then s.Aim = nil; SetFireTarget(s, nil) end
		end
		if Mission.Loading then luaNormDusk() else Mission.DuskDue = true; luaNormCut() end
		luaNormOffer(NORM.destroyers)
	elseif n == 8 then
		if not Mission.IsDusk then luaNormDusk() end
		luaNormOffer(NORM.destroyers)
	end
end

-- the runtime asks in a quiet stage: the fight with the guns in the lane is no contact (they are positions on land), but nobody bombs at double speed
function luaNormBusy(n) return n == 5 and Mission.Found and Mission.GunsLeft > 0 end

function luaNormStatus()
	local function n(party, kinds)
		local r, c = recon and recon[party] and recon[party].own, 0
		for _, k in ipairs(kinds) do for _, u in pairs(r and r[k] or {}) do if type(u) == "table" and not u.Dead then c = c + 1 end end end
		return c
	end
	local ships = { "battleship", "cruiser", "destroyer", "mothership", "submarine", "torpedoboat", "cargo", "landingship" }
	local planes = { "fighter", "divebomber", "torpedobomber", "levelbomber", "reconplane", "kamikaze" }
	return string.format("posts %d hoc %d ashore %d afloat %d lost %d men %d tr %d guns %d col %d units own %d+%d foe %d+%d", Mission.PostsLeft, Mission.HocLeft, Mission.Ashore, Mission.Afloat, Mission.Lost,
		Mission.Men, Mission.TrLeft, Mission.GunsLeft, Mission.ColReached, n(PARTY_ALLIED, ships), n(PARTY_ALLIED, planes), n(PARTY_JAPANESE, ships), n(PARTY_JAPANESE, planes))
end

-- state that is not in the units or in the effects. A checkpoint is saved at the start of a stage: no craft and no column is under way then
function luaNormSave()
	local once, shot = {}, {}
	for k, _ in pairs(Mission.Once) do table.insert(once, k) end
	for k, _ in pairs(Mission.Shot) do table.insert(shot, k) end
	return { ashore = Mission.Ashore, lost = Mission.Lost, landed = Mission.MenLanded or 0, menlost = Mission.MenLost, cols = Mission.ColReached, lane = Mission.Lane, found = Mission.Found,
		over = Mission.LandingOver, once = once, shot = shot }
end
function luaNormLoad(d, stage)
	Mission.LoadStage = stage
	Mission.AshoreBase, Mission.LostBase, Mission.MenLanded, Mission.MenLost = d.ashore, d.lost, d.landed, d.menlost
	Mission.ColReached, Mission.Lane, Mission.Found, Mission.LandingOver = d.cols, d.lane, d.found, d.over
	for _, k in ipairs(d.once or {}) do Mission.Once[k] = true end
	for _, k in ipairs(d.shot or {}) do Mission.Shot[k] = true end
	luaNormRuins()																		-- the load gives a strongpoint its 0 % hull back: a ruin, not a gun
end

-- effect "hoc": every casemate of Pointe du Hoc that is out takes observers from the guns in the lane
function luaNormEffectHoc(id, dead, total)
	local before = Mission.LaneShare
	Mission.LaneShare = 1 - (1 - MK.rules.hoc_share) * dead / total
	if dead == total then luaNormSayOnce(NMT.dlg_hoc) end
	return string.format("fire of the lane guns %.2f -> %.2f", before, Mission.LaneShare)
end

-- ---------------------------------------------------------------- the beginning
function luaNormFadeIn() Blackout(false, "", 1.5) end

-- the strongpoints wait for the landing craft (their orders of the day) and are left alone by the computer's ships until then, but for the helpers' share
function luaNormPostsFire(on)
	local free = luaNormFirst(NORM.helpers, luaNormBy(MK.rules.helper_posts))
	for _, n in ipairs(luaNormPosts()) do
		local u = MK_Unit(n)
		if u and not u.Dead then
			ArtilleryEnable(u, on)
			if on then RemoveUntouchableUnit(u) elseif not luaNormHas(free, n) then AddUntouchableUnit(u) end
		end
	end
end

-- whose planes may leave where: the game gives every map the same pattern and PilotRetreat flies to the nearest zone of its own side. The sea is north-east, the land south-west
function luaNormZones()
	for _, k in ipairs({ -1, 0, 1 }) do
		local x, z, out = k * NORM.border[1] * 2 / 3, k * NORM.border[2] * 2 / 3, 1000
		SetBorderZoneParty({ ["x"] = x, ["y"] = 0, ["z"] = NORM.border[2] + out }, PARTY_ALLIED)
		SetBorderZoneParty({ ["x"] = NORM.border[1] + out, ["y"] = 0, ["z"] = z }, PARTY_ALLIED)
		SetBorderZoneParty({ ["x"] = x, ["y"] = 0, ["z"] = -NORM.border[2] - out }, PARTY_JAPANESE)
		SetBorderZoneParty({ ["x"] = -NORM.border[1] - out, ["y"] = 0, ["z"] = z }, PARTY_JAPANESE)
	end
end
function luaNormBegin(this)
	this.Loading = MK_HasCheckpoint() ~= nil
	for _, n in ipairs({ "CP_Dog", "CP_Easy" }) do											-- where the craft land; the mission is not about taking them
		local hq = MK_Unit(n)
		if hq then SetInvincible(hq, true); AddUntouchableUnit(hq) end
	end
	luaNormZones()
	luaNormPostsFire(false)
	if this.Loading then for _, u in ipairs(luaNormLiving(NORM.bombers)) do luaNormRemove(u) end end			-- their stage is over in every save
	local loaded = MK_Start()
	for _, s in ipairs({ NORM.transports, NORM.gunline, NORM.destroyers, NORM.bombers }) do for _, u in ipairs(luaNormLiving(s)) do luaNormSetupUnit(u, "Allied") end end
	for _, s in ipairs({ luaNormPosts(), NORM.hoc, NORM.flak }) do for _, u in ipairs(luaNormLiving(s)) do luaNormSetupUnit(u, "Japanese") end end
	for _, u in ipairs(luaNormLiving(NORM.transports)) do SetRoleAvailable(u, EROLF_ALL, PLAYER_AI) end
	if loaded and (loaded == 5 or loaded == 6) then luaNormPostsFire(true) end
	local sel = loaded and (loaded <= 3 and luaNormLiving(NORM.gunline)[1] or luaNormLiving(NORM.destroyers)[1]) or nil
	sel = sel or luaNormLiving(NORM.bombers)[1] or luaNormLiving(NORM.gunline)[1] or luaNormLiving(NORM.destroyers)[1]
	if sel then luaNormGive(sel); this.My = sel end
	if not loaded then
		for _, u in ipairs(luaNormLiving(NORM.bombers)) do
			this.DropOn = this.DropOn or {}; this.DropOn[u.Name] = true
			AddListener("ammoType", "NormDrop_" .. u.Name, { ["callback"] = "luaNormDropped", ["entity"] = { u }, ["ammoType"] = { 0 } })
		end
	end
	if this.Loading then luaNormRuins() end													-- what came back at 0 % hull in this load; later a unit must have stood first
	this.Loading = false
	luaDelay(luaNormFadeIn, 1.5)
	print(string.format("NORM start difficulty %d checkpoint %s lane %s", this.Difficulty, tostring(loaded), this.Lane))
end

-- ---------------------------------------------------------------- stage 1: the bombers
-- the Liberators bomb through cloud and their bombs fall inland, as on the day: two squadrons without the player, no strongpoint is hit by them
function luaNormLiberators()
	for i = 1, 2 do
		SpawnNew({ ["party"] = PARTY_ALLIED,
			["groupMembers"] = { { ["Type"] = 993, ["Name"] = "B-24", ["Race"] = USA, ["WingCount"] = 3, ["Equipment"] = 1 } },
			["area"] = { ["refPos"] = luaNormSky(GetPosition(MK_Unit("Anchorage")), 900 + 150 * i, 1600 * i - 2400), ["angleRange"] = { -1, 1 }, ["lookAt"] = GetPosition(MK_Unit(NORM.inland[i])) },
			["excludeRadiusOverride"] = { ["ownHorizontal"] = 50, ["enemyHorizontal"] = 50, ["ownVertical"] = 50, ["enemyVertical"] = 50, ["formationHorizontal"] = 150 },
			["callback"] = "luaNormLiberatorCame" })
	end
end
function luaNormSky(p, y, dx) return { ["x"] = p.x + dx, ["y"] = y, ["z"] = p.z } end
function luaNormLiberatorCame(u)
	if not u or u.Dead then return end
	Mission.B24 = Mission.B24 or {}
	table.insert(Mission.B24, u)
	local to = MK_Unit(NORM.inland[math.mod(table.getn(Mission.B24) - 1, 3) + 1])
	SetRoleAvailable(u, EROLF_ALL, PLAYER_AI)
	SquadronSetTravelAlt(u, 1000)
	SquadronSetAttackAlt(u, 1000)
	SquadronSetReleaseAlt(u, 1000)
	PilotMoveTo(u, to)
	AddProximityTrigger(u, "NormInland" .. table.getn(Mission.B24), "luaNormLiberatorDrops", to, 250)
end
function luaNormLiberatorDrops(u)
	if not u or u.Dead then return end
	SquadronForceRelease(u)
	PilotRetreat(u)
end
function luaNormDropOff(name)															-- also for a squadron that was shot down or never dropped
	if Mission.DropOn and Mission.DropOn[name] then Mission.DropOn[name] = nil; RemoveListener("ammoType", "NormDrop_" .. name) end
end
function luaNormDropped(u)
	if not u or not u.Name or Mission.Dropped[u.Name] then return end
	luaNormDropOff(u.Name)
	Mission.Dropped[u.Name] = MK_Time()
	if u == luaNormSelected() then luaNormSayOnce(NMT.dlg_drop) end
	print(string.format("NORM dropped %s t %.0f", u.Name, MK_Time()))
end

-- ---------------------------------------------------------------- stage 4: the landing craft
function luaNormCraft(t)
	for n, c in pairs(Mission.Craft) do
		if c.s == "go" then
			local u = MK_Unit(n)
			if not u or u.Dead then c.s = "lost"
			elseif u.LandingFinished then luaNormAshore(n, c, t)
			elseif t - c.t >= MK.rules.craft_limit_s then
				-- stuck on the way: near the sand the men wade, else she counts as lost. No craft can hold up the stage
				local _, d = luaNormNearest(u, luaNormLiving({ "CP_Dog", "CP_Easy" }))
				if d <= MK.rules.wade_range then luaNormAshore(n, c, t) else c.s = "lost"; print("NORM stuck " .. n) end
				if c.s == "lost" then luaNormRemove(u) end
			else
				if not c.sent and t >= c.next then
					c.next = t + 5
					local err = StartLanding2(u)
					if err == 1 or err == -8 then c.sent = true
					elseif err == -7 then
						local cp = luaNormNearest(u, luaNormLiving({ "CP_Dog", "CP_Easy" }))
						if cp then NavigatorMoveToPos(u, GetPosition(cp)) end
					end		-- too far for the order: nearer first
				end
			end
		elseif c.s == "ashore" and c.gone and t >= c.gone then
			c.gone = nil
			local u = MK_Unit(n)
			if u and not u.Dead then luaNormRemove(u) end									-- the empty craft goes back: her place on the sand is free
		end
	end
	-- the raiders have a long way home: they turn before the landing is over, or they would hold the quiet stage after it at normal speed
	if MK_Stage() == 4 and MK_Spawned("LCVP4") then
		Mission.LastWave = Mission.LastWave or t
		if t - Mission.LastWave >= MK.rules.raiders_home_s then luaNormSendHome(NORM.raiders) end
	end
	-- every strongpoint is out and the last wave is on its way: nothing can stop the craft and the player has nothing to do any more. They count, and sail on by themselves
	if MK_Stage() == 4 and Mission.PostsLeft == 0 and MK_Spawned("LCVP4") and Mission.Afloat > 0 then
		Mission.FreeFrom = Mission.FreeFrom or t
		if t - Mission.FreeFrom >= MK.rules.free_run_s then
			print(string.format("NORM %d craft land unhindered t %.0f", Mission.Afloat, t))
			for n, c in pairs(Mission.Craft) do if c.s == "go" then luaNormAshore(n, c, t); c.gone = nil; Mission.Free[n] = true end end
			Mission.Once[NMT.dlg_half], Mission.Once[NMT.dlg_enough] = true, true				-- the text says it all
			luaNormSay(NMT.dlg_free)
		end
	end
	luaNormTally()
end
function luaNormAshore(n, c, t)
	c.s = "ashore"; c.gone = t + MK.rules.craft_stay_s
	Mission.MenLanded = (Mission.MenLanded or 0) + MK.rules.men_per_craft - MK.rules.men_lost_per_post * Mission.PostsLeft
end
function luaNormBeachClear()
	for n, c in pairs(Mission.Craft) do
		local u = MK_Unit(n)
		if c.s == "go" then c.s = "lost" end
		if u and not u.Dead and not Mission.Free[n] then luaNormRemove(u) end
	end
	luaNormTally()
end

-- ---------------------------------------------------------------- stage 5: the lane
function luaNormLaneGuns() local t = {}; for i = 1, 5 do t[i] = "Lane" .. Mission.Lane .. "_" .. i end; return t end
function luaNormMark(name, on)
	Mission.Marks = Mission.Marks or {}
	if on and not Mission.Marks[name] then
		if not Mission.MarksUp then Mission.MarksUp = true; luaObj_Add("marker2", 1) end
		if not MK_Unit(name) then return end
		Mission.Marks[name] = GetPosition(MK_Unit(name))
		luaObj_AddUnit("marker2", 1, Mission.Marks[name])
	elseif not on and Mission.Marks[name] then
		luaObj_RemoveUnit("marker2", 1, Mission.Marks[name])
		Mission.Marks[name] = nil
	end
end
function luaNormSearch(t)
	if Mission.Found or t - Mission.StageT0 < 6 then return end
	local mine = {}
	for _, s in ipairs({ NORM.scouts, NORM.fighters, NORM.wing }) do for _, u in ipairs(luaNormLiving(s)) do if not Mission.Home[u.Name] then table.insert(mine, u) end end end
	local left = 0
	for _, k in ipairs(NORM.lanes) do
		if not Mission.LaneDone[k] and MK_Unit("Lane_" .. k) then
			local p, d = GetPosition(MK_Unit("Lane_" .. k)), 1e9
			for _, u in ipairs(mine) do local q = GetPosition(u); d = math.min(d, math.sqrt((q.x - p.x) ^ 2 + (q.z - p.z) ^ 2)) end	-- over the ground: the height does not count
			if k == Mission.Lane and d <= MK.rules.found_range then luaNormFound(NMT.dlg_found); return end
			if k ~= Mission.Lane and d <= MK.rules.empty_range then
				Mission.LaneDone[k] = true
				luaNormMark("Lane_" .. k, false)
				luaNormSay(NMT.dlg_lane)
			else left = left + 1 end
		end
	end
	Mission.LanesLeft = left
end
function luaNormReveal()
	for _, u in ipairs(luaNormLiving(luaNormLaneGuns())) do
		SetForcedReconLevel(u, 2, PARTY_ALLIED)
		RemoveUntouchableUnit(u)
		if Mission.LoadStage == 6 then ArtilleryEnable(u, true) end									-- they fire in stage 6 only
		if luaObj_IsActive("secondary", 3) then luaObj_AddUnit("secondary", 3, u) end
	end
end
function luaNormFound(text)
	Mission.Found = true
	for _, k in ipairs(NORM.lanes) do luaNormMark("Lane_" .. k, false) end
	if Mission.MarksUp then luaObj_Completed("marker2", 1, nil, true) end
	luaNormReveal()
	luaNormSay(text)
	print(string.format("NORM lane %s found t %.0f", Mission.Lane, MK_Time()))
end

-- ---------------------------------------------------------------- stage 6: the columns
function luaNormMembers(c)
	local t = {}
	for _, m in pairs(c.unit and c.unit.Members or {}) do if type(m) == "table" and not m.Dead then table.insert(t, m) end end
	return t
end
function luaNormColumnStart(group, u)
	if not u then return end
	local d = NORM.columns[group]
	local c = { unit = u, name = d[2], n = d[3], t = MK_Time(), limit = luaNormBy(MK.rules.column_s), marks = {} }
	Mission.Cols[d[3]] = c
	LandConvoySetSpeed(u, (MK.rules.column_road_m[d[3]] - MK.rules.column_length_m) / c.limit)	-- its head comes to the end of the road when the clock runs out; the road is a ring, a head beyond the end would start again inland
	LandConvoyStart(u)
	for _, m in ipairs(luaNormMembers(c)) do
		SetForcedReconLevel(m, 2, PARTY_ALLIED)
		if luaObj_IsActive("primary", 3) then luaObj_AddUnit("primary", 3, m); table.insert(c.marks, m) end
	end
	luaNormSay(NMT.dlg_col)
	print(string.format("NORM column %d %s %d vehicles %d s t %.0f", c.n, c.name, table.getn(luaNormMembers(c)), c.limit, c.t))
end
function luaNormColumnOver(c, how)
	c.over = how
	for _, m in ipairs(c.marks) do luaObj_RemoveUnit("primary", 3, m) end
	c.marks = {}
	print(string.format("NORM column %d %s t %.0f", c.n, how, MK_Time()))
end
function luaNormAfterColumn()																	-- the fighter-bombers for the next column if they are here, else a destroyer
	for _, u in ipairs(luaNormLiving(NORM.strikes)) do
		if not Mission.Home[u.Name] then
			if not (Mission.Offer and luaNormHas(Mission.Offer.names, u.Name)) then luaNormOffer({ u.Name }) end
			return
		end
	end
	luaNormOffer(NORM.destroyers)
end
function luaNormAtBeach(c, members)														-- one vehicle at the end of the road is enough
	local e = MK.rules.column_end[c.n]
	for _, m in ipairs(members) do
		local p = GetPosition(m)
		if math.sqrt((p.x - e[1]) ^ 2 + (p.z - e[2]) ^ 2) <= MK.rules.column_near_m then return true end
	end
	return false
end
function luaNormColumns(t)
	local show = nil
	for i = 1, 3 do
		local c = Mission.Cols[i]
		if c and not c.over then
			local m = luaNormMembers(c)
			local left = c.limit - (t - c.t)
			if table.getn(m) > 0 then c.seen = true end
			if table.getn(m) == 0 and not c.seen and t - c.t < 10 then								-- the vehicles are not there yet
			elseif table.getn(m) == 0 then
				luaNormColumnOver(c, "destroyed")
				luaNormSay(NMT.dlg_colgone)
				luaNormSendHome({ "Strike_" .. i })
				luaNormAfterColumn()
			elseif left <= 0 and not luaNormAtBeach(c, m) then
				if left <= -MK.rules.column_late_s then												-- stuck on its road: it does no harm
					luaNormColumnOver(c, "is stuck inland")
					LandConvoyStop(c.unit)
					c.gone = t + 30
					luaNormSay(NMT.dlg_stuck)
					luaNormSendHome({ "Strike_" .. i })
					luaNormAfterColumn()
				elseif not show or left < show.left then show = { left = left, name = c.name, n = table.getn(m) } end
			elseif left <= 0 then
				luaNormColumnOver(c, "reached the beach")
				LandConvoyStop(c.unit)
				Mission.ColReached = Mission.ColReached + 1
				Mission.MenLost = Mission.MenLost + MK.rules.column_men * table.getn(m) / 4			-- a column that lost half its vehicles does half the harm
				c.gone = t + 30
				luaNormSay(NMT.dlg_reach)
				luaNormSendHome({ "Strike_" .. i })
				luaNormAfterColumn()
			else
				if not show or left < show.left then show = { left = left, name = c.name, n = table.getn(m) } end
				if luaNormEvery("flare" .. i, t, 20) then
					local p = GetPosition(m[1])
					Effect("StarShellBurst", { ["x"] = p.x, ["y"] = p.y + 220, ["z"] = p.z })
				end
			end
		elseif c and c.gone and t >= c.gone then c.gone = nil; for _, m in ipairs(luaNormMembers(c)) do Kill(m, true) end end		-- fought down on the sand
	end
	Mission.Column = show ~= nil
	if show then Mission.ColName, Mission.ColLeft, Mission.ColTime = show.name, show.n, math.max(0, math.ceil(show.left)) end
	local over = 0
	for i = 1, 3 do if Mission.Cols[i] and Mission.Cols[i].over then over = over + 1 end end
	Mission.CounterOver = over == 3
end
function luaNormColumnsAway()
	for i = 1, 3 do
		local c = Mission.Cols[i]
		if c then
			if not c.over then luaNormColumnOver(c, "out of time") end
			for _, m in ipairs(luaNormMembers(c)) do Kill(m, true) end
		end
	end
end

-- what stands behind the beach costs men while the counter-attack lasts: strongpoints left alive and the guns in the lane
function luaNormBeach(t, dt)
	local n = MK_Stage()
	if n ~= 5 and n ~= 6 then return end
	Mission.MenLost = Mission.MenLost + dt * Mission.PostsLeft / luaNormBy(MK.rules.post_man_s)
	if n == 6 then Mission.MenLost = Mission.MenLost + dt * Mission.GunsLeft * Mission.LaneShare / luaNormBy(MK.rules.lane_man_s) end
end

-- ---------------------------------------------------------------- stage 7: dusk. The scene keeps its fog and water; sky, light and the hour of the eyes change behind a dark screen
function luaNormDusk()
	Mission.IsDusk, Mission.DuskDue = true, nil
	for _, s in ipairs({ NORM.counters, NORM.raiders }) do for _, u in ipairs(luaNormLiving(s)) do luaNormRemove(u) end end		-- behind the dark screen: a plane on its way home would keep the clock slow
	SetDayTime(22)
	SetSky("sky_051")
	SetLight({ ["Ambient"] = { 58, 60, 78 }, ["Diffuse"] = { 128, 88, 66 }, ["HorizontalAngle"] = 300, ["VerticalAngle"] = 8 })
end

-- ---------------------------------------------------------------- the orders of what nobody steers; the player's unit is left alone
function luaNormShoot(ships, targets)														-- each ship its own target as long as it lives, the nearest first
	if table.getn(targets) == 0 then return end
	local sel = luaNormSelected()
	for i, s in ipairs(ships) do
		if s ~= sel and (not s.Aim or s.Aim.Dead or not luaNormHas(targets, s.Aim)) then
			s.Aim = targets[math.mod(i - 1, table.getn(targets)) + 1]
			SetFireTarget(s, s.Aim)
		end
	end
end
function luaNormFly(planes, targets, wait)													-- attack; without a target circle over a place
	local sel = luaNormSelected()
	for i, p in ipairs(planes) do
		if p ~= sel and not Mission.Home[p.Name] and (not p.Aim or p.Aim.Dead) then
			local a = targets[math.mod(i - 1, math.max(1, table.getn(targets))) + 1]
			if a then p.Aim = a; PilotSetTarget(p, a)
			elseif wait and p.Wait ~= wait then p.Wait = wait; PilotMoveTo(p, MK_Unit(wait)) end
		end
	end
end
function luaNormNear(r, ships, i)															-- each group another one of the four nearest ships: the way is long enough
	local t = {}
	for _, u in ipairs(ships) do table.insert(t, { u = u, d = luaGetDistance(r, u) }) end
	table.sort(t, function(a, b) return a.d < b.d end)
	local n = math.min(4, table.getn(t))
	return n > 0 and { t[math.mod(i, n) + 1].u } or {}
end
function luaNormOrders(t)
	if t < (Mission.NextOrders or 0) then return end
	Mission.NextOrders = t + 15
	local n = MK_Stage()
	local help = luaNormLiving(luaNormFirst(NORM.helpers, luaNormBy(MK.rules.helper_posts)))
	local hoc, flak = luaNormLiving(NORM.hoc), luaNormLiving(NORM.flak)
	local line, dds, tr = luaNormLiving(NORM.gunline), luaNormLiving(NORM.destroyers), luaNormLiving(NORM.transports)
	local all = {}
	for _, s in ipairs({ dds, tr }) do for _, u in ipairs(s) do table.insert(all, u) end end
	if n == 1 then
		luaNormFly(luaNormLiving({ "Baker2", "Baker3", "Baker1" }), help, "Inland_2")
	elseif n <= 4 then
		-- the line shells the helpers' posts and the flak; what the player leaves behind goes on at Pointe du Hoc
		local own = {}
		for _, u in ipairs(help) do table.insert(own, u) end
		for _, u in ipairs(flak) do table.insert(own, u) end
		local left, rest = {}, {}
		for _, s in ipairs(line) do table.insert(s.Mine and left or rest, s) end
		luaNormShoot(rest, table.getn(own) > 0 and own or hoc)
		luaNormShoot(left, table.getn(hoc) > 0 and hoc or own)
		if n == 3 then
			-- fighters against the open machine-gun posts, so many of them as the difficulty leaves to the helpers; the P-38 bombs go to the helpers' strongpoints first
			local mg = luaNormLiving(luaNormFirst(NORM.strafe, luaNormBy(MK.rules.strafe_posts)))
			for _, u in ipairs(mg) do RemoveUntouchableUnit(u) end
			luaNormFly(luaNormLiving(NORM.wing), table.getn(mg) > 0 and mg or help, "AimEasy")
			luaNormFly(luaNormLiving({ "P38_2", "P38_3", "P38_1" }), table.getn(help) > 0 and help or mg, "AimEasy")
		end
	end
	if n == 4 then
		local near = {}
		for i = 1, math.min(table.getn(dds), luaNormBy(MK.rules.landing_ships)) do near[i] = dds[table.getn(dds) + 1 - i] end
		for _, s in ipairs(near) do
			local sel = luaNormSelected()
			if s ~= sel and (not s.Aim or s.Aim.Dead) then
				s.Aim = luaNormNearest(s, luaNormLiving(luaNormPosts()))
				if s.Aim then SetFireTarget(s, s.Aim) end
			end
		end
		for i, r in ipairs(luaNormLiving({ "Rocket_1", "Rocket_2", "Rocket_3" })) do
			if not r.Aim or r.Aim.Dead then r.Aim = luaNormNearest(r, luaNormLiving(luaNormPosts())); if r.Aim then NavigatorAttackMove(r, r.Aim, {}) end end
		end
	elseif n == 5 then
		luaNormFly(luaNormLiving(NORM.scouts), Mission.Found and luaNormLiving(luaNormLaneGuns()) or {}, "AimDog")
	elseif n == 6 then
		for i = 1, 3 do
			local c, p = Mission.Cols[i], luaNormLiving({ "Strike_" .. i })[1]
			local m = c and not c.over and luaNormMembers(c) or {}
			if p then luaNormFly({ p }, (p.Mine or t - (c and c.t or t) > luaNormBy(MK.rules.strike_wait_s)) and m or {}, "AimEasy") end
			-- the last slope lies open to the sea
			if m[1] and t - c.t > 0.6 * c.limit then luaNormShoot(luaNormFirst(dds, luaNormBy(MK.rules.column_ships)), m) end
		end
	end
	for i, r in ipairs(luaNormLiving(NORM.raiders)) do luaNormFly({ r }, luaNormNear(r, all, i)) end
	for i, r in ipairs(luaNormLiving(NORM.counters)) do luaNormFly({ r }, luaNormNear(r, all, i)) end
	for _, s in ipairs(dds) do																	-- a destroyer the player has left goes on with the last way of the plan; an order given while the player steered was skipped
		if s.Mine and s ~= luaNormSelected() then
			s.Mine = nil
			local o = MKR.orders["DD_" .. s.Name]
			local w = o and MK.stages[o.stage] and (MK.stages[o.stage].orders or {})[o.index]
			if w then MKR.order(w, o.stage, o.index); print(string.format("NORM %s goes on with stage %d t %.0f", s.Name, o.stage, t)) end
		end
	end
	if n == 8 then
		if table.getn(tr) > 0 then
			for i, r in ipairs(luaNormLiving(NORM.night)) do luaNormFly({ r }, { tr[math.mod(i, table.getn(tr)) + 1] }) end
			for i, b in ipairs(luaNormLiving(NORM.boats)) do
				if not b.Aim or b.Aim.Dead then b.Aim = tr[math.mod(i, table.getn(tr)) + 1]; NavigatorAttackMove(b, b.Aim, {}) end
			end
		end
		local foe, sel = luaNormLiving(NORM.boats), luaNormSelected()
		for _, s in ipairs(dds) do
			if s ~= sel and (not s.Aim or s.Aim.Dead) then
				local f, d = luaNormNearest(s, foe)
				if f and d < MK.rules.screen_reach then s.Aim = f; NavigatorAttackMove(s, f, {}); print(string.format("NORM %s against %s t %.0f", s.Name, f.Name, t)) end
			end
		end
	end
end

-- ---------------------------------------------------------------- the mission
function luaNorm_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		luaNormBegin(this)
		return
	end
	local now = GameTime()
	if now < this.NextWork then return end
	this.NextWork = now + 0.5
	local dt = this.LastWork and now - this.LastWork or 0
	this.LastWork = now
	luaNormLook()
	MK_Tick()
	local t, n = MK_Time(), MK_Stage()
	if n == 4 or Mission.Afloat > 0 then luaNormCraft(t) end
	if n == 5 then luaNormSearch(t) end
	if n == 6 then luaNormColumns(t) end
	luaNormBeach(t, dt)
	luaNormHolds(t)
	luaNormOrders(t)
	luaNormHomePump(t)
	luaNormOfferPump(t)
	luaNormSayPump(t)
	luaNormScores(t, n)
	luaNormObjectives(t, n)
end

-- a gun position or a vehicle can stand at 0 % hull without being Dead for the game (seen in an earlier flight): it would be counted, shot at and would fire for ever. It is a ruin now
function luaNormRuins()
	local all = {}
	for _, s in ipairs({ NORM.guns, NORM.mgs, NORM.hoc, NORM.flak, luaNormLaneGuns() }) do for _, u in ipairs(luaNormLiving(s)) do table.insert(all, u) end end
	for i = 1, 3 do local c = Mission.Cols[i]; if c and not c.over then for _, m in ipairs(luaNormMembers(c)) do table.insert(all, m) end end end
	for _, u in ipairs(all) do
		local hp = GetHpPercentage(u) or 1
		if hp > 0.01 then u.Stood = true
		elseif u.Stood or Mission.Loading then print(string.format("NORM ruin %s t %.0f", tostring(u.Name), MK_Time())); Kill(u, true) end
	end
end
function luaNormLook()
	luaNormRuins()
	local t, n = MK_Time(), MK_Stage()
	Mission.PostsLeft = luaNormCount(NORM.guns) + luaNormCount(NORM.mgs)
	Mission.HocLeft = luaNormCount(NORM.hoc)
	Mission.EndsLeft = luaNormCount(NORM.ends)
	Mission.TrLeft = luaNormCount(NORM.transports)
	Mission.GunsLeft = n >= 5 and MK_Spawned("Lane" .. Mission.Lane) and luaNormCount(luaNormLaneGuns()) or n < 5 and 5 or Mission.GunsLeft
	for _, r in ipairs(NORM.raiders) do
		local u = MKR.spawned[r]
		if u and u.Dead and not Mission.Removed[r] and not Mission.Shot[r] and u.KillReason ~= "exitzone" then		-- "exitzone": it left the map on its way home
			Mission.Shot[r] = true
			print(string.format("NORM raider %s shot down t %.0f", r, t))
		end
	end
	local shot = 0
	for _, _ in pairs(Mission.Shot) do shot = shot + 1 end
	Mission.RaidersShot = shot
	if n == 1 then
		local done = true
		for _, b in ipairs(luaNormLiving(NORM.bombers)) do if not Mission.Dropped[b.Name] or t - Mission.Dropped[b.Name] < 25 then done = false end end
		Mission.BombersDone = done
	elseif n == 4 then
		Mission.LandingOver = MK_Spawned("LCVP4") and Mission.Afloat == 0 and Mission.AllSent == true
		Mission.AllSent = MK_Spawned("LCVP4")											-- one look later: the craft of the last wave are counted by then
	elseif n == 7 then
		local s = 0
		for _, u in ipairs(luaNormLiving(NORM.destroyers)) do
			local _, d = luaNormNearest(u, { MK_Unit("ScreenWest"), MK_Unit("ScreenEast") })
			if d <= MK.rules.screen_range then s = s + 1 end
		end
		Mission.Screen, Mission.ScreenGoal = s, math.min(MK.rules.screen_wanted, luaNormCount(NORM.destroyers))		-- a lost destroyer cannot be waited for
		if s < Mission.ScreenGoal then Mission.ScreenFrom = nil else Mission.ScreenFrom = Mission.ScreenFrom or t end
		if Mission.ScreenFrom and t - Mission.ScreenFrom >= MK.rules.screen_wait_s and not Mission.Ready then		-- nobody presses the key: the night comes by itself
			Mission.Ready = true
			print(string.format("NORM the screen of %d has waited long enough t %.0f", s, t))
		end
	elseif n == 8 then
		Mission.SeaLeft, Mission.AirLeft = luaNormCount(NORM.boats), luaNormCount(NORM.night)
		Mission.SeaClear = Mission.SeaLeft + Mission.AirLeft == 0
		if MK_Spawned("UBoat") and luaNormCount({ "UBoot" }) > 0 and luaNormSeen(MK_Unit("UBoot")) then luaNormSayOnce(NMT.dlg_uboat) end
	end
	luaNormTally()
end
-- the counters of the landing, all from one look at the craft: a craft is on the way, ashore or lost, never none of them
function luaNormTally()
	local ashore, lost, came, go = Mission.AshoreBase or 0, Mission.LostBase or 0, 0, 0
	for _, c in pairs(Mission.Craft) do
		came = came + 1
		if c.s == "ashore" then ashore = ashore + 1 elseif c.s == "lost" then lost = lost + 1 else go = go + 1 end
	end
	Mission.Ashore, Mission.Lost, Mission.Came, Mission.Afloat = ashore, lost, came, go
	Mission.Men = math.max(0, math.floor((Mission.MenLanded or 0) - Mission.MenLost))
end
-- does the player's side see the unit now (its own recon list; the same list the map shows)
function luaNormSeen(u)
	local r = recon and recon[PARTY_ALLIED] and recon[PARTY_ALLIED].enemy
	for _, units in pairs(r or {}) do
		if type(units) == "table" then for _, x in pairs(units) do if x == u then return true end end end
	end
	return false
end

function luaNormScores(t, n)
	local two = NMT.score_bomb
	local left = ({ [3] = MK.rules.hour_s, [8] = MK.rules.night_s })[n]
	if left then Mission.TimeLeft = math.max(0, math.ceil(left - (t - (Mission.StageT0 or t)))) end
	if n == 2 then two = NMT.score_ship elseif n == 3 then two = NMT.score_hour elseif n == 4 then two = NMT.score_land
	elseif n == 5 then two = Mission.Found and NMT.score_guns or NMT.score_lane
	elseif n == 6 then two = Mission.Column and NMT.score_col or NMT.score_nocol
	elseif n == 7 then two = NMT.score_dusk elseif n == 8 then two = NMT.score_sea end
	DisplayScores(1, 0, NMT.score_main, two)
end

function luaNormObjectives(t, n)
	if Mission.HocLeft == 0 and luaObj_IsActive("secondary", 1) then luaObj_Completed("secondary", 1, true) end
	if 18 - Mission.PostsLeft >= MK.rules.posts_wanted and luaObj_IsActive("secondary", 2) then luaObj_Completed("secondary", 2, true) end
	if n >= 5 and Mission.Found and Mission.GunsLeft == 0 and luaObj_IsActive("secondary", 3) then luaObj_Completed("secondary", 3, true) end
	if n == 4 then
		if Mission.Ashore >= MK.rules.craft_needed / 2 then luaNormSayOnce(NMT.dlg_half) end
		if Mission.Ashore >= MK.rules.craft_needed then luaNormSayOnce(NMT.dlg_enough) end
	end
	local coming = n <= 4 and MK.rules.craft_total - Mission.Came - (Mission.AshoreBase or 0) - (Mission.LostBase or 0) or 0
	if Mission.TrLeft < MK.rules.transports_min then luaObj_Failed("primary", 2); luaNormEnd(false, "transports", NMT.fail_transports)
	elseif not luaNormSelected() and not luaNormAnyUsable() then luaNormEnd(false, "fleet", NMT.fail_fleet)
	elseif n >= 4 and Mission.Ashore + Mission.Afloat + coming < MK.rules.craft_needed then luaObj_Failed("primary", 1); luaNormEnd(false, "craft", NMT.fail_craft)
	elseif Mission.ColReached > MK.rules.columns_max then luaObj_Failed("primary", 3); luaNormEnd(false, "columns", NMT.fail_columns)
	elseif n >= 5 and Mission.Men < MK.rules.men_needed then luaObj_Failed("primary", 1); luaNormEnd(false, "men", NMT.fail_men)
	elseif MK_StageDone(8) then luaNormEnd(true, "all", NMT.win) end
end

function luaNormEnd(won, why, text)
	if Mission.EndMission then return end
	Mission.EndMission = true
	for i = 1, 3 do local c = Mission.Cols[i]; if c and not c.unit.Dead then LandConvoyStop(c.unit) end end		-- nobody looks after them any more, and their road is a ring
	luaNormKeyOff()
	HideScoreDisplay(1, 0)
	local cam = luaNormLiving(NORM.gunline)[1] or luaNormLiving(NORM.destroyers)[1] or luaNormLiving(NORM.transports)[1] or MK_Unit("CP_Easy")
	print(string.format("NORM end %s %s t %.0f ashore %d men %d transports %d columns %d posts %d", won and "won" or "lost", why, MK_Time(), Mission.Ashore, Mission.Men, Mission.TrLeft, Mission.ColReached, Mission.PostsLeft))
	if won then
		MK_End(true)
		for i = 1, 3 do luaObj_Completed("primary", i) end
		if luaNormCount(NORM.gunline) + luaNormCount(NORM.destroyers) == 11 then luaObj_Completed("hidden", 1) else luaObj_Failed("hidden", 1) end
		for i = 1, 5 do luaObj_Failed("secondary", i) end							-- those not completed by now; a completed one stays
		luaMissionCompletedNew(cam, text)
	else
		MK_End(false)
		luaObj_FailedAll(true)
		luaMissionFailedNew(cam, text)
	end
end
