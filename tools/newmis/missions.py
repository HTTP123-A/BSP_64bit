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
    # B20.11 pwunits: own models of the post-war units (tools/postwar_units, data layer 31 postwar_units)
    'G5_MTB': (1959, 'TBoatGen', 'Japan\\SEA\\Japanese Patrolboat'),
    'BlackSwan': (1955, 'DestroyerGen', 'USA\\SEA\\Farragut-class'),
    # round 2 (newmis2, 23.12)
    'Yugumo': (290, 'DestroyerGen', 'Japan\\SEA\\Fubuki-class'),
    'Kagero': (276, 'DestroyerGen', 'Japan\\SEA\\Fubuki-class'),
    'Shiratsuyu': (289, 'DestroyerGen', 'Japan\\SEA\\Fubuki-class'),
    'Pensacola': (297, 'DestroyerGen', 'USA\\SEA\\Northampton-class'),
    'Brooklyn': (252, 'DestroyerGen', 'USA\\SEA\\Brooklyn-class'),
    'Fletcher': (23, 'DestroyerGen', 'USA\\SEA\\Fletcher-class'),
    'Gleaves': (296, 'DestroyerGen', 'USA\\SEA\\Fletcher-class'),
    'Bismarck1942': (942, 'DestroyerGen', 'USA\\SEA\\York-class'),
    'PrinzEugen1945': (243, 'DestroyerGen', 'USA\\SEA\\York-class'),
    'Hood_1941': (301, 'DestroyerGen', 'USA\\SEA\\Hood-class'),
    'KingGeorge': (9, 'DestroyerGen', 'USA\\SEA\\King George V-class'),
    'AllenMSumner': (11, 'DestroyerGen', 'USA\\SEA\\AllenMSumner-class'),
    'Gearing': (308, 'DestroyerGen', 'USA\\SEA\\Farragut-class'),
    'Baltimore': (295, 'DestroyerGen', 'USA\\SEA\\Farragut-class'),
}
# shore batteries (LandFort, top-level entities as in bsm_06): LandFortClasses enum name -> (id, template text)
FORTS = {'coastal_gun_jap': (450, 'Japan\\LAND\\Coastal Gun, Japanese')}
ALLIED, JAPANESE = 'Allied', 'Japanese'


def U(name, cls, x, z, hdg, party, race, gui, player=False, follow=None, speed=8.0, stance='FreeFire', torp=None, hidden=False, crew=None):
    return dict(name=name, cls=cls, x=float(x), z=float(z), hdg=float(hdg), party=party, race=race, gui=gui, player=player, follow=follow,
                speed=speed, stance=stance, torp=torp, hidden=hidden, crew=crew)   # crew: CrewXPLevels Rookie/Regular/Veteran/Elite (newmis2)


def F(name, cls, x, z, hdg, party, race, stance='HoldFire'):
    """a shore battery (LandFort), snapped to the terrain"""
    return dict(name=name, cls=cls, x=float(x), z=float(z), hdg=float(hdg), party=party, race=race, stance=stance)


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
    date=(1942, 8, 9), pos=(0.470, 0.738), picture='fe/missions/WW2SAVO.dds', movie='movies/Footage_IJN08.bik',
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
    date=(1939, 12, 13), pos=(2.830, 1.270), picture='fe/missions/WW2RPLT.dds', movie='movies/Footage_USN07.bik',
    player_classes={21: 1, 263: 2},
))

# ============================================================================================================================================
# 3. Post-War P02 Chumonchin Chan, 2 Jul 1950 - US / Royal Navy side. Coast with islands (scene usn_12_indochina, as the Korean east coast:
#    land west, sea east). Dawn.
# ============================================================================================================================================
P02_NK = [U('G5_1', 'G5_MTB', 600, 7000, 150, JAPANESE, 'USSR', 'G-5 torpedo boat 21', torp=True, speed=4.0),
          U('G5_2', 'G5_MTB', 900, 7300, 150, JAPANESE, 'USSR', 'G-5 torpedo boat 22', torp=True, speed=4.0),
          U('G5_3', 'G5_MTB', 700, 5900, 150, JAPANESE, 'USSR', 'G-5 torpedo boat 23', torp=True, speed=4.0),
          U('G5_4', 'G5_MTB', 1000, 5700, 150, JAPANESE, 'USSR', 'G-5 torpedo boat 24', torp=True, speed=4.0),
          U('Gunboat_1', 'G5_MTB', 2000, 9300, 195, JAPANESE, 'USSR', 'Gunboat 1', torp=False, speed=6.0),
          U('Gunboat_2', 'G5_MTB', 2900, 9000, 195, JAPANESE, 'USSR', 'Gunboat 2', torp=False, speed=6.0)]
P02_AMMO = [U('Ammo_%d' % (i + 1), 'CargoTransJ', 2400 + 78 * i, 9600 + 290 * i, 195, JAPANESE, 'USSR', 'Ammunition ship %d' % (i + 1),
              follow=None if i == 0 else 'Ammo_1', speed=6.0) for i in range(6)]
MISSIONS.append(dict(
    id='PW02', key='p02', script='newmis/pw_p02_chumonchin_chan', template='missions/COTP-USN/usn_12_indochina',
    border=(24000, 24000), title='Chumonchin Chan', side='allied', group='postwar',
    units=[U('Juneau', 'Atlanta', 9500, 1500, 330, ALLIED, 'USA', 'USS Juneau', player=True, speed=10.0),
           U('Jamaica', 'PACK3_Fiji', 9750, 1067, 330, ALLIED, 'GB', 'HMS Jamaica', player=True, follow='Juneau', speed=10.0),
           U('BlackSwan', 'BlackSwan', 10000, 634, 330, ALLIED, 'GB', 'HMS Black Swan', player=True, follow='Juneau', speed=10.0)] + P02_NK + P02_AMMO,
    paths={'AlliedRun': [(9500, 1500), (7000, 6000), (5000, 10500)],
           'ConvoyRoute': [(2400, 9600), (1500, 6000), (650, 3000)]},
    points={'Harbour': (650, 3000), 'BoatsFlee': (-300, 6500)},
    date=(1950, 7, 2), pos=(-0.020, -0.235), picture='fe/missions/PW02.dds', movie='movies/Footage_USN02.bik',
    player_classes={17: 1, 263: 1, 1955: 1},
))

# ============================================================================================================================================
# 4. Battle of Tassafaronga, 30 Nov 1942 - Japanese side (night). Map: Guadalcanal + Savo (terrain of usn_05, as WW2SAVO). Guadalcanal's
#    north coast runs from Cape Esperance (~(-11000, -3000)) south-east to Tassafaronga (~(-2500, -8500)) and on towards Lunga.
#    Tanaka's eight destroyers (six carrying supply drums) come down the coast to drop the drums off Tassafaronga; Wright's Task Force 67
#    (five cruisers, six destroyers) comes in from the east, offshore.
# ============================================================================================================================================
TASSA_IJN = column([('Naganami', 'Yugumo', 'Naganami'), ('Makinami', 'Yugumo', 'Makinami'), ('Oyashio', 'Kagero', 'Oyashio'),
                    ('Kuroshio', 'Kagero', 'Kuroshio'), ('Kagero', 'Kagero', 'Kagero'), ('Kawakaze', 'Shiratsuyu', 'Kawakaze'),
                    ('Suzukaze', 'Shiratsuyu', 'Suzukaze')], -12500, 2500, 135, 400, JAPANESE, 'Japan', speed=12.0)
for u in TASSA_IJN:
    u['player'] = True
TASSA_IJN.append(U('Takanami', 'Yugumo', -11300, 3300, 135, JAPANESE, 'Japan', 'Takanami', player=True, speed=12.0))   # the screen, to seaward
for u in TASSA_IJN:
    u['crew'] = 'Elite'                     # Tanaka's Destroyer Squadron 2, the navy's night-torpedo specialists
TASSA_US = column([('Fletcher', 'Fletcher', 'USS Fletcher'), ('Perkins', 'Mahan', 'USS Perkins'), ('Maury', 'Benham', 'USS Maury'),
                   ('Drayton', 'Mahan', 'USS Drayton'), ('Minneapolis', 'NewOrleans', 'USS Minneapolis'), ('NewOrleans', 'NewOrleans', 'USS New Orleans'),
                   ('Pensacola', 'Pensacola', 'USS Pensacola'), ('Honolulu', 'Brooklyn', 'USS Honolulu'), ('Northampton', 'Northampton', 'USS Northampton'),
                   ('Lamson', 'Mahan', 'USS Lamson'), ('Lardner', 'Gleaves', 'USS Lardner')], 6500, -4500, 300, 480, ALLIED, 'USA', speed=10.0, stance='HoldFire')
for u in TASSA_US:
    u['crew'] = 'Rookie'                    # TF 67 had been put together days before; Wright took command two days before the battle
MISSIONS.append(dict(
    id='WW2TASS', key='tassa', script='newmis/ww2_tassafaronga', template='missions/COTP-USN/usn_05_guadalcanal_1st_battle',
    border=(46000, 40000), title='Battle of Tassafaronga', side='japanese', group='japan',
    units=TASSA_IJN + TASSA_US,
    paths={'TanakaRoute': [(-12500, 2500), (-9000, -500), (-6000, -3000), (-3500, -5500), (-1000, -7800), (2500, -10000), (6000, -11000)],
           'TF67Route': [(6500, -4500), (2000, -2000), (-3000, 0), (-7000, 1000)]},
    points={'Unload': (-1000, -7800), 'Withdraw': (-14000, 6000), 'VanAway': (2000, 15000), 'RearAway': (14000, -8000)},
    date=(1942, 11, 30), pos=(0.474, 0.742), picture='fe/missions/ijn_24_def_gaud.dds', movie='movies/Footage_IJN09.bik',
    player_classes={290: 3, 276: 3, 289: 2},
))

# ============================================================================================================================================
# 5. Battle of the Denmark Strait, 24 May 1941 - German side (japanese party, as Graf Spee). Open sea (scene of challenge 8, as WW2RPLT).
#    Bismarck and Prinz Eugen run south-west; Hood and Prince of Wales close from the south-east on a converging course; the cruisers
#    Norfolk and Suffolk shadow astern. History: opened fire at 26 km (x 0.31 = 8 km), Hood blew up after 8 minutes.
# ============================================================================================================================================
DS_KM = column([('PrinzEugen', 'PrinzEugen1945', 'Prinz Eugen'), ('Bismarck', 'Bismarck1942', 'Bismarck')], -450, 5464, 220, 700, JAPANESE,
               'German', speed=14.0)
for u in DS_KM:
    u['player'] = True
MISSIONS.append(dict(
    id='WW2DMST', key='dstrait', script='newmis/ww2_denmark_strait', template='missions/chg/chg_8_persicope',
    border=(42000, 42000), title='Battle of the Denmark Strait', side='japanese', group='japan',
    units=DS_KM + [U('Hood', 'Hood_1941', 9000, -5000, 300, ALLIED, 'GB', 'HMS Hood', speed=14.0, stance='HoldFire'),
                   U('PrinceOfWales', 'KingGeorge', 9693, -5400, 300, ALLIED, 'GB', 'HMS Prince of Wales', follow='Hood', speed=14.0, stance='HoldFire'),
                   U('Norfolk', 'York', 8000, 15500, 220, ALLIED, 'GB', 'HMS Norfolk', speed=12.0, stance='HoldFire'),
                   U('Suffolk', 'York', 9500, 16300, 220, ALLIED, 'GB', 'HMS Suffolk', speed=12.0, stance='HoldFire')],
    paths={},
    points={'Withdraw': (17000, -14000), 'Atlantic': (-16000, -12000)},
    date=(1941, 5, 24), pos=(2.900, -0.600), picture='fe/missions/KMS01.dds', movie='movies/Footage_IJN07.bik',
    player_classes={942: 1, 243: 1},
))

# ============================================================================================================================================
# 6. Post-War P04 "Sitting Ducks" - Wolmi-do, 13 Sep 1950 - US / Royal Navy side. Coast with islands (scene usn_12_indochina, its south part
#    as Inchon (staged terrain): mainland west of x -500 down to a point at (1600, -2300), Wolmi-do the island x 1300..4000 z -800..2700, an
#    island across x 2300..6000 z -3500..-4600; Flying Fish Channel = the deep water west of it, x 0..2000, then north-east round the point). Day.
#    Six destroyers anchor close off Wolmi-do as bait so that the hidden batteries show themselves; four cruisers fire from further out.
# ============================================================================================================================================
P04_DD = column([('Mansfield', 'AllenMSumner', 'USS Mansfield'), ('DeHaven', 'AllenMSumner', 'USS De Haven'),
                 ('Swenson', 'AllenMSumner', 'USS Lyman K. Swenson'), ('Collett', 'AllenMSumner', 'USS Collett'),
                 ('Gurke', 'Gearing', 'USS Gurke'), ('Henderson', 'Gearing', 'USS Henderson')], 1000, -7500, 0, 450, ALLIED, 'USA', speed=5.0)
P04_CA = [U('Toledo', 'Baltimore', 2000, -10400, 0, ALLIED, 'USA', 'USS Toledo', speed=4.0),        # out of their 9 km gun range of every battery
          U('Rochester', 'Baltimore', 3000, -10600, 0, ALLIED, 'USA', 'USS Rochester', speed=4.0),
          U('Jamaica', 'PACK3_Fiji', 4000, -10600, 0, ALLIED, 'GB', 'HMS Jamaica', speed=4.0),
          U('Kenya', 'PACK3_Fiji', 4900, -10300, 0, ALLIED, 'GB', 'HMS Kenya', speed=4.0)]
for u in P04_DD + P04_CA:
    u['player'] = True
P04_BAT = [F('Battery_%d' % (i + 1), 'coastal_gun_jap', x, z, h, JAPANESE, 'Japan') for i, (x, z, h) in enumerate(
    [(1500, 2000, 90), (1750, 1250, 90), (2250, 750, 120), (2000, 0, 150),         # Wolmi-do
     (-1500, 1000, 90), (-750, 500, 90), (-1000, -500, 120), (-500, -1500, 150)])]   # the Inchon shore
MISSIONS.append(dict(
    menu=False,   # B20.11 (coordinator 23.12): staged but NOT in the mission tree; auto-play cannot win it yet (ships engage only the first battery), fix in B20.12
    id='PW04', key='p04', script='newmis/pw_p04_wolmido', template='missions/COTP-USN/usn_12_indochina',
    border=(24000, 24000), title='Sitting Ducks', side='allied', group='postwar',
    units=P04_DD + P04_CA, forts=P04_BAT,
    paths={'DDRun': [(1000, -7500), (1100, -3400), (1600, -2900), (2000, -2200), (2600, -1900), (3600, -1500), (4800, -300), (4700, 1500)]},
    points={'Anchorage': (4700, 1500), 'CruiserLine': (1500, -6500), 'WolmiDo': (4700, 1000)},
    date=(1950, 9, 13), pos=(-0.060, -0.228), picture='fe/missions/usn18.dds', movie='movies/Footage_USN13.bik',
    player_classes={11: 4, 308: 2, 295: 2, 263: 2},
))
