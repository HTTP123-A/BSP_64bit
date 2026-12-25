"""USN05 Battle of Midway (US): the B-17s of the film before the Akagi phase. They only fly by for 12 s and are taken out after it."""
WHAT = 'the B-17s of the film fly at 2250 m (4500 on the altimeter) instead of 1200'
HISTORY = 'B-17s of Midway bombed the Japanese fleet from 1100-7600 m on 3-6 June 1942, mostly 6000 m and more (hyperwar, AAF in WW II vol. I ch. 12).'
SCENE = {'universe/scenes/missions/usn/usn_5_midway.scn': [('MovieB17', 1200, 2250), ('B17GoTo', 1200, 2250)]}
LUA = {'scripts/missions/usn/usn_5_midway.lua': [('''
	NavigatorMoveToRange(Mission.MovieB17, FindEntity("B17GoTo"))
''', '''
	NavigatorMoveToRange(Mission.MovieB17, FindEntity("B17GoTo"))
	SquadronSetTravelAlt(Mission.MovieB17, 2250, true)		-- altmis: without an order it sinks to the level bombers' 1300 m in the shot
''')]}
HEIGHT = {2250: 'FlyingFortress'}
