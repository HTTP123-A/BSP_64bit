--SceneFile="universe\Scenes\missions\newmis\ww2_denmark_strait.scn"
-- B20.11 NEWMIS2 (newmis layer, tools/newmis): Battle of the Denmark Strait, 24 May 1941, German side (japanese party, as Graf Spee).
-- Bismarck and Prinz Eugen (player) break out into the Atlantic; Hood and Prince of Wales close from the south-east, the cruisers Norfolk
-- and Suffolk shadow astern and keep out of range. History: Hood opened fire at 05:52 on Prinz Eugen, taking her for Bismarck; at 06:00
-- a 15-inch shell from Bismarck's fifth salvo reached Hood's after magazines and she blew up (three survivors); Prince of Wales, with her
-- new turrets jamming, turned away under smoke at 06:13. Bismarck took three hits; one let sea water into her fuel.
-- Here: Hood's thin deck armour - once she has taken some damage, every 20 s a hit may reach a magazine (30 %; certain below 60 % hull).
-- Prince of Wales breaks off when badly hurt or 5 minutes after Hood is gone. The shadowing cruisers only answer fire.
-- Every visible text is in NMT (the layer translates exactly these strings, tools/newmis/loc.tsv).

NMT = {
	obj1 = "Sink HMS Hood within 30 minutes",
	obj2 = "Bismarck must survive",
	sec1 = "Sink or drive off HMS Prince of Wales",
	sec2 = "Keep Bismarck's hull at 80% or more",
	score1 = "Bismarck hull: #Mission.BisHp#%",
	score2 = "HMS Hood hull: #Mission.HoodHp#%",
	dlg_start = "Smoke on the port beam, closing fast: two heavy ships. Lutjens to the squadron: hold your course, fire when they are in range.",
	dlg_open = "The enemy has opened fire! They are aiming at Prinz Eugen. It is the Hood!",
	dlg_hood = "Hood has blown up! A huge explosion amidships, she is breaking in two!",
	dlg_pow = "Prince of Wales is turning away under smoke!",
	dlg_shadow = "The two cruisers astern are still shadowing us.",
	win = "Hood is sunk and Prince of Wales has broken off. The way into the Atlantic is open.",
	win_pow = "Hood and Prince of Wales are both sunk: a total victory in the Denmark Strait!",
	fail_bismarck = "Bismarck has been sunk!",
	fail_time = "The battle has dragged on: the Home Fleet's battleships will soon arrive. The breakout has failed.",
}

function luaPrecacheUnits()
end

function luaStageInit()
	CreateScript("luaDStraitInit")
end

function luaDStraitInit(this)
	Mission = this
	if luaSmartBoot then pcall(luaSmartBoot) end	-- [SMART] smoke screens (ultra mod)
	this.Name = "DenmarkStrait"
	AddLockitPathToSelection("missionglobals")
	LoadSelectedPaths()
	this.Party = SetParty(this, PARTY_JAPANESE)
	SetDayTime(6)					-- Hood opened fire at 05:52
	SetWeather("Clear")

	this.Bismarck = FindEntity("Bismarck")
	this.Eugen = FindEntity("PrinzEugen")
	this.KM = { this.Bismarck, this.Eugen }
	this.Hood = FindEntity("Hood")
	this.PoW = FindEntity("PrinceOfWales")
	this.Shadows = { FindEntity("Norfolk"), FindEntity("Suffolk") }
	this.Heavy = { this.Hood, this.PoW }
	this.Withdraw = FindEntity("Withdraw")
	this.BisHp = 100
	this.HoodHp = 100
	this.OpenRange = 8500		-- history 26 km x 0.31; Hood's guns reach 8.2 km in the game
	this.TimeLimit = 30 * 60

	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = {
		["primary"] = {
			[1] = { ["ID"] = "DSHood", ["Text"] = NMT.obj1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 2000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "DSBismarck", ["Text"] = NMT.obj2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1000 * OBJ_PRIMARY_MULTIPLIER, ["ScoreFailed"] = 0 },
		},
		["secondary"] = {
			[1] = { ["ID"] = "DSPoW", ["Text"] = NMT.sec1, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
			[2] = { ["ID"] = "DSHull", ["Text"] = NMT.sec2, ["Active"] = false, ["Success"] = nil, ["Target"] = {}, ["ScoreCompleted"] = 1500, ["ScoreFailed"] = 0 },
		},
		["hidden"] = {},
	}
	Scoring_SetFinalScoringFunctionName("luaObj_DoScoring")

	this.Dialogues = {}
	for _, k in ipairs({"dlg_start", "dlg_open", "dlg_hood", "dlg_pow", "dlg_shadow"}) do
		this.Dialogues[k] = { ["sequence"] = { { ["message"] = NMT[k] } } }
	end

	SetThink(this, "luaDStrait_think")
	Blackout(true, "", true)
	Music_Control_SetLevel(MUSIC_TENSION)
	luaCheckMusicSetMinLevel(MUSIC_TENSION)
end

function luaDStraitDialog(id)
	if Mission.Dialogues[id] and not Mission.Dialogues[id].printed then
		StartDialog(id, Mission.Dialogues[id])
		Mission.Dialogues[id].printed = true
	end
end

function luaDStraitSetup(this)
	for _, u in ipairs(this.KM) do
		RepairEnable(u, true)
		TorpedoEnable(u, true)
		UnitFreeAttack(u)
	end
	JoinFormation(this.Bismarck, this.Eugen)
	NavigatorMoveToPos(this.Eugen, FindEntity("Atlantic"))
	for _, u in ipairs(this.Heavy) do
		RepairEnable(u, true)
		UnitHoldFire(u)
		TorpedoEnable(u, false)
	end
	NavigatorAttackMove(this.Hood, this.Bismarck, {})
	JoinFormation(this.PoW, this.Hood)
	this.ShadowHp = {}
	for i, u in ipairs(this.Shadows) do
		RepairEnable(u, true)
		UnitHoldFire(u)
		TorpedoEnable(u, false)
		this.ShadowHp[i] = GetHpPercentage(u)
	end
	SetSelectedUnit(this.Bismarck)
	luaObj_Add("primary", 1, this.Hood)
	luaObj_Add("primary", 2, this.Bismarck, true)
	luaObj_Add("secondary", 1, this.PoW)
	luaObj_Add("secondary", 2)
	luaDelay(luaDStraitFadeIn, 1.5)
	luaDelay(luaDStraitStartDialog, 4)
	print("NEWMIS WW2DMST start")
end

function luaDStraitFadeIn() Blackout(false, "", 1.5) end
function luaDStraitStartDialog() luaDStraitDialog("dlg_start") end

function luaDStraitNearestKM(u)
	local best, bd = nil, nil
	for _, k in ipairs(Mission.KM) do
		if not k.Dead then
			local d = luaGetDistance(u, k)
			if not bd or d < bd then best, bd = k, d end
		end
	end
	return best, bd
end

-- the shadowing cruisers keep about 12 km astern of Bismarck; they shoot only once hit
function luaDStraitShadow(this, t)
	if t < (this.NextShadow or 0) then return end
	this.NextShadow = t + 30
	for i, u in ipairs(this.Shadows) do
		if not u.Dead then
			local k, d = luaDStraitNearestKM(u)
			if GetHpPercentage(u) < this.ShadowHp[i] - 0.001 and not u.Answer then
				u.Answer = true
				UnitFreeFire(u)
			end
			if k then
				if d < 11500 then NavigatorMoveToPos(u, this.Withdraw) elseif d > 14000 then NavigatorAttackMove(u, k, {}) end
			end
		end
	end
	if t > 600 then luaDStraitDialog("dlg_shadow") end
end

function luaDStraitHood(this, t)
	local h = this.Hood
	if this.HoodGone or h.Dead then return end
	local _, d = luaDStraitNearestKM(h)
	if not this.Open and (d and d < this.OpenRange or GetHpPercentage(h) < 0.999) then
		this.Open = true
		this.OpenT = t
		for _, u in ipairs(this.Heavy) do if not u.Dead then UnitFreeFire(u) end end
		if not this.Eugen.Dead then SetFireTarget(h, this.Eugen) end			-- Hood's mistake: she took Prinz Eugen for Bismarck
		if not this.Bismarck.Dead then SetFireTarget(this.PoW, this.Bismarck) end
		luaDStraitDialog("dlg_open")
		Music_Control_SetLevel(MUSIC_ACTION)
		print(string.format("NEWMIS WW2DMST open t %.0f d %.0f", t, d or -1))
	end
	if this.Open and not this.Shifted and t - this.OpenT >= 180 and not this.Bismarck.Dead then
		this.Shifted = true
		SetFireTarget(h, this.Bismarck)
		UnitFreeAttack(h)
	end
	local hp = GetHpPercentage(h)
	if this.Open and t >= (this.NextMag or 0) and hp < 0.85 then
		this.NextMag = t + 20
		local rnd = random(0, 1000) / 1000		-- the game's global random(): whole numbers, random() alone gives 0..32767 (the math table has no random here: flight R2, 5 Lua errors)
		if hp < 0.6 or rnd < 0.3 then
			this.HoodGone = true
			this.HoodT = t
			pcall(ExplodeToParts, h)
			pcall(BreakShip, h)
			pcall(Kill, h, true)
			luaDStraitDialog("dlg_hood")
			print(string.format("NEWMIS WW2DMST hood blew up t %.0f hp %.2f", t, hp))
		end
	end
end

function luaDStraitPoW(this, t)
	local p = this.PoW
	if p.Dead or this.PoWGone then return end
	if not this.PoWOff and ((this.HoodGone and t - this.HoodT >= 300) or GetHpPercentage(p) < 0.55) then
		this.PoWOff = true
		this.PoWOffT = t
		if IsInFormation and IsInFormation(p) then LeaveFormation(p) end
		NavigatorMoveToPos(p, this.Withdraw)
		luaDStraitDialog("dlg_pow")
		print(string.format("NEWMIS WW2DMST pow turns away t %.0f hp %.2f", t, GetHpPercentage(p)))
	end
	if this.HoodGone and not this.PoWOff and t >= (this.NextPoW or 0) then
		this.NextPoW = t + 30
		if IsInFormation and IsInFormation(p) then LeaveFormation(p) end
		UnitFreeAttack(p)
		if not this.Bismarck.Dead then NavigatorAttackMove(p, this.Bismarck, {}) end
	end
	if this.PoWOff then
		local _, d = luaDStraitNearestKM(p)
		if t >= (this.NextRun or 0) then this.NextRun = t + 30; NavigatorMoveToPos(p, this.Withdraw) end
		if (d and d > 14000) or t - this.PoWOffT >= 360 then this.PoWGone = true; print(string.format("NEWMIS WW2DMST pow gone t %.0f", t)) end
	end
end

function luaDStrait_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if this.EndMission then return end
	if not this.Started then
		this.Started = true
		this.T0 = GameTime()
		luaDStraitSetup(this)
		return
	end
	local t = GameTime() - this.T0
	luaDStraitHood(this, t)
	luaDStraitPoW(this, t)
	luaDStraitShadow(this, t)

	if this.Bismarck.Dead then
		luaDStraitEnd(this, false, this.Bismarck, NMT.fail_bismarck)
		return
	end
	local bhp = GetHpPercentage(this.Bismarck)
	this.BisHp = math.floor(bhp * 100 + 0.5)
	this.HoodHp = (this.HoodGone or this.Hood.Dead) and 0 or math.floor(GetHpPercentage(this.Hood) * 100 + 0.5)
	DisplayScores(1, 0, NMT.score1, NMT.score2)
	if bhp < 0.8 and luaObj_GetSuccess("secondary", 2) == nil then luaObj_Failed("secondary", 2) end

	local hoodDown = this.HoodGone or this.Hood.Dead
	if hoodDown and luaObj_GetSuccess("primary", 1) == nil then luaObj_Completed("primary", 1, true) end
	local powDone = this.PoW.Dead or this.PoWGone
	if hoodDown and powDone then
		if luaObj_GetSuccess("secondary", 1) == nil then luaObj_Completed("secondary", 1) end
		luaDStraitEnd(this, true, this.Bismarck, this.PoW.Dead and NMT.win_pow or NMT.win)
		return
	end
	if t >= this.TimeLimit then
		if hoodDown then luaDStraitEnd(this, true, this.Bismarck, NMT.win) else luaDStraitEnd(this, false, this.Bismarck, NMT.fail_time) end
	end
end

function luaDStraitEnd(this, won, unit, text)
	this.EndMission = true
	HideScoreDisplay(1, 0)
	if won then
		luaObj_Completed("primary", 2)
		if luaObj_GetSuccess("secondary", 1) == nil then luaObj_Failed("secondary", 1) end
		if luaObj_GetSuccess("secondary", 2) == nil then luaObj_Completed("secondary", 2) end
		print("NEWMIS WW2DMST won")
		luaMissionCompletedNew(unit, text)
	else
		luaObj_FailedAll(true)
		print("NEWMIS WW2DMST lost")
		luaMissionFailedNew(unit, text)
	end
end
