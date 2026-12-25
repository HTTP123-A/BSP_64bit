--SceneFile="universe\Scenes\missions\newmis\ww2_okinawa.scn"
-- missionkit script of missions/ww2_okinawa.json: Okinawa, Operation Iceberg, April 1945, US side. Five stages on the big stock map: battle, quiet
-- submarine search, battle, quiet search for Yamato, last battle. The stage runtime (runtime/mk_stages.lua) runs stages, waves, courses, stage texts, the
-- faster clock of the quiet stages, checkpoints and the counting of the effects; this file does the rest: the strength of the enemy, the enemy's targets,
-- contact reports, landings, objectives, win and loss. Every number comes from the JSON ("rules" -> MK.rules).
-- Every visible text is in NMT; mk_compile.py puts the lockit keys in (English kept as comments).

NMT = {
	dlg_boats = "Suicide boats are coming out of the yards!",
	dlg_zero = "Fighters are rising from the airfields.",
	dlg_fuel = "A fuel tank is burning. One ship of the Yamato force will stay in port.",
	dlg_air = "An airfield is out of action. Fewer kamikazes will come.",
	dlg_subs_out = "No more submarines. The way north is clear.",
	dlg_there = "The transports have reached their waiting position off the west coast.",
	dlg_kami = "Kamikazes from the north!",
	dlg_hq = "The headquarters has fallen.",
	dlg_yam = "Yamato is going down!",
	ct_sub = "Sound contact: bearing #Mission.CtBrg#, about #Mission.CtKm# km from the lead transport.",
	ct_yam = "Radio bearing on the Yamato force: #Mission.CtBrg#, about #Mission.CtKm# km from the lead transport.",
	score_outer = "Outer positions left: #Mission.OuterLeft#",
	score_subs = "Submarines left: #Mission.SubsLeft#",
	score_inst = "Installations destroyed: #Mission.InstDead# of 8",
	score_search = "The Yamato force has not been found",
	score_yamato = "Yamato hull: #Mission.YamHp#%",
	score_fleet = "Transports: #Mission.TrLeft# of 5, carriers: #Mission.CvLeft# of 3",
	win = "The headquarters of Okinawa has fallen and Yamato is on the bottom of the sea.",
	fail_transports = "Too many transports are lost. The landing is called off.",
	fail_carriers = "Too many carriers are lost. The fleet must withdraw.",
	fail_time = "The landing has taken too long. The fleet must withdraw.",
}

function luaPrecacheUnits()
	for _, id in ipairs({ 81, 255, 71, 14, 276, 289, 43, 150, 45, 46, 103 }) do PrepareClass(id) end
end

function luaStageInit()
	CreateScript("luaOkinInit")
end

function luaOkinInit(this)
	Mission = this
	this.Name = "Okinawa"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(8)
	SetWeather("Clear")
	this.Difficulty = GetDifficulty and GetDifficulty() or 1

	-- what the conditions of the stages and the score lines read (rules.fields of the JSON)
	Mission.OuterLeft = 8
	Mission.InstDead = 0
	Mission.SubsLeft = 0
	Mission.SubsOut = false
	Mission.TrThere = false
	Mission.FireOpen = false
	Mission.Sighted = false
	Mission.YamNear = false
	Mission.HQOut = false
	Mission.YamDead = false
	Mission.YamHp = 100
	Mission.TrLeft = 5
	Mission.CvLeft = 3
	Mission.CtBrg = 0
	Mission.CtKm = 0
	-- the enemy's strength, changed by the effects
	Mission.GunSkill = luaOkinBy(MK.rules.gun_skill)
	Mission.YamShips = luaOkinBy(MK.rules.yamato_ships)
	Mission.Raids = luaOkinBy(MK.rules.raids)
	Mission.RaidPlanes = luaOkinBy(MK.rules.raid_planes)
	this.Waves = {}
	this.SayQueue = {}
	this.Once = {}
	this.NextWork = 0

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = MK_BuildObjectives()
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	SetThink(this, "luaOkin_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

-- ---------------------------------------------------------------- small helpers
function luaOkinBy(t) return t[(Mission.Difficulty or 1) + 1] or t[2] end			-- a rule with one value per difficulty
function luaOkinRnd(a, b) return a + (b - a) * random(0, 10000) / 10000 end			-- the game's random() gives a whole number 0..32767, not 0..1
function luaOkinHp(u) if not u or u.Dead then return 0 end return GetHpPercentage(u) end
-- a base is out when it is destroyed or no longer Japanese (a command building without hull turns neutral, one that was taken is ours)
function luaOkinOut(name)
	local b = MK_Unit(name)
	return not b or b.Dead or b.Party ~= PARTY_JAPANESE
end
function luaOkinCount(names)
	local n = 0
	for _, x in ipairs(names) do if not luaOkinOut(x) then n = n + 1 end end
	return n
end
function luaOkinAlive(group)
	local t = {}
	for _, u in ipairs(MK_GroupUnits(group) or {}) do if u and not u.Dead then table.insert(t, u) end end
	return t
end
function luaOkinShips(names)
	local t = {}
	for _, n in ipairs(names) do
		local u = MK_Unit(n)
		if u and not u.Dead then table.insert(t, u) end
	end
	return t
end
function luaOkinNearest(u, list)
	local best, bd = nil, 1e9
	for _, x in ipairs(list) do
		if not x.Dead then
			local d = luaGetDistance(u, x)
			if d < bd then best, bd = x, d end
		end
	end
	return best, bd
end
function luaOkinFleet()
	local t = {}
	for _, g in ipairs({ "TF58", "TF54", "TF51" }) do for _, u in ipairs(luaOkinAlive(g)) do table.insert(t, u) end end
	return t
end
function luaOkinLeadTransport() return luaOkinShips(OKIN.transports)[1] end
-- does the player's side see the unit now (its own recon list; the same list the map shows)
function luaOkinSeen(u)
	local r = recon and recon[PARTY_ALLIED] and recon[PARTY_ALLIED].enemy
	for _, units in pairs(r or {}) do
		if type(units) == "table" then for _, x in pairs(units) do if x == u then return true end end end
	end
	return false
end

OKIN = {
	transports = { "Sarasota", "Sherburne", "Clinton", "Burleigh", "CharlesCarroll" },
	carriers = { "Hornet", "Bennington", "BelleauWood" },
	outer = { "Battery_1", "Battery_2", "Battery_3", "Battery_4", "Battery_5", "Battery_6", "Lookout_1", "Lookout_2" },
	depots = { "Depot_1", "Depot_2", "Depot_3", "Depot_4" },
	fields = { "AirField01", "AirField02" },
	installations = { "AirField01", "AirField02", "Shipyard01", "Shipyard02", "Depot_1", "Depot_2", "Depot_3", "Depot_4" },
	guns = { "Gun_North_1", "Gun_North_2", "Gun_North_3", "Gun_Centre_1", "Gun_Centre_2", "Gun_Shuri_1", "Gun_Shuri_2", "Gun_Shuri_3",
		"AA_North_1", "AA_North_2", "AA_North_3", "AA_North_4", "AA_Centre_1", "AA_Centre_2", "AA_Shuri_1", "AA_Shuri_2", "AA_Shuri_3" },
	paths = { "OKI_YamatoWest", "OKI_YamatoMid", "OKI_YamatoEast" },
}

-- ---------------------------------------------------------------- texts
-- one text every 8 s of real time (the mission clock runs faster in quiet phases): two texts of the same moment are not shown on top of each other
function luaOkinSay(key) table.insert(Mission.SayQueue, key) end
function luaOkinSayOnce(key)
	if Mission.Once[key] or Mission.Loading then return end
	Mission.Once[key] = true
	luaOkinSay(key)
end
function luaOkinSayPump(t)
	if table.getn(Mission.SayQueue) == 0 or t < (Mission.NextSay or 4) then return end
	Mission.NextSay = t + 8 * (MKR.tc.on and MKR.tc.factor or 1)
	local key = table.remove(Mission.SayQueue, 1)
	StartDialog(key, { ["sequence"] = { { ["message"] = key } } })
end

-- a contact report: direction and rough distance from the lead transport, never a position
function luaOkinReport(u, key)
	local tr = luaOkinLeadTransport()
	if not tr then return end
	local a, b = GetPosition(tr), GetPosition(u)
	local err = MK.rules.report_error_deg
	local brg = math.deg(math.atan2(b.x - a.x, b.z - a.z)) + luaOkinRnd(-err, err)
	brg = math.floor(brg / 10 + 0.5) * 10
	while brg < 0 do brg = brg + 360 end
	while brg >= 360 do brg = brg - 360 end
	local part = MK.rules.report_error_dist
	local km = luaGetDistance(tr, u) / 500 * luaOkinRnd(1 - part, 1 + part)			-- the map shows 1 km per 500 m
	Mission.CtBrg = brg
	Mission.CtKm = math.max(2, math.floor(km / 2 + 0.5) * 2)
	MissionNarrative(key)
	print(string.format("OKIN report %s bearing %d km %d t %.0f", u.Name, Mission.CtBrg, Mission.CtKm, MK_Time()))
end

-- ---------------------------------------------------------------- hooks of the stage runtime
-- skill levels by difficulty, as the game's own missions (enemy: STUN / SPNORMAL / SPVETERAN, own: ELITE / SPVETERAN / SPNORMAL)
function luaOkinSetupUnit(u, side, group)
	if not u or u.Dead then return end
	if side == "Allied" then
		SetSkillLevel(u, ({ [0] = SKILL_ELITE, [1] = SKILL_SPVETERAN, [2] = SKILL_SPNORMAL })[Mission.Difficulty] or SKILL_SPVETERAN)
	else
		SetSkillLevel(u, ({ [0] = SKILL_STUN, [1] = SKILL_SPNORMAL, [2] = SKILL_SPVETERAN })[Mission.Difficulty] or SKILL_SPNORMAL)
	end
	if group and string.sub(group, 1, 4) ~= "Raid" and group ~= "Fighters" then
		RepairEnable(u, group ~= "YamatoForce")					-- the force has no time to mend: what the planes do to it stays done (flight O3: Yamato won back 12 % of her hull a minute)
		UnitFreeFire(u)
		if group ~= "TF51" and group ~= "TF58" then TorpedoEnable(u, true) end
	end
end

-- which units of a wave come: what the player destroyed is missing here
function luaOkinWaveUnits(group, names)
	local n = table.getn(names)
	if group == "Subs" then n = luaOkinBy(MK.rules.subs)
	elseif group == "YamatoForce" then n = Mission.YamShips
	elseif group == "BoatsN1" or group == "BoatsN2" then if luaOkinOut("Shipyard01") then n = 0 end
	elseif group == "BoatsS1" or group == "BoatsS2" then if luaOkinOut("Shipyard02") then n = 0 end
	elseif group == "Fighters" then n = ({ [0] = 0, [1] = 2, [2] = 3 })[luaOkinCount(OKIN.fields)]
	elseif string.sub(group, 1, 4) == "Raid" then
		n = Mission.RaidPlanes
		if tonumber(string.sub(group, 5)) > Mission.Raids then n = 0 end
	end
	local out = {}
	for i = 1, math.min(n, table.getn(names)) do out[i] = names[i] end
	return out
end

function luaOkinWave(group, units, restored)
	Mission.Waves[group] = units
	if group == "Subs" then
		Mission.SubsCame = true
		Mission.NextReport = MK_Time() + MK.rules.report_first_s
	elseif group == "YamatoForce" then
		Mission.YamPath = Mission.YamPath or OKIN.paths[random(1, 3)]
		Mission.NextReport = MK_Time() + MK.rules.report_first_s
		for i = 2, table.getn(units) do if not IsInFormation(units[i]) then JoinFormation(units[i], units[1]) end end
		luaOkinYamatoSail()
		if not restored then print(string.format("OKIN yamato force %d ships %s", table.getn(units), Mission.YamPath)) end
	elseif string.sub(group, 1, 5) == "Boats" then luaOkinSayOnce(NMT.dlg_boats)
	elseif group == "Fighters" then luaOkinSayOnce(NMT.dlg_zero)
	elseif string.sub(group, 1, 4) == "Raid" then
		luaOkinSayOnce(NMT.dlg_kami)
		if restored then return end                              -- the saved number has this raid already
		Mission.RaidsCame = (Mission.RaidsCame or 0) + 1
		print(string.format("OKIN raid %d planes %d of %d raids", Mission.RaidsCame, table.getn(units), Mission.Raids))
	end
	Mission.NextOrders = 0
end

function luaOkinStage(n, what)
	if what ~= "start" then
		-- stages 1 and 3 may also end by their time limit: luaOkinObjectives completes 1 and 4 only when the targets are really out
		if n == 4 then luaObj_Completed("primary", 5, true) end
		return
	end
	if n == 5 then Mission.Sighted = true; Mission.NextOrders = 0 end
	Music_Control_SetLevel((n == 2 or n == 4) and MUSIC_TENSION or MUSIC_ACTION)
end

function luaOkinStatus()
	local function n(party, kinds)
		local r, c = recon and recon[party] and recon[party].own, 0
		for _, k in ipairs(kinds) do for _, u in pairs(r and r[k] or {}) do if type(u) == "table" and not u.Dead then c = c + 1 end end end
		return c
	end
	local ships = { "battleship", "cruiser", "destroyer", "mothership", "submarine", "torpedoboat", "cargo", "landingship" }
	local planes = { "fighter", "divebomber", "torpedobomber", "levelbomber", "reconplane", "kamikaze" }
	return string.format("outer %d inst %d subs %d tr %d cv %d yam %d units own %d+%d foe %d+%d guns %d", Mission.OuterLeft, Mission.InstDead, Mission.SubsLeft, Mission.TrLeft,
		Mission.CvLeft, Mission.YamHp, n(PARTY_ALLIED, ships), n(PARTY_ALLIED, planes), n(PARTY_JAPANESE, ships), n(PARTY_JAPANESE, planes), luaOkinCount(OKIN.guns) + luaOkinCount(OKIN.outer))
end

-- state that is not in the units or in the effects
function luaOkinSave()
	local once = {}
	for k, _ in pairs(Mission.Once) do table.insert(once, k) end
	return { path = Mission.YamPath, came = Mission.SubsCame or false, raids = Mission.RaidsCame or 0, once = once }
end
function luaOkinLoad(d, stage)
	Mission.YamPath, Mission.SubsCame, Mission.RaidsCame = d.path, d.came, d.raids
	for _, k in ipairs(d.once or {}) do Mission.Once[k] = true end
	if stage >= 5 then Mission.Sighted = true end
end

-- ---------------------------------------------------------------- effects: absolute, from the number of targets that are out
function luaOkinEffectAA(id, dead, total)
	local base, before = luaOkinBy(MK.rules.gun_skill), Mission.GunSkill
	local down = 0
	for _, n in ipairs(MK.rules.gun_steps) do if dead >= n then down = down + 1 end end
	Mission.GunSkill = math.max(0, base - down)
	local n = luaOkinGuns()
	return string.format("skill of %d guns %d -> %d (at the start %d)", n, before, Mission.GunSkill, base)
end
function luaOkinGuns()
	local n = 0
	for _, set in ipairs({ OKIN.guns, OKIN.outer }) do
		for _, x in ipairs(set) do
			if not luaOkinOut(x) then SetSkillLevel(MK_Unit(x), Mission.GunSkill); n = n + 1 end
		end
	end
	return n
end
function luaOkinEffectFuel(id, dead, total)
	local base, before = luaOkinBy(MK.rules.yamato_ships), Mission.YamShips
	if MK_Spawned("YamatoForce") and not Mission.Loading then return string.format("the force is at sea already, still %d ships", before) end
	Mission.YamShips = math.max(MK.rules.yamato_ships_min, base - dead)
	luaOkinSayOnce(NMT.dlg_fuel)
	return string.format("Yamato force %d -> %d ships (at the start %d)", before, Mission.YamShips, base)
end
function luaOkinEffectAir(id, dead, total)
	local r0, p0, r1, p1 = luaOkinBy(MK.rules.raids), luaOkinBy(MK.rules.raid_planes), Mission.Raids, Mission.RaidPlanes
	Mission.Raids = math.max(1, r0 - dead * MK.rules.raids_per_field)
	Mission.RaidPlanes = math.max(1, p0 - dead)
	luaOkinSayOnce(NMT.dlg_air)
	return string.format("raids %d -> %d, planes per raid %d -> %d (at the start %d x %d)", r1, Mission.Raids, p1, Mission.RaidPlanes, r0, p0)
end

-- ---------------------------------------------------------------- the enemy's orders
function luaOkinYamatoSail()
	local y = luaOkinAlive("YamatoForce")[1]
	if y and Mission.YamPath then NavigatorMoveOnPath(y, MK_Unit(Mission.YamPath), PATH_FM_SIMPLE, PATH_SM_JOIN) end
end

function luaOkinOrders(t)
	if t < (Mission.NextOrders or 0) then return end
	Mission.NextOrders = t + 30
	local fleet = luaOkinFleet()
	if table.getn(fleet) == 0 then return end
	local tr = luaOkinShips(OKIN.transports)
	for i, s in ipairs(luaOkinAlive("Subs")) do							-- each I-boat keeps to its transport while it lives
		if not s.Aim or s.Aim.Dead then
			s.Aim = table.getn(tr) > 0 and tr[math.mod(i - 1, table.getn(tr)) + 1] or fleet[1]
			NavigatorAttackMove(s, s.Aim, {})
		end
	end
	for _, g in ipairs({ "BoatsN1", "BoatsN2", "BoatsS1", "BoatsS2" }) do
		for _, b in ipairs(luaOkinAlive(g)) do
			if not b.Aim or b.Aim.Dead then
				b.Aim = luaOkinNearest(b, fleet)
				if b.Aim then NavigatorAttackMove(b, b.Aim, {}) end
			end
		end
	end
	for _, z in ipairs(luaOkinAlive("Fighters")) do
		if not z.Aim or z.Aim.Dead then
			z.Aim = luaOkinNearest(z, fleet)
			if z.Aim then PilotSetTarget(z, z.Aim) end
		end
	end
	local big = luaOkinShips({ "Hornet", "Bennington", "BelleauWood", "Tennessee", "WestVirginia", "Sarasota", "Sherburne", "Clinton", "Burleigh", "CharlesCarroll" })
	if table.getn(big) == 0 then big = fleet end
	for r = 1, 6 do
		for i, k in ipairs(luaOkinAlive("Raid" .. r)) do
			if not k.Aim or k.Aim.Dead then
				k.Aim = big[math.mod(r + i * 3, table.getn(big)) + 1]
				PilotSetTarget(k, k.Aim)
			end
		end
	end
	if Mission.Sighted then											-- found: she no longer creeps along her course, she goes for the transports
		local y = luaOkinAlive("YamatoForce")[1]
		if y and (not y.Aim or y.Aim.Dead) then
			if IsInFormation(y) and GetFormationLeader(y) ~= y then LeaveFormation(y) end
			y.Aim = luaOkinNearest(y, table.getn(tr) > 0 and tr or fleet)
			NavigatorAttackMove(y, y.Aim, {})
		end
	end
	-- the transports land by themselves when they are there and the player does not steer them
	if MK_Stage() == 5 and not Mission.HQOut then
		local hq = MK_Unit("CommandStation_South")
		local sel = GetSelectedUnit and GetSelectedUnit()
		for _, u in ipairs(tr) do
			if u ~= sel and luaGetDistance(u, hq) < MK.rules.landing_range and t >= (u.NextLanding or 0) then
				u.NextLanding = t + 90
				local err = StartLanding2(u)
				print(string.format("OKIN landing %s %s", u.Name, tostring(err)))
			end
		end
	end
end

-- ---------------------------------------------------------------- the searches
function luaOkinSearch(t)
	local n = MK_Stage()
	if n == 2 and Mission.SubsCame then
		if t >= (Mission.NextReport or 0) then
			Mission.NextReport = t + MK.rules.report_every_s
			local tr, hidden = luaOkinLeadTransport(), {}
			for _, s in ipairs(luaOkinAlive("Subs")) do if not luaOkinSeen(s) then table.insert(hidden, s) end end
			local s = tr and luaOkinNearest(tr, hidden)
			if s then luaOkinReport(s, NMT.ct_sub) end
		end
	elseif n == 4 and Mission.Sighted then								-- found: the search ends when she is near; until then the clock may run fast
		local y = luaOkinAlive("YamatoForce")[1]
		local f = y and luaOkinNearest(y, luaOkinFleet())
		if not y or (f and luaGetDistance(y, f) < MK.rules.near_range) then Mission.YamNear = true end
	elseif n == 4 then
		local force = luaOkinAlive("YamatoForce")
		for _, u in ipairs(force) do
			if luaOkinSeen(u) then
				Mission.Sighted = true
				print(string.format("OKIN sighted %s t %.0f", u.Name, t))
				return
			end
		end
		if table.getn(force) == 0 and MK_Spawned("YamatoForce") then Mission.Sighted = true end
		if t >= (Mission.NextReport or 0) and force[1] then
			Mission.NextReport = t + MK.rules.report_every_s
			luaOkinReport(force[1], NMT.ct_yam)
		end
	end
end

-- ---------------------------------------------------------------- the mission
-- the player's ship is lost: he goes on with a warship of the gun line, then of the carrier force, then with whatever floats; with a leader only when nobody else is left
-- (the stage runtime gives a leader the player holds no course). The dead ship is not asked for her place
function luaOkinNextUnit()
	local lead = nil
	for _, g in ipairs({ "TF54", "TF58", "Picket", "TF51" }) do
		for _, u in ipairs(luaOkinAlive(g)) do
			if u ~= MK_Leader(g) then return u end
			lead = lead or u
		end
	end
	return lead
end
function luaOkinFadeIn() Blackout(false, "", 1.5) end

function luaOkinBegin(this)
	this.Loading = MK_HasCheckpoint() ~= nil
	if not this.Loading then
		for _, g in ipairs({ "TF58", "TF54", "TF51" }) do
			local lead = MK_Leader(g)
			for _, u in ipairs(MK_GroupUnits(g)) do if u ~= lead then JoinFormation(u, lead) end end
		end
	end
	local loaded = MK_Start()
	this.Loading = false
	for _, g in ipairs({ "TF58", "TF54", "TF51", "Picket" }) do for _, u in ipairs(luaOkinAlive(g)) do luaOkinSetupUnit(u, "Allied", g) end end
	luaOkinGuns()
	-- not the leader of Task Force 54: the stage runtime gives a leader the player holds no course
	local sel = luaOkinShips({ "WestVirginia", "SanFrancisco", "Hornet" })[1] or luaOkinFleet()[1]
	if sel then SetSelectedUnit(sel) end
	luaDelay(luaOkinFadeIn, 1.5)
	print(string.format("OKIN start difficulty %d checkpoint %s", this.Difficulty, tostring(loaded)))
end

function luaOkin_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		luaOkinBegin(this)
		return
	end
	local now = GameTime()
	if now < this.NextWork then return end
	this.NextWork = now + 0.5
	luaOkinLook()
	MK_Tick()
	local t = MK_Time()
	luaOkinSearch(t)
	luaOkinOrders(t)
	luaOkinSayPump(t)
	luaOkinScores()
	luaOkinObjectives(t)
end

function luaOkinLook()
	Mission.OuterLeft = luaOkinCount(OKIN.outer)
	Mission.InstDead = 8 - luaOkinCount(OKIN.installations)
	Mission.SubsLeft = table.getn(luaOkinAlive("Subs"))
	Mission.SubsOut = Mission.SubsCame and Mission.SubsLeft == 0 or false
	Mission.TrLeft = table.getn(luaOkinShips(OKIN.transports))
	Mission.CvLeft = table.getn(luaOkinShips(OKIN.carriers))
	Mission.HQOut = luaOkinOut("CommandStation_South")
	local tr = luaOkinLeadTransport()
	if tr and MK_Stage() == 2 and luaGetDistance(tr, MK_Unit("FleetNorth")) < MK.rules.arrive_range then
		local g = MK_Leader("TF54")
		if not g or g.Dead or g == GetSelectedUnit() or luaGetDistance(g, MK_Unit("FireNorth")) < MK.rules.arrive_range then Mission.TrThere = true end
	end
	if MK_Stage() == 2 and Mission.InstDead >= 1 then
		local g = MK_Leader("TF54")
		if g and not g.Dead and luaGetDistance(g, MK_Unit("FireNorth")) < MK.rules.arrive_range then Mission.FireOpen = true end
	end
	if MK_Spawned("YamatoForce") then
		local y = MK_Unit("Yamato")
		Mission.YamDead = not y or y.Dead or false
		Mission.YamHp = math.ceil(luaOkinHp(y) * 100)
	end
end

function luaOkinScores()
	local n, one = MK_Stage(), NMT.score_outer
	if n == 2 then one = NMT.score_subs elseif n == 3 then one = NMT.score_inst elseif n == 4 and not Mission.Sighted then one = NMT.score_search elseif n >= 4 then one = NMT.score_yamato end
	DisplayScores(1, 0, one, NMT.score_fleet)
end

function luaOkinObjectives(t)
	if Mission.SubsOut then luaObj_Completed("secondary", 1); luaOkinSayOnce(NMT.dlg_subs_out)
	elseif Mission.TrThere then luaOkinSayOnce(NMT.dlg_there) end
	if Mission.OuterLeft <= 3 and MK_StageDone(1) then luaObj_Completed("primary", 1, true) end
	if Mission.InstDead >= 4 and MK_StageDone(3) then luaObj_Completed("primary", 4, true) end
	if luaOkinCount(OKIN.fields) == 0 then luaObj_Completed("secondary", 2) end
	if luaOkinCount(OKIN.depots) == 0 then luaObj_Completed("secondary", 3) end
	if Mission.HQOut and luaObj_IsActive("primary", 6) then luaObj_Completed("primary", 6, true); luaOkinSayOnce(NMT.dlg_hq) end
	if Mission.YamDead and luaObj_IsActive("primary", 7) then luaObj_Completed("primary", 7, true); luaOkinSayOnce(NMT.dlg_yam) end
	if Mission.TrLeft < MK.rules.transports_min then luaObj_Failed("primary", 2); luaOkinEnd(false, "transports", NMT.fail_transports)
	elseif Mission.CvLeft < MK.rules.carriers_min then luaObj_Failed("primary", 3); luaOkinEnd(false, "carriers", NMT.fail_carriers)
	elseif MK_StageDone(5) then luaOkinEnd(true, "all", NMT.win)
	elseif t >= MK.rules.mission_limit_s then luaOkinEnd(false, "time", NMT.fail_time) end
end

function luaOkinEnd(won, why, text)
	if Mission.EndMission then return end
	Mission.EndMission = true
	HideScoreDisplay(1, 0)
	local cam = luaOkinShips({ "Tennessee" })[1] or luaOkinFleet()[1] or MK_Unit("CommandStation_South")
	print(string.format("OKIN end %s %s t %.0f", won and "won" or "lost", why, MK_Time()))
	if won then
		MK_End(true)
		for i = 1, 7 do luaObj_Completed("primary", i) end
		if table.getn(luaOkinAlive("YamatoForce")) == 0 then luaObj_Completed("hidden", 1) else luaObj_Failed("hidden", 1) end
		for i = 1, 3 do luaObj_Failed("secondary", i) end						-- those not completed by now; a completed one stays
		luaMissionCompletedNew(cam, text)
	else
		MK_End(false)
		luaObj_FailedAll(true)
		luaMissionFailedNew(cam, text)
	end
end
