"""IJN02 Force Z (Japan): three squadrons of G3Ms with bombs and their Oscars; the G4Ms with torpedoes stay at 15 m."""
WHAT = 'the G3Ms with bombs and the Oscars with them fly at 1750 m (3500 on the altimeter) and bomb from there; before they started at 1500 and bombed from 1300'
HISTORY = ('10 December 1941: the level bombers of the Mihoro and Genzan groups had orders for 2500 m, the ships reported them at 3050-3660 m; torpedoes from 45-60 m '
           '(Admiralty Battle Summary no. 14).')
SCENE = {'universe/scenes/missions/ijn/ijn_2_force.scn': [('Nell1', 1500, 1750), ('Nell2', 1500, 1750), ('Nell3', 1500, 1750), ('Oscar1', 1500, 1750)]}
LUA = {'scripts/missions/ijn/ijn_2_force.lua': [('''
	Mission.BettyTable = {}
''', '''
	for i = 1, 3 do		-- altmis: the bombers with bombs
		SquadronSetTravelAlt(FindEntity("Nell" .. i), 1750, true)
		SquadronSetAttackAlt(FindEntity("Nell" .. i), 1750, true)
	end

	Mission.BettyTable = {}
''')]}
HEIGHT = {1750: 'Nell'}
