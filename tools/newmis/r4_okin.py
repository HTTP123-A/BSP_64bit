"""r4_okin.py - WW2OKIN: Okinawa, Operation Iceberg, 1 April 1945, US side - the pilot mission on a big map (bigmap1, 24.12).
Scene: the stock Okinawa map (template usn_14_battle_of_okinawa, border 97 x 61 km engine = 194 x 122 km shown). Of the template battle only the
bases named in `keep` stay. The stage version (tools/missionkit/missions/ww2_okinawa.json) has five stages and checkpoints and goes over the plain
script lua/ww2_okinawa.lua when the missionkit layer runs. Waves are hidden units of this scene.
Stand-ins, named in the briefing: no Kerama Islands on this map (the outer guns stand on the south-west coast), I-boats are all Type B, the
attack transports are the game's troop transport, the picket submarine Threadfin (Balao class) is a Gato."""
from missions import U, F, CV, PL, ALLIED, JAPANESE

J = 'Japan\\SEA\\'; A = 'USA\\SEA\\'
CLASSES = {
    'Essex': (256, 'MotherShipGen', A + 'Essex-class'), 'Independence': (298, 'MotherShipGen', A + 'Bogue-class'),
    'PACK3_NewMexico': (260, 'DestroyerGen', A + 'PACK3_NewMexico-class'), 'PACK3_Colorado': (259, 'DestroyerGen', A + 'PACK3_Colorado-class'),
    'Cleveland': (18, 'DestroyerGen', A + 'Cleveland-class'), 'TroopTransUS_light': (234, 'DestroyerGen', A + 'USTroopTransport'),
    'Gato': (30, 'SubmarineGen', A + 'Gato-class Submarine'), 'TypeB': (81, 'SubmarineGen', J + 'Submarine TypeB w Jake'),
    'Yamato1945': (255, 'DestroyerGen', J + 'Yamato-class'), 'Agano': (71, 'DestroyerGen', J + 'Agano-class'),
    'Akizuki': (14, 'DestroyerGen', J + 'Fubuki-class'), 'Kamikazeboat': (43, 'TBoatGen', "USA\\SEA\\PT Boat 80' Elco"),
}


def own(name, cls, x, z, hdg, gui, **kw): return U(name, cls, x, z, hdg, ALLIED, 'USA', gui, player=True, **kw)
def foe(name, cls, x, z, hdg, gui, **kw): return U(name, cls, x, z, hdg, JAPANESE, 'Japan', gui, hidden=True, **kw)


BIG, LIGHT = [('Hellcat', 30), ('Helldiver', 15), ('Avenger', 15)], [('Hellcat', 20), ('Avenger', 9)]
FLEET = [   # Task Force 58: three carriers and their screen, 20 km out
    CV('Hornet', 'Essex', -27000, -9000, 30, ALLIED, 'USA', 'USS Hornet', BIG, player=True, speed=8.0),
    CV('Bennington', 'Essex', -27900, -9500, 30, ALLIED, 'USA', 'USS Bennington', BIG, player=True, speed=8.0),
    CV('BelleauWood', 'Independence', -26600, -10000, 30, ALLIED, 'USA', 'USS Belleau Wood', LIGHT, player=True, speed=8.0),
    own('Harrison', 'Fletcher', -26300, -8000, 30, 'USS Harrison'), own('McKee', 'Fletcher', -28100, -8300, 30, 'USS McKee'),
    own('Murray', 'Fletcher', -25700, -9500, 30, 'USS Murray'), own('Ringgold', 'Fletcher', -28500, -10400, 30, 'USS Ringgold'),
    # Task Force 54: the bombardment group. Tennessee's guns reach 10.9 km, the shore batteries' 5.5 km
    own('Tennessee', 'PACK3_NewMexico', -19250, -12800, 90, 'USS Tennessee'), own('WestVirginia', 'PACK3_Colorado', -19850, -12800, 90, 'USS West Virginia'),
    own('SanFrancisco', 'NewOrleans', -19350, -13700, 90, 'USS San Francisco'), own('Birmingham', 'Cleveland', -19950, -13700, 90, 'USS Birmingham'),
    own('Twiggs', 'Fletcher', -19350, -12000, 90, 'USS Twiggs'), own('PaulHamilton', 'Fletcher', -19950, -12000, 90, 'USS Paul Hamilton'),
    # Task Force 51: the transports wait for their escort
    own('Sarasota', 'TroopTransUS_light', -14000, -14600, 0, 'USS Sarasota', speed=0.0), own('Sherburne', 'TroopTransUS_light', -14500, -14900, 0, 'USS Sherburne', speed=0.0),
    own('Clinton', 'TroopTransUS_light', -13500, -14900, 0, 'USS Clinton', speed=0.0), own('Burleigh', 'TroopTransUS_light', -14500, -15500, 0, 'USS Burleigh', speed=0.0),
    own('CharlesCarroll', 'TroopTransUS_light', -13500, -15500, 0, 'USS Charles Carroll', speed=0.0),
    own('Bush', 'Fletcher', -15100, -14100, 0, 'USS Bush', speed=0.0), own('Colhoun', 'Fletcher', -12900, -14100, 0, 'USS Colhoun', speed=0.0),
    own('Threadfin', 'Gato', -19500, 9000, 0, 'USS Threadfin', speed=0.0),
]
WAVES = [   # stage 2: I-boats on the transports' way north
    foe('I44', 'TypeB', -9000, -5500, 220, 'I-44', speed=4.0), foe('I47', 'TypeB', -14000, -2500, 180, 'I-47', speed=4.0),
    foe('I53', 'TypeB', -11000, 500, 180, 'I-53', speed=4.0), foe('I56', 'TypeB', -17000, -6500, 150, 'I-56', speed=4.0),
    foe('I58', 'TypeB', -7000, -1500, 220, 'I-58', speed=4.0),
    # stage 4: the Yamato force, 7 April
    foe('Yamato', 'Yamato1945', -14000, 21500, 180, 'Yamato', speed=11.0), foe('Yahagi', 'Agano', -14000, 20500, 180, 'Yahagi', speed=11.0),
    foe('Fuyutsuki', 'Akizuki', -13000, 21000, 180, 'Fuyutsuki', speed=11.0), foe('Suzutsuki', 'Akizuki', -15000, 21000, 180, 'Suzutsuki', speed=11.0),
    foe('Isokaze', 'Kagero', -13000, 22000, 180, 'Isokaze', speed=11.0), foe('Hamakaze', 'Kagero', -15000, 22000, 180, 'Hamakaze', speed=11.0),
    foe('Yukikaze', 'Kagero', -13500, 22900, 180, 'Yukikaze', speed=11.0), foe('Kasumi', 'Shiratsuyu', -14500, 22900, 180, 'Kasumi', speed=11.0),
]
for w in range(2):          # stage 3: suicide boats, two waves of four from each yard
    for i in range(4):
        WAVES.append(foe('ShinyoN%d%d' % (w + 1, i + 1), 'Kamikazeboat', 2600 - 400 * w, 1700 + 200 * i, 270, 'Shinyo', torp=False))
        WAVES.append(foe('ShinyoS%d%d' % (w + 1, i + 1), 'Kamikazeboat', 4100 - 300 * w, -2700 + 200 * i, 270, 'Shinyo', torp=False))
for i in range(3): WAVES.append(PL('Zero%d' % (i + 1), 'Zero', 4300 + 500 * i, 6000, 900, 270, JAPANESE, 'Japan', 3))
KAMI = ('KamikazeZero', 'KamikazeVal', 'KamikazeJudy', 'KamikazeZero')
for r in range(6):          # stage 5: raids from Kyushu, over the north edge
    for i in range(4):
        WAVES.append(PL('Kami%d%d' % (r + 1, i + 1), KAMI[i], -18000 + 3000 * (r % 3) + 500 * i, 30200, 900 + 60 * i, 180, JAPANESE, 'Japan', 1))

GROUND = [F('Battery_%d' % (i + 1), 'coastal_gun_jap', x, z, h, JAPANESE, 'Japan', stance='FreeFire') for i, (x, z, h) in enumerate(
    [(-5750, -11600, 300), (-6260, -12400, 285), (-6580, -13000, 270), (-6460, -13700, 260), (-6130, -14400, 260), (-4190, -8300, 280)])]
GROUND += [F('Lookout_1', 'watchtower', -5900, -14800, 270, JAPANESE, 'Japan'), F('Lookout_2', 'watchtower', -3700, -8400, 280, JAPANESE, 'Japan')]
GROUND += [F('Depot_%d' % (i + 1), 'oiltank_big', x, z, 0, JAPANESE, 'Japan') for i, (x, z) in enumerate([(4000, 2700), (3800, 2300), (5300, -1600), (5450, -1700)])]

def _ja(new, *old): return {('%s, Japanese %s' % (k, n)): ('%s_%d' % (new, i + 1), None) for i, (k, n) in enumerate(old)}
HOUSES = ('okinawa_house_01', 'okinawa_house_02', 'okinawa_house_03', 'okinawa_house_05', 'japanese_house_01', 'japanese_house_02', 'japanese_house_03', 'japanese_house_04', 'BarakkD',
          'Raktar_D', 'building10', 'building14', 'Hangar_new1', 'Hangar_new2', 'radiotower', 'watertank', 'Stat_val_closed', 'Stat_kate', 'daru-c')
KEEP = dict(
    children=dict({n: None for n in ('AirField01', 'AirField02', 'Hangar 02', 'Hangar_Airfield02', 'Shipyard01', 'Shipyard02', 'Hangar_Shipyard02', 'CommandStation_South')}, **{'Hangar 01': 'Japanese'},
                  **_ja('Gun_North', ('Coastal Gun', '05'), ('Coastal Gun', '02'), ('Coastal Gun', '15')), **_ja('Gun_Centre', ('Coastal Gun', '10'), ('Coastal Gun', '07')),
                  **_ja('Gun_Shuri', ('Coastal Gun', '13'), ('Coastal Gun', '12'), ('Coastal Gun', '11')), **_ja('AA_North', *[('Heavy AA', n) for n in ('02', '04', '03', '23')]),
                  **_ja('AA_Centre', *[('Heavy AA', n) for n in ('09', '16')]), **_ja('AA_Shuri', *[('Heavy AA', n) for n in ('15', '13', '11')])),
    scenery=[(HOUSES, 3700, 3700, 900, 30), (HOUSES, 3500, 2500, 600, 15), (HOUSES, 5150, -2300, 800, 20), (HOUSES, 100, -5900, 900, 30)],
    top=dict({'PTHangar - SINGLE 01': 'Japanese', 'ExitPath_Shipyard01': None, 'ExitPath_Shipyard02': None},
             **{'LandingPoint_South%s' % n: None for n in ('05', '06', '07', '08', '10', '11', '12', '15', '18', '19')}))

MISSION = dict(
    id='WW2OKIN', key='okin', script='newmis/ww2_okinawa', template='missions/COTP-USN/usn_14_battle_of_okinawa',
    border=(97000, 61000), title='Okinawa: Operation Iceberg', side='allied', group='allies', units=FLEET + WAVES, forts=GROUND, keep=KEEP,
    # one straight leg for Task Force 54, the first point just before the end: at a corner the leader of a slow formation follows the engine's turning circle round and round instead of going on (flights P1, P2, R3); its course must not meet that of the transports
    paths={'OKI_BombardIn': [(-13000, -12800), (-12800, -12800)], 'OKI_BombardNorth': [(-4700, -100), (-4600, 100)],
           'OKI_BombardBeach': [(-3500, 1400), (-3300, 1500)], 'OKI_BombardSouth': [(-6000, -500), (-7800, -3000), (-6500, -4500)],
           'OKI_TransportNorth': [(-13700, -13700), (-12500, -8500), (-9000, -2500)], 'OKI_TransportWait': [(-9000, -3000), (-7800, -3000)],
           'OKI_TransportLand': [(-7000, -3500), (-1600, -5000)], 'OKI_CarrierNorth': [(-26000, -7000), (-24000, -1000), (-23000, 1000)],
           'OKI_CarrierLoop': [(-23000, 1000), (-22000, 5000), (-26000, 5000), (-26000, 0)],
           'OKI_YamatoWest': [(-14500, 20000), (-18000, 13000), (-15000, 3000), (-8500, -2500)], 'OKI_YamatoMid': [(-14000, 20000), (-13000, 12000), (-8500, -2500)],
           'OKI_YamatoEast': [(-13000, 20000), (-6500, 14000), (-5500, 5000), (-8500, -2500)]},
    points={'FleetNorth': (-9000, -2500), 'FireNorth': (-4600, 100), 'BeachWait': (-7800, -3000), 'Landing': (-1600, -5000), 'YamatoGoal': (-8500, -2500)},
    date=(1945, 4, 1), pos=(-0.047, 0.066), picture='fe/missions/WW2OKIN.dds', movie='movies/Footage_USN14.bik',
    player_classes={256: 2, 298: 1, 260: 1, 259: 1, 294: 1, 18: 1, 23: 8, 234: 5, 30: 1},
)

MENU = {'WW2OKIN': dict(
    name='Okinawa: Operation Iceberg', shortname='Operation Iceberg',
    helpline="SIDE MISSION - INVASION ON A BIG MAP##Lead the fleet through the landing on Okinawa: battles, quiet searches and the last sortie of Yamato. (US Navy, April 1945)",
    background="April 1945. Operation Iceberg is the last great landing of the war. The sea around Okinawa is wide, and you do not fight all the time: battles and quiet searches take turns, and the clock runs faster while nothing happens. First silence the guns that guard the approach. Then bring the transports north through waters where submarines wait. Strike the airfields, the fuel tanks and the suicide-boat yards: what you destroy there will be missing from the last battle. Find the battleship Yamato, which sails from the Inland Sea on a voyage without return, stop her, and take the Japanese headquarters.##Changes to history: the outer guns stand on the south-west coast because this map has no Kerama Islands, and the events of a week are put into one day. The gun duel with Yamato is an assumption: in reality, aircraft sank her on 7 April 1945, before she reached Okinawa.##Models: Tennessee is shown as her class looked in 1941, the attack transports by the light troop transport, USS Threadfin (Balao class) by the Gato class, all Japanese submarines by Type B, and Kasumi (Asashio class) by the Shiratsuyu class.",
    debriefing="The landing on 1 April met little resistance on the beaches, but the battle for Okinawa lasted until 22 June. On 7 April carrier aircraft caught Yamato north of the island; she went down with most of her crew, and with her Yahagi and four of the eight destroyers. Kamikaze attacks sank more than thirty American ships during the campaign and damaged several hundred. Okinawa was the last large battle of the Pacific War.",
    p=['Destroy at least five of the eight outer positions: batteries and lookout posts', 'Keep at least three of the five transports afloat', 'Keep at least two of the three carriers afloat',
       'Knock out at least four of the eight installations: airfields, fuel tanks, boat yards', 'Find the Yamato force', 'Take or destroy the Japanese headquarters', 'Sink Yamato'],
    s=['Sink the Japanese submarines', 'Destroy both airfields', 'Destroy all four fuel tanks'],
    hints=["Your battleships outrange the shore guns: stop about 16 km (on the map) from the coast.",
           'A contact report gives only a direction and a rough distance: send a destroyer there, slow down and listen.',
           'Every fuel tank you burn leaves one ship of the Yamato force in port; every airfield you destroy means fewer kamikazes.',
           'Search for Yamato with scout planes to the north; the submarine Threadfin is already waiting there.'],
    h=['Sink every ship of the Yamato force'], hh=['They have fuel for one way only.'],
)}

FLIGHT = dict(think='luaOkin_think', own=['Hornet', 'Tennessee', 'Sarasota'], foe=['Yamato', 'Yahagi'], prio=['Yamato'], stand=9000, nomove=False)
