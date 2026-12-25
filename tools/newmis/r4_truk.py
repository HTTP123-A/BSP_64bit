"""r4_truk.py - WW2TRUK: Truk, Operation Hailstone, 16-18 February 1944, US side - the second mission on a big map (bigmap2, 25.12).
Scene: the stock map of Truk lagoon (template usn_13_truk, border 100 x 100 km engine): twelve landscapes round a lagoon, the North Pass between two reef islands at
(5500, 11000), three airfields, a shipyard. Of the template battle only the bases named in `keep` stay. Positions are engine metres, 500 m = 1 km shown.
The stage version (tools/missionkit/missions/ww2_truk.json) has seven stages and checkpoints and goes over the plain script lua/ww2_truk.lua. Waves are hidden units of this scene.
Stand-ins and changes to history, named in the briefing: the airfields and the depots stand where this map has flat ground, not on their own islands; see MENU['background']."""
import math
from missions import U, F, CV, PL, ALLIED, JAPANESE

J = 'Japan\\SEA\\'; A = 'USA\\SEA\\'
CLASSES = {
    'Essex': (256, 'MotherShipGen', A + 'Essex-class'), 'Independence': (298, 'MotherShipGen', A + 'Bogue-class'), 'EnterpriseAA': (957, 'MotherShipGen', A + 'Yorktown-class'),
    'Iowa': (15, 'DestroyerGen', A + 'Iowa-class'), 'Atlanta': (17, 'DestroyerGen', A + 'Atlanta-class'), 'Gato': (30, 'SubmarineGen', A + 'Gato-class Submarine'),
    'TypeB': (81, 'SubmarineGen', J + 'Submarine TypeB w Jake'), 'Agano': (71, 'DestroyerGen', J + 'Agano-class'), 'KatoriCR': (964, 'DestroyerGen', J + 'Agano-class'),
    'Mutsuki': (362, 'DestroyerGen', J + 'Fubuki-class'), 'Minekaze': (75, 'DestroyerGen', J + 'Minekaze-class'), 'FleetOilerJ': (85, 'DestroyerGen', J + 'Japan Tanker'),
    'TroopTransJ_light': (224, 'DestroyerGen', J + 'Troop Transport Light-class'),
}
FORTS = {'gumicsonak': (129, 'Landforts\\Accessories\\Rubber lifeboat')}


def own(name, cls, x, z, hdg, gui, **kw): return U(name, cls, x, z, hdg, ALLIED, 'USA', gui, player=True, **kw)
def foe(name, cls, x, z, hdg, gui, **kw): return U(name, cls, x, z, hdg, JAPANESE, 'Japan', gui, **kw)
def air(name, cls, x, z, y, hdg, wing, equip=None): return dict(PL(name, cls, x, z, y, hdg, ALLIED, 'USA', wing), player=True, equip=equip)
def zero(name, x, z, y, hdg, wing=3, cls='Zero', equip=None): return dict(PL(name, cls, x, z, y, hdg, JAPANESE, 'Japan', wing), equip=equip)


BIG, LIGHT = [('Hellcat', 30), ('Helldiver', 15), ('Avenger', 15)], [('Hellcat', 20), ('Avenger', 9)]
SKATE = [own('Skate', 'Gato', 6450, 15650, 212, 'USS Skate', speed=0.0)]
FLEET = [   # Task Force 58, one group stands for three: 16 km (32 on the map) east of the lagoon
    CV('Enterprise', 'EnterpriseAA', 22000, 1000, 0, ALLIED, 'USA', 'USS Enterprise', [('Hellcat', 30), ('Dauntless', 15), ('Avenger', 15)], player=True, speed=8.0),
    CV('Essex', 'Essex', 22700, 300, 0, ALLIED, 'USA', 'USS Essex', BIG, player=True, speed=8.0), CV('Intrepid', 'Essex', 22700, 1700, 0, ALLIED, 'USA', 'USS Intrepid', BIG, player=True, speed=8.0),
    CV('Cabot', 'Independence', 22000, -400, 0, ALLIED, 'USA', 'USS Cabot', LIGHT, player=True, speed=8.0),
    own('SanDiego', 'Atlanta', 21400, 1700, 0, 'USS San Diego'), own('SanFrancisco', 'NewOrleans', 23400, 1000, 0, 'USS San Francisco'),
    own('Owen', 'Fletcher', 20900, 700, 0, 'USS Owen'), own('Stembel', 'Fletcher', 21200, -700, 0, 'USS Stembel'), own('TheSullivans', 'Fletcher', 22200, 2600, 0, 'USS The Sullivans'),
    own('StephenPotter', 'Fletcher', 23700, 2200, 0, 'USS Stephen Potter'), own('Hickox', 'Fletcher', 23500, -500, 0, 'USS Hickox'),
]
HUNTERS = [   # Task Group 50.9, stage 4: the two battleships hunt, the cruisers close the North Pass
    own('NewJersey', 'Iowa', 15500, 17500, 290, 'USS New Jersey', hidden=True), own('Iowa', 'Iowa', 16300, 17200, 290, 'USS Iowa', hidden=True),
    own('Izard', 'Fletcher', 14600, 18300, 290, 'USS Izard', hidden=True), own('Charrette', 'Fletcher', 14900, 17000, 290, 'USS Charrette', hidden=True),
    own('Minneapolis', 'NewOrleans', 8800, 17000, 270, 'USS Minneapolis', hidden=True), own('NewOrleans', 'NewOrleans', 9500, 16700, 270, 'USS New Orleans', hidden=True),
    own('Bradford', 'Fletcher', 8100, 17600, 270, 'USS Bradford', hidden=True),
]
# what lies in the lagoon: name, class, text, place. The five of the north anchorage raise steam in stage 3 and run for the North Pass
ANCHORED = [('AikokuMaru', 'TroopTransJ_light', 'Aikoku Maru', 5200, -200, 135), ('FujikawaMaru', 'CargoTransJ', 'Fujikawa Maru', 3700, -1150, 200), ('RioDeJaneiroMaru', 'TroopTransJ_light', 'Rio de Janeiro Maru', 3800, -2100, 180),
            ('SanFranciscoMaru', 'CargoTransJ', 'San Francisco Maru', 4600, 500, 130), ('NippoMaru', 'CargoTransJ', 'Nippo Maru', 3000, -1200, 260), ('HeianMaru', 'TroopTransJ_light', 'Heian Maru', 4200, 3700, 80),
            ('ShinkokuMaru', 'FleetOilerJ', 'Shinkoku Maru', -1700, 3200, 90), ('HokiMaru', 'CargoTransJ', 'Hoki Maru', 3400, 3600, 70), ('KiyosumiMaru', 'TroopTransJ_light', 'Kiyosumi Maru', -2500, 3200, 90),
            ('YamagiriMaru', 'CargoTransJ', 'Yamagiri Maru', 2500, 3000, 60), ('Fumizuki', 'Mutsuki', 'Fumizuki', -1200, 5800, 60), ('Tachikaze', 'Minekaze', 'Tachikaze', 2300, -3600, 30)]
RUNNERS = [('UnkaiMaru', 'CargoTransJ', 'Unkai Maru No. 6', 1400, 9500, 60), ('HanakawaMaru', 'CargoTransJ', 'Hanakawa Maru', 2100, 9100, 60), ('ShotanMaru', 'CargoTransJ', 'Shotan Maru', 2800, 9500, 60),
           ('FujisanMaru', 'FleetOilerJ', 'Fujisan Maru', 3400, 9000, 60), ('MomokawaMaru', 'CargoTransJ', 'Momokawa Maru', 4100, 9500, 60)]
LAGOON = [foe(n, c, x, z, h, g, speed=0.0) for n, c, g, x, z, h in ANCHORED + RUNNERS]
OUTSIDE = [   # stage 1: the cruiser Agano leaves by the North Pass, two boats guard it
    foe('Agano', 'Agano', 5300, 12300, 355, 'Agano', hidden=True, speed=8.0), foe('Oite', 'Yunagi', 5700, 12900, 355, 'Oite', hidden=True, speed=8.0),
    foe('Chaser_1', 'JapPT', 4300, 14300, 90, 'CH-28', hidden=True, speed=5.0, torp=False), foe('Chaser_2', 'JapPT', 7600, 13700, 270, 'CH-33', hidden=True, speed=5.0, torp=False),
    # stage 4: the training cruiser Katori and her convoy, already past the pass
    foe('Katori', 'KatoriCR', -1500, 20500, 300, 'Katori', hidden=True, speed=5.5), foe('Maikaze', 'Kagero', -900, 19800, 300, 'Maikaze', hidden=True, speed=5.5),
    foe('Nowaki', 'Kagero', -2300, 21100, 300, 'Nowaki', hidden=True, speed=5.5), foe('AkagiMaru', 'TroopTransJ_light', -1000, 20900, 300, 'Akagi Maru', hidden=True, speed=5.5),
    foe('ShonanMaru', 'JapPT', -1900, 20000, 300, 'Shonan Maru No. 15', hidden=True, speed=5.5, torp=False),
    # stage 7: two submarines on Intrepid's way east
    foe('IBoat_1', 'TypeB', 29500, 5500, 225, 'I-Boat', hidden=True, speed=4.0), foe('IBoat_2', 'TypeB', 30500, 500, 280, 'I-Boat', hidden=True, speed=4.0),
]
AIR = [air('Sweep_%d' % (i + 1), 'Hellcat', 10800, z, 1300 + 60 * i, 270, 5) for i, z in enumerate((-2500, -500, 1500, 3500))]                                  # stage 2
for w in range(3):                                                                                                                                          # stage 3: three strikes
    AIR += [air('Dive_%d' % (w + 1), 'Helldiver', 10800, -1800, 1500, 270, 5, 1), air('Bomb_%d' % (w + 1), 'Avenger', 10900, 300, 1000, 270, 5, 2),
            air('Torp_%d' % (w + 1), 'Avenger', 10900, 2400, 600, 270, 3, 1), air('Cover_%d' % (w + 1), 'Hellcat', 10300, 1300, 1700, 270, 3)]
AIR += [air('Night_%d' % (i + 1), 'Avenger', 10200, 6600 - 900 * i, 260, 250, 3, 2) for i in range(4)]                                                         # stage 7: twelve Avengers of Enterprise
AIR += [air('Dawn_1', 'Helldiver', 10800, -2600, 1500, 270, 5, 1), air('Dawn_2', 'Helldiver', 10800, 2600, 1500, 270, 5, 1), air('Dawn_3', 'Avenger', 10900, 600, 700, 270, 5, 2),
        air('Dawn_4', 'Avenger', 10900, -900, 600, 270, 3, 1), air('Dawn_5', 'Hellcat', 10400, 1500, 1700, 270, 5, 1), air('Dawn_6', 'Helldiver', 11000, 4200, 1500, 260, 5, 1)]       # Dawn_6: the flyers who were picked up
FIELDS = {'Param': (57, 1546), 'Eten': (3014, -2243), 'Moen': (6057, 421)}
AIR += [zero('Zero_%s_%d' % (n, i + 1), x + (0, 500, -400, 300, 100)[i], z + (0, 300, 500, -500, 700)[i], 400 + 120 * i, 90) for n, (x, z) in FIELDS.items() for i in range(5)]     # 1, 2: stage 2; 3, 4: stage 3; 5: stage 7
AIR += [zero('Kate_%d' % (i + 1), 17500 - 150 * i, z, 230 + 20 * i, h, 3, 'Kate', 1) for i, (z, h) in enumerate([(1500, 90), (-3800, 60), (6500, 120), (-600, 85), (4000, 105)])]                                                    # stage 6
AIR += [zero('Snooper', 14200, -2500, 700, 75, 1, 'Betty')]
GROUND = [F('Tank_%d' % (i + 1), 'oiltank_big', x, z, 0, JAPANESE, 'Japan') for i, (x, z) in enumerate([(6200, -2200), (6300, -2200), (6200, -2300), (6300, -2300)])]
RAFTS = [dict(F('Raft_%d' % (i + 1), 'gumicsonak', x, z, 40 * i, 'Neutral', 'USA'), hidden=True, y=0.0, afloat=True) for i, (x, z) in enumerate([(19300, 3000), (18200, 1600), (18300, -300), (19400, -1700)])]


def _guns(isle, coast, flak):
    return dict({'Coastal Gun %02d' % n: ('Gun_%s_%d' % (isle, n), None) for n in coast}, **{'Heavy AA %02d' % n: ('AA_%s_%d' % (isle, n), None) for n in flak})
SMALL = ('kishangar', 'building14', 'hangar_a_long2', 'hangar_a_opened', 'BarakkD', 'BarakkE', 'Tent_01', 'Tent_03', 'Tent_04', 'Raktar_01', 'Raktar_02', 'radiotower', 'watertank', 'dlc_controltower1')
KEEP = dict(
    lands={'Landscape 03': dict(children=dict({'Airfield2': ('Field_Eten', None), 'Multi Hangar 1': ('Hangar_Eten', None)}, **_guns('Eten', (2, 3), (1, 2, 3))), tag=' Eten', scenery=[(SMALL, 3050, -2240, 500, 14)]),
           'Landscape 06': dict(children=dict({'Airfield5': ('Field_Param', None), 'Multi Hangar 1': ('Hangar_Param', None)}, **_guns('Param', (1, 2, 3), (1, 2, 3))), tag=' Param', scenery=[(SMALL, 57, 1546, 600, 25)]),
           'Landscape 08': dict(children={'JapAF': ('Field_Moen', None), 'Multi Hangar 1': ('Hangar_Moen', None)}),
           'Shipyard_Landscape': dict(children=_guns('Dublon', (1, 2, 3), (1, 2, 3)), tag=' Dublon', scenery=[(SMALL + ('tank_1',), 5250, 3600, 400, 15)])},
    top={'Shipyard Entity CB3': 'Japanese', 'Shipyard Object CB3': 'Japanese', 'ShipyardPath CB3': None})

RING = [(round(23800 - 1800 * math.cos(math.radians(30 * i))), round(1000 + 1800 * math.sin(math.radians(30 * i)))) for i in range(12)]                            # the carriers' round: corners of 30 degrees
MISSION = dict(
    id='WW2TRUK', key='truk', script='newmis/ww2_truk', template='missions/usn/usn_13_truk',
    border=(100000, 100000), title='Truk: Operation Hailstone', side='allied', group='allies', units=SKATE + FLEET + HUNTERS + LAGOON + OUTSIDE + AIR, forts=GROUND + RAFTS, keep=KEEP,
    paths={'TRUK_Round': RING, 'TRUK_Home': [(27500, 3500), (31000, 4500), (36000, 5000)], 'TRUK_Agano': [(5300, 13000), (5100, 15000), (4700, 18000), (4300, 23000)],
           'TRUK_Beat1': [(4300, 14300), (6300, 14500), (6500, 14100), (4500, 13900)], 'TRUK_Beat2': [(7600, 13700), (6900, 15300), (6600, 15200), (7200, 13700)],
           'TRUK_Run1': [(3000, 10700), (5200, 12000), (4800, 15000), (3500, 24000)], 'TRUK_Run2': [(3600, 10300), (5600, 12000), (5400, 15000), (4500, 24000)],
           'TRUK_West': [(-3500, 21200), (-9000, 21500), (-20000, 20500)], 'TRUK_NorthWest': [(-3300, 22200), (-7500, 26000), (-15000, 33000)], 'TRUK_North': [(-2300, 22500), (-3500, 27000), (-5000, 38000)],
           'TRUK_Hunt': [(8000, 18500), (2000, 20700), (-6000, 22500)], 'TRUK_Guard': [(9500, 15800), (8000, 14600), (8600, 16600)], 'TRUK_Escape': [(-6000, 23000), (-14000, 25500), (-26000, 28000)]},
    points={'Lookout': (6000, 14900), 'NorthPass': (5500, 11800), 'Lagoon': (3500, 1500), 'FleetArea': (23800, 1000)},
    date=(1944, 2, 17), pos=(0.150, 0.107), picture='fe/missions/WW2TRUK.dds', movie='movies/Footage_USN14.bik',
    player_classes={30: 1, 957: 1, 256: 2, 298: 1, 17: 1, 294: 3, 23: 8, 15: 2, 26: 34, 38: 30, 113: 44},
)

MENU = {'WW2TRUK': dict(
    name='Truk: Operation Hailstone', shortname='Operation Hailstone',
    helpline="SIDE MISSION - STRIKE ON A STRATEGIC BASE##Wear down the Japanese base at Truk step by step: a submarine at the pass, the fighter sweep, strikes in an order you choose, a hunt at sea, a night at the rafts and the general attack. (US Navy, February 1944)",
    background="February 1944. The lagoon of Truk is the main Japanese base in the central Pacific. Task Force 58 has come to put it out of action in two days. You will change your place several times. First the submarine Skate feels her way to the North Pass and looks into the lagoon. At dawn the Hellcats sweep the sky. Then you choose what the bombers strike first, and there is not time for everything: airfields you destroy send no fighters and no torpedo planes; without fuel the ships leave slowly; without the submarine base no I-boat waits for your carriers. What escapes through the North Pass meets the battleships. After dark pick up the flyers who came down at sea, guard the carriers, and finish the base with the night strike and the general attack.##Changes to history: this map has flat ground on few islands, so the airfields, the fuel tanks and the submarine base stand near their real places, not on them. Three days are put into one mission, and one carrier group stands for three. Which ships ran for the North Pass is our choice, and destroyers pick up the flyers; in history submarines and floatplanes did. Two I-boats wait only in this mission. Skate hit Agano far out at sea, not at the pass, and her look into the lagoon is our addition.##Models: the transports stand for the auxiliary cruisers and the submarine tender, one cargo ship for all other freighters, a patrol boat for the submarine chasers and for the trawler Shonan Maru No. 15. Enterprise is shown as she looked in 1945, and the Avengers show no radar.",
    debriefing="On 17 and 18 February 1944 Task Force 58 sank about 200,000 tons of shipping at Truk: some thirty merchant ships and auxiliaries. Skate had torpedoed the cruiser Agano on 16 February, and she sank early the next morning. The cruisers Naka and Katori and four destroyers were lost as well. Only the destroyer Nowaki escaped the battleships, although their shells fell close to her at a distance of about 32 km. More than 200 Japanese aircraft were destroyed. The Americans lost 25 aircraft. A single torpedo plane hit Intrepid in the night, killed eleven of her crew and jammed her rudder. In the same night twelve Avengers of Enterprise bombed the ships by radar, the first strike of this kind from an American carrier.",
    p=['Sink 12 of the 24 Japanese ships (patrol boats do not count)', 'Put at least two of the three airfields out of action', 'Keep at least three of the four carriers afloat', 'Keep at least one of the two battleships afloat'],
    s=['Sink the cruiser Agano', 'Burn all four fuel tanks', 'Destroy the submarine base', 'Sink the cruiser Katori', 'Pick up at least three of the four raft crews', 'Bring Intrepid through the night without a torpedo hit'],
    hints=["Skate sees best at periscope depth. Go slowly, stay away from the patrol boats and look into the lagoon first.",
           'In the strike stages Enter changes the main target. All squadrons you do not fly go for it.',
           'Airfields first: every one you destroy sends no more fighters, and fewer torpedo planes come at night.',
           'Burning fuel tanks slow down the ships that run for the North Pass. The battleships catch them more easily.',
           'Stop a destroyer next to a raft for some seconds to take the crew aboard. Crews you save fly again in the general attack.',
           'Shoot down the lone scout plane in the evening. If it reports the carriers, one more group of torpedo planes comes.'],
    h=['Sink the destroyer Nowaki'], hh=['One fast ship escaped the battleships in history.'],
)}

FLIGHT = dict(think='luaTruk_think', own=['Skate', 'NewJersey', 'Enterprise'], foe=['Katori', 'FujikawaMaru'], prio=['Katori'], stand=8000, nomove=False)
