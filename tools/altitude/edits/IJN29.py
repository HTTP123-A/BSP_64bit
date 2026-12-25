"""IJN29 Hawaii (Japan): two waves of four B-29 squadrons against the player's carriers."""
WHAT = 'the B-29s come at 2750 m (5500 on the altimeter) instead of 1200 and start 15500 m from the carriers instead of 9200, so that fighters have 6 minutes to climb'
HISTORY = ('B-29s by day flew at 6000-9000 m, from March 1945 on at 3700-6250 m (AAF in WW II vol. V ch. 18-20). Japanese radar picket and carrier radar saw such formations at 100-150 km; '
           'the mission shows them to the player from the first second (SetForcedReconLevel).')
LUA = {'scripts/missions/ijn/ijn_29_hawaii.lua': [('''
	PlaneSpawn.y = 1200
	PlaneSpawn.z = PlaneSpawn.z + 9200
''', '''
	PlaneSpawn.y = 2750		-- altmis: 1550 m higher, 6300 m farther: 6 minutes for the fighters to climb
	PlaneSpawn.z = PlaneSpawn.z + 15500
'''), ('''
		PilotSetTarget(unit, trg)
		NavigatorAttackMove(unit, trg)
		table.insert(Mission.InitPlanes, unit)
''', '''
		PilotSetTarget(unit, trg)
		NavigatorAttackMove(unit, trg)
		SquadronSetTravelAlt(unit, 2750, true)
		SquadronSetAttackAlt(unit, 2750, true)
		table.insert(Mission.InitPlanes, unit)
''')]}
HEIGHT = {2750: 'Superfortress'}
OTHER = {15500: 'metres from the first carrier'}
ARRIVE = [('a fighter from the deck', 15500, 41, 0, 2750, 10, 'flown: from 12000 m the fighters came only after the first bombs, before the layer they shot down all eight squadrons with their bombs')]
