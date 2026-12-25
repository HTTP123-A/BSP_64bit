"""JM16 Invasion of Hawaii (Japan): two squadrons of B-29s against the player's fleet, 64 km away."""
WHAT = 'the two B-29 squadrons come at 2750 m (5500 on the altimeter) instead of 1300 (they started at 150); B-25s and carrier planes stay low'
HISTORY = 'B-29s by day flew at 6000-9000 m, from March 1945 on at 3700-6250 m (AAF in WW II vol. V ch. 18-20); B-25s against ships attacked from 45-1830 m (vol. IV ch. 4-5).'
SCENE = {'universe/scenes/missions/COTP-IJN/PRCPIJN/ijn_14_invasion_of_havaii.scn': [('117', 150, 2750), ('11701', 150, 2750)]}
LUA = {'scripts/missions/COTP-IJN/PRCPIJN/jm14.lua': [('''
						squadron = luaJM14USNSpawn(117)
						squadron2 = luaJM14USNSpawn(11701)
''', '''
						squadron = luaJM14USNSpawn(117)
						squadron2 = luaJM14USNSpawn(11701)
						for _, b29 in pairs({ squadron, squadron2 }) do		-- altmis
							SquadronSetTravelAlt(b29, 2750, true)
							SquadronSetAttackAlt(b29, 2750, true)
						end
''')]}
HEIGHT = {2750: 'Superfortress'}
