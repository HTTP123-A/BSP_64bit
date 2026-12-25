"""IJN24 Defence of Guadalcanal (Japan): the B-17s of the last film (12 s, then the mission is complete)."""
WHAT = 'the B-17s of the last film fly at 2250 m (4500 on the altimeter) instead of 1300'
HISTORY = 'The first B-17 raids on Guadalcanal came at 4270 m on 31 July 1942 (AAF in WW II WW-3).'
SCENE = {'universe/scenes/missions/ijn/ijn_24_def_gaud.scn': [('B17_%d' % i, 1300, 2250) for i in range(1, 6)]}
LUA = {'scripts/missions/ijn/ijn_24_def_gaud.lua': [('''
		PilotSetTarget(unit, Mission.HQs[1])
''', '''
		PilotSetTarget(unit, Mission.HQs[1])
		SquadronSetTravelAlt(unit, 2250, true)		-- altmis: or they sink to the level bombers' 1300 m in the shot
		SquadronSetAttackAlt(unit, 2250, true)
''')]}
HEIGHT = {2250: 'FlyingFortress'}
THREED = 'cruisers to their nav point, both on the water'
