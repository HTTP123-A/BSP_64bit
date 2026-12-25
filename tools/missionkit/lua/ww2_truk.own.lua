--SceneFile="universe\Scenes\missions\newmis\ww2_truk.scn"
-- missionkit script of missions/ww2_truk.json: Truk, Operation Hailstone, 16-18 February 1944, US side. Seven stages: Skate at the North Pass (quiet), the fighter sweep, the strikes in
-- an order the player chooses, the hunt for the Katori group (quiet until the contact), the rafts (quiet), the torpedo planes in the night, the night strike and the general attack.
-- The stage runtime (runtime/mk_stages.lua) runs stages, waves, courses, stage texts, the faster clock and the checkpoints; this file does the rest: the change of role and of the main
-- target on one key, orders of what the player does not steer, what each target does to the later stages, rafts, light, win and loss. Every number of the balance is in the JSON
-- ("rules" -> MK.rules). Every visible text is in NMT; mk_compile.py puts the lockit keys in (English kept as comments).

NMT = {
	offer = "Press #Mission.KeyName# to take command of #Mission.OfferName#",
	taken = "You command #Mission.OfferName#",
	offer_hell = "Press #Mission.KeyName# to fly with the Hellcats",
	taken_hell = "You lead a squadron of Hellcats",
	offer_dive = "Press #Mission.KeyName# to fly with the Helldivers",
	taken_dive = "You lead a squadron of Helldivers",
	offer_aven = "Press #Mission.KeyName# to fly with the Avengers",
	taken_aven = "You lead a squadron of Avengers",
	aim_fields = "Main target: airfields. #Mission.KeyName# changes it",
	aim_fuel = "Main target: fuel tanks. #Mission.KeyName# changes it",
	aim_base = "Main target: submarine base. #Mission.KeyName# changes it",
	aim_ships = "Main target: ships. #Mission.KeyName# changes it",
	aim_done = "This target is destroyed. The squadrons take the next one. #Mission.KeyName# changes it",
	dlg_look = "The lagoon is full of ships. Their places are on the map now. Next: the cruiser that is coming out.",
	dlg_seen = "They have found you! Go deep and turn away.",
	dlg_abeam = "The cruiser is passing the marker now. Get close, then fire your torpedoes.",
	dlg_late = "Agano is drawing away. Fire now, or she is gone.",
	dlg_agano = "Agano is sinking.",
	dlg_agano_gone = "Agano has slipped away to the north.",
	dlg_skate = "Skate does not answer any more. The carriers go on without her.",
	dlg_airclear = "The sky over Truk is ours.",
	dlg_field = "An airfield is out of action. It sends no more planes.",
	dlg_fuel = "A fuel tank is burning. The ships that run will be slower.",
	dlg_base = "The submarine base is destroyed. No I-boat will wait for our carriers.",
	dlg_minute = "One minute left. Then the strikes turn for home.",
	dlg_last = "One minute left. Make every bomb count.",
	dlg_run = "Ships in the north are raising steam. They run for the North Pass!",
	dlg_guard = "Ships are coming out of the North Pass. Our cruisers open fire.",
	dlg_sight = "Smoke on the horizon! It is Katori and her convoy.",
	dlg_katori = "Katori is going down.",
	dlg_nowaki = "Nowaki leaves the others and runs west at full speed!",
	dlg_escaped = "A ship has escaped.",
	dlg_escaped_more = "The hunt is over. The other ships have escaped.",
	ct_kat = "Search plane: enemy ships, bearing #Mission.CtBrg#, about #Mission.CtKm# km from your battleships",
	ct_radar = "Radar: torpedo planes, bearing #Mission.CtBrg#, about #Mission.CtKm# km from Intrepid",
	ct_saved = "A raft crew is aboard.",
	ct_raft = "Lookout: smoke from a raft, bearing #Mission.CtBrg#, about #Mission.CtKm# km from your ship",
	dlg_crews = "Three crews are saved. They will fly again tomorrow.",
	dlg_snoop = "A lone scout plane is coming. Shoot it down before it reports the carriers.",
	dlg_told = "The scout plane has reported us. More torpedo planes will come.",
	dlg_shot = "The scout plane is down. It has reported nothing.",
	dlg_near = "They are inside the screen. Shoot them down before they drop!",
	dlg_hit = "A torpedo has hit Intrepid in the stern! Her rudder is jammed.",
	dlg_steer = "Intrepid steers with her engines now. She can only go slowly.",
	dlg_clear = "The torpedo planes are gone.",
	dlg_dawn = "Daylight! All squadrons attack. Finish the base.",
	dlg_crewfly = "The crews from the rafts are flying with us.",
	dlg_iboat = "Submarines are waiting for Intrepid in the east! Send the destroyers.",
	dlg_goal = "Twelve ships and two airfields are out. Hold on until the squadrons turn home.",
	score_main = "Ships sunk: #Mission.Sunk# (12 needed), airfields out: #Mission.FieldsOut# (2 needed), carriers: #Mission.CvLeft# of 4",
	score_look = "Look into the lagoon: periscope depth, close to the marker",
	score_agano = "Agano: hull #Mission.AganoHp#%",
	score_sweep = "Enemy fighter groups left: #Mission.ZerosLeft#",
	score_fields = "Main target: airfields. Tanks burning: #Mission.TanksOut# of 4. Time left: #Mission.TimeLeft# s",
	score_fuel = "Main target: fuel tanks, burning: #Mission.TanksOut# of 4. Time left: #Mission.TimeLeft# s",
	score_base = "Main target: submarine base. Tanks burning: #Mission.TanksOut# of 4. Time left: #Mission.TimeLeft# s",
	score_ships = "Main target: ships. Tanks burning: #Mission.TanksOut# of 4. Time left: #Mission.TimeLeft# s",
	score_hunt = "The Katori group has not been found",
	score_chase = "Katori group left: #Mission.GroupLeft# of 5, escaped: #Mission.GroupAway#",
	score_rafts = "Rafts left: #Mission.RaftsLeft#, crews saved: #Mission.Saved# (3 wanted)",
	score_night = "Torpedo planes in the air: #Mission.KatesLeft#, Intrepid: hull #Mission.IntrepidHp#%",
	win = "Truk is finished as a base.",
	fail_carriers = "Two carriers are lost. The task force must withdraw.",
	fail_battleships = "Both battleships are lost. The operation is called off.",
	fail_base = "Time is up, and the base at Truk still works.",
}

TRUK = {
	carriers = { "Enterprise", "Essex", "Intrepid", "Cabot" },
	screen = { "Owen", "Stembel", "TheSullivans", "StephenPotter", "Hickox" },
	cruisers = { "SanDiego", "SanFrancisco" },
	hunters = { "NewJersey", "Iowa" },
	hunt_dd = { "Izard", "Charrette" },
	guard = { "Minneapolis", "NewOrleans", "Bradford" },
	anchored = { "AikokuMaru", "FujikawaMaru", "RioDeJaneiroMaru", "SanFranciscoMaru", "NippoMaru", "HeianMaru", "ShinkokuMaru", "HokiMaru", "KiyosumiMaru", "YamagiriMaru", "Fumizuki", "Tachikaze" },
	runners = { "UnkaiMaru", "HanakawaMaru", "ShotanMaru", "FujisanMaru", "MomokawaMaru" },
	katori = { "Katori", "Maikaze", "Nowaki", "AkagiMaru", "ShonanMaru" },
	leaving = { "Agano", "Oite" },
	chasers = { "Chaser_1", "Chaser_2" },
	iboats = { "IBoat_1", "IBoat_2" },
	isles = { "Param", "Eten", "Moen" },
	tanks = { "Tank_1", "Tank_2", "Tank_3", "Tank_4" },
	yard = "Shipyard Object CB3",
	flak = { "AA_Param_1", "AA_Param_2", "AA_Param_3", "AA_Eten_1", "AA_Eten_2", "AA_Eten_3", "AA_Dublon_1", "AA_Dublon_2", "AA_Dublon_3" },
	sweep = { "Sweep_1", "Sweep_2", "Sweep_3", "Sweep_4" },
	strikes = { { "Dive_1", "Bomb_1", "Torp_1", "Cover_1" }, { "Dive_2", "Bomb_2", "Torp_2", "Cover_2" }, { "Dive_3", "Bomb_3", "Torp_3", "Cover_3" } },
	night = { "Night_1", "Night_2", "Night_3", "Night_4" },
	dawn = { "Dawn_1", "Dawn_2", "Dawn_3", "Dawn_4", "Dawn_5", "Dawn_6" },
	kates = { "Kate_1", "Kate_2", "Kate_3", "Kate_4", "Kate_5" },
	routes = { "TRUK_West", "TRUK_NorthWest", "TRUK_North" },
	border = 50000,																			-- half the map
	aims = { "fields", "fuel", "base", "ships" },
	-- the last stage of each wave of planes: after a load they are taken away again when it is over
	stage = { Sweep = 2, Strike1 = 3, Strike2 = 3, Strike3 = 3, Snooper = 5 },
	-- hour, weather, sky, light of a stage: 1-4 day (the scene's own), 5 dusk, 6 night, 7 night and then dawn
	light = { dusk = { 19, "sky_051", { 58, 60, 78 }, { 128, 88, 66 }, 300, 8 }, night = { 23, "sky_095", { 34, 37, 46 }, { 58, 68, 88 }, 282, 25 }, dawn = { 8, "sky_064", { 104, 104, 110 }, { 150, 138, 120 }, 95, 18 } },
	names = { NewJersey = "USS New Jersey", Iowa = "USS Iowa", Izard = "USS Izard", Charrette = "USS Charrette", Minneapolis = "USS Minneapolis", NewOrleans = "USS New Orleans", Bradford = "USS Bradford",
		Owen = "USS Owen", Stembel = "USS Stembel", TheSullivans = "USS The Sullivans", StephenPotter = "USS Stephen Potter", Hickox = "USS Hickox", SanDiego = "USS San Diego",
		SanFrancisco = "USS San Francisco", Enterprise = "USS Enterprise", Essex = "USS Essex", Intrepid = "USS Intrepid", Cabot = "USS Cabot", Skate = "USS Skate" },
}

function luaPrecacheUnits()
	for _, id in ipairs({ 15, 23, 294, 26, 38, 113, 150, 162, 167, 81, 71, 352, 77, 964, 276, 224, 87, 85, 129 }) do PrepareClass(id) end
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
	SetDayTime(17)
	SetWeather("Clear")
	this.Difficulty = GetDifficulty and GetDifficulty() or 1

	-- what the conditions of the stages and the score lines read (rules.fields of the JSON)
	Mission.Sunk = 0
	Mission.EscapedN = 0
	Mission.FieldsOut = 0
	Mission.TanksOut = 0
	Mission.CvLeft = 4
	Mission.SkateOver = false
	Mission.AganoHp = 100
	Mission.ZerosLeft = 0
	Mission.AirClear = false
	Mission.StrikeOver = false
	Mission.HuntOver = false
	Mission.GroupLeft = 5
	Mission.GroupAway = 0
	Mission.RaftsLeft = 4
	Mission.RaftsOver = false
	Mission.Saved = 0
	Mission.KatesLeft = 0
	Mission.RaidOver = false
	Mission.IntrepidHp = 100
	Mission.GoalsMet = false
	Mission.TimeLeft = 0
	Mission.CtBrg = 0
	Mission.CtKm = 0
	Mission.OfferName = ""
	luaTrukKeyFind()
	this.Aim = "fields"										-- the main target of the squadrons the player does not fly
	this.SunkNames = {}
	this.Escaped = {}
	this.Ship = {}
	this.Removed = {}										-- taken away by the script: neither sunk nor shot down
	this.Home = {}
	this.Rafts = {}
	this.Shot = {}
	this.Looked = false
	this.BaseOut = false
	this.Speed = 1											-- share of their speed the ships that run still have, changed by the effect "fuel"
	this.SayQueue = {}
	this.Once = {}
	this.Jobs = {}											-- what is done behind the next dark screen
	this.NextWork = 0

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = MK_BuildObjectives()
	this.Objectives["marker2"] = { [1] = { ["ID"] = "TrukMarks", ["Text"] = "", ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 0, ["ScoreFailed"] = 0 } }
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	SetThink(this, "luaTruk_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

-- ---------------------------------------------------------------- small helpers
function luaTrukBy(t) return t[(Mission.Difficulty or 1) + 1] or t[2] end			-- a rule with one value per difficulty
function luaTrukLiving(names)
	local t = {}
	for _, n in ipairs(names) do
		local u = MK_Unit(n)
		if u and not u.Dead then table.insert(t, u) end
	end
	return t
end
function luaTrukCount(names) return table.getn(luaTrukLiving(names)) end
function luaTrukFirst(names, n) local t = {}; for i = 1, math.min(n, table.getn(names)) do t[i] = names[i] end; return t end
function luaTrukHas(names, n) for _, x in ipairs(names) do if x == n then return true end end return false end
function luaTrukSelected() local u = GetSelectedUnit(); if u and not u.Dead then return u end return nil end
-- the units the player may still take: living, and not on their way home
function luaTrukUsable(names)
	local t = {}
	for _, u in ipairs(luaTrukLiving(names)) do if not Mission.Home[u.Name] then table.insert(t, u) end end
	return t
end
function luaTrukAnyUsable()
	local n = MK_Stage()
	if n == 2 or n == 3 or n == 7 then																-- while squadrons fly he goes on flying: one with bombs first
		local any = nil
		for _, u in ipairs(n == 2 and luaTrukUsable(TRUK.sweep) or luaTrukSquadrons()) do
			if n == 2 or luaTrukJobOf(u.Name) ~= "fighter" and not luaTrukEmpty(u) then return u end
			any = any or u
		end
		if any then return any end
	end
	for _, s in ipairs({ (MK_Stage() == 4) and TRUK.hunters or TRUK.screen, TRUK.screen, TRUK.cruisers, TRUK.guard, TRUK.hunt_dd, TRUK.hunters, TRUK.carriers }) do
		local u = luaTrukUsable(s)[1]
		if u then return u end
	end
	return nil
end
function luaTrukNearest(u, list)
	local best, bd = nil, 1e9
	for _, x in ipairs(list) do
		if not x.Dead then
			local d = luaGetDistance(u, x)
			if d < bd then best, bd = x, d end
		end
	end
	return best, bd
end
function luaTrukIsPlane(u) return u.Class ~= nil and MKR.kind(u) == "plane" end
function luaTrukEvery(name, t, s)													-- true at most once every s seconds
	Mission.Clock = Mission.Clock or {}
	if t < (Mission.Clock[name] or -1) then return false end
	Mission.Clock[name] = t + s
	return true
end
-- away without a wreck: not counted as a loss or a kill. Never the unit the player sits in: that one goes when the player has left it
function luaTrukRemove(u)
	if not u or u.Dead then return end
	if u == luaTrukSelected() then Mission.Home[u.Name] = 0; return end
	Mission.Removed[u.Name] = true
	if MKR.tc.hull then MKR.tc.hull[u.ID] = nil end											-- taken away by the script: no hit that stops the faster clock
	Kill(u, true)
end
-- planes that are done fly off and are taken away a minute later, but not before the eyes of the player: at the latest three minutes later
function luaTrukSendHome(names)
	for _, u in ipairs(luaTrukLiving(names)) do
		if not Mission.Home[u.Name] then
			Mission.Home[u.Name] = MK_Time() + 60
			if u ~= luaTrukSelected() then PilotRetreat(u) end
		end
	end
end
function luaTrukHomePump(t)
	for n, at in pairs(Mission.Home) do
		local u = MK_Unit(n)
		if not u or u.Dead then Mission.Home[n] = nil
		elseif t >= at and u ~= luaTrukSelected() then
			local sel = luaTrukSelected()
			if t >= at + 120 or not sel or luaGetDistance(sel, u) > 3500 then Mission.Home[n] = nil; luaTrukRemove(u) end
		end
	end
end
function luaTrukRnd(a, b) return a + (b - a) * random(0, 10000) / 10000 end			-- the game's random() gives a whole number 0..32767, not 0..1

-- ---------------------------------------------------------------- texts
-- one text every 8 s of real time: two texts of the same moment are not shown on top of each other
function luaTrukSay(key) table.insert(Mission.SayQueue, key) end
function luaTrukSayOnce(key)
	if Mission.Once[key] or Mission.Loading then return end
	Mission.Once[key] = true
	luaTrukSay(key)
end
function luaTrukSayPump(t)
	if table.getn(Mission.SayQueue) == 0 or t < (Mission.NextSay or 4) then return end
	Mission.NextSay = t + 8 * (MKR.tc.on and MKR.tc.factor or 1)
	local key = table.remove(Mission.SayQueue, 1)
	StartDialog(key, { ["sequence"] = { { ["message"] = key } } })
end

-- ---------------------------------------------------------------- the change of role: offered by a text, taken with one key, never forced while the player's unit lives
-- the key: IC_MENU_SELECT ("Confirm" in the options, Enter at first). The game hands an input listener every press of an action of the group IG_ALWAYS, also outside films and
-- menus. IC_ENDMOVIEPLAY is in that group too, but Space belongs to it as well, and Space clears the target in play: a role would be taken over by accident
function luaTrukKeyFind()
	Mission.Key, Mission.KeyName = IC_MENU_SELECT, "Enter"
	if X360COMP then Mission.Key, Mission.KeyName = IC_SM_JUMP_IN, ICON_Y or "Y"; return end
	local keys = GetConfiguredInput and GetConfiguredInput(IC_MENU_SELECT)
	if type(keys) ~= "table" or type(keys[1]) ~= "string" then return end
	luaSetNarrativeParam(IC_MENU_SELECT, 77)												-- the key the player has chosen, in the words of the game's own hints
	if Control and type(Control.NarrativeParam77) == "string" then Mission.KeyName = Control.NarrativeParam77 end
end
function luaTrukKeyOn(fn)
	if Mission.KeyOn then RemoveListener("input", "TrukKey") end
	Mission.KeyOn = fn
	AddListener("input", "TrukKey", { ["callback"] = fn, ["inputID"] = { Mission.Key }, ["inputValue"] = {} })
end
function luaTrukKeyOff()
	if Mission.KeyOn then RemoveListener("input", "TrukKey") end
	Mission.KeyOn = nil
end
function luaTrukOffer(names)
	Mission.Pool = names
	Mission.Offer = nil
	luaTrukKeyOff()
	local u, sel = luaTrukUsable(names)[1], luaTrukSelected()
	if not u or (sel and luaTrukHas(names, sel.Name)) then return end
	Mission.Offer = { names = names, n = 0, next = MK_Time(), till = luaTrukStrikeStage() and MK_Time() + MK.rules.offer_s or nil }	-- then the key is the main target's again
	luaTrukKeyOn("luaTrukTake")
	print(string.format("TRUK offer %s t %.0f", u.Name, MK_Time()))
end
-- every tick: which unit the player holds. The game answers nil only when there is none: the last one is lost. An open map, a film or a computer at the wheel do not change the
-- answer. A lost unit is replaced in this same tick, without a key and without the dark screen: first the units of this stage, then a destroyer, a big ship, a plane
function luaTrukHolds(t)
	local sel, my = luaTrukSelected(), Mission.My
	if sel then
		if my and my ~= sel and not my.Dead then luaTrukLeft(my) end
		sel.Mine, sel.Aim, sel.Wait = true, nil, nil										-- when the player leaves it, it gets fresh orders
		Mission.My = sel
		return
	end
	if my and not my.Dead then luaTrukGive(my); return end									-- it lives: the player gets it back, no words about it
	local o, j = Mission.Offer, Mission.Jump
	Mission.Jump = { names = o and o.names or j and j.names or Mission.Pool or TRUK.screen, left = my and my.Name }
	Mission.Offer = nil
	luaTrukKeyOff()
	print(string.format("TRUK the player's unit %s is lost t %.0f", tostring(my and my.Name), t))
	luaTrukJump()
end
function luaTrukLeft(u)																	-- what was left behind gets its orders now
	u.Aim = nil
	u.Mine = true
	Mission.NextOrders = 0
	if Mission.Home[u.Name] and luaTrukIsPlane(u) then PilotRetreat(u) end					-- its stage is over: it flies home, also when he took the next unit on the map
end
function luaTrukGive(u)																	-- the game lets nobody take a unit that is not open to the player
	SetRoleAvailable(u, EROLF_ALL, PLAYER_ANY)
	SetSelectedUnit(u)
end
function luaTrukOfferPump(t)
	local o, sel = Mission.Offer, luaTrukSelected()
	if Mission.Cut and GameTime() - Mission.Cut > 5 * (MKR.tc.on and MKR.tc.factor or 1) then print("TRUK the dark screen did not answer"); luaTrukDark() end
	if Mission.Jump or not sel then return end
	if not o then return end
	if o.till and t >= o.till then Mission.Offer = nil; luaTrukKeyOff(); return end
	local u = luaTrukUsable(o.names)[1]
	if not u or (sel and luaTrukHas(o.names, sel.Name)) then Mission.Offer = nil; luaTrukKeyOff(); return end		-- nobody left, or taken over by the map or the unit keys
	if o.n < 3 and t >= o.next then
		o.n = o.n + 1; o.next = t + 40 * (MKR.tc.on and MKR.tc.factor or 1)
		local text = luaTrukKindText(u, "offer")
		MissionNarrative(text)
	end
end
function luaTrukTake()
	luaTrukKeyOff()																-- first of all: a held key comes again
	local o = Mission.Offer
	Mission.Offer = nil
	if not o or Mission.EndMission or Mission.Jump then return end
	local sel = luaTrukSelected()
	Mission.Jump = { names = o.names, left = sel and sel.Name }
	luaTrukCut()
end
-- the game keeps one waiting function for the dark screen, a second Blackout throws the first one away: so the change of role and the hours of the day share this one
function luaTrukCut()
	if Mission.Cut or Mission.EndMission then return end
	Mission.Cut = GameTime()
	Blackout(true, "luaTrukDark", 0.7)
end
function luaTrukDark()
	if not Mission.Cut then return end
	Mission.Cut = nil
	local jobs = Mission.Jobs
	Mission.Jobs = {}
	for _, j in ipairs(jobs) do luaTrukJob(j) end
	luaTrukJump()
	Blackout(false, "", 0.7)
end
function luaTrukJump()
	local j = Mission.Jump
	Mission.Jump, Mission.JumpT = nil, MK_Time()
	if j and not Mission.EndMission then
		local u = luaTrukUsable(j.names)[1] or luaTrukAnyUsable()							-- she may have been lost in this second
		if u then
			luaTrukGive(u)
			Mission.My = u; u.Mine, u.Aim, u.Wait = true, nil, nil
			local text = luaTrukKindText(u, "taken")
			MissionNarrative(text)
			Mission.KeyRest = MK_Time() + 6												-- a key held down comes again: it must not change the main target
			print(string.format("TRUK role %s left %s t %.0f", u.Name, tostring(j.left), MK_Time()))
		end
		local left = j.left and MK_Unit(j.left)
		if left and not left.Dead and left ~= u then luaTrukLeft(left) end
	end
end
-- ships by their name, squadrons by their planes
function luaTrukKindText(u, what)
	Mission.OfferName = TRUK.names[u.Name] or u.Name
	if not luaTrukIsPlane(u) then return NMT[what] end
	local id = u.Class.ID
	return NMT[what .. (id == 26 and "_hell" or id == 38 and "_dive" or "_aven")]
end

-- ---------------------------------------------------------------- the main target: Enter goes on to the next one that still stands
function luaTrukAimList(aim)
	local t = {}
	if aim == "fields" then for _, n in ipairs(TRUK.isles) do if not luaTrukFieldOut(n) then table.insert(t, MK_Unit("Hangar_" .. n)) end end
	elseif aim == "fuel" then t = luaTrukLiving(TRUK.tanks)
	elseif aim == "base" then t = luaTrukLiving({ TRUK.yard })
	else for _, s in ipairs({ TRUK.anchored, TRUK.runners }) do for _, u in ipairs(luaTrukLiving(s)) do if not Mission.Escaped[u.Name] then table.insert(t, u) end end end end
	return t
end
function luaTrukNextAim()
	local at = 1
	for i, a in ipairs(TRUK.aims) do if a == Mission.Aim then at = i end end
	for i = 1, 4 do
		local a = TRUK.aims[math.mod(at + i - 1, 4) + 1]
		if a ~= Mission.Aim and table.getn(luaTrukAimList(a)) > 0 then return a end
	end
	return nil
end
function luaTrukSetAim(aim)
	Mission.Aim = aim
	for _, u in ipairs(luaTrukSquadrons()) do u.Aim = nil end
	Mission.NextOrders = 0
	print(string.format("TRUK main target %s t %.0f", aim, MK_Time()))
end
function luaTrukChangeAim()
	luaTrukKeyOff()																-- a held key comes again: the key is on again after two seconds
	Mission.KeyRest = MK_Time() + 2
	if Mission.EndMission or Mission.Jump or not luaTrukStrikeStage() then return end
	local a = luaTrukNextAim()
	if not a then return end
	luaTrukSetAim(a)
	MissionNarrative(NMT["aim_" .. a])
end
function luaTrukStrikeStage() local n = MK_Stage(); return n == 3 or n == 7 end
function luaTrukAimPump(t)
	if not luaTrukStrikeStage() or not MK_Spawned(MK_Stage() == 3 and "Strike1" or "NightStrike") then return end	-- first the squadrons and their offer, then what they attack
	if table.getn(luaTrukAimList(Mission.Aim)) == 0 then									-- destroyed: the squadrons go on with the next one, the player may choose another
		local a = luaTrukNextAim()
		if a then luaTrukSetAim(a); MissionNarrative(NMT.aim_done) end
	end
	if Mission.Offer or Mission.Jump or Mission.KeyOn or t < (Mission.KeyRest or 0) then return end
	luaTrukKeyOn("luaTrukChangeAim")
	luaTrukTellOnce("aim" .. MK_Stage(), NMT["aim_" .. Mission.Aim])
end
function luaTrukTellOnce(id, text)
	if Mission.Once[id] or Mission.Loading then return end
	Mission.Once[id] = true
	MissionNarrative(text)
end

-- ---------------------------------------------------------------- hooks of the stage runtime
-- skill levels by difficulty, as the game's own missions (enemy: STUN / SPNORMAL / SPVETERAN, own: ELITE / SPVETERAN / SPNORMAL)
function luaTrukSetupUnit(u, side, group)
	if not u or u.Dead then return end
	if side == "Allied" then SetSkillLevel(u, ({ [0] = SKILL_ELITE, [1] = SKILL_SPVETERAN, [2] = SKILL_SPNORMAL })[Mission.Difficulty] or SKILL_SPVETERAN)
	else SetSkillLevel(u, ({ [0] = SKILL_STUN, [1] = SKILL_SPNORMAL, [2] = SKILL_SPVETERAN })[Mission.Difficulty] or SKILL_SPNORMAL) end
	if luaTrukIsPlane(u) then
		if side ~= "Allied" and group ~= "Snooper" then SetForcedReconLevel(u, 2, PARTY_ALLIED) end	-- called out by the radar of the ships: on the map from the start
	elseif MKR.kind(u) then
		UnitFreeFire(u)
		if side ~= "Allied" then TorpedoEnable(u, true); RepairEnable(u, false) end			-- what is done to them stays done
	end
end

-- which units of a wave come: what the player destroyed is missing here
function luaTrukWaveUnits(group, names)
	local n, kind, isle = table.getn(names), string.sub(group, 1, 5), string.sub(group, 7)
	local by = Mission.Difficulty or 1
	if kind == "ZeroA" then n = luaTrukFieldOut(isle) and 0 or ({ [0] = 1, [1] = 2, [2] = 2 })[by]
	elseif kind == "ZeroB" then n = (luaTrukFieldOut(isle) or luaTrukShotDown("^Zero_%a+_[12]$") >= luaTrukBy(MK.rules.zeros_for_less) and isle == "Moen") and 0 or 1
	elseif kind == "ZeroC" then n = (luaTrukFieldOut(isle) or by == 0) and 0 or 1
	elseif kind == "ZeroD" then n = luaTrukFieldOut(isle) and 0 or 1
	elseif string.sub(group, 1, 4) == "Raid" then if tonumber(string.sub(group, 5)) > luaTrukRaids() then n = 0 end
	elseif string.sub(group, 1, 6) == "Strike" then return luaTrukPick(names, luaTrukBy(MK.rules.no_bombs) and "^Bomb" or "^$")
	elseif group == "Rescued" then if Mission.Saved < MK.rules.rafts_wanted then n = 0 end
	elseif group == "IBoats" then n = Mission.BaseOut and 0 or luaTrukBy(MK.rules.iboats) end
	return luaTrukFirst(names, n)
end
function luaTrukPick(names, without) local t = {}; for _, n in ipairs(names) do if not string.find(n, without) then table.insert(t, n) end end; return t end
-- groups of torpedo planes in the night: one for every airfield that still works, one more when the scout has reported, and what the difficulty adds; one always comes, as in history
function luaTrukRaids() return math.max(1, math.min(4, 3 - Mission.FieldsOut + luaTrukBy(MK.rules.raids_more))) + (Mission.Told and 1 or 0) end		-- a report always brings one more
function luaTrukShotDown(pattern) local n = 0; for x, _ in pairs(Mission.Shot) do if string.find(x, pattern) then n = n + 1 end end; return n end

function luaTrukWave(group, units, restored)
	local over = restored and TRUK.stage[group] or restored and string.sub(group, 1, 4) == "Zero" and 0
	if over and over < (Mission.LoadStage or 0) then for _, u in ipairs(units) do luaTrukRemove(u) end return end
	if string.sub(group, 1, 4) == "Raid" and restored then for _, u in ipairs(units) do luaTrukRemove(u) end return end
	if units[1] and luaTrukIsPlane(units[1]) then
		for i, u in ipairs(units) do if i > 1 then LeaveFormation(u) end; u.Came = MK_Time() end
	end
	if group == "Sweep" then luaTrukOffer(TRUK.sweep)
	elseif group == "Strike1" then luaTrukOffer(TRUK.strikes[1])
	elseif group == "NightStrike" then luaTrukOffer(TRUK.night)
	elseif group == "DawnStrike" then luaTrukOffer(TRUK.dawn)
	elseif group == "Rescued" then luaTrukSayOnce(NMT.dlg_crewfly)
	elseif group == "Leaving" then
		local a = units[1]
		if a and not restored then AddDamage(a, a.Class.HP * MK.rules.agano_damage) end						-- she had not been repaired since Rabaul
		for i, u in ipairs(units) do if i > 1 then LeaveFormation(u) end; NavigatorMoveOnPath(u, MK_Unit("TRUK_Agano"), PATH_FM_SIMPLE, PATH_SM_JOIN); SetShipSpeed(u, MK.rules.agano_speed) end
	elseif group == "Hunters" then if not restored then luaTrukOffer(TRUK.hunters) end
	elseif group == "Katori" then
		if restored then return end
		for i, u in ipairs(units) do if MK.rules.katori_damage[i] > 0 then AddDamage(u, u.Class.HP * MK.rules.katori_damage[i]) end end	-- the planes had hit all of them in the morning
		Mission.Route = Mission.Route or TRUK.routes[random(1, 3)]
		if units[1] then NavigatorMoveOnPath(units[1], MK_Unit(Mission.Route), PATH_FM_SIMPLE, PATH_SM_JOIN) end
		luaTrukSlow()
		Mission.NextReport = MK_Time() + MK.rules.report_first_s
		print("TRUK route " .. Mission.Route)
	elseif group == "Snooper" then if not restored then luaTrukSay(NMT.dlg_snoop) end
	elseif group == "IBoats" then for _, u in ipairs(units) do SetSubmarineDepthLevel(u, 1) end; if units[1] and luaTrukCount({ "Intrepid" }) > 0 then luaTrukSayOnce(NMT.dlg_iboat) end end
	Mission.NextOrders = 0
end

function luaTrukStage(n, what)
	if what ~= "start" then
		if n == 1 then if Mission.SunkNames["Agano"] then luaObj_Completed("secondary", 1, true) else luaObj_Failed("secondary", 1) end; luaTrukMark("Lookout", false)
		elseif n == 4 then
			if Mission.SunkNames["Katori"] then luaObj_Completed("secondary", 4, true) else luaObj_Failed("secondary", 4) end
			luaTrukCloseHunt()
		elseif n == 5 then
			for _, r in ipairs(Mission.Rafts) do if r.s == "wait" then luaTrukRaftEnd(r, "left") end end
			luaTrukRaftsDone()
			if Mission.Saved < MK.rules.rafts_wanted then luaObj_Failed("secondary", 5) end
		elseif n == 6 then if Mission.IntrepidHit or luaTrukCount({ "Intrepid" }) == 0 then luaObj_Failed("secondary", 6) else luaObj_Completed("secondary", 6, true) end end
		return
	end
	Mission.StageT0 = MK_Time()
	Mission.NextOrders = 0
	Mission.Offer = nil
	luaTrukKeyOff()
	Music_Control_SetLevel((n == 1 or n == 4 or n == 5) and MUSIC_TENSION or MUSIC_ACTION)
	if n == 1 then luaTrukMark("Lookout", true)
	elseif n == 2 then luaTrukBehindDark("morning")
	elseif n == 3 then
		luaTrukSendHome(TRUK.sweep)
		if Mission.Looked then luaTrukReveal() end
	elseif n == 4 then
		for _, s in ipairs(TRUK.strikes) do luaTrukSendHome(s) end
		for _, z in ipairs(luaTrukZeros()) do luaTrukSendHome({ z.Name }) end						-- nobody is left for them to fight: they would only hold the quiet clock
	elseif n == 5 then
		luaTrukBehindDark("dusk")
		luaTrukRaftsOut()
		luaTrukOffer(TRUK.screen)
	elseif n == 6 then
		luaTrukBehindDark("night")
		local i = MK_Unit("Intrepid")
		Mission.IntrepidBase = i and not i.Dead and GetHpPercentage(i) or 0
		if not luaTrukHas(TRUK.screen, (luaTrukSelected() or {}).Name) then luaTrukOffer(TRUK.screen) end
	elseif n == 7 then
		luaTrukSetAim(Mission.FieldsOut < MK.rules.fields_needed and "fields" or "ships")
		luaTrukReveal()																	-- the day has shown where everything lies, with or without Skate
		if Mission.Loading then luaTrukBehindDark("night") end
		luaTrukBehindDark("home")
	end
end

-- the runtime asks in a quiet stage: a ship beside a raft, a boat that hunts Skate, the enemy group in sight of the battleships
function luaTrukBusy(n) return n == 5 and Mission.Taking == true or n == 1 and Mission.Hunted == true or n == 4 and (Mission.Sighted == true and Mission.GroupLeft > 0 or luaTrukRunnerNear()) end
function luaTrukRunnerNear()																	-- a ship that comes out of the pass within range of the player's guns
	local me = luaTrukSelected()
	if not me or luaTrukIsPlane(me) then return false end
	for _, u in ipairs(luaTrukLiving(TRUK.runners)) do
		if not Mission.Escaped[u.Name] and GetPosition(u).z >= MK.rules.pass_z then
			if luaGetDistance(me, u) <= MK.rules.guard_range then return true end
		end
	end
	return false
end

function luaTrukStatus()
	local function n(party, kinds)
		local r, c = recon and recon[party] and recon[party].own, 0
		for _, k in ipairs(kinds) do for _, u in pairs(r and r[k] or {}) do if type(u) == "table" and not u.Dead then c = c + 1 end end end
		return c
	end
	local ships = { "battleship", "cruiser", "destroyer", "mothership", "submarine", "torpedoboat", "cargo", "landingship" }
	local planes = { "fighter", "divebomber", "torpedobomber", "levelbomber", "reconplane", "kamikaze" }
	return string.format("sunk %d escaped %d fields %d tanks %d base %s cv %d saved %d hit %s aim %s units own %d+%d foe %d+%d", Mission.Sunk, Mission.EscapedN, Mission.FieldsOut, Mission.TanksOut, tostring(Mission.BaseOut),
		Mission.CvLeft, Mission.Saved, tostring(Mission.IntrepidHit or false), Mission.Aim, n(PARTY_ALLIED, ships), n(PARTY_ALLIED, planes), n(PARTY_JAPANESE, ships), n(PARTY_JAPANESE, planes))
end

-- state that is not in the units or in the effects
function luaTrukSave()
	local function keys(t) local o = {}; for k, _ in pairs(t) do table.insert(o, k) end; return o end
	return { sunk = keys(Mission.SunkNames), escaped = keys(Mission.Escaped), once = keys(Mission.Once), shot = keys(Mission.Shot), looked = Mission.Looked, told = Mission.Told or false, saved = Mission.Saved,
		hit = Mission.IntrepidHit or false, run = Mission.RunOn or false, route = Mission.Route, aim = Mission.Aim }
end
function luaTrukLoad(d, stage)
	Mission.LoadStage = stage
	for k, t in pairs({ sunk = Mission.SunkNames, escaped = Mission.Escaped, once = Mission.Once, shot = Mission.Shot }) do for _, x in ipairs(d[k] or {}) do t[x] = true end end
	Mission.Looked, Mission.Told, Mission.Saved, Mission.IntrepidHit, Mission.RunOn, Mission.Route, Mission.Aim = d.looked, d.told, d.saved, d.hit, d.run, d.route, d.aim
	luaTrukRuins()																		-- the load gives a building its 0 % hull back: a ruin, not a hangar
	luaTrukCountOut()																	-- before the stage starts: it chooses the main target
	luaTrukCount24()
	if Mission.RunOn and stage == 4 then Mission.Sail = true end
end

-- ---------------------------------------------------------------- effects: absolute, from the number of targets that are out
function luaTrukEffectAir(id, dead, total)
	luaTrukSayOnce(NMT.dlg_field)
	return string.format("%d fields still send planes, groups in the night %d", total - dead, luaTrukRaids())
end
function luaTrukEffectFuel(id, dead, total)
	local before = Mission.Speed
	Mission.Speed = 1 - MK.rules.slow_per_tank * dead
	luaTrukSlow()
	if MK_Stage() <= 4 then luaTrukSayOnce(NMT.dlg_fuel) end									-- later nobody runs any more
	return string.format("speed of the ships that run %.2f -> %.2f", before, Mission.Speed)
end
function luaTrukEffectBase(id, dead, total)
	Mission.BaseOut = true
	if not MK_Spawned("IBoats") then luaTrukSayOnce(NMT.dlg_base) end							-- later they are already there
	return "no I-boats"
end
-- the top speed itself: no later order changes it
function luaTrukSlow()
	for _, s in ipairs({ TRUK.runners, TRUK.katori }) do
		for _, u in ipairs(luaTrukLiving(s)) do
			u.TopSpeed = u.TopSpeed or u.Class.MaxSpeed
			local v = luaTrukHas(TRUK.katori, u.Name) and not (u.Name == "Nowaki" and Mission.NowakiOff) and math.min(MK.rules.group_speed, u.TopSpeed) or u.TopSpeed
			SetShipMaxSpeed(u, v * Mission.Speed)
		end
	end
end

-- ---------------------------------------------------------------- the beginning, the light
function luaTrukFadeIn() Blackout(false, "", 1.5) end
function luaTrukLight(name)
	local l = TRUK.light[name]
	Mission.LightNow = name
	SetDayTime(l[1])
	SetSky(l[2])
	SetLight({ ["Ambient"] = l[3], ["Diffuse"] = l[4], ["HorizontalAngle"] = l[5], ["VerticalAngle"] = l[6] })
end
-- behind a dark screen: the hour, and what must not vanish before the eyes of the player
function luaTrukBehindDark(job)
	table.insert(Mission.Jobs, job)
	if Mission.Loading then Mission.AfterLoad = true else luaTrukCut() end						-- a load begins with a dark screen of its own
end
function luaTrukJob(job)
	print(string.format("TRUK behind the dark screen: %s t %.0f", job, MK_Time()))
	if job == "morning" then
		SetDayTime(8)
		for _, s in ipairs({ TRUK.leaving, TRUK.chasers, { "Skate" } }) do for _, u in ipairs(luaTrukLiving(s)) do luaTrukRemove(u) end end
	elseif job == "dusk" then
		luaTrukLight("dusk")
		for _, s in ipairs({ TRUK.katori, TRUK.runners }) do for _, u in ipairs(luaTrukLiving(s)) do if Mission.Escaped[u.Name] then luaTrukRemove(u) end end end
	elseif job == "home" then luaTrukIntrepidHome()
	elseif job == "skate" then luaTrukRemove(luaTrukLiving({ "Skate" })[1])
	else luaTrukLight(job) end
end
-- whose planes may leave where: the game gives every map the same pattern and PilotRetreat flies to the nearest zone of its own side. The carriers are east, the lagoon is west
function luaTrukZones()
	local b = TRUK.border
	for _, k in ipairs({ -1, 0, 1 }) do
		local p, out = k * b * 2 / 3, 1000
		SetBorderZoneParty({ ["x"] = b + out, ["y"] = 0, ["z"] = p }, PARTY_ALLIED)
		SetBorderZoneParty({ ["x"] = p, ["y"] = 0, ["z"] = b + out }, PARTY_ALLIED)
		SetBorderZoneParty({ ["x"] = -b - out, ["y"] = 0, ["z"] = p }, PARTY_JAPANESE)
		SetBorderZoneParty({ ["x"] = p, ["y"] = 0, ["z"] = -b - out }, PARTY_JAPANESE)
	end
end
function luaTrukBegin(this)
	this.Loading = MK_HasCheckpoint() ~= nil
	luaTrukZones()
	if not this.Loading then
		local lead = MK_Leader("TF58")
		for _, u in ipairs(MK_GroupUnits("TF58")) do if u ~= lead then JoinFormation(u, lead) end end
		for _, n in ipairs(TRUK.isles) do luaTrukHurtHangar(MK_Unit("Hangar_" .. n), MK.rules.hangar_hull) end
		luaTrukHurtHangar(MK_Unit(TRUK.yard), MK.rules.base_hull)
	end
	local skate = MK_Unit("Skate")
	if skate then SetUnlimitedAirSupply(skate, true); SetSubmarineDepthLevel(skate, 1) end
	local loaded = MK_Start()
	if loaded and loaded > 1 and skate and not skate.Dead then luaTrukBehindDark("skate") end				-- her part is over
	for _, s in ipairs({ TRUK.carriers, TRUK.cruisers, TRUK.screen, { "Skate" } }) do for _, u in ipairs(luaTrukLiving(s)) do luaTrukSetupUnit(u, "Allied") end end
	for _, s in ipairs({ TRUK.anchored, TRUK.runners, TRUK.flak }) do for _, u in ipairs(luaTrukLiving(s)) do luaTrukSetupUnit(u, "Japanese") end end
	if loaded then
		luaTrukSlow()
		if this.Looked and loaded > 1 then luaTrukReveal() end
	end
	local sel = loaded == 4 and luaTrukLiving(TRUK.carriers)[1] or loaded and luaTrukLiving(TRUK.screen)[1] or luaTrukLiving({ "Skate" })[1] or luaTrukLiving(TRUK.carriers)[1]
	if sel then luaTrukGive(sel); this.My = sel end
	this.Loading = false
	luaDelay(luaTrukFadeIn, 1.5)
	print(string.format("TRUK start difficulty %d checkpoint %s", this.Difficulty, tostring(loaded)))
end
-- an airfield is out when its one hangar falls (5500 hull, 70 armour): the difficulty says how much of it stands at the start
function luaTrukHurtHangar(u, part) if u and not u.Dead then AddDamage(u, u.Class.HP * (1 - luaTrukBy(part))) end end
function luaTrukFieldOut(isle)
	local h, f = MK_Unit("Hangar_" .. isle), MK_Unit("Field_" .. isle)
	return not h or h.Dead or not f or f.Dead or f.Party ~= PARTY_JAPANESE
end

-- ---------------------------------------------------------------- stage 1: Skate
function luaTrukMarksUp() if not luaObj_IsActive("marker2", 1) then luaObj_Add("marker2", 1) end end			-- after a load it is there already
function luaTrukMark(name, on)
	Mission.Marks = Mission.Marks or {}
	if on and not Mission.Marks[name] then
		luaTrukMarksUp()
		Mission.Marks[name] = GetPosition(MK_Unit(name))
		luaObj_AddUnit("marker2", 1, Mission.Marks[name])
	elseif not on and Mission.Marks[name] then
		luaObj_RemoveUnit("marker2", 1, Mission.Marks[name])
		Mission.Marks[name] = nil
	end
end
-- what lies in the lagoon is on the map now, and its flak
function luaTrukReveal()
	for _, s in ipairs({ TRUK.anchored, TRUK.runners, TRUK.flak }) do for _, u in ipairs(luaTrukLiving(s)) do SetForcedReconLevel(u, 2, PARTY_ALLIED) end end
end
function luaTrukSkate(t)
	local s, a = luaTrukLiving({ "Skate" })[1], MK_Unit("Agano")
	Mission.AganoHp = a and not a.Dead and math.ceil(GetHpPercentage(a) * 100) or 0
	if not s then
		if not Mission.SkateOver then luaTrukSay(NMT.dlg_skate); print(string.format("TRUK Skate lost t %.0f", t)) end
		Mission.SkateOver, Mission.Hunted = true, false
		return
	end
	-- the look: at periscope depth near the marker for some seconds
	if not Mission.Looked then
		local at, me = GetPosition(MK_Unit("Lookout")), GetPosition(s)
		if math.sqrt((at.x - me.x) ^ 2 + (at.z - me.z) ^ 2) <= MK.rules.look_range and GetSubmarineDepthLevel(s) <= 1 then
			Mission.LookFrom = Mission.LookFrom or t
			if t - Mission.LookFrom >= MK.rules.look_s then
				Mission.Looked = true
				luaTrukMark("Lookout", false)
				luaTrukReveal()
				luaTrukSay(NMT.dlg_look)
				print(string.format("TRUK looked t %.0f", t))
			end
		else Mission.LookFrom = nil end
	end
	-- a boat that sees her comes, and goes back to its beat when it has lost her
	local seen = luaGetReconLevel(s, PARTY_JAPANESE) >= 2
	if seen then Mission.SeenT = t; luaTrukSayOnce(NMT.dlg_seen) end
	local hunt = Mission.SeenT ~= nil and t - Mission.SeenT < MK.rules.hunt_s
	if hunt ~= (Mission.Hunted or false) then
		Mission.Hunted = hunt
		local b = luaTrukNearest(s, luaTrukLiving(TRUK.chasers))
		if hunt and b then b.Hunts = true; NavigatorAttackMove(b, s, {})
		elseif not hunt then
			for i, c in ipairs(TRUK.chasers) do
				local u = MK_Unit(c)
				if u and not u.Dead and u.Hunts then u.Hunts = nil; NavigatorMoveOnPath(u, MK_Unit("TRUK_Beat" .. i), PATH_FM_CIRCLE, PATH_SM_JOIN) end
			end
		end
	end
	-- the cruiser
	if a and not a.Dead and GetPosition(a).z >= MK.rules.agano_abeam_z then luaTrukSayOnce(NMT.dlg_abeam) end
	if a and not a.Dead and GetPosition(a).z >= MK.rules.agano_late_z and not Mission.Escaped["Agano"] then luaTrukSayOnce(NMT.dlg_late) end
	if a and not a.Dead and GetPosition(a).z >= MK.rules.agano_gone_z and not Mission.Escaped["Agano"] then
		for _, n in ipairs(TRUK.leaving) do local u = MK_Unit(n); if u and not u.Dead then Mission.Escaped[n] = true end end
		luaTrukSay(NMT.dlg_agano_gone)
	elseif Mission.SunkNames["Agano"] then luaTrukSayOnce(NMT.dlg_agano) end
	if a and (a.Dead or Mission.Escaped["Agano"]) then
		Mission.AganoEnd = Mission.AganoEnd or t
		if t - Mission.AganoEnd >= MK.rules.agano_end_s then Mission.SkateOver = true end
	end
end

-- ---------------------------------------------------------------- the ships: sunk, escaped, running
function luaTrukShipNames() local t = {}; for _, s in ipairs({ TRUK.anchored, TRUK.runners, TRUK.katori, TRUK.leaving }) do for _, n in ipairs(s) do table.insert(t, n) end end; return t end
-- the game finds no unit by its name once it is dead: so each ship is kept from the time she lives
function luaTrukCount24()
	local sunk, esc = 0, 0
	for _, n in ipairs(luaTrukShipNames()) do
		local u = Mission.Ship[n] or MK_Unit(n)
		Mission.Ship[n] = u
		if u and u.Dead and not Mission.SunkNames[n] and not Mission.Removed[n] then					-- also one that was given up as escaped: the torpedoes were already running
			Mission.SunkNames[n], Mission.Escaped[n] = true, nil
			print(string.format("TRUK sunk %s t %.0f", n, MK_Time()))
		end
		if Mission.SunkNames[n] then sunk = sunk + 1 elseif Mission.Escaped[n] then esc = esc + 1 end
	end
	Mission.Sunk, Mission.EscapedN = sunk, esc
end
function luaTrukEscape(u, quiet)
	if Mission.Escaped[u.Name] then return end
	Mission.Escaped[u.Name] = true
	if not quiet then luaTrukSay(NMT.dlg_escaped) end
	print(string.format("TRUK escaped %s t %.0f", u.Name, MK_Time()))
end
function luaTrukSail()																		-- the five of the north anchorage: each on the nearer of two ways through the pass
	for i, n in ipairs(TRUK.runners) do
		local u = MK_Unit(n)
		if u and not u.Dead and not Mission.Escaped[n] then NavigatorMoveOnPath(u, MK_Unit("TRUK_Run" .. (i <= 3 and 1 or 2)), PATH_FM_SIMPLE, PATH_SM_JOIN) end
	end
	luaTrukSlow()
end
function luaTrukRunners(t)
	local n = MK_Stage()
	if n == 3 and not Mission.RunOn and t - Mission.StageT0 >= MK.rules.run_s then
		Mission.RunOn = true
		luaTrukSay(NMT.dlg_run)
		luaTrukSail()
		print(string.format("TRUK the runners sail t %.0f", t))
	elseif Mission.Sail then Mission.Sail = nil; luaTrukSail() end
	if n == 4 then for _, u in ipairs(luaTrukLiving(TRUK.runners)) do if GetPosition(u).z >= MK.rules.runner_gone_z then luaTrukEscape(u) end end end
end
-- the hunt is over: who is outside the pass has escaped, who is inside stays there
function luaTrukCloseHunt()
	local before = Mission.EscapedN
	for _, u in ipairs(luaTrukLiving(TRUK.katori)) do luaTrukEscape(u, true) end
	for _, u in ipairs(luaTrukLiving(TRUK.runners)) do
		if GetPosition(u).z >= MK.rules.away_z then luaTrukEscape(u, true) elseif u ~= luaTrukSelected() then NavigatorStop(u) end
	end
	luaTrukCount24()
	if Mission.EscapedN > before then luaTrukSay(Mission.EscapedN > before + 1 and NMT.dlg_escaped_more or NMT.dlg_escaped) end			-- one text for all of them: the next stage has its own words
end

-- ---------------------------------------------------------------- stage 4: the hunt
-- a report gives a direction and a rough distance from the battleships, never a place
function luaTrukReport(u, from, text)
	local a, b, err, part = GetPosition(from), u.x and u or GetPosition(u), MK.rules.report_error_deg, MK.rules.report_error_dist
	local brg = math.floor((math.deg(math.atan2(b.x - a.x, b.z - a.z)) + luaTrukRnd(-err, err)) / 10 + 0.5) * 10
	while brg < 0 do brg = brg + 360 end
	while brg >= 360 do brg = brg - 360 end
	Mission.CtBrg = brg
	Mission.CtKm = math.max(2, math.floor(math.sqrt((b.x - a.x) ^ 2 + (b.z - a.z) ^ 2) / 500 * luaTrukRnd(1 - part, 1 + part) / 2 + 0.5) * 2)		-- the map shows 1 km per 500 m
	MissionNarrative(text)
	print(string.format("TRUK report bearing %d km %d t %.0f", Mission.CtBrg, Mission.CtKm, MK_Time()))
end
function luaTrukHunt(t)
	if not MK_Spawned("Katori") then return end
	local group, big = {}, luaTrukLiving(TRUK.hunters)[1]
	for _, u in ipairs(luaTrukLiving(TRUK.katori)) do if not Mission.Escaped[u.Name] then table.insert(group, u) end end
	Mission.GroupLeft, Mission.GroupAway = table.getn(group), 0
	for _, x in ipairs(TRUK.katori) do if Mission.Escaped[x] then Mission.GroupAway = Mission.GroupAway + 1 end end
	if not Mission.Sighted then
		for _, u in ipairs(group) do
			local _, d = luaTrukNearest(u, luaTrukTaskGroup())
			if luaTrukSeen(u) and d < MK.rules.sight_range then
				Mission.Sighted, Mission.SightT, Mission.NextOrders, Mission.NextReport = true, t, 0, t + MK.rules.chase_every_s
				luaTrukSay(NMT.dlg_sight)
				print(string.format("TRUK sighted %s t %.0f", u.Name, t))
				break
			end
		end
	end
	if group[1] and big and t >= (Mission.NextReport or 0) then															-- in the chase too: smoke and squalls hide them, and the player may be far
		Mission.NextReport = t + (Mission.Sighted and MK.rules.chase_every_s or MK.rules.report_every_s)
		luaTrukReport(Mission.Sighted and luaTrukNearest(big, group) or group[1], big, NMT.ct_kat)
	end
	if Mission.SunkNames["Katori"] then luaTrukSayOnce(NMT.dlg_katori) end
	-- Nowaki leaves them when she can do no more for them
	local w = MK_Unit("Nowaki")
	if w and not w.Dead and Mission.Sighted and not Mission.NowakiOff and not Mission.Escaped["Nowaki"] and (Mission.SunkNames["Katori"] or t - Mission.SightT >= MK.rules.nowaki_s) then
		Mission.NowakiOff = true
		if IsInFormation(w) then LeaveFormation(w) end
		luaTrukSlow()
		NavigatorMoveOnPath(w, MK_Unit("TRUK_Escape"), PATH_FM_SIMPLE, PATH_SM_JOIN)
		SetShipSpeed(w, w.TopSpeed or w.Class.MaxSpeed)
		luaTrukSay(NMT.dlg_nowaki)
	end
	if Mission.Sighted then
		for _, u in ipairs(group) do
			local _, d = luaTrukNearest(u, luaTrukTaskGroup())
			if d > MK.rules.lost_range then luaTrukEscape(u) end
		end
	end
	local left = 0
	for _, u in ipairs(luaTrukLiving(TRUK.katori)) do if not Mission.Escaped[u.Name] and (u.Name ~= "Nowaki" or not Mission.SunkNames["Katori"]) then left = left + 1 end end
	local out = 0
	for _, u in ipairs(luaTrukLiving(TRUK.runners)) do if not Mission.Escaped[u.Name] and GetPosition(u).z >= MK.rules.pass_z then out = out + 1 end end
	if left + out == 0 then
		Mission.HuntEnd = Mission.HuntEnd or t													-- some time for a last chase
		if table.getn(luaTrukLiving({ "Nowaki" })) == 0 or Mission.Escaped["Nowaki"] or t - Mission.HuntEnd >= MK.rules.last_chase_s then Mission.HuntOver = true end
	else Mission.HuntEnd = nil end
end
function luaTrukTaskGroup() local t = {}; for _, s in ipairs({ TRUK.hunters, TRUK.hunt_dd, TRUK.guard }) do for _, u in ipairs(luaTrukLiving(s)) do table.insert(t, u) end end; return t end

-- ---------------------------------------------------------------- stage 5: rafts and the scout. A raft is a place with men: the model only shows it
function luaTrukRaftsOut()
	Mission.Rafts = {}
	for i, p in ipairs(MK.rules.rafts) do
		local e = { n = i, x = p[1], z = p[2], s = "wait", mark = { ["x"] = p[1], ["y"] = 0, ["z"] = p[2] } }
		local u = GenerateObject("Raft_" .. i)
		if u then SetInvincible(u, true); e.u = u end
		luaTrukMarksUp()
		luaObj_AddUnit("marker2", 1, e.mark)
		table.insert(Mission.Rafts, e)
	end
end
function luaTrukRaftEnd(e, s)
	e.s = s
	if e.u and not e.u.Dead then Kill(e.u, true) end
	if e.mark then luaObj_RemoveUnit("marker2", 1, e.mark); e.mark = nil end
end
function luaTrukRaftsDone()																	-- who was on the way to a raft that is empty now goes back to the screen
	for _, u in ipairs(luaTrukLiving(TRUK.screen)) do if u.Raft then u.Raft = nil; u.Back = true end end
end
function luaTrukRescue(t)
	local left, taking = 0, false
	for _, e in ipairs(Mission.Rafts) do
		if e.s == "wait" then
			local by = nil
			for _, s in ipairs({ TRUK.screen, TRUK.cruisers }) do
				for _, u in ipairs(luaTrukLiving(s)) do
					local p = GetPosition(u)
					if math.sqrt((p.x - e.x) ^ 2 + (p.z - e.z) ^ 2) <= MK.rules.raft_range and (GetEntitySpeed(u) or 99) <= MK.rules.raft_speed then by = u end
				end
			end
			if not by then e.from = nil
			else
				taking = true
				e.from = e.from or t
				if t - e.from >= MK.rules.raft_take_s then
					Mission.Saved = Mission.Saved + 1
					MissionNarrative(NMT.ct_saved)
					print(string.format("TRUK raft %d taken by %s t %.0f", e.n, by.Name, t))
					luaTrukRaftEnd(e, "saved")
					by.Raft = nil
					if by ~= luaTrukSelected() then by.Back = true end
				end
			end
			if e.s == "wait" then left = left + 1 end
		end
	end
	Mission.RaftsLeft, Mission.Taking = left, taking
	if Mission.Saved >= MK.rules.rafts_wanted and luaObj_IsActive("secondary", 5) then luaObj_Completed("secondary", 5, true); luaTrukSayOnce(NMT.dlg_crews) end
	-- the second destroyer goes for the raft that is farthest from the player's ship; when the time runs out she takes the next one
	local dd = nil
	for _, u in ipairs(luaTrukLiving(TRUK.screen)) do if u ~= luaTrukSelected() then dd = dd or u end end
	if left == 0 then luaTrukRaftsDone() end
	-- where the nearest raft is, again and again: with the scout near the clock runs at normal speed, and minutes without a word are long
	local me = luaTrukSelected()
	if me and not luaTrukIsPlane(me) and left > 0 and not taking and t - Mission.StageT0 >= MK.rules.raft_every_s and luaTrukEvery("raft", t, MK.rules.raft_every_s) then
		local p, near, nd = GetPosition(me), nil, 1e12
		for _, e in ipairs(Mission.Rafts) do if e.s == "wait" then local d = (p.x - e.x) ^ 2 + (p.z - e.z) ^ 2; if d < nd then near, nd = e, d end end end
		luaTrukReport({ ["x"] = near.x, ["z"] = near.z }, me, NMT.ct_raft)
	end
	if dd and left > 0 and t - Mission.StageT0 >= luaTrukBy(MK.rules.raft_help_s) then
		if not dd.Raft or dd.Raft.s ~= "wait" then
			local best, bd, me = nil, -1, luaTrukSelected() or dd
			for _, e in ipairs(Mission.Rafts) do if e.s == "wait" then local p = GetPosition(me); local d = (p.x - e.x) ^ 2 + (p.z - e.z) ^ 2; if d > bd then best, bd = e, d end end end
			dd.Raft = best
			if IsInFormation(dd) then LeaveFormation(dd) end
			NavigatorMoveToPos(dd, { ["x"] = best.x, ["y"] = 0, ["z"] = best.z })
			print(string.format("TRUK %s goes for raft %d t %.0f", dd.Name, best.n, t))
		end
		local p, e = GetPosition(dd), dd.Raft
		if math.sqrt((p.x - e.x) ^ 2 + (p.z - e.z) ^ 2) <= MK.rules.raft_range * 0.8 then NavigatorStop(dd) end
	end
	-- the scout: it reports when it has been near the carriers for a while
	local s = MKR.spawned["Snooper"]
	if s and not Mission.ScoutOver then
		if s.Dead then
			Mission.ScoutOver = true
			if not Mission.Removed["Snooper"] then luaTrukSay(NMT.dlg_shot) end
		elseif t - (s.Came or t) >= luaTrukBy(MK.rules.scout_s) then
			Mission.ScoutOver, Mission.Told = true, true
			luaTrukSay(NMT.dlg_told)
			luaTrukSendHome({ "Snooper" })
			print(string.format("TRUK the scout reports t %.0f", t))
		end
	end
	Mission.RaftsOver = left == 0 and (Mission.ScoutOver or false)
end

-- ---------------------------------------------------------------- stage 6: the night
function luaTrukNight(t)
	local i = MK_Unit("Intrepid")
	local hp = i and not i.Dead and GetHpPercentage(i) or 0
	Mission.IntrepidHp = math.ceil(hp * 100)
	if not Mission.IntrepidHit and hp > 0 and hp < (Mission.IntrepidBase or 0) - MK.rules.hit_hull then
		Mission.IntrepidHit = true
		luaTrukSay(NMT.dlg_hit)
		SetFailure(i, "SteeringJam", MK.rules.jam_s)
		Mission.JamT = t + MK.rules.jam_s																-- the game does not read the seconds for a rudder: cleared below
		print(string.format("TRUK Intrepid hit, hull %.2f t %.0f", hp, t))
	end
	local left, came, cv = 0, true, luaTrukLiving(TRUK.carriers)
	for r, n in ipairs(TRUK.kates) do
		local k = MKR.spawned[n]
		local w = MKR.waves["Raid" .. r]
		if not (w and (w.spawned or w.skipped)) then came = false end
		if k and not k.Dead then
			local _, d = luaTrukNearest(k, cv)
			if d < MK.rules.raid_near then luaTrukSayOnce(NMT.dlg_near); k.NearT = k.NearT or t end
			if t - (k.Came or t) >= MK.rules.raid_s or k.NearT and t - k.NearT >= MK.rules.raid_stay_s then luaTrukSendHome({ n }) end
			if not Mission.Home[n] then left = left + 1 end
		end
	end
	Mission.KatesLeft = left
	-- the radar of the carriers: where the nearest group is that has not attacked yet
	local far, fd = nil, nil
	for _, k in ipairs(luaTrukLiving(TRUK.kates)) do
		local d = i and not i.Dead and luaGetDistance(i, k) or 0
		if not Mission.Home[k.Name] and d > MK.rules.raid_near and (not fd or d < fd) then far, fd = k, d end
	end
	if far and luaTrukEvery("radar", t, MK.rules.radar_every_s) then luaTrukReport(far, i, NMT.ct_radar) end
	if came and left == 0 then
		if not Mission.RaidOver then luaTrukSay(NMT.dlg_clear) end
		Mission.RaidOver = true
	end
end
function luaTrukJam(t)
	if Mission.JamT and t >= Mission.JamT then
		Mission.JamT = nil
		local i = MK_Unit("Intrepid")
		if i and not i.Dead then ClearFailure(i, "SteeringJam"); SetShipMaxSpeed(i, MK.rules.hit_speed); luaTrukSay(NMT.dlg_steer) end
	end
end
-- stage 7: hit or not, she goes home east with two destroyers
function luaTrukIntrepidHome()
	local i = MK_Unit("Intrepid")
	if not i or i.Dead then return end
	if Mission.JamT then ClearFailure(i, "SteeringJam"); Mission.JamT = nil end
	if Mission.IntrepidHit then SetShipMaxSpeed(i, MK.rules.hit_speed) end
	if i == luaTrukSelected() then return end
	if IsInFormation(i) then LeaveFormation(i) end
	NavigatorMoveOnPath(i, MK_Unit("TRUK_Home"), PATH_FM_SIMPLE, PATH_SM_JOIN)
	SetShipSpeed(i, MK.rules.hit_speed)
	for _, u in ipairs(luaTrukLiving({ "TheSullivans", "StephenPotter" })) do if u ~= luaTrukSelected() then JoinFormation(u, i) end end
end

-- ---------------------------------------------------------------- the orders of what nobody steers; the player's unit is left alone
function luaTrukSquadrons()																	-- bombers and fighters of the strikes
	local t = {}
	local sets = { TRUK.strikes[1], TRUK.strikes[2], TRUK.strikes[3], TRUK.night, TRUK.dawn }
	for _, s in ipairs(sets) do for _, u in ipairs(luaTrukUsable(s)) do table.insert(t, u) end end
	return t
end
function luaTrukJobOf(n)																	-- what a squadron carries: torpedoes only for ships, fighters against fighters
	if string.find(n, "^Torp") or n == "Dawn_4" then return "torpedo" end
	if string.find(n, "^Cover") or n == "Dawn_5" or string.find(n, "^Sweep") then return "fighter" end
	return "bomb"
end
function luaTrukEmpty(u) return luaTrukJobOf(u.Name) ~= "fighter" and table.getn(GetPayloads(u) or {}) == 0 end
-- two squadrons for one target, the near and the damaged ones first: one squadron alone sinks nothing, five on one ship waste their bombs
function luaTrukChoose(p, targets)
	local best, bs, on = nil, 1e12, {}
	for _, u in ipairs(luaTrukSquadrons()) do if u ~= p and u.Aim and not u.Aim.Dead then on[u.Aim.Name] = (on[u.Aim.Name] or 0) + 1 end end
	for _, x in ipairs(targets) do
		local s = luaGetDistance(p, x) * (0.4 + (GetHpPercentage(x) or 1)) + ((on[x.Name] or 0) >= 2 and 1e6 or 0)
		if s < bs then best, bs = x, s end
	end
	return best
end
function luaTrukFly(p, targets)
	if p == luaTrukSelected() or Mission.Home[p.Name] or (p.Aim and not p.Aim.Dead) then return end
	local a = luaTrukChoose(p, targets)
	if a then p.Aim = a; p.Wait = nil; PilotSetTarget(p, a)
	elseif not p.Wait then p.Wait = true; p.Aim = nil; PilotMoveTo(p, MK_Unit("Lagoon")) end
end
function luaTrukZeros()
	local t = {}
	for _, n in ipairs(TRUK.isles) do for i = 1, 5 do local u = MKR.spawned["Zero_" .. n .. "_" .. i]; if u and not u.Dead and not Mission.Home[u.Name] then table.insert(t, u) end end end
	return t
end
function luaTrukOrders(t)
	if t < (Mission.NextOrders or 0) then return end
	Mission.NextOrders = t + 10
	local n, zeros = MK_Stage(), luaTrukZeros()
	-- a course puts the speed back to full: the fleet and the two boats at the pass go slowly
	local lead = MK_Leader("TF58")
	if lead and lead ~= luaTrukSelected() and not (n == 7 and lead.Name == "Intrepid") then SetShipSpeed(lead, MK.rules.fleet_speed) end
	if n == 1 then for _, u in ipairs(luaTrukLiving(TRUK.chasers)) do if not u.Hunts then SetShipSpeed(u, MK.rules.beat_speed) end end end
	-- own planes
	local flak = luaTrukLiving(TRUK.flak)
	for _, p in ipairs(luaTrukUsable(TRUK.sweep)) do luaTrukFly(p, table.getn(zeros) > 0 and zeros or flak) end
	local ships, main = luaTrukAimList("ships"), luaTrukAimList(Mission.Aim)
	for _, p in ipairs(luaTrukSquadrons()) do
		local job = luaTrukJobOf(p.Name)
		if job == "fighter" then
			if p.Aim and not luaTrukIsPlane(p.Aim) and table.getn(zeros) > 0 then p.Aim = nil end
			luaTrukFly(p, table.getn(zeros) > 0 and zeros or flak)
		elseif luaTrukEmpty(p) then																-- the racks load themselves again in the air after 60-80 s (racks.cpp reload); if not, home
			p.EmptyT = p.EmptyT or t
			if t - p.EmptyT >= MK.rules.reload_wait_s and p ~= luaTrukSelected() then luaTrukSendHome({ p.Name }) end
		else
			if p.EmptyT then p.EmptyT, p.Aim = nil, nil end										-- loaded again: a fresh order
			luaTrukFly(p, job == "torpedo" and ships or main)
		end
	end
	-- enemy fighters: the nearest squadron, bombers first
	local mine = luaTrukUsable(TRUK.sweep)
	for _, u in ipairs(luaTrukSquadrons()) do table.insert(mine, u) end
	for _, z in ipairs(zeros) do
		if not z.Aim or z.Aim.Dead or Mission.Home[z.Aim.Name] then z.Aim = luaTrukNearest(z, mine); if z.Aim then PilotSetTarget(z, z.Aim) end end
	end
	if n == 4 then
		-- the hunters: along their way until the enemy is seen, then at him; the cruisers in the pass take what comes out
		local group, runs = {}, {}
		for _, u in ipairs(luaTrukLiving(TRUK.katori)) do if not Mission.Escaped[u.Name] then table.insert(group, u) end end
		for _, u in ipairs(luaTrukLiving(TRUK.runners)) do if not Mission.Escaped[u.Name] and GetPosition(u).z >= MK.rules.pass_z then table.insert(runs, u) end end
		if Mission.Sighted then
			for i, s in ipairs(luaTrukLiving({ "NewJersey", "Iowa", "Izard", "Charrette" })) do luaTrukAttack(s, luaTrukNearest(s, group)) end
			local m = luaTrukLiving({ "Maikaze" })[1]														-- a sunk ship has no place: asked for one the script breaks off
			if m then luaTrukAttack(m, luaTrukNearest(m, luaTrukTaskGroup())) end				-- she turned on the big ships with torpedoes
		end
		for _, s in ipairs(luaTrukLiving(TRUK.guard)) do
			local r, d = luaTrukNearest(s, runs)
			if r and d <= MK.rules.guard_range then luaTrukAttack(s, r); luaTrukSayOnce(NMT.dlg_guard) end
		end
	elseif n == 5 then
		local s = luaTrukLiving({ "Snooper" })[1]
		if s and not Mission.Home["Snooper"] and not s.Wait then s.Wait = true; PilotMoveTo(s, luaTrukLiving(TRUK.carriers)[1]) end
	elseif n == 6 then
		local cv = luaTrukLiving({ "Intrepid", "Essex", "Enterprise", "Cabot" })
		for i, k in ipairs(luaTrukLiving(TRUK.kates)) do
			if not Mission.Home[k.Name] and (not k.Aim or k.Aim.Dead) then k.Aim = cv[i <= 3 and 1 or 2] or cv[1]; if k.Aim then PilotSetTarget(k, k.Aim) end end
		end
	elseif n == 7 then
		local cv, boats = luaTrukLiving({ "Intrepid", "Essex", "Enterprise", "Cabot" }), luaTrukLiving(TRUK.iboats)
		for _, b in ipairs(boats) do luaTrukAttack(b, cv[1]) end
		for i, s in ipairs(luaTrukLiving({ "Hickox", "Owen" })) do
			local b, d = luaTrukNearest(s, boats)
			if b and d < MK.rules.screen_reach then luaTrukAttack(s, b) end
		end
	end
	luaTrukBack()
end
-- a ship the player has left, or one that comes back from a raft, takes her place again: the leader her way, the others their leader
function luaTrukBack()
	for g, names in pairs({ TF58 = { TRUK.carriers, TRUK.cruisers, TRUK.screen }, Hunters = { TRUK.hunters, TRUK.hunt_dd }, Guard = { TRUK.guard } }) do
		local lead = MK_Leader(g)
		for _, s in ipairs(luaTrukAll(names)) do
			if s ~= luaTrukSelected() and (s.Mine or s.Back) and not (s.Raft and s.Raft.s == "wait") and not luaTrukAims(s) then
				s.Mine, s.Back = nil, nil
				if s.Name == "Intrepid" and MK_Stage() == 7 then luaTrukIntrepidHome()
				elseif s ~= lead then if lead then JoinFormation(s, lead) end
				else
					local w = MKR.orders[g] and MK.stages[MKR.orders[g].stage].orders[MKR.orders[g].index] or MK.groups[g]
					MKR.sail(g, w.path, w.mode)
				end
				print(string.format("TRUK %s goes back to %s t %.0f", s.Name, s == lead and "the way" or g, MK_Time()))
			end
		end
	end
end
function luaTrukAll(sets) local t = {}; for _, s in ipairs(sets) do for _, u in ipairs(luaTrukLiving(s)) do table.insert(t, u) end end return t end
function luaTrukAims(s) return s.Aim ~= nil and not s.Aim.Dead and not Mission.Escaped[s.Aim.Name] end			-- who has escaped is no target any more
function luaTrukAttack(s, target)
	if not s or s.Dead or not target or target.Dead or s == luaTrukSelected() or luaTrukAims(s) then return end
	if IsInFormation(s) and GetFormationLeader(s) ~= s then LeaveFormation(s) end
	s.Aim = target
	NavigatorAttackMove(s, target, {})
end
-- the player's bombs are gone and another squadron has some: he may go over to it. One text, then the key is the main target's again
function luaTrukFresh(t)
	local me = luaTrukSelected()
	if me and luaTrukIsPlane(me) and not luaTrukEmpty(me) then me.DryT, me.Offered = nil, nil end		-- loaded again
	if not luaTrukStrikeStage() or Mission.Offer or Mission.Jump or not me or not luaTrukIsPlane(me) or not luaTrukEmpty(me) or me.Offered then return end
	me.DryT = me.DryT or t
	if t - me.DryT < 4 then return end
	local names = {}
	for _, u in ipairs(luaTrukSquadrons()) do if u ~= me and luaTrukJobOf(u.Name) ~= "fighter" and not luaTrukEmpty(u) then table.insert(names, u.Name) end end
	if table.getn(names) == 0 then return end
	me.Offered = true
	luaTrukOffer(names)
	if Mission.Offer then Mission.Offer.till = t + MK.rules.fresh_s end
end

-- ---------------------------------------------------------------- the mission
function luaTruk_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		luaTrukBegin(this)
		return
	end
	local now = GameTime()
	if now < this.NextWork then return end
	this.NextWork = now + 0.5
	if this.AfterLoad then																-- the world is as it was saved; now what the stage changes at its start
		this.AfterLoad = nil
		local jobs = this.Jobs
		this.Jobs = {}
		for _, j in ipairs(jobs) do luaTrukJob(j) end
	end
	luaTrukLook()
	MK_Tick()
	local t, n = MK_Time(), MK_Stage()
	if n == 1 then luaTrukSkate(t) end
	luaTrukRunners(t)
	if n == 4 and not MK_StageDone(4) then luaTrukHunt(t) end
	if n == 5 and not MK_StageDone(5) then luaTrukRescue(t) end
	if n == 6 then luaTrukNight(t) end
	luaTrukJam(t)
	if n == 7 and not Mission.DawnOn and t - Mission.StageT0 >= MK.rules.dawn_s then
		Mission.DawnOn = true
		luaTrukBehindDark("dawn")
		luaTrukSay(NMT.dlg_dawn)
	end
	luaTrukHolds(t)
	luaTrukOrders(t)
	luaTrukHomePump(t)
	luaTrukFresh(t)
	luaTrukOfferPump(t)
	luaTrukAimPump(t)
	luaTrukSayPump(t)
	luaTrukScores(t, n)
	luaTrukObjectives(t, n)
end

-- a building can stand at 0 % hull without being Dead for the game (seen in earlier flights): it is a ruin
function luaTrukRuins()
	local all = { TRUK.yard }
	for _, n in ipairs(TRUK.isles) do table.insert(all, "Hangar_" .. n) end
	for _, s in ipairs({ TRUK.tanks, TRUK.flak }) do for _, n in ipairs(s) do table.insert(all, n) end end
	for _, u in ipairs(luaTrukLiving(all)) do
		local hp = GetHpPercentage(u) or 1
		if hp > 0.01 then u.Stood = true
		elseif u.Stood or Mission.Loading then print(string.format("TRUK ruin %s t %.0f", tostring(u.Name), MK_Time())); Kill(u, true) end
	end
end
function luaTrukCountOut()
	local out = 0
	for _, i in ipairs(TRUK.isles) do if luaTrukFieldOut(i) then out = out + 1 end end
	Mission.FieldsOut = out
	Mission.TanksOut = 4 - luaTrukCount(TRUK.tanks)
	Mission.CvLeft = luaTrukCount(TRUK.carriers)
end
function luaTrukLook()
	luaTrukRuins()
	luaTrukCount24()
	local t, n = MK_Time(), MK_Stage()
	luaTrukCountOut()
	for x, u in pairs(MKR.spawned) do
		if string.find(x, "^Zero") and u.Dead and not Mission.Removed[x] and not Mission.Shot[x] and u.KillReason ~= "exitzone" then Mission.Shot[x] = true; print(string.format("TRUK shot down %s t %.0f", x, t)) end
	end
	local zeros = table.getn(luaTrukZeros())
	if n == 2 then
		local all = true
		for _, i in ipairs(TRUK.isles) do local w = MKR.waves["ZeroA_" .. i]; if not (w and (w.spawned or w.skipped)) then all = false end end
		Mission.ZerosLeft = zeros
		if all and zeros == 0 and not Mission.AirClear then Mission.AirClear = true; luaTrukSayOnce(NMT.dlg_airclear) end
	end
	Mission.StrikeOver = Mission.FieldsOut == 3 and Mission.TanksOut == 4 and Mission.BaseOut and table.getn(luaTrukAimList("ships")) <= 3
	Mission.GoalsMet = Mission.Sunk >= MK.rules.ships_needed and Mission.FieldsOut >= MK.rules.fields_needed
end
-- does the player's side see the unit now (its own recon list; the same list the map shows)
function luaTrukSeen(u)
	local r = recon and recon[PARTY_ALLIED] and recon[PARTY_ALLIED].enemy
	for _, units in pairs(r or {}) do
		if type(units) == "table" then for _, x in pairs(units) do if x == u then return true end end end
	end
	return false
end

function luaTrukScores(t, n)
	local two = Mission.Looked and NMT.score_agano or NMT.score_look
	local left = ({ [3] = MK.rules.strike_s, [7] = MK.rules.attack_s })[n]
	if left then
		Mission.TimeLeft = math.max(0, math.ceil(left - (t - (Mission.StageT0 or t))))
		if Mission.TimeLeft <= 60 and not MK_StageDone(n) then luaTrukSayOnce(n == 3 and NMT.dlg_minute or NMT.dlg_last) end
	end
	if n == 2 then two = NMT.score_sweep elseif n == 3 or n == 7 then two = NMT["score_" .. Mission.Aim]
	elseif n == 4 then two = Mission.Sighted and NMT.score_chase or NMT.score_hunt elseif n == 5 then two = NMT.score_rafts elseif n == 6 then two = NMT.score_night end
	DisplayScores(1, 0, NMT.score_main, two)
end

function luaTrukObjectives(t, n)
	if Mission.TanksOut == 4 and luaObj_IsActive("secondary", 2) then luaObj_Completed("secondary", 2, true) end
	if Mission.BaseOut and luaObj_IsActive("secondary", 3) then luaObj_Completed("secondary", 3, true) end
	if Mission.SunkNames["Nowaki"] and luaObj_IsActive("hidden", 1) then luaObj_Completed("hidden", 1, true) end
	if n == 7 and Mission.GoalsMet then luaTrukSayOnce(NMT.dlg_goal) end
	if Mission.Cut then return end															-- a dark screen is on its way: the game keeps one, that of the end would throw it away
	if Mission.CvLeft < MK.rules.carriers_min then luaObj_Failed("primary", 3); luaTrukEnd(false, "carriers", NMT.fail_carriers)
	elseif n >= 4 and MK_Spawned("Hunters") and luaTrukCount(TRUK.hunters) == 0 then luaObj_Failed("primary", 4); luaTrukEnd(false, "battleships", NMT.fail_battleships)
	elseif MK_StageDone(7) then
		if Mission.GoalsMet then luaTrukEnd(true, "all", NMT.win) else luaTrukEnd(false, "base", NMT.fail_base) end
	end
end

function luaTrukEnd(won, why, text)
	if Mission.EndMission then return end
	Mission.EndMission = true
	luaTrukKeyOff()
	HideScoreDisplay(1, 0)
	if luaObj_IsActive("marker2", 1) then luaObj_Completed("marker2", 1, nil, true) end						-- the marks on the map are an objective of their own: closed with the mission
	local cam = luaTrukLiving(TRUK.carriers)[1] or luaTrukLiving(TRUK.screen)[1] or MK_Unit(TRUK.yard)
	print(string.format("TRUK end %s %s t %.0f sunk %d escaped %d fields %d tanks %d base %s carriers %d saved %d hit %s", won and "won" or "lost", why, MK_Time(), Mission.Sunk, Mission.EscapedN, Mission.FieldsOut,
		Mission.TanksOut, tostring(Mission.BaseOut), Mission.CvLeft, Mission.Saved, tostring(Mission.IntrepidHit or false)))
	if won then
		MK_End(true)
		for i = 1, 4 do luaObj_Completed("primary", i) end
		if not Mission.SunkNames["Nowaki"] then luaObj_Failed("hidden", 1) end
		for i = 1, 6 do luaObj_Failed("secondary", i) end									-- those not completed by now; a completed one stays
		luaMissionCompletedNew(cam, text)
	else
		MK_End(false)
		luaObj_FailedAll(true)
		luaMissionFailedNew(cam, text)
	end
end
