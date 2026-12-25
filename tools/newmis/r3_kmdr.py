"""r3_kmdr.py - round-3 mission WW2KMDR: Battle of the Komandorski Islands, 26 March 1943 (US Navy date; 27 March local), US side, day.
Open sea (scene of challenge 8, as WW2RPLT / WW2DMST). Rear Admiral McMorris' Task Group 16.6 (two cruisers, four destroyers) meets
Vice Admiral Hosogaya's Fifth Fleet (four cruisers, four destroyers) escorting two transports to Attu. Game coords: x east, z north.
The US group comes up from the south, Hosogaya's cruisers screen the convoy further north; Attu lies off the east edge, Paramushiro
(Hosogaya's base) off the north-west. History: first contact 07:30, the Japanese opened fire at about 20,000 yd at 08:40, then a 3.5-hour
retreating gun battle; scale plan x 0.31, compressed into <= 25 min of game time (tools/newmis/lua/ww2_komandorski.lua)."""
from missions import U, F, column, ALLIED, JAPANESE

# only the classes missions.CLASSES does not have yet (Pensacola, Takao, Kuma, CargoTransJ are there)
CLASSES = {
    'Omaha': (368, 'DestroyerGen', 'USA\\SEA\\Atlanta-class'),
    'Benson': (367, 'DestroyerGen', 'USA\\SEA\\Fletcher-class'),
    'Farragut': (288, 'DestroyerGen', 'USA\\SEA\\Farragut-class'),
    'Myoko': (293, 'DestroyerGen', 'Japan\\SEA\\Mogami-class'),
    'Nagara': (383, 'DestroyerGen', 'Japan\\SEA\\Kuma-class'),
    'ariake': (306, 'DestroyerGen', 'Japan\\SEA\\Fubuki-class'),
    'Akatsuki': (275, 'DestroyerGen', 'Japan\\SEA\\Akatsuki-class'),
}

# Task Group 16.6 in column behind the flagship Richmond, course 015 (scouting north at dawn)
TG166 = column([('Richmond', 'Omaha', 'USS Richmond'), ('Bailey', 'Benson', 'USS Bailey'), ('Coghlan', 'Benson', 'USS Coghlan'),
                ('SaltLakeCity', 'Pensacola', 'USS Salt Lake City'), ('Dale', 'Farragut', 'USS Dale'), ('Monaghan', 'Farragut', 'USS Monaghan')],
               -1500, -9000, 15, 450, ALLIED, 'USA', lead_player=True, speed=10.0)
for u in TG166:
    u['player'] = True
    u['crew'] = 'Regular'
TG166[3]['crew'] = 'Veteran'            # Salt Lake City: Cape Esperance, October 1942
# Hosogaya's main body: Nachi (flag), Maya, Tama, Abukuma, Wakaba, Hatsushimo, Ikazuchi in column, course 100 (towards Attu)
FIFTH = column([('Nachi', 'Myoko', 'Nachi'), ('Maya', 'Takao', 'Maya'), ('Tama', 'Kuma', 'Tama'), ('Abukuma', 'Nagara', 'Abukuma'),
                ('Wakaba', 'ariake', 'Wakaba'), ('Hatsushimo', 'ariake', 'Hatsushimo'), ('Ikazuchi', 'Akatsuki', 'Ikazuchi')],
               1500, 4000, 100, 450, JAPANESE, 'Japan', speed=9.0, stance='HoldFire')
for u in FIFTH:
    u['crew'] = 'Regular'
# the convoy further north-east: two transports and the destroyer Inazuma
CONVOY = [U('AsakaMaru', 'CargoTransJ', 8000, 9000, 105, JAPANESE, 'Japan', 'Asaka Maru', speed=6.0, stance='HoldFire'),
          U('SakitoMaru', 'CargoTransJ', 7517, 9129, 105, JAPANESE, 'Japan', 'Sakito Maru', follow='AsakaMaru', speed=6.0, stance='HoldFire'),
          U('Inazuma', 'Akatsuki', 8300, 8300, 105, JAPANESE, 'Japan', 'Inazuma', follow='AsakaMaru', speed=6.0, stance='HoldFire', crew='Regular')]

MISSION = dict(
    id='WW2KMDR', key='kmdr', script='newmis/ww2_komandorski', template='missions/chg/chg_8_persicope',
    border=(42000, 42000), title='Battle of the Komandorski Islands', side='allied', group='allies',
    units=TG166 + FIFTH + CONVOY,
    paths={'ConvoyRoute': [(8000, 9000), (12000, 7500), (16000, 4500), (19000, 2500)],
           'HosoRoute': [(1500, 4000), (6000, 3000), (11000, 1500)]},
    points={'Attu': (19000, 2500), 'Paramushiro': (-18500, 18000)},
    date=(1943, 3, 26), pos=(0.660, -0.550), picture='fe/missions/WW2KMDR.dds', movie='movies/Footage_USN07.bik',
    player_classes={297: 1, 368: 1, 367: 2, 288: 2},
)

MENU = {'WW2KMDR': dict(
    name='Battle of the Komandorski Islands',
    shortname='Komandorski Islands',
    helpline="SIDE MISSION - SURFACE ACTION##Command Rear Admiral McMorris' cruisers and destroyers against a Japanese force twice their size in the Bering Sea. (US Navy, 26 March 1943)",
    background="26 March 1943, Bering Sea. Japanese transports are carrying supplies to Attu under escort by the heavy cruisers Nachi and Maya. Admiral McMorris has the US cruisers Salt Lake City and Richmond and four destroyers. Turn the convoy back and keep Salt Lake City afloat.",
    debriefing="For three and a half hours the two forces fought a running gun battle at long range, the Americans retreating to the west. "
               "Nachi was hit early on her bridge, a turret and her torpedo mounts. Salt Lake City was hit again and again, and shortly before "
               "noon salt water in her fuel stopped her engines: she lay dead in the water while the destroyers Bailey, Coghlan and Monaghan "
               "made a torpedo attack through the Japanese fire to cover her. Just then Hosogaya, short of fuel and ammunition and expecting "
               "American bombers from Amchitka, broke off and withdrew, and the transports turned back with him. It was one of the last daylight "
               "gun battles of the war fought by surface ships alone, without aircraft or submarines. The Japanese never again tried to reinforce "
               "Attu by surface ship; Hosogaya was relieved of his command, and in May the Americans retook the island.",
    p=['Turn back the convoy: no Japanese transport may reach Attu', 'USS Salt Lake City must survive'],
    s=["Hit Nachi hard: bring Hosogaya's flagship below half hull", 'Do not lose a destroyer'],
    hints=['The Japanese heavy cruisers outgun you and slightly outrange you: fight at long range and keep moving.',
           'Do not run head-on at the Japanese line: their cruisers and destroyers carry long-range torpedoes.',
           "Concentrate your fire on Nachi, Hosogaya's flagship: if she is badly hit, he may lose heart.",
           'Hosogaya is short of fuel and ammunition and fears American bombers: hold him off long enough and he will turn back.'],
    h=['Sink one of the Japanese transports'],
    hh=['Look behind the cruiser screen.'],
)}

FLIGHT = dict(think='luaKmdr_think',
              own=['Richmond', 'Bailey', 'Coghlan', 'SaltLakeCity', 'Dale', 'Monaghan'],
              foe=['Nachi', 'Maya', 'Tama', 'Abukuma', 'Wakaba', 'Hatsushimo', 'Ikazuchi', 'Inazuma', 'AsakaMaru', 'SakitoMaru'],
              prio=['Nachi', 'Maya'], stand=7500, nomove=False)
