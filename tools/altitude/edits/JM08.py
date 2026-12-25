"""JM08 Defence of Guadalcanal (Japan): first air raid, four squadrons of B-17s against the headquarters."""
WHAT = 'the B-17s come at 2250 m (4500 on the altimeter) instead of 1000; the way of 12 km (5 minutes) stays. B-25s, dive bombers (500 m) and C-47s (1000 m) stay'
HISTORY = 'B-17s over Guadalcanal and the Solomons in 1942 bombed from 3000-4900 m (first raid 4270 m, AAF in WW II WW-3); B-25s there attacked from 45-1830 m (AAF in WW II vol. IV ch. 4-5).'
_WAVE = '''
	--local spawncoord = {["x"] = 0, ["y"] = 500, ["z"] = 2000}
	local spawncoord = {["x"] = 7500, ["y"] = 1000, ["z"] = 7500}
	local coordtbl = {}
	--local coordtbl = {}
	SpawnNew({
		["party"] = PARTY_ALLIED,
		["groupMembers"] = wavetbl,
		["area"] = {
			["refPos"] = spawncoord,
			["angleRange"] = {luaJM8RAD(0), luaJM8RAD(180)},
			["lookAt"] = GetPosition(Mission.CommandBuilding),
		},
		["excludeRadiusOverride"] = {
			["ownHorizontal"] = 50,
			["enemyHorizontal"] = 200,
			["ownVertical"] = 75,
			["enemyVertical"] = 150,
			["formationHorizontal"] = 100,
		},
		["callback"] = "luaBomberWaveSpawned",
'''        # the C-47 wave has the same line for its start: the anchor goes on to the callback
LUA = {'scripts/missions/COTP-IJN/PRCPIJN/prcpjm08.lua': [(_WAVE, _WAVE.replace('["y"] = 1000, ["z"] = 7500}', '["y"] = 2250, ["z"] = 7500}		-- altmis: B-17s 1250 m higher')), ('''
			table.insert(Mission.B17, unit)
			SquadronSetTravelAlt(unit, 1000)
			SquadronSetAttackAlt(unit, 1000)
''', '''
			table.insert(Mission.B17, unit)
			SquadronSetTravelAlt(unit, 2250, true)		-- altmis
			SquadronSetAttackAlt(unit, 2250, true)
''')]}
HEIGHT = {2250: 'FlyingFortress'}
ARRIVE = [('a fighter called up at 150 m', 12300, 41, 150, 2250, 10, 'flown: from (7500, 7500) to the headquarters near (500, -2700)')]
