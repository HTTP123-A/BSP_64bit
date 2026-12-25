"""IJN23 Defence of Fiji (Japan): four squadrons of B-17s against the two airfields at the start."""
WHAT = 'the B-17s come at 2250 m (4500 on the altimeter) instead of 500; they start 16-21 km away instead of 11-16, 6.5 minutes instead of the 5.5 of the slow climb they had'
HISTORY = 'B-17s in the South Pacific bombed bases from 3000-4900 m (first raid on Guadalcanal 4270 m, AAF in WW II WW-3). The Corsairs with bombs stay at 500 m.'
SCENE = {'universe/scenes/missions/ijn/ijn_23_def_fiji.scn': [('B17_%d' % i, 500, 2250) for i in range(1, 5)]}
LUA = {'scripts/missions/ijn/ijn_23_def_fiji.lua': [('''
	PilotSetTarget(FindEntity("B17_4"), FindEntity("Airfield2"))
''', '''
	PilotSetTarget(FindEntity("B17_4"), FindEntity("Airfield2"))
	for i = 1, 4 do		-- altmis: 5 km farther back on their line, so that fighters have time to climb
		local b17 = FindEntity("B17_" .. i)
		local from = GetPosition(b17)
		PutTo(b17, {["x"] = from.x - 4500, ["y"] = 2250, ["z"] = from.z - 2500})
		SquadronSetTravelAlt(b17, 2250, true)
		SquadronSetAttackAlt(b17, 2250, true)
	end
''')]}
HEIGHT = {2250: 'FlyingFortress'}
OTHER = {4500: 'metres farther west', 2500: 'metres farther south'}
ARRIVE = [('a fighter from Airfield1', 16200, 41, 0, 2250, 10, 'flown: without the 5 km the bombs fell 60 s earlier than before the layer')]
