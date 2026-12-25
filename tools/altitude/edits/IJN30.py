"""IJN30 Finale (Japan): six B-29 squadrons against the player's two airfields."""
WHAT = 'the B-29s come at 2750 m (5500 on the altimeter) instead of 1200 and start 16 km from the airfields instead of 11'
HISTORY = 'B-29s by day flew at 6000-9000 m, from March 1945 on at 3700-6250 m (AAF in WW II vol. V ch. 18-20); land radar gave the defence far more than 5 minutes.'
LUA = {'scripts/missions/ijn/ijn_30_finale.lua': [
    ('Mission.LookAt = {["x"] = 0000, ["y"] = 1200, ["z"] = 8000}', '	Mission.LookAt = {["x"] = 0000, ["y"] = 2750, ["z"] = 8000}		-- altmis: B-29s 1550 m higher'),
    ('Mission.RSpawn = {["x"] = 5500, ["y"] = 1200, ["z"] = -4000}', '	Mission.RSpawn = {["x"] = 13500, ["y"] = 2750, ["z"] = -4000}		-- altmis: and farther out, so that fighters have time to climb'),
    ('Mission.LSpawn = {["x"] = -5500, ["y"] = 1200, ["z"] = -3000}', '	Mission.LSpawn = {["x"] = -13500, ["y"] = 2750, ["z"] = -3000}'),
] + [('''
			PilotSetTarget(unit, Mission.Airfields[%d])
			NavigatorAttackMove(unit, Mission.Airfields[%d])

		end

		SetForcedReconLevel(unit, 2, PARTY_JAPANESE)
''' % (n, n), '''
			PilotSetTarget(unit, Mission.Airfields[%d])
			NavigatorAttackMove(unit, Mission.Airfields[%d])
		end
		SquadronSetTravelAlt(unit, 2750, true)		-- altmis
		SquadronSetAttackAlt(unit, 2750, true)
		SetForcedReconLevel(unit, 2, PARTY_JAPANESE)
''' % (n, n)) for n in (2, 1)]}
HEIGHT = {2750: 'Superfortress'}
OTHER = {13500: 'metres east and west', 8000: 'where the B-29s look at'}
ARRIVE = [('a fighter from the airfields', 16400, 41, 0, 2750, 10, 'flown: the airfields lie near (0, 6300); from 11.9 km the fighters met the B-29s only over the fields and part 1 was lost, before the layer they met them 4 km out')]
THREED = "the player's two fighters to the nav point of the last part, both stay at 200 m"
