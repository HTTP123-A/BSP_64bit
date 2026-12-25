"""r4_dunk.py - WW2DUNK: Dunkirk, Operation Dynamo, 1 June 1940, British side (dunkirk, 25.12.2026).
Scene: a stretch of the stock Guadalcanal north coast (template prcpijn_08) that runs WSW - ENE like the coast from Dunkirk to La Panne: sea in the north,
a low wide beach, no palms. The template's battle is stripped. Sky, light and calm grey sea come from the stock scene multi/scene12 (extras.py: donor).
x 9600..12200 = harbour and beach, the East Mole stands at (10000, -5550) and runs 470 m to the north-west; the ground there is 0 .. -10 m.
The stage version (tools/missionkit/missions/ww2_dunkirk.json, lua/ww2_dunkirk.own.lua) goes over the plain script when the missionkit layer runs.
Stand-ins, named in the briefing: HMS Icarus is shown by the Tribal class, the personnel ships by the US light troop transport, coasters by a cargo ship,
trawlers and little ships by the game's fishing and rescue boats and yachts, He 111 by the G3M, Bf 109 E by the 109 T, the S-boats by the Japanese patrol
boat, British soldiers by marines."""
import math
from missions import U, F, PL, ALLIED, JAPANESE

E, C = 'USA\\SEA\\', 'Japan\\SEA\\'
CLASSES = {
    'PACK3_Icarus': (265, 'DestroyerGen', E + 'Clemson-class'), 'TroopTransUS_light': (234, 'DestroyerGen', E + 'USTroopTransport'),
    'CargoTransUS': (37, 'DestroyerGen', E + 'US Cargo Transport'), 'Trawler': (988, 'DestroyerGen', C + 'Rescue'), 'Fishingboat': (246, 'DestroyerGen', C + 'Fishingboat'),
    'SmallFisher': (989, 'DestroyerGen', C + 'Fishingboat'), 'Rescue': (96, 'DestroyerGen', C + 'Rescue'), 'Yacht': (95, 'DestroyerGen', C + 'Yacht'),
    'GermanType7': (193, 'SubmarineGen', C + 'German Type VII submarine'),
}
NO_UNITLIB = ('Trawler', 'Fishingboat', 'SmallFisher', 'Rescue', 'Yacht')   # civil boats the game's own scenes place although unitlib has no line for them
P, L = 'Landforts\\Piers\\', 'Landforts\\'
FORTS = {
    'molo_fa_c_long_b': (584, P + 'Pier, Wooden, Long2'), 'gumicsonak': (129, L + 'Accessories\\Rubber lifeboat'), 'borult_csonak': (128, L + 'Accessories\\Overcast boat'),
    'buoy': (212, L + 'Accessories\\Buoy'), 'Us_truck': (464, L + 'Vehicles\\US Truck'), 'Tent_01': (115, L + 'Houses\\Tent - Tent01'),
    'homokzsak_kupac1': (729, L + 'Accessories\\Sandbag, Lots 01'), 'light_aa_us_sandbag': (629, 'USA\\LAND\\Light AA, Sandbag, US'),
    'sydney_houses_01': (662, L + 'Houses\\House, Sydney 01'), 'sydney_houses_02': (668, L + 'Houses\\House, Sydney 02'), 'sydney_houses_08': (681, L + 'Houses\\House, Sydney 08'),
    'sydney_houses_09': (687, L + 'Houses\\House, Sydney 09'), 'Raktar_D': (557, L + 'Houses\\Storage, 04'),
}


def own(name, cls, x, z, hdg, gui, player=False, speed=0.0, **kw): return U(name, cls, x, z, hdg, ALLIED, 'GB', gui, player=player, speed=speed, **kw)
def foe(name, cls, x, z, hdg, gui, **kw): return U(name, cls, x, z, hdg, JAPANESE, 'German', gui, hidden=True, **kw)
def raf(name, x, z, hdg, wing, y=900): return PL(name, 'Hurricane', x, z, y, hdg, ALLIED, 'GB', wing)


def raid(name, cls, n, x, z, y, hdg, wing=3, equip=0):
    """n squadrons side by side, 450 m apart: name1 .. name<n>"""
    return [dict(PL('%s%d' % (name, i + 1), cls, x + 320 * i, z - 320 * i, y + 60 * i, hdg, JAPANESE, 'German', wing), equip=equip) for i in range(n)]


FLEET = [
    own('Icarus', 'PACK3_Icarus', 9300, -4100, 60, 'HMS Icarus', player=True, speed=6.0),
    own('Vanquisher', 'VampireCR', 8300, -3450, 60, 'HMS Vanquisher', speed=6.0), own('Windsor', 'VampireCR', 11900, -2700, 60, 'HMS Windsor', speed=6.0),
    own('RoyalDaffodil', 'TroopTransUS_light', 9620, -5080, 331, 'Royal Daffodil'), own('LadyOfMann', 'TroopTransUS_light', 9960, -4990, 331, 'Lady of Mann'),
]
LITTLE = [   # they come over the horizon in stage 2, from Ramsgate
    ('Sundowner', 'Yacht', 'Sundowner'), ('MasseyShaw', 'Rescue', 'Massey Shaw'), ('NewBritannic', 'Fishingboat', 'New Britannic'), ('Elvin', 'Yacht', 'Elvin'),
    ('Endeavour', 'Fishingboat', 'Endeavour'), ('Letitia', 'SmallFisher', 'Letitia'), ('Resolute', 'Rescue', 'Resolute'), ('Tamzine', 'SmallFisher', 'Tamzine')]
WAVES = [U(n, c, 8700 - 230 * (i % 4) + 90 * (i // 4), -2200 + 120 * (i % 4) + 330 * (i // 4), 145, ALLIED, 'GB', g, hidden=True, speed=5.0) for i, (n, c, g) in enumerate(LITTLE)]
WAVES += [U(n, 'Trawler', 7550 - 260 * i, -2000 + 160 * i, 145, ALLIED, 'GB', g, hidden=True, speed=5.0) for i, (n, g) in enumerate((('Fyldea', 'HMT Fyldea'), ('Olvina', 'HMT Olvina'), ('Saon', 'HMT Saon')))]
WAVES += [U(n, 'CargoTransUS', 6800 - 420 * i, -1100 + 260 * i, 145, ALLIED, 'GB', g, hidden=True, speed=6.0) for i, (n, g) in enumerate((('DorrienRose', 'Dorrien Rose'), ('Levenwood', 'Levenwood')))]
WAVES += [raf('RafRed%d' % (i + 1), 4200 - 400 * i, 1500 + 300 * i, 120, 3) for i in range(2)] + [raf('RafLone', 4600, 1200, 120, 1, 700)]
SEA = [foe('U62', 'GermanType7', 10500, -700, 190, 'U-62', speed=3.0), foe('U60', 'GermanType7', 12900, 700, 215, 'U-60', speed=3.0)]
SEA += [foe('SBoatA%d' % (i + 1), 'JapPT', 15600 + 160 * i, 2300 + 260 * i, 240, 'S-boat', torp=True, speed=12.0) for i in range(2)]
# torpedo boats and a submarine at the way out, whichever route is taken: the same boats, seaward of the end of each route (hidden; only those of the chosen route come)
WAYOUT = {'X': ((8500, 3500, 215), (9300, 3300, 225)), 'Y': ((12000, 4100, 205), (12800, 3800, 220)), 'Z': ((4700, -900, 160), (5000, -400, 170))}
SEA += [foe('U9%s' % r, 'GermanType7', *s, 'U-9', speed=3.0) for r, (s, _) in WAYOUT.items()]
SEA += [foe('SBoat%s%d' % (r, i + 1), 'JapPT', b[0] + 170 * i, b[1] + 120 * i, b[2], 'S-boat', torp=True, speed=12.0) for r, (_, b) in WAYOUT.items() for i in range(3)]
STUKA, HE, ME = dict(cls='Ju87D5', wing=3, equip=1), dict(cls='Nell', wing=3, equip=1), dict(cls='Bf109T', wing=3)
AIR = raid('LevelA', n=2, x=16500, z=-7600, y=1500, hdg=280, **HE) + raid('StukaA', n=3, x=16000, z=-8200, y=1400, hdg=290, **STUKA) + raid('StrafeA', n=2, x=17000, z=-5200, y=500, hdg=268, **ME)
AIR += raid('StukaB', n=3, x=16000, z=-8200, y=1400, hdg=290, **STUKA) + raid('StrafeB', n=2, x=17000, z=-5200, y=500, hdg=268, **ME)
AIR += raid('LevelB', n=2, x=16500, z=-7600, y=1500, hdg=280, **HE) + raid('StukaC', n=2, x=16000, z=-8200, y=1400, hdg=290, **STUKA)
AIR += raid('StukaD', n=3, x=16000, z=-8200, y=1400, hdg=290, **STUKA) + raid('StrafeC', n=2, x=17000, z=-5200, y=500, hdg=268, **ME) + raid('LevelC', n=2, x=16500, z=-7600, y=1500, hdg=280, **HE)
AIR += raid('StukaE', n=2, x=18800, z=-7000, y=1400, hdg=300, **STUKA) + raid('StukaX', n=3, x=17800, z=-3000, y=1400, hdg=290, **STUKA)
AIR += raid('StrafeZ', n=2, x=14500, z=-10500, y=500, hdg=300, **ME)

MOLE = (10000.0, -5550.0, 331.0)                                             # foot, direction
MX, MZ = math.sin(math.radians(MOLE[2])), math.cos(math.radians(MOLE[2]))
def mole(s, side=0.0): return round(MOLE[0] + MX * s + MZ * side, 1), round(MOLE[1] + MZ * s - MX * side, 1)   # s m from the foot, side m to the right
GB = dict(party=ALLIED, race='GB'); NO = dict(party='Neutral', race=None)
def prop(*a): return dict(F(*a, **NO), prop=True)                              # scenery no script names
GROUND = [dict(F('Mole_%02d' % (i + 1), 'molo_fa_c_long_b', *mole(24 + 47 * i), MOLE[2] - 90, **NO), y=0.0, legs=10.4, deck=3.3) for i in range(10)]
GROUND += [F('BeachGun_%d' % (i + 1), 'light_aa_us_sandbag', x, z, 330, stance='FreeFire', **GB) for i, (x, z) in enumerate(((10700, -5330), (11300, -4960), (11900, -4500)))]
GROUND += [F('CoastGun_%d' % (i + 1), 'coastal_gun_jap', x, z, 20, JAPANESE, 'German', stance='FreeFire') for i, (x, z) in enumerate(((1900, -5350), (2030, -5450), (2160, -5550)))]
GROUND += [F('Tank_%d' % (i + 1), 'oiltank_big', x, z, 0, **NO) for i, (x, z) in enumerate(((9369, -6334), (9269, -6395), (9425, -6173)))]
TOWN = [(9544, -6134), (9546, -6216), (9605, -5990), (9618, -6121), (9749, -5931), (9710, -6044), (9823, -5999), (9803, -6068), (9939, -5918), (9900, -6018), (9997, -5870), (10093, -5735),
        (10124, -5806), (10104, -5907), (10176, -5674), (10201, -5778), (10307, -5838), (10403, -5545), (10369, -5766), (10600, -5560), (10672, -5522), (10795, -5355), (10868, -5280), (10885, -5382),
        (11046, -5283), (11174, -5242), (11252, -5241), (11336, -5069), (11453, -5024), (11549, -5076), (11646, -4885), (11742, -4915), (11819, -4741), (11906, -4781), (12016, -4641), (12101, -4470)]
KIND = ('sydney_houses_01', 'sydney_houses_09', 'sydney_houses_02', 'sydney_houses_09', 'sydney_houses_08', 'Raktar_D')
GROUND += [prop('House_%02d' % (i + 1), KIND[i % len(KIND)], x, z, (37 * i) % 360) for i, (x, z) in enumerate(TOWN)]
TRUCKS = [(10260, -5485), (10370, -5430), (10590, -5294), (10920, -5128), (11140, -4953), (11250, -4887), (11360, -4826), (11580, -4680), (11690, -4595), (11910, -4434), (12020, -4345)]
GROUND += [prop('Truck_%02d' % (i + 1), 'Us_truck', x, z, (70 * i) % 360) for i, (x, z) in enumerate(TRUCKS)]
GROUND += [prop('Bags_%d' % (i + 1), 'homokzsak_kupac1', x, z, 330) for i, (x, z) in enumerate(((10480, -5348), (11030, -5029), (11470, -4742), (11800, -4520)))]
GROUND += [prop('Tent_%d' % (i + 1), 'Tent_01', x, z, 40 * i) for i, (x, z) in enumerate(((10700, -5250), (10810, -5190), (11700, -4640)))]
def sea(name, cls, x, z, hdg=0, **kw): return dict(F(name, cls, x, z, hdg, **NO), y=0.0, afloat=True, **kw)
GATES = {'GateX': (9100, -1500), 'GateY': (10600, -2000), 'GateZ': (8300, -2500)}
EXITS = {'ExitX': (7700, 2300), 'ExitY': (11300, 2900), 'ExitZ': (5000, -2400)}   # Z is the shortest way and Y the longest, as in 1940
GROUND += [sea('Buoy_' + n, 'buoy', *p, prop=True) for n, p in list(GATES.items()) + list(EXITS.items())] + [sea('Raft', 'gumicsonak', 10700, -3300, 40, hidden=True)]   # the script brings it when the pilot is down
GROUND += [sea('Hulk_%d' % (i + 1), 'borult_csonak', x, z, 60 * i, prop=True) for i, (x, z) in enumerate(((10400, -4700), (11100, -4800), (11500, -4500), (9300, -5300), (11900, -4250)))]

A = [(11060, -4965), (11000, -5000), (10940, -5040), (10880, -5075), (10820, -5115), (10760, -5135), (10700, -5170), (10640, -5210), (10580, -5245), (10520, -5285), (10460, -5320), (10400, -5360),
     (10340, -5395), (10280, -5435), (10220, -5450), (10160, -5490), (10100, -5510)]
B = [(12120, -4235), (12060, -4270), (12000, -4310), (11940, -4345), (11880, -4385), (11820, -4440), (11760, -4495), (11700, -4535), (11640, -4570), (11580, -4610), (11520, -4665), (11460, -4700),
     (11400, -4740), (11340, -4775), (11280, -4815), (11220, -4870), (11160, -4910), (11100, -4945)]
# dense where ships lie off the beach (the game draws a man up to 500 m away): 120 men, 20 m from row to row
MEN = [dict(name='Men_Beach', pts=A[A.index((10760, -5135)):], rows=34, columns=2, speed=2.0), dict(name='Men_East', pts=B[8:], rows=26, columns=2, speed=2.0)]

MISSION = dict(
    id='WW2DUNK', key='dunk', script='newmis/ww2_dunkirk', template='missions/COTP-IJN/PRCPIJN/prcpijn_08_defend_guadalcanal',
    border=(64000, 52000), title='Dunkirk: Operation Dynamo', side='allied', group='allies', units=FLEET + WAVES + SEA + AIR, forts=GROUND,
    donor='missions/multi/scene12', max_wave=100, effects='StukaSiren,MoreRealGiantSmoke', men=MEN,
    command=[dict(name='Bastion', cls='Headquarter', x=10700, z=-5420, hdg=330, **GB), dict(name='MaloPost', cls='CommandPost', x=11700, z=-4950, hdg=330, **GB)],
    paths={'DUN_WatchWest': [(8300, -3450), (8900, -2700), (8000, -2000)], 'DUN_WatchEast': [(11900, -2700), (13000, -1900), (12000, -1500)],
           'DUN_Raf': [(9000, -3600), (11800, -3000), (12600, -1500), (9600, -1800)]},
    points=dict(GATES, Assembly=(9600, -2600), YTurn=(12000, -400), **EXITS),
    date=(1940, 6, 1), pos=(-3.0, 1.3), picture='fe/missions/WW2DUNK.dds', movie='movies/Footage_USN07.bik', player_classes={265: 1, 959: 2},
)

MENU = {'WW2DUNK': dict(
    name='Dunkirk: Operation Dynamo', shortname='Operation Dynamo',
    helpline="SIDE MISSION - BRING THEM HOME##Guard the mole, take the last men aboard and cover the ships home. (Royal Navy, June 1940)",
    background="June 1940. An army waits on the sand at Dunkirk with the sea in front of it and the enemy behind it. The docks are burning; only the long wooden mole and the open beach are left. You command the destroyer HMS Icarus. Guard the ships while they load, wait for the little ships from England, then go in yourself for the last groups. How long you stay is your decision: a ship lying still is the best target. At the end choose a route and cover the ships home. Every ship that sinks takes the men aboard with her.##Changes to history: the events of 29 May to 1 June are put into one day, numbers and distances are smaller, and the torpedo boats attack by day.##Models: HMS Icarus (I class) is shown by the Tribal class, the personnel ships by a troop transport, the little ships by fishing boats and yachts, the level bombers by the G3M, the German torpedo boats by a patrol boat.",
    debriefing="Between 27 May and 4 June 1940, 338,226 men were landed in England: 239,555 from the harbour and 98,671 from the beaches. 861 ships took part and 243 of them were sunk, among them six British destroyers. The last ship, HMS Shikari, left at 3:40 on 4 June. About 40,000 French soldiers, who had held the line, had to stay behind.",
    p=['Bring at least 4,000 men home', 'Bring Royal Daffodil or Lady of Mann home above half hull', 'Shoot down at least 12 enemy planes', 'Sink at least one submarine',
       'Choose a route and bring the ships past the safe line'],
    s=['Bring 5,200 men home', 'Bring 6,500 men home', 'Stop at the mole and take the last groups aboard', 'Sink two submarines', 'Bring both personnel ships home above half hull'],
    hints=['A ship takes men aboard only when she is near the mole or the beach and almost still.', 'A hit stops the loading for a while. Do not stay when the dive bombers come.',
           'Route Z is short but passes the coast guns, X is watched from the air, Y is long. Torpedo boats and a submarine wait at the end of each.'],
    h=['Pick up the pilot of the last fighter'], hh=['One fighter stays when the others turn for home.'],
)}

FLIGHT = dict(think='luaDunk_think', own=['Icarus', 'RoyalDaffodil', 'LadyOfMann'], foe=['U62'], prio=['Icarus'], stand=2500, nomove=False)

# train 6, 25.12: three flights, a careful, an average and a careless player: all lost, both personnel ships sunk at the mole after 320, 342 and 2,347 s. Set "release" in ww2_dunkirk.json again with it
HELD = 'no player has won it yet'
