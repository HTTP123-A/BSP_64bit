"""r3_esper.py - B20.12 NEWMIS3 (round 3): Battle of Cape Esperance, 11-12 October 1942, US side (night).
Map: Guadalcanal + Savo (terrain of usn_05, as WW2SAVO / WW2TASS). Savo spans about x -6800..-1700, z 3800..9200; Guadalcanal's north coast runs
from Cape Esperance (~(-12000, -2300)) south-east past Tassafaronga (~(-2500, -8900)) to (3000, -14900) (Lunga side; the land tile ends there).
Rear Admiral Goto's bombardment group (three heavy cruisers, two destroyers) comes down from the north-west, past the west side of Savo, to
shell Henderson Field from off Lunga (point Bombard). Rear Admiral Scott's Task Force 64 (two heavy, two light cruisers, five destroyers, one
column) steams south-west across Goto's course: it crosses the Japanese T. Distances: history x 0.31 (Helena's radar contact at ~25 km ->
7.8 km in the script). Goto's ships start 10.4 km from the nearest US ship (heavy cruiser guns 9.1 km)."""
from missions import U, column, ALLIED, JAPANESE

# ---- classes not yet in missions.CLASSES (enum ShipClasses id, global.enums of game_clean_b207)
CLASSES = {
    'Benson': (367, 'DestroyerGen', 'USA\\SEA\\Fletcher-class'),       # Benson 1941
    'Fubuki': (73, 'DestroyerGen', 'Japan\\SEA\\Fubuki-class'),        # Fubuki 1942
}

# Task Force 64 in one column, course 225 (south-west): van destroyers, the four cruisers, rear destroyers. Farenholt (DD-491) and Laffey
# (DD-459) were Benson-class; Duncan (DD-485), Buchanan (DD-484) and McCalla (DD-488) Gleaves-class.
ESPER_US = column([('Farenholt', 'Benson', 'USS Farenholt'), ('Duncan', 'Gleaves', 'USS Duncan'), ('Laffey', 'Benson', 'USS Laffey'),
                   ('SanFrancisco', 'NewOrleans', 'USS San Francisco'), ('Boise', 'Brooklyn', 'USS Boise'),
                   ('SaltLakeCity', 'Pensacola', 'USS Salt Lake City'), ('Helena', 'Brooklyn', 'USS Helena'),
                   ('Buchanan', 'Gleaves', 'USS Buchanan'), ('McCalla', 'Gleaves', 'USS McCalla')], -9000, 10000, 225, 400, ALLIED, 'USA', speed=10.0)
for u in ESPER_US:
    u['player'] = True                      # the whole task force is the player's (switch ship); San Francisco (flag) is selected first
    u['crew'] = 'Regular'
# Goto's Cruiser Division 6 in column, course 135 (south-east), the destroyers on either beam of Aoba
ESPER_IJN = column([('Aoba', 'PACK3_Aoba', 'Aoba'), ('Furutaka', 'GIFT_Furutaka', 'Furutaka'), ('Kinugasa', 'PACK3_Aoba', 'Kinugasa')],
                   -19000, 14000, 135, 500, JAPANESE, 'Japan', speed=15.0, stance='HoldFire')
ESPER_IJN += [U('Fubuki', 'Fubuki', -19850, 13150, 135, JAPANESE, 'Japan', 'Fubuki', follow='Aoba', speed=15.0, stance='HoldFire'),
              U('Hatsuyuki', 'Fubuki', -18150, 14850, 135, JAPANESE, 'Japan', 'Hatsuyuki', follow='Aoba', speed=15.0, stance='HoldFire')]
for u in ESPER_IJN:
    u['crew'] = 'Veteran'                   # Cruiser Division 6 had fought at Savo Island two months before

MISSION = dict(
    id='WW2CESP', key='esper', script='newmis/ww2_cape_esperance', template='missions/COTP-USN/usn_05_guadalcanal_1st_battle',
    border=(46000, 40000), title='Battle of Cape Esperance', side='allied', group='allies',
    units=ESPER_US + ESPER_IJN,
    paths={'GotoRoute': [(-19000, 14000), (-12500, 7500), (-9500, 2500), (-5500, -2000), (-2500, -5300), (0, -8300), (2500, -11500)],
           'ScottRoute': [(-9000, 10000), (-12000, 7000), (-16000, 3000)]},
    points={'Bombard': (2500, -11500), 'Withdraw': (-20000, 16500)},
    date=(1942, 10, 11), pos=(0.466, 0.744), picture='fe/missions/WW2CESP.dds', movie='movies/Footage_USN02.bik',
    player_classes={367: 2, 296: 3, 294: 1, 252: 2, 297: 1},
)

MENU = {'WW2CESP': dict(
    name='Battle of Cape Esperance',
    shortname='Cape Esperance',
    helpline="SIDE MISSION - NIGHT SURFACE ACTION##Lead Rear Admiral Scott's Task Force 64 against a Japanese cruiser force coming to shell Henderson Field. (US Navy, 11 October 1942)",
    background="Night of 11 October 1942, off Cape Esperance. Japanese cruisers led by Aoba are heading for Guadalcanal to shell Henderson Field. Admiral Scott's US cruisers San Francisco and Helena are in their path. Intercept the Japanese before they can bring the airfield under fire.",
    debriefing="Helena's radar found Goto's ships at 25 kilometres, and Scott's column crossed their T. Goto took the American ships for his own "
               "reinforcement group and ordered recognition signals instead of gunfire; he was mortally wounded on Aoba's bridge. Furutaka and "
               "the destroyer Fubuki were sunk and Aoba was wrecked, but Kinugasa hit back hard and Boise was badly damaged by a fire in her "
               "forward magazines. The destroyer Duncan, caught between the two lines, was lost, and Farenholt was hit by both sides. Cape "
               "Esperance was the first American victory in a night surface action, but the Japanese reinforcement group landed its troops "
               "and guns, and two nights later battleships shelled Henderson Field.",
    p=['Stop the bombardment: no Japanese cruiser may reach the waters off Lunga Point', 'Sink at least two Japanese ships, at least one of them a cruiser'],
    s=["Sink Aoba, Admiral Goto's flagship", 'Do not lose a cruiser'],
    hints=["Helena's radar sees the Japanese long before they see you. Cross their course and open fire together: cross the T.",
           'Admiral Goto thinks your ships are his own reinforcement group. His ships hold their fire for a short time after you open fire.',
           'Kinugasa and the destroyer Hatsuyuki react faster than the others. Watch for their torpedoes.',
           'If a Japanese cruiser reaches the waters off Lunga Point, it will shell Henderson Field and the mission fails.'],
    h=['Do not lose a destroyer'],
    hh=['Keep your destroyers together in the dark.'],
)}

FLIGHT = dict(think='luaEsper_think',
              own=['Farenholt', 'Duncan', 'Laffey', 'SanFrancisco', 'Boise', 'SaltLakeCity', 'Helena', 'Buchanan', 'McCalla'],
              foe=['Aoba', 'Furutaka', 'Kinugasa', 'Fubuki', 'Hatsuyuki'],
              prio=['Aoba', 'Furutaka', 'Kinugasa'], stand=3000, nomove=False)
