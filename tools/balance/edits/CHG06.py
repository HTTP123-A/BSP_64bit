"""CHG06 Force Z: the strike of the 22nd Air Flotilla in its real size (layer ijnwin)."""
WHAT = 'each airfield sends eight squadrons at once instead of four (five of eight with torpedoes), and the 26 torpedo Bettys of the Kanoya group are in the air at the start'
HISTORY = '''10.12.1941: about 85 aircraft of the Genzan, Mihoro (G3M Nell) and Kanoya (26 G4M Betty, all with torpedoes) groups, 34 with bombs and 50 with torpedoes,
all in the air since the morning (take-off 07:55-08:20), first attack 11:13, Genzan torpedoes about 11:40, Kanoya about 12:20; both ships sunk (Wikipedia, Sinking of Prince of Wales
and Repulse; the counts differ from 84 to 88 by source). The mission sent 24 aircraft at once, 12 with torpedoes, over 17 km at the slower speeds of the realism layer:
the hulls were repaired (12 % a minute) between two strikes. Now 48 from the fields and the 26 of the Kanoya group: 74, of them 56 with torpedoes. HMS Hermes and her
fighters were not there; the challenge has them on purpose and they stay, like the rest of the enemy. The start point and the split of the Kanoya group over the ships are for the game.'''
S = 'scripts/missions/chg/chg_6_forcez.lua'
LUA = {S: [
 ('''	SetAirBaseSlot(this.JapAirfields[1], 1, 166, 3, 1)
	SetAirBaseSlot(this.JapAirfields[1], 2, 166, 3, 1)
	SetAirBaseSlot(this.JapAirfields[1], 3, 167, 3, 2)
	SetAirBaseSlot(this.JapAirfields[1], 4, 167, 3, 2)
	SetAirBaseSlot(this.JapAirfields[2], 1, 166, 3, 1)
	SetAirBaseSlot(this.JapAirfields[2], 2, 166, 3, 1)
	SetAirBaseSlot(this.JapAirfields[2], 3, 167, 3, 2)
	SetAirBaseSlot(this.JapAirfields[2], 4, 167, 3, 2)
''', '''	local strike = {{167, 2}, {166, 2}, {166, 1}, {167, 2}, {166, 2}, {166, 1}, {167, 2}, {166, 1}}	-- ijnwin: the strike in its real size, 5 of 8 with torpedoes
	for i = 1, 2 do
		SetAirBaseSlotCount(this.JapAirfields[i], 8)
		for slot, load in ipairs(strike) do SetAirBaseSlot(this.JapAirfields[i], slot, load[1], 3, load[2]) end
	end
'''),
 ('''		Mission.FreeToGo = true
''', '''		Mission.FreeToGo = true
		luaForceKanoya()	-- ijnwin
'''),
 ('''function luaForceSelectAirfield()
''', '''function luaForceKanoya()	-- ijnwin: the Kanoya group (26 G4M, all with torpedoes) was in the air like the others; 7 squadrons go for Repulse, 2 for Prince of Wales
	for i = 0, 8 do
		SpawnNew({
			["party"] = PARTY_JAPANESE,
			["groupMembers"] = {
				{
					["Type"] = 167,
					["Name"] = "G4M Betty",
					["Crew"] = 1,
					["Race"] = JAPAN,
					["WingCount"] = i == 8 and 2 or 3,
					["Equipment"] = 2,
				},
			},
			["area"] = {
				["refPos"] = {["x"] = 1000 + 500 * math.mod(i, 3), ["y"] = 200, ["z"] = -9000 + 500 * math.floor(i / 3)},
				["angleRange"] = {DEG(-10), DEG(10)},
				["lookAt"] = GetPosition(FindEntity("Hermes")),
			},
			["callback"] = i < 7 and "luaForceKanoyaRepulse" or "luaForceKanoyaWales",
			["excludeRadiusOverride"] = {
				["ownHorizontal"] = 150,
				["enemyHorizontal"] = 150,
				["ownVertical"] = 50,
				["enemyVertical"] = 50,
				["formationHorizontal"] = 100,
			},
		})
	end
end

function luaForceKanoyaRepulse(unit)
	local ship = FindEntity("Repulse")
	if ship and not ship.Dead then PilotSetTarget(unit, ship) end
end

function luaForceKanoyaWales(unit)
	local ship = FindEntity("Prince of Wales")
	if ship and not ship.Dead then PilotSetTarget(unit, ship) end
end

function luaForceSelectAirfield()
'''),
]}
