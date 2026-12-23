"""missions.py - the new missions of the newmis layer (B20.8 NEWMIS, 22.12): scenes (units, paths, points) and their menu entries.
Positions are engine metres (scale plan: history x 0.31, gun ranges as the scale layers give them; checked by layer.py N4 / N8).
Ship stand-ins are named honestly in each briefing (owner rule: only assets we have)."""

# ---- unit classes used: ShipClasses enum name -> (VehicleClass id, scene kind, template text of the editor)
CLASSES = {
    'Takao': (69, 'DestroyerGen', 'Japan\\SEA\\Takao-class'),
    'PACK3_Aoba': (258, 'DestroyerGen', 'Japan\\SEA\\Takao-class'),
    'GIFT_Furutaka': (268, 'DestroyerGen', 'Japan\\SEA\\Mogami-class'),
    'Kuma': (70, 'DestroyerGen', 'Japan\\SEA\\Kuma-class'),
    'YubariCR': (963, 'DestroyerGen', 'Japan\\SEA\\Agano-class'),
    'Yunagi': (352, 'DestroyerGen', 'Japan\\SEA\\Fubuki-class'),
    'NewOrleans': (294, 'DestroyerGen', 'USA\\SEA\\NewOrleans-class'),
    'Northampton': (19, 'DestroyerGen', 'USA\\SEA\\Northampton-class'),
    'York': (21, 'DestroyerGen', 'USA\\SEA\\York-class'),
    'Mahan': (309, 'DestroyerGen', 'USA\\SEA\\Farragut-class'),
    'Benham': (366, 'DestroyerGen', 'USA\\SEA\\Farragut-class'),
    'Atlanta': (17, 'DestroyerGen', 'USA\\SEA\\Atlanta-class'),
    'PACK3_Fiji': (263, 'DestroyerGen', 'USA\\SEA\\NewOrleans-class'),
    'VampireCR': (959, 'DestroyerGen', 'USA\\SEA\\Farragut-class'),
    'GrafSpee': (870, 'DestroyerGen', 'USA\\SEA\\York-class'),
    'JapPT': (77, 'TBoatGen', 'Japan\\SEA\\Japanese Patrolboat'),
    'CargoTransJ': (87, 'DestroyerGen', 'Japan\\SEA\\Japan Cargo Transport'),
}
ALLIED, JAPANESE = 'Allied', 'Japanese'


def U(name, cls, x, z, hdg, party, race, gui, player=False, follow=None, speed=8.0, stance='FreeFire', torp=None, hidden=False):
    return dict(name=name, cls=cls, x=float(x), z=float(z), hdg=float(hdg), party=party, race=race, gui=gui, player=player, follow=follow,
                speed=speed, stance=stance, torp=torp, hidden=hidden)


def column(names_classes_guis, x0, z0, hdg, gap, party, race, lead_player=False, speed=8.0, stance='FreeFire'):
    """ships in line ahead: the first at (x0, z0), each next one `gap` m behind the one before, following the leader"""
    import math
    fx, fz = math.sin(math.radians(hdg)), math.cos(math.radians(hdg))
    out = []
    for i, (n, c, g) in enumerate(names_classes_guis):
        out.append(U(n, c, x0 - fx * gap * i, z0 - fz * gap * i, hdg, party, race, g, player=lead_player, follow=None if i == 0 else names_classes_guis[0][0],
                     speed=speed, stance=stance))
    return out


MISSIONS = []

# ============================================================================================================================================
# 1. Battle of Savo Island, 9 Aug 1942 - Japanese side. Map: Savo + north-west Guadalcanal (terrain usn06_2nd_guadalcanal, scene of the
#    First Naval Battle of Guadalcanal). Savo centre ~(-4000, 6500), Cape Esperance ~(-11000, -3000).
# ============================================================================================================================================
SAVO_IJN = column([('Chokai', 'Takao', 'Chokai'), ('Aoba', 'PACK3_Aoba', 'Aoba'), ('Kako', 'GIFT_Furutaka', 'Kako'),
                   ('Kinugasa', 'PACK3_Aoba', 'Kinugasa'), ('Furutaka', 'GIFT_Furutaka', 'Furutaka'), ('Tenryu', 'Kuma', 'Tenryu'),
                   ('Yubari', 'YubariCR', 'Yubari'), ('Yunagi', 'Yunagi', 'Yunagi')], -14500, 1500, 105, 450, JAPANESE, 'Japan', lead_player=True, speed=13.0)
for u in SAVO_IJN:
    u['player'] = True                      # the whole force is the player's (switch ship); Chokai is selected first
SAVO_SOUTH = [U('Canberra', 'York', -3500, -1800, 119, ALLIED, 'GB', 'HMAS Canberra', speed=6.0, stance='HoldFire'),
              U('Chicago', 'Northampton', -3937, -1558, 119, ALLIED, 'USA', 'USS Chicago', follow='Canberra', speed=6.0, stance='HoldFire'),
              U('Bagley', 'Mahan', -2700, -1700, 119, ALLIED, 'USA', 'USS Bagley', follow='Canberra', speed=6.0, stance='HoldFire'),
              U('Patterson', 'Mahan', -3100, -2400, 119, ALLIED, 'USA', 'USS Patterson', follow='Canberra', speed=6.0, stance='HoldFire')]
SAVO_NORTH = [U('Vincennes', 'NewOrleans', 0, 6000, 29, ALLIED, 'USA', 'USS Vincennes', speed=6.0, stance='HoldFire'),
              U('Quincy', 'NewOrleans', -242, 5563, 29, ALLIED, 'USA', 'USS Quincy', follow='Vincennes', speed=6.0, stance='HoldFire'),
              U('Astoria', 'NewOrleans', -485, 5126, 29, ALLIED, 'USA', 'USS Astoria', follow='Vincennes', speed=6.0, stance='HoldFire'),
              U('Helm', 'Mahan', 600, 6600, 29, ALLIED, 'USA', 'USS Helm', follow='Vincennes', speed=6.0, stance='HoldFire'),
              U('Wilson', 'Benham', -300, 6800, 29, ALLIED, 'USA', 'USS Wilson', follow='Vincennes', speed=6.0, stance='HoldFire')]
SAVO_PICKETS = [U('Blue', 'Mahan', -9500, 11500, 56, ALLIED, 'USA', 'USS Blue', speed=6.0, stance='HoldFire'),
                U('RalphTalbot', 'Mahan', -1000, 14000, 90, ALLIED, 'USA', 'USS Ralph Talbot', speed=6.0, stance='HoldFire')]
MISSIONS.append(dict(
    id='WW2SAVO', key='savo', script='newmis/ww2_savo_island', template='missions/COTP-USN/usn_05_guadalcanal_1st_battle',
    border=(46000, 40000), title='Battle of Savo Island', side='japanese', group='japan',
    units=SAVO_IJN + SAVO_SOUTH + SAVO_NORTH + SAVO_PICKETS,
    paths={'IJNRoute': [(-14500, 1500), (-10000, 300), (-6000, 1000), (-3000, -1000), (1500, 2500), (3000, 7000), (-1000, 12500), (-9000, 13000)],
           'SouthPatrol': [(-3500, -1800), (1500, -4500), (-4500, -1200)],
           'NorthPatrol': [(0, 6000), (2500, 10500), (6500, 9500), (4000, 5000)],
           'BluePatrol': [(-9500, 11500), (-6500, 13500), (-11500, 9500)],
           'TalbotPatrol': [(-1000, 14000), (3000, 14000), (-4000, 14000)]},
    points={'Withdraw': (-12000, 12500)},
    date=(1942, 8, 9), pos=(0.470, 0.738), picture='fe/missions/usn_8_cape.dds', movie='movies/Footage_IJN08.bik',
    player_classes={69: 1, 258: 2, 268: 2, 70: 1, 963: 1, 352: 1},
))

# ============================================================================================================================================
# 2. Battle of the River Plate, 13 Dec 1939 - Royal Navy side. Open sea (scene of challenge 8, nav +-22 km), day.
# ============================================================================================================================================
MISSIONS.append(dict(
    id='WW2RPLT', key='rplate', script='newmis/ww2_river_plate', template='missions/chg/chg_8_persicope',
    border=(42000, 42000), title='Battle of the River Plate', side='allied', group='allies',
    units=[U('Exeter', 'York', 3000, -2500, 320, ALLIED, 'GB', 'HMS Exeter', player=True, speed=12.0),
           U('Ajax', 'PACK3_Fiji', 9000, 2500, 290, ALLIED, 'GB', 'HMS Ajax', player=True, speed=12.0),
           U('Achilles', 'PACK3_Fiji', 9423, 2654, 290, ALLIED, 'GB', 'HMNZS Achilles', player=True, follow='Ajax', speed=12.0),
           U('GrafSpee', 'GrafSpee', -3000, 9000, 140, JAPANESE, 'German', 'Admiral Graf Spee', speed=12.0, stance='FreeAttack')],
    paths={},
    points={'Montevideo': (-17000, 6000)},
    date=(1939, 12, 13), pos=(2.830, 1.270), picture='fe/missions/KMS04.dds', movie='movies/Footage_USN07.bik',
    player_classes={21: 1, 263: 2},
))

# ============================================================================================================================================
# 3. Post-War P02 Chumonchin Chan, 2 Jul 1950 - US / Royal Navy side. Coast with islands (scene usn_12_indochina, as the Korean east coast:
#    land west, sea east). Dawn.
# ============================================================================================================================================
P02_NK = [U('G5_1', 'JapPT', 600, 7000, 150, JAPANESE, 'USSR', 'G-5 torpedo boat 21', torp=True, speed=4.0),
          U('G5_2', 'JapPT', 900, 7300, 150, JAPANESE, 'USSR', 'G-5 torpedo boat 22', torp=True, speed=4.0),
          U('G5_3', 'JapPT', 700, 5900, 150, JAPANESE, 'USSR', 'G-5 torpedo boat 23', torp=True, speed=4.0),
          U('G5_4', 'JapPT', 1000, 5700, 150, JAPANESE, 'USSR', 'G-5 torpedo boat 24', torp=True, speed=4.0),
          U('Gunboat_1', 'JapPT', 2000, 9300, 195, JAPANESE, 'USSR', 'Gunboat 1', torp=False, speed=6.0),
          U('Gunboat_2', 'JapPT', 2900, 9000, 195, JAPANESE, 'USSR', 'Gunboat 2', torp=False, speed=6.0)]
P02_AMMO = [U('Ammo_%d' % (i + 1), 'CargoTransJ', 2400 + 78 * i, 9600 + 290 * i, 195, JAPANESE, 'USSR', 'Ammunition ship %d' % (i + 1),
              follow=None if i == 0 else 'Ammo_1', speed=6.0) for i in range(6)]
MISSIONS.append(dict(
    id='PW02', key='p02', script='newmis/pw_p02_chumonchin_chan', template='missions/COTP-USN/usn_12_indochina',
    border=(24000, 24000), title='Chumonchin Chan', side='allied', group='postwar',
    units=[U('Juneau', 'Atlanta', 9500, 1500, 330, ALLIED, 'USA', 'USS Juneau', player=True, speed=10.0),
           U('Jamaica', 'PACK3_Fiji', 9750, 1067, 330, ALLIED, 'GB', 'HMS Jamaica', player=True, follow='Juneau', speed=10.0),
           U('BlackSwan', 'VampireCR', 10000, 634, 330, ALLIED, 'GB', 'HMS Black Swan', player=True, follow='Juneau', speed=10.0)] + P02_NK + P02_AMMO,
    paths={'AlliedRun': [(9500, 1500), (7000, 6000), (5000, 10500)],
           'ConvoyRoute': [(2400, 9600), (1500, 6000), (650, 3000)]},
    points={'Harbour': (650, 3000), 'BoatsFlee': (-300, 6500)},
    date=(1950, 7, 2), pos=(-0.020, -0.235), picture='fe/missions/komandorski.dds', movie='movies/Footage_USN02.bik',
    player_classes={17: 1, 263: 1, 959: 1},
))
