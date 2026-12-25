"""USN18 Iwo Jima (US): first part, twelve B-29s on the way over the island. The part ends when the leader is within 1000 m of the nav point BmbNav, measured
in THREE dimensions (luaGetDistance3D): the nav point has to go up with the bombers, or the part never ends."""
WHAT = 'the B-29s, the Japanese fighters that meet them and the Hellcats fly 1350 m higher: B-29 at 2750 m (5500 on the altimeter); the point that ends the first part goes up too'
HISTORY = ('B-29s bombed Iwo Jima from the Marianas by day from December 1944 at 6000-9000 m; by day from March 1945 on they came down to 3700-6250 m (AAF in WW II vol. V ch. 18-20). '
           'The kamikaze and Ohka parts of the mission stay as they are.')
SCENE = {'universe/scenes/missions/COTP-USN/PRCPUS/prcp_13_iwojima.scn':
         [('B29_%d' % i, 1400, 2750) for i in range(1, 13)] + [('Hellcat_%d' % i, 1600, 2950) for i in range(1, 4)] + [('BmbNav', 1400, 2750)]}
LUA = {'scripts/missions/COTP-USN/PRCPUS/prcp_13_iwojima.lua': [
    ('SquadronSetTravelAlt(unit, 1400, true)', '		SquadronSetTravelAlt(unit, 2750, true)		-- altmis: 1350 m higher; the nav point BmbNav of the scene as well'),
    ('SquadronSetAttackAlt(unit, 1400, true)', '		SquadronSetAttackAlt(unit, 2750, true)'),
    ('pos.y = 1400', '	pos.y = 2750		-- altmis')]}
HEIGHT = {2750: 'Superfortress', 2950: 'Hellcat'}
THREED = 'bomber to BmbNav < 1000 m: the nav point goes up by the same 1350 m'
