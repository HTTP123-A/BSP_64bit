"""r3_java.py - B20.12 NEWMIS3 (round 3): Battle of the Java Sea, 27 February 1942, Japanese side (day, the 16:16 opening).
Open sea (scene of challenge 8, as WW2RPLT / WW2DMST; staged nav +-22 km, border 42 km). x = east, z = north.
Rear Admiral Takagi's force (player: heavy cruisers Nachi, Haguro; Destroyer Squadron 2 = Jintsu + four Kagero class; Destroyer Squadron 4 =
Naka + two Asashio and four Shiratsuyu class) stands between the Allied Combined Striking Force and the eastern Java invasion convoy (four
transports, north). Doorman's force (five cruisers, nine destroyers) comes up from the south-east, course 320, for the convoy.
Distances: history x 0.31 (gunfire opened at ~25 km -> 7.8 km; the Myoko class reaches 9.1 km in the game). Start: Nachi 14 km from De Ruyter,
the nearest enemy pair (Jintsu - Electra) 10 km apart (Kagero / Sendai guns 5.7 km, Tribal 4.8 km)."""
from missions import U, column, ALLIED, JAPANESE

# ---- classes not yet in missions.CLASSES (enum ShipClasses id of global.enums, game_clean_b207; template texts as the stock ijn_03 scene)
CLASSES = {
    'Myoko': (293, 'DestroyerGen', 'Japan\\SEA\\Mogami-class'),        # Myoko 1945
    'Sendai': (384, 'DestroyerGen', 'Japan\\SEA\\Kuma-class'),         # Sendai 1944
    'DeRuyter': (20, 'DestroyerGen', 'USA\\SEA\\DeRuyter-class'),      # DeRuyter 1935
    'JavaCR': (958, 'DestroyerGen', 'USA\\SEA\\DeRuyter-class'),       # Java 1933
    'Clemson': (25, 'DestroyerGen', 'USA\\SEA\\Clemson-class'),        # Clemson 1930
    'PACK3_Icarus': (265, 'DestroyerGen', 'USA\\SEA\\Clemson-class'),  # Tribal 1941 (British destroyer)
}
# (the enum's Asashio = 289 is the Shiratsuyu 1945 class: Asagumo and Minegumo are written as Shiratsuyu, the same model)

JAVA_CA = column([('Nachi', 'Myoko', 'Nachi'), ('Haguro', 'Myoko', 'Haguro')], 3500, 8500, 205, 700, JAPANESE, 'Japan', speed=12.0)
JAVA_DS2 = column([('Jintsu', 'Sendai', 'Jintsu'), ('Yukikaze', 'Kagero', 'Yukikaze'), ('Tokitsukaze', 'Kagero', 'Tokitsukaze'),
                   ('Amatsukaze', 'Kagero', 'Amatsukaze'), ('Hatsukaze', 'Kagero', 'Hatsukaze')], -500, 5500, 190, 450, JAPANESE, 'Japan', speed=12.0)
JAVA_DS4 = column([('Naka', 'Sendai', 'Naka'), ('Asagumo', 'Shiratsuyu', 'Asagumo'), ('Minegumo', 'Shiratsuyu', 'Minegumo'),
                   ('Murasame', 'Shiratsuyu', 'Murasame'), ('Samidare', 'Shiratsuyu', 'Samidare'), ('Harusame', 'Shiratsuyu', 'Harusame'),
                   ('Yudachi', 'Shiratsuyu', 'Yudachi')], -5500, 7000, 175, 420, JAPANESE, 'Japan', speed=12.0)
JAVA_IJN = JAVA_CA + JAVA_DS2 + JAVA_DS4
for u in JAVA_IJN:
    u['player'] = True                      # the whole force is the player's (switch ship); Nachi (Takagi's flag) is selected first
    u['crew'] = 'Veteran'                   # trained for torpedo and night fighting
# the eastern invasion convoy (41 transports in history), AI ships steaming slowly west, far to the north
JAVA_CONVOY = [U('Transport%d' % (i + 1), 'CargoTransJ', -3000 + 520 * i, 14500 + 60 * i, 270, JAPANESE, 'Japan', 'Transport %d' % (i + 1),
                 follow=None if i == 0 else 'Transport1', speed=2.5) for i in range(4)]

# the Combined Striking Force: cruisers in line ahead, course 320; the British destroyers ahead, the Dutch on the port quarter, the US astern
JAVA_ABDA_CA = column([('DeRuyter', 'DeRuyter', 'HNLMS De Ruyter'), ('Exeter', 'York', 'HMS Exeter'), ('Houston', 'Northampton', 'USS Houston'),
                       ('Perth', 'PACK3_Fiji', 'HMAS Perth'), ('Java', 'JavaCR', 'HNLMS Java')], 6500, -5500, 320, 600, ALLIED, 'GB', speed=12.0,
                      stance='HoldFire')
for u in JAVA_ABDA_CA:
    if u['name'] == 'Houston': u['race'] = 'USA'
JAVA_ABDA_DD = [U('Electra', 'PACK3_Icarus', 4600, -2900, 320, ALLIED, 'GB', 'HMS Electra', follow='DeRuyter', speed=12.0, stance='HoldFire'),
                U('Encounter', 'PACK3_Icarus', 5800, -2600, 320, ALLIED, 'GB', 'HMS Encounter', follow='DeRuyter', speed=12.0, stance='HoldFire'),
                U('Jupiter', 'PACK3_Icarus', 7300, -3200, 320, ALLIED, 'GB', 'HMS Jupiter', follow='DeRuyter', speed=12.0, stance='HoldFire'),
                U('Kortenaer', 'VampireCR', 5000, -7600, 320, ALLIED, 'GB', 'HNLMS Kortenaer', follow='DeRuyter', speed=12.0, stance='HoldFire'),
                U('WitteDeWith', 'VampireCR', 5500, -8200, 320, ALLIED, 'GB', 'HNLMS Witte de With', follow='DeRuyter', speed=12.0, stance='HoldFire')]
JAVA_ABDA_DD += column([('Edwards', 'Clemson', 'USS John D. Edwards'), ('Alden', 'Clemson', 'USS Alden'), ('Ford', 'Clemson', 'USS John D. Ford'),
                        ('PaulJones', 'Clemson', 'USS Paul Jones')], 9300, -9000, 320, 400, ALLIED, 'USA', speed=12.0, stance='HoldFire')
for u in JAVA_ABDA_DD[5:]:
    u['follow'] = 'DeRuyter'
JAVA_ABDA = JAVA_ABDA_CA + JAVA_ABDA_DD
for u in JAVA_ABDA:
    u['crew'] = 'Regular'                   # good crews, but four navies without common signals, codes or doctrine

MISSION = dict(
    id='WW2JAVA', key='java', script='newmis/ww2_java_sea', template='missions/chg/chg_8_persicope',
    border=(42000, 42000), title='Battle of the Java Sea', side='japanese', group='japan',
    units=JAVA_IJN + JAVA_CONVOY + JAVA_ABDA,
    paths={'TakagiRoute': [(3500, 8500), (2000, 3000), (-500, -2500)],
           'DesRon2Route': [(-500, 5500), (1000, 1000), (2500, -3000)],
           'DesRon4Route': [(-5500, 7000), (-4000, 2500), (-2000, -1500)],
           'ConvoyRoute': [(-3000, 14500), (-9000, 15300), (-17000, 16000)],
           'AlliedRoute': [(6500, -5500), (3000, -1000), (0, 4000), (-3000, 9500), (-6000, 13500)],
           'NorthRoute': [(4000, -4000), (8000, 2000), (6000, 9000), (0, 13000), (-6000, 15000)]},
    points={'Surabaya': (12000, -17000), 'Convoy': (-3000, 14500)},
    date=(1942, 2, 27), pos=(-0.165, 0.630), picture='fe/missions/WW2JAVA.dds', movie='movies/Footage_IJN03.bik',
    player_classes={293: 2, 384: 2, 276: 4, 289: 6},
)

MENU = {'WW2JAVA': dict(
    name='Battle of the Java Sea',
    shortname='Java Sea',
    helpline="SIDE MISSION - SURFACE ACTION##Lead Rear Admiral Takagi's cruisers and destroyers against Doorman's Allied striking force north "
             "of Surabaya. (Japan, 27 February 1942)",
    background="27 February 1942. A Japanese invasion convoy is approaching Java. Takagi's heavy cruisers Nachi and Haguro guard the transports north of Surabaya. Doorman is closing in with five Allied cruisers led by De Ruyter. Stop them before they reach the convoy.",
    debriefing="The gun action opened at 16:16 at about 25 kilometres. At 17:08 an 8-inch shell from Haguro burst in Exeter's boiler room; she "
               "slowed and turned away, the cruisers behind her turned with her, and the Allied line fell into confusion. A Type 93 torpedo "
               "broke the Dutch destroyer Kortenaer in two, and Electra was sunk by gunfire while covering Exeter. Doorman tried again and "
               "again to reach the convoy. In the night Nachi and Haguro fired their torpedoes: De Ruyter and Java blew up and sank, and "
               "Doorman went down with his flagship. Jupiter was lost on a mine. No Japanese ship was sunk; the destroyer Asagumo was badly "
               "damaged. Within two days Houston, Perth, Exeter and Encounter were sunk as well, and on 1 March the convoy landed its troops "
               "on Java.",
    p=['Sink at least two of the five Allied cruisers', 'Protect the invasion convoy: no transport may be sunk'],
    s=['Sink HNLMS De Ruyter and HNLMS Java', 'Do not lose a cruiser'],
    hints=['Nachi and Haguro outrange most of the Allied cruisers: open fire as soon as the enemy is in range.',
           'The Allied ships hardly evade torpedoes: a spread of Type 93s from long range can decide the battle.',
           'Doorman is making for the convoy in the north: keep your ships between his cruisers and the transports, but do not throw them away: '
           'if ten of your fourteen warships are sunk, the battle is lost.',
           'When an Allied cruiser is badly hit, the ships behind her may follow her out of the line: use the confusion to attack.'],
    h=['Sink HMS Exeter before she can limp back to Surabaya'],
    hh=['Watch for a wounded cruiser turning south.'],
)}

FLIGHT = dict(think='luaJava_think', own=[u['name'] for u in JAVA_IJN], foe=[u['name'] for u in JAVA_ABDA],
              prio=['DeRuyter', 'Exeter', 'Houston', 'Perth', 'Java'], stand=4000, nomove=False)
