--SceneFile="universe\Scenes\missions\newmis\ww2_komandorski.scn"
-- B20.12 NEWMIS3 (newmis layer, tools/newmis, module r3_kmdr.py): Battle of the Komandorski Islands, 26 March 1943 (US Navy date), US side, day.
-- Rear Admiral McMorris' Task Group 16.6 (player: Salt Lake City, Richmond, Bailey, Coghlan, Dale, Monaghan) meets Vice Admiral Hosogaya's
-- Fifth Fleet (Nachi, Maya, Tama, Abukuma, Wakaba, Hatsushimo, Ikazuchi) screening the transports Asaka Maru and Sakito Maru (with
-- Inazuma) on their way to Attu. History: a 3.5-hour retreating gun battle at long range; Nachi was hit early (bridge, a turret, her
-- torpedo mounts; her main battery lost power for a time); the Japanese concentrated on Salt Lake City, which went dead in the water
-- shortly before noon; the destroyers made a covering torpedo charge; Hosogaya, short of fuel and ammunition and expecting US bombers,
-- broke off and the convoy turned back with him. Compressed into <= 25 min (scale plan x 0.31).
-- Here: the Japanese hold fire until a US ship is within their gun range (9.1 km); then each cruiser steers for a long-range band
-- round Salt Lake City (every 30 s a point KeepMid m from her, broadside on; the destroyers follow Abukuma; AI ships turn slowly, so
-- a player who closes still gets a close fight) and the heavy cruisers (gunnery one skill step better) concentrate on her. Torpedoes
-- only for the Japanese destroyers, at US ships within TorpRange. Nachi's first damage: her torpedoes are out for good and her main
-- battery holds fire for NachiPause s. Salt Lake City below DeadAt hull: dead in the water for DeadFor s. Nachi and Maya keep
-- HeavyFloor hull until the withdrawal (neither was sunk). Hosogaya withdraws (every ship and the convoy to Paramushiro; no more
-- torpedoes, fire only at ships within AnswerRange) when Nachi is below NachiBreak / Maya below MayaBreak after MinFight s of fighting,
-- the fight has lasted AmmoT s (fuel and ammunition), US destroyers press a torpedo charge (two within ChargeRange of a heavy cruiser
-- after ChargeAfter s) or both transports are sunk. Won WinAfter s after the withdrawal began (Salt Lake City afloat).
-- Balance (flights R1-R11, C1-C2 big/pctest): auto-play wins at t 575-602 with Salt Lake City down to 33-45 % and Bailey lost; with
-- MinFight 480 (R4-R8) or a passive column that does not hit Nachi (C2) Salt Lake City is sunk.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc_kmdr.tsv).

NMT = {
	obj1 = "Turn back the convoy: no Japanese transport may reach Attu",
	obj2 = "USS Salt Lake City must survive",
	sec1 = "Hit Nachi hard: bring Hosogaya's flagship below half hull",
	sec2 = "Do not lose a destroyer",
	hid1 = "Sink one of the Japanese transports",
	score1 = "Salt Lake City hull: #Mission.SlcHp#%",
	score2 = "Nachi hull: #Mission.NachiHp#%",
	dlg_start = "Richmond to Task Group: radar contacts to the north, several ships. They may be the Attu transports. All ships, close and investigate.",
	dlg_sight = "Those are not transports: two heavy cruisers, two light cruisers and destroyers. They outgun us two to one. Keep the range open and fight.",
	dlg_open = "The Japanese have opened fire! Their salvoes are falling around Salt Lake City.",
	dlg_nachi = "Hits on Nachi! Her bridge is burning and her main battery has stopped firing.",
	dlg_torp = "Torpedo tracks! Do not close their line head-on.",
	dlg_dead = "Salt Lake City is dead in the water! Destroyers, make smoke and go in with torpedoes!",
	dlg_power = "Salt Lake City has power again and is under way.",
	dlg_withdraw = "The Japanese are turning away to the west! Hosogaya is breaking off, and the transports are turning back with him.",
	dlg_cargo = "A Japanese transport is sinking!",
	win = "Hosogaya has broken off and his convoy has turned back. Attu will not be reinforced.",
	fail_slc = "Salt Lake City has been sunk!",
	fail_attu = "A Japanese transport has reached Attu. The garrison is reinforced.",
	fail_time = "Hosogaya is still pressing on, and his convoy is getting through to Attu.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaKmdrInit")
end

function luaKmdrInit(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "Komandorski"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_ALLIED)
	SetDayTime(8)					-- the Japanese opened fire at 08:40; a cold grey Bering Sea morning
	SetWeather("Clear")				-- the only weather the game's scripts set; the scene keeps its own sky

	this.SLC = FindEntity("SaltLakeCity")
	this.Richmond = FindEntity("Richmond")
	this.USDD = { FindEntity("Bailey"), FindEntity("Coghlan"), FindEntity("Dale"), FindEntity("Monaghan") }
	this.US = { this.Richmond, this.USDD[1], this.USDD[2], this.SLC, this.USDD[3], this.USDD[4] }
	this.Nachi = FindEntity("Nachi")
	this.Maya = FindEntity("Maya")
	this.Heavy = { this.Nachi, this.Maya }
	this.Cruisers = { this.Nachi, this.Maya, FindEntity("Tama"), FindEntity("Abukuma") }
	this.Main = { this.Nachi, this.Maya, FindEntity("Tama"), FindEntity("Abukuma"), FindEntity("Wakaba"), FindEntity("Hatsushimo"), FindEntity("Ikazuchi") }
	this.Inazuma = FindEntity("Inazuma")
	this.Cargo = { FindEntity("AsakaMaru"), FindEntity("SakitoMaru") }
	this.IJN = {}
	for _, u in ipairs(this.Main) do table.insert(this.IJN, u) end
	table.insert(this.IJN, this.Inazuma)
	this.Attu = FindEntity("Attu")
	this.Paramushiro = FindEntity("Paramushiro")
	this.ConvoyRoute = FindEntity("ConvoyRoute")
	this.HosoRoute = FindEntity("HosoRoute")

	this.SlcHp = 100
	this.NachiHp = 100
	this.OpenRange = 9100		-- the Japanese heavy cruisers' guns reach 9.1 km in the game (Salt Lake City's 9.0 km)
	this.SightRange = 11500
	this.KeepMin = 7500		-- the long-range band the Japanese main body keeps from Salt Lake City
	this.KeepMax = 9000
	this.KeepMid = 8200
	this.TorpRange = 3000		-- Japanese destroyers use torpedoes only at ships that come this close
	this.NachiPause = 75		-- Nachi's main battery without power after her first hits
	this.DeadAt = 0.35		-- Salt Lake City dead in the water below this hull ...
	this.DeadFor = 90		-- ... for this long
	this.NachiBreak = 0.40		-- Hosogaya breaks off: Nachi below this hull
	this.MayaBreak = 0.35		-- or Maya below this
	this.AmmoT = 780		-- or after this much fighting (fuel and ammunition; bombers expected)
	this.ChargeRange = 5000		-- or two US destroyers this close to a heavy cruiser ...
	this.ChargeAfter = 420		-- ... after this much fighting
	this.MinFight = 240		-- Nachi or Maya hit hard counts only after this much fighting
	this.HeavyFloor = 0.25		-- until Hosogaya breaks off his heavy cruisers keep this much hull (history: neither was sunk)
	this.WinAfter = 120
	this.AnswerRange = 3000	-- breaking off, a Japanese ship answers only a US ship this close
	this.AttuRange = 2000
	this.TimeLimit = 1490

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "KmdrConvoy", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "KmdrSLC", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "KmdrNachi", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "KmdrDD", ["Text"] = NMT.sec2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {
			[1] = { ["ID"] = "KmdrCargo", ["Text"] = NMT.hid1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_HIDDEN_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_start", "dlg_sight", "dlg_open", "dlg_nachi", "dlg_torp", "dlg_dead", "dlg_power", "dlg_withdraw", "dlg_cargo"}) do
		this.Dialogues[k] = { ["sequence"] = { { ["message"] = NMT[k] } } }
	end

	SetThink(this, "luaKmdr_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaKmdrDialog(id)
	if Mission.Dialogues[id] and not Mission.Dialogues[id].printed then
		StartDialog(id, Mission.Dialogues[id])
		Mission.Dialogues[id].printed = true
	end
end

-- skill levels by difficulty, as the game's own missions (enemy: STUN / SPNORMAL / SPVETERAN, own: ELITE / SPVETERAN / SPNORMAL)
function luaKmdrSkills(this)
	this.Difficulty = GetDifficulty and GetDifficulty() or 1
	this.SkillLevel = ({ [0] = SKILL_STUN, [1] = SKILL_SPNORMAL, [2] = SKILL_SPVETERAN })[this.Difficulty] or SKILL_SPNORMAL
	this.SkillLevelOwn = ({ [0] = SKILL_ELITE, [1] = SKILL_SPVETERAN, [2] = SKILL_SPNORMAL })[this.Difficulty] or SKILL_SPVETERAN
	for _, u in ipairs(this.US) do if not u.Dead then pcall(SetSkillLevel, u, this.SkillLevelOwn) end end
	for _, u in ipairs(this.IJN) do if not u.Dead then pcall(SetSkillLevel, u, this.SkillLevel) end end
	-- the heavy cruisers' gunnery one step better (history: they straddled and hit Salt Lake City again and again)
	local better = ({ [0] = SKILL_SPNORMAL, [1] = SKILL_SPVETERAN, [2] = SKILL_ELITE })[this.Difficulty] or SKILL_SPVETERAN
	for _, h in ipairs(this.Heavy) do if not h.Dead then pcall(SetSkillLevel, h, better) end end
end

function luaKmdrSetup(this)
	luaKmdrSkills(this)
	for _, u in ipairs(this.US) do
		RepairEnable(u, true)
		TorpedoEnable(u, true)
	end
	for i, u in ipairs(this.Main) do
		RepairEnable(u, true)
		UnitHoldFire(u)
		TorpedoEnable(u, false)
		if i > 4 then JoinFormation(u, this.Main[4]) end		-- Wakaba, Hatsushimo, Ikazuchi follow Abukuma (Destroyer Squadron 1)
	end
	this.Leader = this.Nachi
	for _, u in ipairs(this.Cargo) do RepairEnable(u, true); UnitHoldFire(u) end
	RepairEnable(this.Inazuma, true)
	UnitHoldFire(this.Inazuma)
	TorpedoEnable(this.Inazuma, false)
	JoinFormation(this.Cargo[2], this.Cargo[1])
	JoinFormation(this.Inazuma, this.Cargo[1])
	NavigatorMoveOnPath(this.Cargo[1], this.ConvoyRoute, PATH_FM_SIMPLE, PATH_SM_BEGIN)
	this.NachiHp0 = GetHpPercentage(this.Nachi)
	for _, h in ipairs(this.Heavy) do pcall(SetInvincible, h, this.HeavyFloor) end
	this.IJNHp = {}
	for i, u in ipairs(this.IJN) do this.IJNHp[i] = GetHpPercentage(u) end
	SetSelectedUnit(this.Richmond)
	luaObj_Add("primary", 1)
	for _, c in ipairs(this.Cargo) do luaObj_AddUnit("primary", 1, c) end
	luaObj_Add("primary", 2, this.SLC, true)
	luaObj_Add("secondary", 1, this.Nachi)
	luaObj_Add("secondary", 2)
	luaDelay(luaKmdrFadeIn, 1.5)
	luaDelay(luaKmdrStartDialog, 4)
	print("NEWMIS WW2KMDR start")
end

function luaKmdrFadeIn() Blackout(false, "", 1.5) end
function luaKmdrStartDialog() luaKmdrDialog("dlg_start") end

function luaKmdrNearest(u, set)
	local best, bd = nil, nil
	for _, v in ipairs(set) do
		if not v.Dead then
			local d = luaGetDistance(u, v)
			if not bd or d < bd then best, bd = v, d end
		end
	end
	return best, bd
end

function luaKmdrHp(u)
	if u.Dead then return 0 end
	return GetHpPercentage(u)
end

-- the ship the Japanese aim at: Salt Lake City (history), else Richmond, else the nearest US ship
function luaKmdrTarget(this, from)
	if not this.SLC.Dead then return this.SLC end
	if not this.Richmond.Dead then return this.Richmond end
	return (luaKmdrNearest(from, this.US))
end

-- a point at distance r from target t, in the direction of ship u rotated by a degrees; each ship keeps the side it chose first (the one
-- nearer the map centre) and changes it only when the point would leave the map
function luaKmdrBandPoint(t, u, a, r)
	local pt, pu = GetPosition(t), GetPosition(u)
	local dx, dz = pu.x - pt.x, pu.z - pt.z
	local d = math.sqrt(dx * dx + dz * dz)
	if d < 1 then dx, dz, d = 0, 1, 1 end
	dx, dz = dx / d, dz / d
	local function at(sg)
		local rad = math.rad(a * sg)
		local c, sn = math.cos(rad), math.sin(rad)
		return pt.x + (dx * c - dz * sn) * r, pt.z + (dx * sn + dz * c) * r
	end
	local x1, z1 = at(1)
	local x2, z2 = at(-1)
	local n1, n2 = math.max(math.abs(x1), math.abs(z1)), math.max(math.abs(x2), math.abs(z2))
	if not u.Side then u.Side = (n1 <= n2) and 1 or -1 end
	if u.Side == 1 and n1 > 17000 and n2 < n1 then u.Side = -1 elseif u.Side == -1 and n2 > 17000 and n1 < n2 then u.Side = 1 end
	local x, z = x1, z1
	if u.Side == -1 then x, z = x2, z2 end
	local p = GetPosition(t)
	p.x = math.max(-18500, math.min(18500, x))
	p.z = math.max(-18500, math.min(18500, z))
	return p
end

-- the ship the status lines follow: Nachi, else Maya, else the first ship afloat
function luaKmdrLeader(this)
	if this.Leader and not this.Leader.Dead then return this.Leader end
	local l = nil
	for _, u in ipairs(this.Main) do if not u.Dead then l = u; break end end
	this.Leader = l
	if l then print(string.format("NEWMIS WW2KMDR new leader %s", tostring(l.Name))) end
	return l
end

-- Hosogaya's main body: hold fire until in range, then a long-range gun duel on Salt Lake City; torpedoes only at close range
function luaKmdrFifth(this, t)
	local l = luaKmdrLeader(this)
	if not l then return end
	local tg = luaKmdrTarget(this, l)
	if not tg then return end
	local _, dmin = nil, nil
	for _, j in ipairs(this.IJN) do
		if not j.Dead then
			local _, d = luaKmdrNearest(j, this.US)
			if d and (not dmin or d < dmin) then dmin = d end
		end
	end
	if not this.Sighted and dmin and dmin < this.SightRange then
		this.Sighted = true
		luaKmdrDialog("dlg_sight")
	end
	local hit = false
	for i, u in ipairs(this.IJN) do if not u.Dead and GetHpPercentage(u) < this.IJNHp[i] - 0.001 then hit = true end end
	if not this.Fight and ((dmin and dmin < this.OpenRange) or hit) then
		this.Fight = true
		this.FightT = t
		for _, u in ipairs(this.Main) do if not u.Dead and not (u == this.Nachi and this.NachiPaused) then UnitFreeFire(u) end end
		if not this.Inazuma.Dead then UnitFreeFire(this.Inazuma) end
		for _, h in ipairs(this.Heavy) do if not h.Dead and not (h == this.Nachi and this.NachiPaused) then SetFireTarget(h, tg) end end
		luaKmdrDialog("dlg_open")
		Music_Control_SetLevel(MUSIC_ACTION)
		print(string.format("NEWMIS WW2KMDR fight t %.0f d %.0f %s", t, dmin or -1, hit and "hit" or "range"))
	end
	if this.Withdrawn then
		-- breaking off: no more torpedoes; each ship answers only a US ship that follows within AnswerRange
		if t >= (this.NextWd or 0) then
			this.NextWd = t + 15
			for _, u in ipairs(this.IJN) do
				if not u.Dead then
					local _, du = luaKmdrNearest(u, this.US)
					TorpedoEnable(u, false)
					if du and du < this.AnswerRange then UnitFreeFire(u) else UnitHoldFire(u) end
				end
			end
		end
		return
	end
	if t < (this.NextMove or 0) then return end
	this.NextMove = t + 30
	-- the band, for each cruiser on its own (formations turn too slowly, flights R4-R6): closer than KeepMin -> open the range, beyond
	-- KeepMax -> close to KeepMid, else broadside on (a circle round her); the light cruisers a little further out; the destroyers follow Abukuma
	for i, c in ipairs(this.Cruisers) do
		if not c.Dead then
			local ct = luaKmdrTarget(this, c)
			local off = (i - 1) * 400
			local d = luaGetDistance(c, ct)
			local p
			if d < this.KeepMin + off then p = luaKmdrBandPoint(ct, c, 35, this.KeepMax + off + 1500)
			elseif d > this.KeepMax + off then p = luaKmdrBandPoint(ct, c, 25, this.KeepMid + off)
			else p = luaKmdrBandPoint(ct, c, 75, this.KeepMid + off) end
			NavigatorMoveToPos(c, p)
			if c == l and t >= (this.NextMoveLog or 0) then
				this.NextMoveLog = t + 60
				local pl, ps = GetPosition(c), GetPosition(ct)
				print(string.format("NEWMIS WW2KMDR move t %.0f lead %.0f %.0f tgt %.0f %.0f to %.0f %.0f d %.0f", t, pl.x, pl.z, ps.x, ps.z, p.x, p.z, d))
			end
		end
	end
	if this.Fight then
		for _, h in ipairs(this.Heavy) do
			if not h.Dead and not (h == this.Nachi and this.NachiPaused) then SetFireTarget(h, tg) end
		end
	end
	-- Type 93 torpedoes only for a destroyer with a US ship close by (history: the cruisers' long-range spreads all missed)
	for _, u in ipairs(this.IJN) do
		if not u.Dead and u ~= this.Nachi and u ~= this.Maya and u ~= this.Cruisers[3] and u ~= this.Cruisers[4] then
			local _, du = luaKmdrNearest(u, this.US)
			local on = du and du < this.TorpRange or false
			if on ~= u.TorpOn then
				u.TorpOn = on
				TorpedoEnable(u, on)
				if on then pcall(NavigatorForceTorpedo, u, true); luaKmdrDialog("dlg_torp"); print(string.format("NEWMIS WW2KMDR torpedoes %s t %.0f d %.0f", tostring(u.Name), t, du)) end
			end
		end
	end
end

-- Nachi's first hits (bridge, a turret, the torpedo mounts): her torpedoes are out for good, her main battery stops for a while
function luaKmdrNachi(this, t)
	local n = this.Nachi
	if n.Dead then return end
	if not this.NachiHit and GetHpPercentage(n) < this.NachiHp0 - 0.02 then
		this.NachiHit = true
		this.NachiTorpOut = true
		this.NachiPaused = true
		this.NachiPauseT = t
		TorpedoEnable(n, false)
		UnitHoldFire(n)
		luaKmdrDialog("dlg_nachi")
		print(string.format("NEWMIS WW2KMDR nachi hit t %.0f hp %.2f", t, GetHpPercentage(n)))
	end
	if this.NachiPaused and t - this.NachiPauseT >= this.NachiPause then
		this.NachiPaused = false
		UnitFreeFire(n)
		print(string.format("NEWMIS WW2KMDR nachi fires again t %.0f", t))
	end
end

-- Salt Lake City dead in the water (history: salt water in her fuel lines stopped her boilers shortly before noon)
function luaKmdrSLC(this, t)
	local s = this.SLC
	if s.Dead then return end
	if not this.SlcDead and GetHpPercentage(s) < this.DeadAt then
		this.SlcDead = true
		this.SlcDeadT = t
		SetShipMaxSpeed(s, 0.5)
		luaKmdrDialog("dlg_dead")
		print(string.format("NEWMIS WW2KMDR slc dead in the water t %.0f hp %.2f", t, GetHpPercentage(s)))
	end
	if this.SlcDead and not this.SlcPower and t - this.SlcDeadT >= this.DeadFor then
		this.SlcPower = true
		SetShipMaxSpeed(s, (s.Class and s.Class.MaxSpeed or 16) * 0.75)
		luaKmdrDialog("dlg_power")
		print(string.format("NEWMIS WW2KMDR slc under way t %.0f", t))
	end
end

-- Hosogaya breaks off: the reasons history gives (flagship hit, fuel and ammunition, the destroyers' charge), or nothing left to escort
function luaKmdrBreakOff(this, t)
	if this.Withdrawn then return end
	local why = nil
	local cargoLeft = 0
	for _, c in ipairs(this.Cargo) do if not c.Dead then cargoLeft = cargoLeft + 1 end end
	local long = this.Fight and t - this.FightT >= this.MinFight
	if long and luaKmdrHp(this.Nachi) < this.NachiBreak then why = "nachi"
	elseif long and luaKmdrHp(this.Maya) < this.MayaBreak then why = "maya"
	elseif cargoLeft == 0 then why = "convoy"
	elseif this.Fight and t - this.FightT >= this.AmmoT then why = "ammo"
	elseif this.Fight and t - this.FightT >= this.ChargeAfter then
		for _, h in ipairs(this.Heavy) do
			if not h.Dead then
				local n = 0
				for _, dd in ipairs(this.USDD) do if not dd.Dead and luaGetDistance(dd, h) < this.ChargeRange then n = n + 1 end end
				if n >= 2 then why = "charge" end
			end
		end
	end
	if not why then return end
	this.Withdrawn = true
	this.WithdrawT = t
	for _, u in ipairs(this.IJN) do if not u.Dead then UnitHoldFire(u); TorpedoEnable(u, false) end end
	for _, h in ipairs(this.Heavy) do if not h.Dead then pcall(SetInvincible, h, false) end end
	for _, u in ipairs(this.Main) do if not u.Dead then NavigatorMoveToPos(u, this.Paramushiro) end end
	for _, c in ipairs(this.Cargo) do if not c.Dead then NavigatorMoveToPos(c, this.Paramushiro) end end
	if not this.Inazuma.Dead and not this.Cargo[1].Dead then NavigatorMoveToPos(this.Inazuma, this.Paramushiro) end
	luaKmdrDialog("dlg_withdraw")
	print(string.format("NEWMIS WW2KMDR withdraw %s t %.0f nachi %.2f maya %.2f slc %.2f", why, t, luaKmdrHp(this.Nachi), luaKmdrHp(this.Maya), luaKmdrHp(this.SLC)))
end

function luaKmdrStatus(this, t)
	if t < (this.NextStatus or 0) then return end
	this.NextStatus = t + 60
	local l = this.Leader
	local d = -1
	if l and not l.Dead and not this.SLC.Dead then d = luaGetDistance(l, this.SLC) end
	local alive = 0
	for _, u in ipairs(this.US) do if not u.Dead then alive = alive + 1 end end
	local ij = 0
	for _, u in ipairs(this.IJN) do if not u.Dead then ij = ij + 1 end end
	print(string.format("NEWMIS WW2KMDR m t %.0f slc %.2f rich %.2f nachi %.2f maya %.2f us %d ijn %d d %.0f fight %s wd %s",
		t, luaKmdrHp(this.SLC), luaKmdrHp(this.Richmond), luaKmdrHp(this.Nachi), luaKmdrHp(this.Maya), alive, ij, d,
		tostring(this.Fight and true or false), tostring(this.Withdrawn and true or false)))
end

function luaKmdr_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		luaKmdrSetup(this)
		return
	end
	local t = GameTime() - this.T0
	luaKmdrNachi(this, t)
	luaKmdrFifth(this, t)
	luaKmdrSLC(this, t)
	luaKmdrBreakOff(this, t)
	luaKmdrStatus(this, t)

	this.SlcHp = math.floor(luaKmdrHp(this.SLC) * 100 + 0.5)
	this.NachiHp = math.floor(luaKmdrHp(this.Nachi) * 100 + 0.5)
	DisplayScores(1, 0, NMT.score1, NMT.score2)

	if this.SLC.Dead then
		luaKmdrEnd(this, false, "slc", NMT.fail_slc)
		return
	end
	for _, u in ipairs(this.US) do if u.Dead and not u.Counted then u.Counted = true; print(string.format("NEWMIS WW2KMDR us ship sunk %s t %.0f", tostring(u.Name), t)) end end
	if luaKmdrHp(this.Nachi) < 0.5 and luaObj_GetSuccess("secondary", 1) == nil then luaObj_Completed("secondary", 1) end
	for _, dd in ipairs(this.USDD) do
		if dd.Dead and luaObj_GetSuccess("secondary", 2) == nil then luaObj_Failed("secondary", 2) end
	end
	for _, c in ipairs(this.Cargo) do
		if c.Dead and not c.Counted then
			c.Counted = true
			luaKmdrDialog("dlg_cargo")
			luaObj_Add("hidden", 1)
			luaObj_Completed("hidden", 1)
			print(string.format("NEWMIS WW2KMDR transport sunk %s t %.0f", tostring(c.Name), t))
		end
		if not c.Dead and luaGetDistance(c, this.Attu) < this.AttuRange then
			luaKmdrEnd(this, false, "attu", NMT.fail_attu)
			return
		end
	end
	if this.Withdrawn and luaObj_GetSuccess("primary", 1) == nil then luaObj_Completed("primary", 1, true) end
	if this.Withdrawn and t - this.WithdrawT >= this.WinAfter then
		luaKmdrEnd(this, true, "withdraw", NMT.win)
		return
	end
	if t >= this.TimeLimit then
		luaKmdrEnd(this, false, "time", NMT.fail_time)
	end
end

function luaKmdrEnd(this, won, why, text)
	this.EndMission = true
	local unit = this.Richmond
	if unit.Dead then for _, u in ipairs(this.US) do if not u.Dead then unit = u; break end end end
	HideScoreDisplay(1, 0)
	if won then
		luaObj_Completed("primary", 1, true)
		luaObj_Completed("primary", 2)
		if luaObj_GetSuccess("secondary", 1) == nil then luaObj_Failed("secondary", 1) end
		if luaObj_GetSuccess("secondary", 2) == nil then luaObj_Completed("secondary", 2) end
		print(string.format("NEWMIS WW2KMDR won %s t=%d", why, GameTime()))
		luaMissionCompletedNew(unit, text)
	else
		luaObj_FailedAll(true)
		print(string.format("NEWMIS WW2KMDR lost %s t=%d", why, GameTime()))
		luaMissionFailedNew(unit, text)
	end
end
