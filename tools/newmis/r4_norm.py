"""r4_norm.py - WW2NORM: Normandy, Omaha Beach and Pointe du Hoc, 6 June 1944, US side (25.12).
Scene: the north-east coast of the stock Okinawa map (template usn_14_battle_of_okinawa), empty there: it runs WNW - ESE with the sea to the NNE and has bluffs of 45-55 m
500 m inland, as Omaha (30-50 m). A reef in the middle leaves two clean landing places: Dog in the west, Easy and Fox in the east. Pointe du Hoc = the corner of
the bay 2.9 km to the north-west (5.8 km on the map, 6.5 km in history); a slope, no cliff. Sky and light: a grey morning of another stock scene.
The stage version (tools/missionkit/missions/ww2_normandy.json) has eight stages and checkpoints and goes over the plain script lua/ww2_normandy.lua.
Stand-ins, named in the briefing: see MENU['background']."""
import math
from beach import HQ, COLUMN
from missions import U, F, PL, ALLIED, JAPANESE

A = 'USA\\SEA\\'; J = 'Japan\\SEA\\'
CLASSES = {
    'NewYork': (13, 'DestroyerGen', A + 'NewYork-class'), 'WyomingCR': (955, 'DestroyerGen', A + 'NewYork-class'),
    'TroopTransUS_light': (234, 'DestroyerGen', A + 'USTroopTransport'), 'Higgins': (40, 'LandingShipGen', A + 'Tarawa Higgins LCVP'),
    'LSM': (12, 'LandingShipGen', A + 'Landing Ship, Medium - Rocket'), 'GermanType7': (193, 'SubmarineGen', J + 'German Type VII submarine'),
}
S = 'Landforts\\Spec buildings\\'
FORTS = {'newbunker-small': (612, S + 'New Bunker, Small'), 'newbunker-medium': (611, S + 'New Bunker, Medium'), 'weakbunker-med1': (231, S + 'Medium Bunker_a, Tarawa'), 'weakbunker-med2': (232, S + 'Medium Bunker_b, Tarawa'),
         'bunker-med': (403, S + 'Medium Bunker, Concrete'), 'light_aa_jap': (451, 'Japan\\LAND\\Light AA, Japanese'), 'civ-house1': (500, 'Landforts\\Houses\\House, Small, Wooden, White'),
         'civ-house2': (503, 'Landforts\\Houses\\House, Medium, Stone, White'), 'tankcsapda2': (728, 'Landforts\\Accessories\\Anti-Tank Obstacle'), 'szogesdrot1': (131, 'Landforts\\Accessories\\Barbwire 1')}

# the waterline from west to east (ground 0.3 m), measured every 50 m along a line of heading 127.6; SEA = the way out to sea
SEA = 37.6; LAND = SEA + 180.0; NX, NZ = math.sin(math.radians(SEA)), math.cos(math.radians(SEA)); EX, EZ = NZ, -NX
SHORE = [(-600, 13958, 9084), (-550, 13990, 9044), (-500, 14032, 9017), (-450, 14074, 8989), (-400, 14109, 8952), (-350, 14156, 8931), (-300, 14190, 8895), (-250, 14240, 8877), (-200, 14274, 8840),
         (-150, 14314, 8809), (-100, 14351, 8776), (-50, 14391, 8745), (0, 14440, 8727), (50, 14482, 8700), (100, 14522, 8669), (300, 14717, 8595), (500, 14912, 8520), (700, 15046, 8367), (900, 15158, 8184),
         (1100, 15294, 8034), (1300, 15446, 7902), (1350, 15495, 7884), (1400, 15527, 7844), (1450, 15572, 7820), (1500, 15611, 7790), (1550, 15646, 7753), (1600, 15693, 7732), (1650, 15728, 7695), (1700, 15762, 7658),
         (1750, 15812, 7640), (1800, 15844, 7600), (1850, 15879, 7563), (1900, 15914, 7526), (1950, 15963, 7509), (2000, 15998, 7472), (2050, 16040, 7444), (2100, 16079, 7414), (2150, 16129, 7396), (2200, 16171, 7369),
         (2250, 16225, 7357), (2300, 16265, 7327), (2350, 16309, 7302), (2400, 16356, 7281), (2450, 16396, 7251)]


def at(s, inland):
    """a place of the beach: s metres along the shore (0 = west, 2450 = east), `inland` metres behind the waterline (less than 0 = at sea)"""
    for (a, ax, az), (b, bx, bz) in zip(SHORE, SHORE[1:]):
        if s <= b: break
    k = (s - a) / (b - a); return round(ax + (bx - ax) * k - NX * inland, 1), round(az + (bz - az) * k - NZ * inland, 1)


# ---- the Allied ships. The heavy ships lie 5.3 km out: their guns reach the beach and Pointe du Hoc, the guns on the shore (4.6 and 5.2 km) do not reach them
def ship(name, cls, s, out, gui, race='USA', hdg=128, **kw):
    x, z = at(max(-600, min(2450, s)), 0); d = s - max(-600, min(2450, s))
    return U(name, cls, round(x + EX * d + NX * out, 1), round(z + EZ * d + NZ * out, 1), hdg, ALLIED, race, gui, player=kw.pop('player', True), speed=0.0, **kw)


GUNLINE = [ship('Texas', 'NewYork', -500, 5250, 'USS Texas'), ship('Glasgow', 'PACK3_Fiji', 300, 5450, 'HMS Glasgow', 'GB'), ship('Montcalm', 'Brooklyn', 900, 5450, 'FFS Montcalm', 'French'),
           ship('GeorgesLeygues', 'Brooklyn', 1500, 5450, 'FFS Georges Leygues', 'French'), ship('Arkansas', 'WyomingCR', 2100, 5400, 'USS Arkansas')]
DESTROYERS = [ship('Satterlee', 'Gleaves', -1100, 5600, 'USS Satterlee', hdg=217), ship('McCook', 'Gleaves', -100, 6000, 'USS McCook', hdg=217), ship('Carmick', 'Gleaves', 600, 6000, 'USS Carmick', hdg=217),
              ship('Doyle', 'Gleaves', 1200, 6000, 'USS Doyle', hdg=217), ship('Frankford', 'Gleaves', 1800, 6000, 'USS Frankford', hdg=217), ship('Talybont', 'VampireCR', -1700, 5750, 'HMS Talybont', 'GB', hdg=217)]
TRANSPORTS = [ship('Ancon', 'TroopTransUS_light', 900, 7600, 'USS Ancon'), ship('SamuelChase', 'TroopTransUS_light', 500, 7100, 'USS Samuel Chase'), ship('Henrico', 'TroopTransUS_light', 1300, 7100, 'USS Henrico'),
              ship('CharlesCarroll', 'TroopTransUS_light', 100, 7600, 'USS Charles Carroll'), ship('ThomasJefferson', 'TroopTransUS_light', 1700, 7600, 'USS Thomas Jefferson')]
ROCKETS = [ship('Rocket_%d' % (i + 1), 'LSM', s, 3300, 'LCT(R)', hdg=217, player=False, hidden=True) for i, s in enumerate((-150, 1700, 2100))]
# four waves of twelve: four for Dog, eight for Easy and Fox; a place of its own for every craft
CRAFT = []
for w in range(4):
    for i in range(12):
        s = -520 + 140 * i if i < 4 else 1420 + 125 * (i - 4)
        CRAFT.append(ship('LCVP_%d%02d' % (w + 1, i + 1), 'Higgins', s, 1700 + 70 * w, 'LCVP %d-%d' % (w + 1, i + 1), hdg=LAND, player=False, hidden=True))


def air(name, cls, s, out, y, hdg, party, race, wing, **kw):
    x, z = ship('x', 'LSM', s, out, '')['x'], ship('x', 'LSM', s, out, '')['z']; eq = kw.pop('equip', None); own = party == ALLIED
    u = PL(name, cls, x, z, y, hdg, party, race, wing, **kw); u.update(player=own, equip=eq); return u


PLANES = [air('Baker%d' % (i + 1), 'FlyingFortress', s, 4300 + 250 * i, 900, LAND, ALLIED, 'USA', 5, hidden=False, equip=1) for i, s in enumerate((200, 1100, 2000))]
PLANES += [air('P38_%d' % (i + 1), 'Lightning', s, 4500, 700, LAND, ALLIED, 'USA', 3, equip=1) for i, s in enumerate((100, 1000, 1900))]                    # stage 3
PLANES += [air('P47_%d' % (i + 1), 'N15Thunderbolt', s, 4800, 800, LAND, ALLIED, 'USA', 3) for i, s in enumerate((-200, 1500))]
PLANES += [air('Scout_%d' % (i + 1), 'Lightning', s, 4300, 600, LAND + 40, ALLIED, 'USA', 3, equip=1) for i, s in enumerate((-900, -300))]                  # stage 5: the search
PLANES += [air('Strike_%d' % (i + 1), 'Lightning', s, 4300, 600, LAND, ALLIED, 'USA', 3, equip=1) for i, s in enumerate((300, 1200, 2000))]                 # stage 6: one for each column
FOE = JAPANESE
def foe(name, cls, s, inland, y, wing, hdg=SEA, **kw): return air(name, cls, s, -inland, y, hdg, FOE, 'German', wing, **kw)


LUFTWAFFE = [foe('Raider_1', 'Bf109T', -600, 5200, 700, 2), foe('Raider_2', 'Fw190A5', 2400, 5400, 600, 2), foe('Raider_3', 'Bf109T', 1200, 5600, 900, 3), foe('Raider_4', 'Fw190A5', -200, 5400, 500, 2, equip=1),   # stage 2: small and scattered
             foe('Raider_5', 'Bf109T', 2000, 5200, 800, 2)]
LUFTWAFFE += [foe('Counter_1', 'Ju87D5', 400, 5600, 1100, 3, equip=1), foe('Counter_2', 'Fw190A5', 1600, 5400, 700, 3, equip=1), foe('Counter_3', 'Ju87D5', 2300, 5600, 1100, 3, equip=1), foe('Counter_4', 'Bf109T', -300, 5200, 900, 3)]
LUFTWAFFE += [foe('Night_%d' % (i + 1), 'Betty', s, -13500, 500 + 60 * i, 3, hdg=h, equip=1) for i, (s, h) in enumerate([(-3300, 180), (4200, 252), (-2700, 178), (3700, 248)])]   # stage 8


def sea(name, cls, s, out, hdg, gui, **kw):
    q = ship('x', 'LSM', s, out, ''); return U(name, cls, q['x'], q['z'], hdg, FOE, 'German', gui, hidden=True, **kw)


SEAFORCE = [sea('SBoot_1%d' % (i + 1), 'JapPT', -1700 - 170 * i, 11800, 172, 'S-Boot', torp=True, speed=8.0) for i in range(3)]
SEAFORCE += [sea('SBoot_2%d' % (i + 1), 'JapPT', 3900 + 170 * i, 11500, 262, 'S-Boot', torp=True, speed=8.0) for i in range(3)]
SEAFORCE += [sea('UBoot', 'GermanType7', 1000, 9700, 217, 'U-Boot Typ VII', speed=3.0)]

# ---- the defences: WN60-WN73 from the mouth of D-1 (s = -300) to the cliff over F-1 (s = 2350)
GUN_POSTS = [('WN73', 'weakbunker-med1', -470, 190), ('WN72', 'newbunker-small', -330, 90), ('WN70', 'weakbunker-med2', 30, 230), ('WN66', 'weakbunker-med1', 620, 210), ('WN65', 'weakbunker-med2', 1060, 130), ('WN64', 'weakbunker-med1', 1290, 260),
             ('WN62a', 'weakbunker-med2', 1690, 170), ('WN62b', 'weakbunker-med1', 1770, 250), ('WN61', 'newbunker-small', 2010, 90), ('WN60', 'weakbunker-med2', 2380, 230)]
MG_POSTS = [('MG72', -230, 110), ('MG71', -120, 150), ('MG70', 90, 130), ('MG65', 1390, 120), ('MG62a', 1620, 120), ('MG62b', 1850, 140), ('MG61', 2110, 130), ('MG60', 2300, 150)]
def post(name, cls, s, d, hdg=SEA): return F(name, cls, *at(s, d), hdg, FOE, 'German', stance='FreeFire')


HOC, HOCX, HOCZ, HOC_IN = 60.0, 12120.0, 11000.0, 240.0       # Pointe du Hoc: the corner of the bay, its way out to sea and inland
def hoc(along, inland):
    f, r = math.radians(HOC_IN), math.radians(HOC_IN - 90); return round(HOCX + math.sin(f) * inland + math.sin(r) * along, 1), round(HOCZ + math.cos(f) * inland + math.cos(r) * along, 1)


CASEMATES = [F('Hoc_%d' % (i + 1), 'newbunker-medium', *hoc(a, d), HOC, FOE, 'German') for i, (a, d) in enumerate([(-200, 170), (-120, 220), (-40, 180), (40, 220), (120, 180), (200, 230)])]
LANES = {'A': (-350, 480), 'B': (60, 560), 'C': (420, 470)}  # the guns were moved into a lane: one of three places
HIDDEN_GUNS = [dict(F('Lane%s_%d' % (k, i + 1), 'coastal_gun_jap', *hoc(a + 40 * i - 80, d + 12 * (i % 2)), HOC, FOE, 'German'), hidden=True) for k, (a, d) in LANES.items() for i in range(5)]
FLAK = [post('Flak_1', 'light_aa_jap', -400, 330), post('Flak_2', 'light_aa_jap', 400, 330), post('Flak_3', 'light_aa_jap', 1500, 330), post('Flak_4', 'light_aa_jap', 2200, 330),
        F('Flak_Hoc1', 'light_aa_jap', *hoc(-90, 300), HOC, FOE, 'German'), F('Flak_Hoc2', 'light_aa_jap', *hoc(150, 310), HOC, FOE, 'German')]
VILLAGES = []
for v, s, d in (('Vierville', -330, 640), ('SaintLaurent', 820, 760), ('Colleville', 2020, 760)):
    VILLAGES += [F('%s_%d' % (v, i + 1), ('civ-house1', 'civ-house2')[i % 2], *at(max(-600, min(2450, s + a)), d + b), 40 * i, 'Neutral', 'French') for i, (a, b) in enumerate([(-90, 0), (-45, 45), (0, -25), (50, 40), (95, 5)])]
    VILLAGES.append(F(v + '_Tower', 'watchtower', *at(s + 70, d + 75), 0, 'Neutral', 'French'))
OBSTACLES = [F('Trap_%02d' % (i + 1), 'tankcsapda2', *at(s, 72), 30 * i, 'Neutral', 'German') for i, s in enumerate([-560, -440, -320, -200, -80, 20, 1400, 1520, 1640, 1760, 1880, 2000, 2120, 2240, 2360])]
OBSTACLES += [F('Wire_%02d' % (i + 1), 'szogesdrot1', *at(s, 90), SEA, 'Neutral', 'German') for i, s in enumerate([-500, -380, -260, -140, -20, 1460, 1580, 1700, 1820, 1940, 2060, 2180, 2300])]

LANDING = [('LP_Dog%02d' % (i + 1), *at(-590 + 36 * i, 0), LAND) for i in range(18)] + [('LP_Easy%02d' % (i + 1), *at(1355 + 32.5 * i, 0), LAND) for i in range(34)]
HQS = [HQ('CP_Dog', 'CommandStation', 6, *at(-300, 760), SEA, FOE, 'German', 1000, 2650), HQ('CP_Easy', 'CommandStation', 6, *at(1900, 790), SEA, FOE, 'German', 1050, 2650)]
ROADS = {'Road_D1': [at(-160, 1150), at(-190, 900), at(-180, 650), at(-190, 420), at(-185, 250), at(-180, 120)],       # down the Vierville draw
         'Road_E1': [at(1180, 1200), at(1190, 950), at(1200, 700), at(1180, 450), at(1175, 250), at(1170, 120)],       # Saint-Laurent
         'Road_E3': [at(2250, 1250), at(2240, 1000), at(2200, 720), at(2215, 480), at(2205, 260), at(2210, 120)]}      # Colleville
COLUMNS = [COLUMN('Column_1', 'Road_E3', ['Jap_spgun', 'Jap_spgun', 'Jap_tank', 'Jap_truck'], FOE, 'German', 6.0), COLUMN('Column_2', 'Road_D1', ['Jap_spgun', 'Jap_tank', 'Jap_spgun', 'Jap_truck'], FOE, 'German', 6.0),
           COLUMN('Column_3', 'Road_E1', ['Jap_tank', 'Jap_spgun', 'Jap_spgun', 'Jap_spgun'], FOE, 'German', 6.0)]


def wet(s, out): q = ship('x', 'LSM', s, out, ''); return q['x'], q['z']


MISSION = dict(
    id='WW2NORM', key='norm', script='newmis/ww2_normandy', template='missions/COTP-USN/usn_14_battle_of_okinawa',
    border=(56000, 46000), title='Normandy: Omaha Beach', side='allied', group='allies',
    units=GUNLINE + DESTROYERS + TRANSPORTS + ROCKETS + CRAFT + PLANES + LUFTWAFFE + SEAFORCE,
    forts=[post(n, c, s, d) for n, c, s, d in GUN_POSTS] + [post(n, 'bunker-med', s, d) for n, s, d in MG_POSTS] + CASEMATES + HIDDEN_GUNS + FLAK + VILLAGES + OBSTACLES,
    keep=dict(children={}), hqs=HQS, landing=LANDING, roads=ROADS, columns=COLUMNS,
    sky_of=('missions/chg/chg_2_java', {'LinFogDistEnd': '9000.0000', 'ObjectRenderClip': '13000.0000'}),
    plant_reef=at(400, 0), plant_near=('Doyle',) + wet(1200, 2500),
    paths={'NORM_Satterlee': [wet(-1100, 5300), wet(-1250, 3300), wet(-1500, 2600)], 'NORM_Talybont': [wet(-1700, 5500), wet(-1900, 3700), wet(-1950, 3000)],
           'NORM_McCook': [wet(-100, 5700), wet(-300, 1500), wet(-250, 1050)], 'NORM_Carmick': [wet(600, 5700), wet(500, 1600), wet(500, 1200)],
           'NORM_Doyle': [wet(1200, 5700), wet(1250, 1500), wet(1250, 1100)], 'NORM_Frankford': [wet(1800, 5700), wet(2050, 1500), wet(2050, 1050)],
           'NORM_ScreenWest': [wet(-300, 2500), wet(-900, 6800), wet(-1100, 8300)], 'NORM_ScreenEast': [wet(2100, 2500), wet(2900, 6800), wet(3000, 8300)]},
    points={'AimDog': at(-350, 200), 'AimEasy': at(1000, 180), 'AimFox': at(1950, 170), 'Inland_1': at(200, 1700), 'Inland_2': at(1100, 1800), 'Inland_3': at(2000, 1700), 'Lane_A': hoc(*LANES['A']), 'Lane_B': hoc(*LANES['B']),
            'Lane_C': hoc(*LANES['C']), 'ScreenWest': wet(-1100, 8300), 'ScreenEast': wet(3000, 8300), 'Anchorage': wet(900, 7400), 'HomeSea': wet(900, 14000)},
    land_points=('AimDog', 'AimEasy', 'AimFox', 'Inland_1', 'Inland_2', 'Inland_3', 'Lane_A', 'Lane_B', 'Lane_C'),
    date=(1944, 6, 6), pos=(-2.300, -0.380), picture='fe/missions/usn_1_marshall.dds', movie='movies/Footage_USN14.bik',
    player_classes={13: 1, 955: 1, 263: 1, 252: 2, 296: 5, 959: 1, 234: 5},
)

MENU = {'WW2NORM': dict(
    name='Normandy: Omaha Beach', shortname='Omaha Beach',
    helpline="SIDE MISSION - LANDING##Bomb the coast, shell it, strafe it and bring the men ashore. Then hold the beach against counter-attacks and guard the anchored ships after dark. (US Navy, 6 June 1944)",
    background="6 June 1944. Off the coast of Normandy lies the largest landing fleet of the war. Its hardest beach has the name Omaha: a strip of sand under high bluffs, watched by the strongpoints that the Germans number from 60 to 73. You will change your place several times. First the bombers, then the guns of the battleships, then the fighter-bombers, then the destroyers close under the shore. Each change is announced and needs one key.##What you destroy stays destroyed. A strongpoint left standing fires at the landing craft. Bring at least half of the craft ashore, keep the transports afloat, and stop the self-propelled guns before they reach the sand. Pointe du Hoc, the headland in the west, is said to hold six heavy guns.##Changes to history: hours are pressed into half an hour and distances are shortened. By day almost no German aircraft came to this beach. No account we read says that German armour reached it. That night torpedo boats were at sea, but not here, and no submarine is known to have reached the anchorage.##Models: the B-24s of the raid are joined by B-17s for you to fly. Glasgow is shown by a Leander-class cruiser, the French cruisers by the Brooklyn class, Talybont by HMAS Vampire, the transports and Ancon by the light troop transport. German armour, torpedo boats and night bombers are shown by Japanese ones, and the coast is that of Okinawa. The vehicles of the columns carry no guns: they are dangerous when they arrive. The number of men ashore is reckoned from the landing craft.",
    debriefing="On 6 June 1944 the Liberators bombed through cloud, and their bombs fell inland, up to three miles behind Omaha Beach. The defences were still in action when the first men landed at 0630. Destroyers came to within 1,000 yards of the beach, some to 800, and helped to break the strongpoints at the exits. At Pointe du Hoc the Rangers found the casemates empty, then found the guns in a lane inland and destroyed them. By nightfall more than 34,000 Americans were ashore. The Army's own histories put the losses of the day at between 2,000 and 3,000 men.",
    p=['Bring 24 of the 48 landing craft to Omaha Beach and keep 450 men there', 'Keep at least three of the five anchored transports afloat', 'Stop the three armoured columns: no more than one may reach the beach'],
    s=['Destroy the six casemates at Pointe du Hoc with ship guns', 'Destroy at least 14 of the 18 strongpoints above the beach', 'Find the five hidden guns behind Pointe du Hoc and destroy them'],
    hints=['Every strongpoint left standing fires at the landing craft. The two concrete ones at the ends of the beach, WN72 and WN61, are the worst.', 'Bombs break the concrete strongpoints. Machine guns are enough for the open machine-gun posts.',
           'Press Enter when a new command is offered. What you leave behind goes on by itself.', 'The columns drive downhill to the beach. Your planes reach them first, the guns of your ships only on the last slope.',
           'Shoot down most of the small groups of planes in the morning, and fewer planes come with the counter-attack.', 'At dusk put the destroyers between the anchored ships and the open sea.'],
    h=['Lose no warship'], hh=['Every destroyer that comes home can guard the anchorage.'],
)}

FLIGHT = dict(think='luaNorm_think', own=['Texas', 'Frankford', 'Ancon'], foe=['WN72', 'WN61'], prio=['WN72', 'WN61'], stand=5200, nomove=False)

# 25.12: the columns lie in the landscape, four of five bots won; one flight stopped at 678 s in the support map of the HUD (guest fault 0000005C).
# Set "release" in ww2_normandy.json again with it
HELD = 'one flight of five stops in the support map, under search'
