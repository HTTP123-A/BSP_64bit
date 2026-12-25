"""USNOS Osumi (US): the last film, one B-29 with escort and the big bomb. All cameras hang on the planes, the bomb or the ground."""
WHAT = 'in the last film the B-29 flies at 2750 m (5500 on the altimeter) instead of 1400, its Bearcats and the Japanese fighters 1350 m higher with it'
HISTORY = ('Enola Gay dropped her bomb from 9470 m, Bockscar from 8800 m in August 1945 (AAF in WW II vol. V ch. 23); 5500 on the altimeter is the height the altitude group gives B-29s by day. '
           'The Ohka carriers and the air attacks of the mission stay.')
SCENE = {'universe/scenes/missions/COTP-USN/us_osumi.scn': [('EnolaGay', 1400, 2750), ('Bearcat', 1600, 2950), ('Hayate', 1200, 2550)]}
LUA = {'scripts/missions/COTP-USN/us_osumi.lua': [
    ('SquadronSetTravelAlt(Mission.EnolaGay, 1400)', '	SquadronSetTravelAlt(Mission.EnolaGay, 2750, true)		-- altmis: 1350 m higher, the two escorts of the scene as well'),
    ('SquadronSetAttackAlt(Mission.EnolaGay, 1400)', '	SquadronSetAttackAlt(Mission.EnolaGay, 2750, true)')]}
HEIGHT = {2750: 'EnolaGay', 2950: 'F2G', 2550: 'A8M'}
THREED = 'troops to a transport, both on the water'
