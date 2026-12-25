"""CHG09 Coup de Grace: the patrol line of I-26, I-17 and I-25 before the damaged Enterprise (layer ijnwin)."""
WHAT = 'I-17 counts in the lose, ammunition, alarm and escort checks and gets the same torpedoes; the three boats lie 7.4 km north-east of Enterprise instead of 34-54 km off, beside the track of Denver; Enterprise does not mend her hull at sea and after the first torpedo hit makes 12 knots at most'
HISTORY = '''The battle itself is invented. Real: after the Eastern Solomons (24.8.1942, Enterprise hit by three bombs) I-15 and I-17 were ordered to chase the carrier
force; on 27.8. I-17 sighted ENTERPRISE retiring south, I-15 the task force 15 minutes later, no attack came of it; on 31.8. I-26 hit Saratoga from 3,830 yards with one of six
torpedoes; in September and October I-15, I-17, I-19 and I-26 lay in patrol lines near San Cristobal (combinedfleet.com, tabular records of I-15, I-17, I-26). I-25 was
off Oregon from 15.8. to 24.10.1942: its place here is the invention of the challenge and is kept. The map scaled x3 had put the boats 34-54 km away. Until 25.12 they lay
right on the track of the cruiser Denver (cl_path, 48 km to the harbour at 31 knots); since the helm follows a path as written she ran over them, and the carrier was gone.
Hull and speed: Enterprise, hit by three bombs on 24.8., had to go to Pearl Harbor for repairs from 10.9. to the middle of October (Wikipedia, USS Enterprise CV-6);
Saratoga, hit by one torpedo of I-26 on 31.8., lay dead in the water for a time and was towed by Minneapolis before she steamed again (combinedfleet.com I-26; Wikipedia,
USS Saratoga CV-3). In the game she mended from 35 % to 100 % hull in six minutes and ran from the boats at 30 knots with 25 %. The sources give no speed: 12 knots from the
first torpedo hit on is our figure (Saratoga: one torpedo). Shells of the deck guns do not slow her.'''
S = 'scripts/missions/chg/chg_9_coup.lua'
LUA = {S: [
 ('''			NavigatorEnable(this.Enterprise, true)
''', '''			NavigatorEnable(this.Enterprise, true)
			RepairEnable(this.Enterprise, false)	-- ijnwin: no dockyard at sea; fires and flooding are still fought
			AddListener("hit", "CDGTorpedoed", {["callback"] = "luaCDGTorpedoed", ["target"] = {this.Enterprise}, ["targetDevice"] = {}, ["attacker"] = {}, ["attackType"] = {"TORPEDO"}, ["attackerPlayerIndex"] = {}, ["damageCaused"] = {}, ["fireCaused"] = {}, ["leakCaused"] = {}})	-- ijnwin
'''),
 ('''function luaCheckSubDistance(this)
''', '''function luaCDGTorpedoed()	-- ijnwin: the first torpedo hit cripples her, as Saratoga by I-26: 12 knots at most (6.2 m/s)
	if not Mission.Crippled and not Mission.Enterprise.Dead then
		Mission.Crippled = true
		SetShipMaxSpeed(Mission.Enterprise, 6.2)
	end
end

function luaCheckSubDistance(this)
'''),
 ('''	this.PlayerUnit2 = FindEntity("I-25")
''', '''	this.PlayerUnit2 = FindEntity("I-25")
	this.PlayerUnits = {this.PlayerUnit1, this.PlayerUnit2, FindEntity("I-17")}	-- ijnwin: all three boats count
'''),
 ('''	SetCatapultStock(FindEntity("I-26"), 0)
	SetCatapultStock(FindEntity("I-25"), 0)
''', '''	for index, unit in pairs(this.PlayerUnits) do SetCatapultStock(unit, 0) end	-- ijnwin: I-17 too
'''),
 ('''		luaObj_Add("primary",1, {this.Enterprise,this.PlayerUnit1,this.PlayerUnit2})
''', '''		luaObj_Add("primary",1, {this.Enterprise,this.PlayerUnits[1],this.PlayerUnits[2],this.PlayerUnits[3]})	-- ijnwin: I-17 too
'''),
 ('''		ShipSetTorpedoStock(this.PlayerUnit1, 24)
		ShipSetTorpedoStock(this.PlayerUnit2, 24)
''', '''		for index, unit in pairs(this.PlayerUnits) do ShipSetTorpedoStock(unit, 24) end	-- ijnwin: I-17 too
'''),
 ('''	if not Mission.P1Dead and not Mission.Enterprise.Dead and not Mission.OnWay then
		if luaGetDistance(Mission.PlayerUnit1, Mission.Enterprise) < Mission.AlertDistance then
''', '''	local unit3 = this.PlayerUnits[3]	-- ijnwin: I-17 raises the alarm too
	if not unit3.Dead and not Mission.Enterprise.Dead and not Mission.OnWay then
		if luaGetDistance(unit3, Mission.Enterprise) < Mission.AlertDistance then
			NavigatorMoveOnPath(Mission.Enterprise, this.FleePath, PATH_FM_SIMPLE, PATH_SM_JOIN)
			Mission.OnWay = true
			Mission.EscortNeeded = true
		end
	end

	if not Mission.P1Dead and not Mission.Enterprise.Dead and not Mission.OnWay then
		if luaGetDistance(Mission.PlayerUnit1, Mission.Enterprise) < Mission.AlertDistance then
'''),
 ('''		if not this.PlayerUnit1.Dead and not this.Clark.Dead then
''', '''		local unit3 = this.PlayerUnits[3]	-- ijnwin: DeHaven answers I-17 too
		if not unit3.Dead and not this.Clark.Dead and luaGetDistance(unit3, this.Clark) < 2400 then
			Mission.ClarkIsActive = true
			NavigatorEnable(this.Clark, true)
		end

		if not this.PlayerUnit1.Dead and not this.Clark.Dead then
'''),
 ('''						if GetPrimaryTarget(unit) ~= Mission.PlayerUnit1 and GetPrimaryTarget(unit) ~= Mission.PlayerUnit2 then
''', '''						if GetPrimaryTarget(unit) ~= Mission.PlayerUnit1 and GetPrimaryTarget(unit) ~= Mission.PlayerUnit2 and GetPrimaryTarget(unit) ~= Mission.PlayerUnits[3] then	-- ijnwin: I-17 too
'''),
 ('''	if this.PlayerUnit1.Dead and this.PlayerUnit2.Dead and not this.GameOver then
''', '''	if table.getn(luaRemoveDeadsFromTable(this.PlayerUnits)) == 0 and not this.GameOver then	-- ijnwin: lost only with all three
'''),
 ('''	if not Mission.P1Dead and not Mission.P2Dead then
		if this.PlayerUnit1.TorpedoStock == 0 and this.PlayerUnit2.TorpedoStock == 0 and not this.Low_Ammo then
			this.Low_Ammo = true
			if not this.Enterprise.Dead then
				luaDelay(luaCDGMissionFail_LowAmmo, 80)
			end
		end
	end
''', '''	local living, empty = luaRemoveDeadsFromTable(this.PlayerUnits), true	-- ijnwin: low only when every living boat is empty
	for index, unit in pairs(living) do
		if GetProperty(unit, "TorpedoStock") ~= 0 then empty = false end
	end
	if empty and table.getn(living) > 0 and not this.Low_Ammo then
		this.Low_Ammo = true
		if not this.Enterprise.Dead then
			luaDelay(luaCDGMissionFail_LowAmmo, 80)
		end
	end
'''),
]}
SCENE = {'universe/scenes/missions/chg/chg_9_coup.scn': [
 ('move', 'I-26', 8500, -39400, 188.2, 'north-east of Enterprise, 7.4 km, 2.5 km beside the track of Denver'),
 ('move', 'I-17', 9700, -39700, 197.8, 'north-east of Enterprise, 7.4 km'),
 ('move', 'I-25', 10900, -40200, 207.9, 'north-east of Enterprise, 7.4 km'),
]}
