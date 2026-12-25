"""PRCP08 Indochina (US): B-29s against the railway bridge, the player escorts them with P-38s, later attacks the train low down."""
_UP = 1900
_B29 = {'03': 900, '01': 780, '02': 920, '04': 770, '05': 920, '06': 810, '07': 1000, '08': 950, '09': 770, '10': 951}
_ZERO = {'East': (600, 600, 600, 650, 700, 600), 'West': (700,) * 6}
WHAT = ('the ten B-29 squadrons, the P-38s with them and the Zeros that meet them fly 1900 m higher (B-29 at 2670-2900 m, 5300-5800 on the altimeter); the B-29s and B-17s that '
        'pass in the background at 2750 and 2250 m. The bridge film, the Corsairs, the train part and its Raidens stay low')
HISTORY = 'B-29s of XX Bomber Command bombed Bangkok, Rangoon and bridges in Burma and Indochina by day in 1944-45 from about 5500-7000 m (AAF in WW II vol. V ch. 4-5).'
SCENE = {'universe/scenes/missions/COTP-USN/usn_12_indochina.scn':
         [('B-29 Superfortress ' + k, y, y + _UP) for k, y in _B29.items()] + [('P38 Lightning 01', 850, 850 + _UP)] +
         [('Zero%sTemplate %02d' % (k, i + 1), y, y + _UP) for k, ys in _ZERO.items() for i, y in enumerate(ys)] +
         [('NavB17Spawn1', 150, 2250), ('NavB17Spawn2', 150, 2250), ('NavB17Spawn3', 450, 2250)]}
_ORDER = '''			SquadronSetTravelAlt(generatedZero, %d)%s
			SquadronSetAttackAlt(generatedZero, %d)'''
_EAST, _WEST = '			local generatedZero = GenerateObject(Mission.ZeroTemplates%s[i].Name)' % 'East', '			local generatedZero = GenerateObject(Mission.ZeroTemplates%s[i].Name)' % 'West'
_LOG = '''
-- RELEASE_LOGOFF  			luaLog("west zero general")
-- RELEASE_LOGOFF  			luaLog(generatedZero)'''
_AIM = '\n			PilotSetTarget(generatedZero, Mission.Bombers[luaRnd(1,3)])\n'
LUA = {'scripts/missions/COTP-USN/usn_12_indochina.lua': [
    ('spawnpos.y = 1100', '				spawnpos.y = 2750		-- altmis: B-29s in the background'),
    ('''SquadronSetTravelAlt(spawnedB29,1100)
		SquadronSetAttackAlt(spawnedB29,1100)
		SquadronSetReleaseAlt(spawnedB29,1100)''', '''		SquadronSetTravelAlt(spawnedB29,2750)
		SquadronSetAttackAlt(spawnedB29,2750)
		SquadronSetReleaseAlt(spawnedB29,2750)'''),
    ('PutTo(spawnedB29, {["x"]=b17pos.x,["y"]=600,["z"]=b17pos.z})', '		PutTo(spawnedB29, {["x"]=b17pos.x,["y"]=2250,["z"]=b17pos.z})'),
    ('''SquadronSetTravelAlt(operettb17,800)
	SquadronSetAttackAlt(operettb17,800)
	SquadronSetReleaseAlt(operettb17,800)''', '''	SquadronSetTravelAlt(operettb17,2250)		-- altmis: the nav points NavB17Spawn of the scene are at this height
	SquadronSetAttackAlt(operettb17,2250)
	SquadronSetReleaseAlt(operettb17,2250)'''),
    (_EAST + _AIM + _ORDER % (700, '', 700), _EAST + _AIM + _ORDER % (2600, '		-- altmis: 70 m below the lowest B-29s, as before', 2600)),
    (_WEST + _LOG + _AIM + _ORDER % (700, '', 700), _WEST + _LOG + _AIM + _ORDER % (2600, '', 2600))]}
HEIGHT = {2750: 'Superfortress', 2250: 'FlyingFortress', 2600: 'Zero', 2500: 'Zero', 2550: 'Zero'}
HEIGHT.update({y + _UP: 'Superfortress' for y in _B29.values()})
