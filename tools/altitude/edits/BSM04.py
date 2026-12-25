"""BSM04 Vengeance at Luzon (US): escort of the B-17s to the airfield. The whole fight moves up by 1050 m, so nobody has to climb more than before."""
WHAT = 'the B-17s, their escort (Donald, Cat) and the Zeros of the first part fly 1050 m higher: B-17 at 2250 m (4500 on the altimeter)'
HISTORY = ('B-17s over Luzon in December 1941 bombed from 6000-7600 m and Zeros met them there (AAF in WW II vol. I ch. 6); attacks on ships and airfields came down '
           'to 3000-4500 m. The planes of the second part (Dauntless 900 m, torpedo planes 400 m, fighters over the battleship 300 m) stay.')
SCENE = {'universe/scenes/missions/bsm/bsm_04_vengance_at_luzon.scn': [('Donald', 1220, 2270), ('B-17', 1200, 2250), ('Wildcat', 1185, 2235)]}
LUA = {'scripts/missions/bsm/bsm_04_vengance_at_luzon.lua': [
    ('SquadronSetTravelAlt(Mission.Donald, 1220)', '	SquadronSetTravelAlt(Mission.Donald, 2270)		-- altmis: 1050 m higher, with the B-17s'),
    ('SquadronSetTravelAlt(Mission.Cat, 1185)', '	SquadronSetTravelAlt(Mission.Cat, 2235)'),
    ('SquadronSetTravelAlt(Mission.FortressRed, 1200)', '	SquadronSetTravelAlt(Mission.FortressRed, 2250, true)'),
    ('SquadronSetAttackAlt(Mission.FortressRed, 1200)', '	SquadronSetAttackAlt(Mission.FortressRed, 2250, true)'),
    ('''
	spawnpos.y = spawnpos.y + alt
''', '''
	spawnpos.y = spawnpos.y + alt - 150		-- altmis: the nav point is at 1200 already, 1200 more: 2250, the height of the B-17s
'''),
    ('SquadronSetTravelAlt(unit, 1200)', '		SquadronSetTravelAlt(unit, 2250, true)'),
    ('SquadronSetAttackAlt(unit, 1200)', '		SquadronSetAttackAlt(unit, 2250, true)')]}
HEIGHT = {2250: 'FlyingFortress', 2270: 'Wildcat', 2235: 'Wildcat'}
OTHER = {150: 'taken off the 2400 m the nav point and the argument give'}
