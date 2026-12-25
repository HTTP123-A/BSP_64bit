"""CHG05 Tulagi (Japan): eight squadrons of B-17s against the player's airfield, which must not be lost."""
WHAT = ('the B-17s come at 2250 m (4500 on the altimeter) instead of 1200, from 9-10 km instead of 6.5-7.5 km, and the player has a patrol of five Zeros at 1650 m '
        'from the start (the squadron "A6M Zero" of the scene, which no line of the script used)')
HISTORY = ('B-17s from Espiritu Santo bombed Tulagi and Guadalcanal from 3000-4900 m (first raid 4270 m, AAF in WW II WW-3). A Zero needs about 4 minutes to that height, so the '
           'Japanese stood patrols and had warning from their posts on the islands: the patrol waits 600 m below the bombers, and the bombers come from farther away.')
SCENE = {'universe/scenes/missions/chg/chg_5_tulagi.scn': [('A6M Zero', 600, 1650)]}
LUA = {'scripts/missions/chg/chg_5_tulagi.lua': [
    ('luaDelaySet("TimeToSpawn", true, 31)', '''
			luaDelaySet("TimeToSpawn", true, 31)
			GenerateObject("A6M Zero")		-- altmis: a standing patrol, or no fighter is up there in time
'''),
    ('luaSquadronSupply(this.B17Tmpl, 2, luaPC2B17Spawned, "ammo", ST_ABSANGLE, Mission.Airfield, 6500, 7500, 1200, -150, -210)',
     '				luaSquadronSupply(this.B17Tmpl, 2, luaPC2B17Spawned, "ammo", ST_ABSANGLE, Mission.Airfield, 9000, 10000, 2250, -150, -210)		-- altmis: 1050 m higher, 2500 m farther: time for the Zeros to climb'),
    ('''
	table.insert(Mission.B17s, unit)
	Mission.B17sSpawned = Mission.B17sSpawned + 1
''', '''
	table.insert(Mission.B17s, unit)
	Mission.B17sSpawned = Mission.B17sSpawned + 1
	SquadronSetTravelAlt(unit, 2250, true)		-- altmis
	SquadronSetAttackAlt(unit, 2250, true)
''')]}
HEIGHT = {2250: 'FlyingFortress', 1650: 'Zero'}
OTHER = {9000: 'least distance to the airfield', 10000: 'greatest distance to the airfield'}
ARRIVE = [('a Zero from the airfield', 9000, 40, 0, 2250, 10, 'the bombers must not be over the field before the first fighter from the ground can reach them')]
