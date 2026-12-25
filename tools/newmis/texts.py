"""texts.py - English menu texts of the new missions (lockit FE.mtree_<id>_*), and the section labels of the Single Player page.
Mission (Lua) texts are the NMT tables of tools/newmis/lua/*.lua (lockit missionglobals.newmis_<key>_<name>).
Translations: tools/newmis/loc.tsv (translation memory: one row per English text, columns ja, zh-TW, th, vi; empty = English shows).
'##' = a new line (the game's own texts use it)."""

MENU = {
    'WW2SAVO': {
        'name': 'Battle of Savo Island',
        'shortname': 'Savo Island',
        'helpline': "SIDE MISSION - NIGHT SURFACE ACTION##Lead Admiral Mikawa's cruisers in a surprise night attack on the Allied screen off Guadalcanal. (Japan, 9 August 1942)",
        'background': "August 1942. US Marines have landed on Guadalcanal and Tulagi, and their transports are still unloading off Lunga Point. "
                      "Vice Admiral Gunichi Mikawa has gathered every ship he could find at Rabaul: the heavy cruisers Chokai, Aoba, Kako, Kinugasa and "
                      "Furutaka, the light cruisers Tenryu and Yubari and the destroyer Yunagi. Two Allied cruiser groups guard the passages on either side "
                      "of Savo Island, with two picket destroyers further out. Slip past the pickets in the dark, strike the southern group, then turn on "
                      "the northern group before it can react. Our crews are trained for night fighting and our Type 93 torpedoes outrange anything the "
                      "Allies have.##Models: Tenryu is shown by a Kuma-class cruiser, HMAS Canberra (County class) by the York-class model and the "
                      "Bagley-class destroyers by Mahan-class ships.",
        'debriefing': "In about forty minutes Mikawa's cruisers sank HMAS Canberra and the US heavy cruisers Vincennes, Quincy and Astoria and damaged "
                      "Chicago, for light damage to their own ships. It was the worst defeat of the US Navy in a fair fight at sea. Mikawa did not go "
                      "on to attack the transports: fearing American carrier aircraft at dawn, he withdrew to the north-west, and the Marines on "
                      "Guadalcanal kept their supplies.",
        'p': ['Sink at least three of the five Allied heavy cruisers', 'Chokai must survive'],
        's': ['Do not lose a cruiser', 'Sink all five Allied heavy cruisers'],
        'hints': ['Keep clear of the picket destroyers Blue and Ralph Talbot: if one sees you, the whole Allied screen is warned.',
                  'The Allied ships hold their fire until they see you close by or are hit. Open with a torpedo spread.',
                  'Your Type 93 torpedoes run far and fast: launch them before the enemy turns towards you.',
                  'You have 40 minutes before dawn brings the American carrier aircraft.'],
    },
    'WW2RPLT': {
        'name': 'Battle of the River Plate',
        'shortname': 'River Plate',
        'helpline': "SIDE MISSION - SURFACE ACTION##Command Commodore Harwood's three cruisers against the pocket battleship Admiral Graf Spee. (Royal Navy, 13 December 1939)",
        'background': "December 1939. The German pocket battleship Admiral Graf Spee has sunk nine merchant ships in the South Atlantic and the Indian "
                      "Ocean. Commodore Henry Harwood guessed that she would make for the rich shipping off the River Plate, and he was right: at dawn "
                      "on 13 December his Force G sights her smoke. Graf Spee carries six 11-inch guns and outranges every ship you have. Harwood's "
                      "plan is to split his force so that she must divide her fire: the heavy cruiser Exeter attacks from one side, the light cruisers "
                      "Ajax and Achilles from the other. Close the range quickly, hit her hard and do not let her escape.##Models: Exeter is shown by "
                      "the York-class model (her own class), Ajax and Achilles by the Leander-class model (their own class).",
        'debriefing': "Exeter was battered out of the fight with most of her guns silenced, and Ajax lost her two after turrets, but Graf Spee had been "
                      "hit many times. Captain Langsdorff broke off the action and ran for neutral Montevideo. Unable to repair his ship in the 72 "
                      "hours allowed, and believing that a much larger British force was waiting outside, he scuttled Graf Spee in the River Plate "
                      "estuary on 17 December. The first great naval battle of the war was a British victory.",
        'p': ['Damage Admiral Graf Spee until she breaks off the action', 'Keep at least two of your three cruisers afloat'],
        's': ['Sink Admiral Graf Spee before she reaches the River Plate'],
        'hints': ['Graf Spee can aim her main guns at only one target at a time: attack her from two sides.',
                  'Your cruisers are faster than Graf Spee: close in to where your guns hit hard.',
                  'Torpedoes can finish her off once she is slowed.',
                  'If Exeter is badly hit, pull her back: you need two cruisers afloat.'],
    },
    'PW02': {
        'name': 'Chumonchin Chan',
        'shortname': 'Chumonchin Chan',
        'helpline': 'POST-WAR CAMPAIGN P02 - SURFACE ACTION##USS Juneau, HMS Jamaica and HMS Black Swan meet North Korean torpedo boats off the east coast of Korea. (US Navy / Royal Navy, 2 July 1950)',
        'background': "Korea, 2 July 1950. A week after the North Korean invasion, the anti-aircraft cruiser USS Juneau, the cruiser HMS Jamaica and "
                      "the sloop HMS Black Swan are steaming along the east coast to shell the coastal road the enemy army is using. At dawn four "
                      "torpedo boats come out from under the coast, while two gunboats escort a column of ships loaded with ammunition for the front. "
                      "Beat off the torpedo attack, then stop the ammunition ships before they reach the harbour.##Models: Juneau (a modified "
                      "Atlanta-class cruiser) is shown by the Atlanta-class model and Jamaica (Colony class) by the Leander-class model; the sloop "
                      "Black Swan and the Soviet-built G-5 torpedo boats have their own models, and the gunboats are shown by the G-5 model.",
        'debriefing': "Three of the four torpedo boats were sunk by the cruisers' gunfire; the fourth escaped under the coast. Later that morning "
                      "Juneau went after the ammunition ships and sank most of them close inshore. It was one of the very few surface actions of the "
                      "Korean War: the small North Korean navy never again came out to fight the United Nations warships.",
        'p': ['Sink at least three of the four torpedo boats', 'USS Juneau and HMS Jamaica must survive'],
        's': ['Sink at least four of the six ammunition ships before they reach the harbour', 'HMS Black Swan must survive'],
        'hints': ['The torpedo boats attack in pairs: turn your bows towards them to make yourselves a narrow target.',
                  'Fast boats are hard to hit at long range: let them close, then use every gun.',
                  'The ammunition ships are slow but hug the coast: do not let them reach the harbour.',
                  'Black Swan is small: keep her behind the cruisers.'],
    },
}

# Single Player page: the two side sections get room for the Royal Navy, the Kriegsmarine ... (lockit labels of layer 21, changed here)
LABELS = {
    'FE.main_usn_dlc': 'Side Missions - Allies', 'FE.main_usn_dlc_title': 'Side Missions - Allies',
    'FE.main_usn_dlc_help': 'Allied side: other versions, what-ifs, bonus, by date',
    'FE.main_ijn_dlc': 'Side Missions - Japan & Axis', 'FE.main_ijn_dlc_title': 'Side Missions - Japan & Axis',
    'FE.main_ijn_dlc_help': 'Japanese and Axis side: other versions, what-ifs, bonus, by date',
}
# the Post-War row (exe work as branch trainrow: row key 7 -> page 8 -> group 6); written now so the exe change only needs the keys
POSTWAR_LABELS = {
    'FE.main_postwar': 'Post-War Campaign', 'FE.main_postwar_title': 'Post-War Campaign',
    'FE.main_postwar_help': 'Korea, Taiwan Strait, Suez - the last gun and torpedo battles',
}

# ---- round 2 (newmis2, 23.12)
MENU.update({
    'WW2TASS': {
        'name': 'Battle of Tassafaronga',
        'shortname': 'Tassafaronga',
        'helpline': "SIDE MISSION - NIGHT DESTROYER ACTION##Lead Rear Admiral Tanaka's eight destroyers against an American cruiser force off Guadalcanal. (Japan, 30 November 1942)",
        'background': "November 1942. The army on Guadalcanal is starving. Rear Admiral Raizo Tanaka's destroyers run supplies down the Slot at night: "
                      "drums of food and medicine, roped together, are pushed overboard off Tassafaronga for the soldiers to haul ashore. Tonight eight "
                      "destroyers make the run, six of them loaded with drums and carrying fewer reload torpedoes. But an American force of five cruisers "
                      "and six destroyers is waiting off the coast, with radar. If they come, drop the drums, turn towards the enemy and attack with "
                      "torpedoes: our Type 93s run far and fast, and in the dark the enemy can only see our gun flashes.##Models: Naganami, Makinami and "
                      "Takanami are shown by the Yugumo-class model (their own class), Kagero, Kuroshio and Oyashio by the Kagero-class model, Kawakaze and "
                      "Suzukaze by the Shiratsuyu-class model; USS Maury (Gridley class) by a Benham-class ship.",
        'debriefing': "Takanami, the ship nearest to the Americans, drew their gunfire and was sunk. The other destroyers turned and fired more than forty "
                      "torpedoes. Minneapolis, New Orleans, Pensacola and Northampton were all hit; Northampton sank and the other three were out of the "
                      "war for most of a year. Tanaka lost one destroyer. Tassafaronga was the last great victory of the Japanese destroyer force, though "
                      "the drums did not reach the army that night.",
        'p': ['Put at least two of the five American cruisers out of action (sunk or below half hull)', 'Keep at least four of your eight destroyers afloat'],
        's': ['Sink at least one American cruiser', 'Do not lose more than one destroyer'],
        'hints': ['The Americans see you first on radar, but they wait before opening fire: use those minutes to launch torpedoes.',
                  'Takanami sails nearest to the enemy and will draw their fire.',
                  'Fire torpedoes at the cruisers, then turn away: gun duels favour the enemy.',
                  'A cruiser below half hull stops fighting and counts as out of action.'],
    },
    'WW2DMST': {
        'name': 'Battle of the Denmark Strait',
        'shortname': 'Denmark Strait',
        'helpline': "SIDE MISSION - BATTLESHIP ACTION##Command Bismarck and Prinz Eugen against HMS Hood and HMS Prince of Wales between Iceland and Greenland. (Kriegsmarine, 24 May 1941)",
        'background': "May 1941, Operation Rheinubung. The new battleship Bismarck and the heavy cruiser Prinz Eugen are breaking out into the Atlantic "
                      "to attack the convoys from America. The British cruisers Norfolk and Suffolk found them in the Denmark Strait and have shadowed "
                      "them through the night. Now, at dawn, smoke appears on the port beam: the battlecruiser Hood, pride of the Royal Navy, and the "
                      "brand-new battleship Prince of Wales are closing at full speed. Hood is fast and powerful but old, with thin deck armour. "
                      "Admiral Lutjens' orders are to avoid battle, but there is no way round. Fight them off and keep Bismarck fit to raid.##"
                      "Models: Bismarck, Prinz Eugen, Hood and Prince of Wales are shown by their own classes, Norfolk and Suffolk (County class) by the "
                      "York-class model.",
        'debriefing': "At 06:00, eight minutes after the first shot, a shell from Bismarck's fifth salvo reached Hood's after magazines. She blew up and "
                      "sank in three minutes; only three of her 1,418 men survived. Prince of Wales, hit seven times and with her new turrets failing, "
                      "turned away under smoke. But Bismarck had been hit three times, and one shell had opened her fuel tanks to the sea. Lutjens "
                      "made for France. Three days later the Home Fleet caught her, and Bismarck was sunk on 27 May.",
        'p': ['Sink HMS Hood', 'Bismarck must survive'],
        's': ['Sink or drive off HMS Prince of Wales', "Keep Bismarck's hull above 80%"],
        'hints': ['Hood first fires at Prinz Eugen, mistaking her for Bismarck: use those minutes to hit Hood hard.',
                  "Hood's deck armour is thin: once she is damaged, any hit may reach a magazine.",
                  "Bismarck's guns outrange Hood's: open fire as soon as you can.",
                  'The two cruisers astern only shadow you: leave them alone.'],
    },
    'PW04': {
        'name': 'Sitting Ducks',
        'shortname': 'Wolmi-do',
        'helpline': 'POST-WAR CAMPAIGN P04 - SHORE BOMBARDMENT##Six US destroyers anchor off Wolmi-do as bait for the hidden North Korean guns before the Inchon landing. (US Navy / Royal Navy, 13 September 1950)',
        'background': "Korea, 13 September 1950. In two days the Marines will land at Inchon, behind the North Korean army. First the island of "
                      "Wolmi-do, which guards the harbour, must be cleared. Its guns are hidden in caves and dug-outs and no aircraft has found them all. "
                      "So six destroyers - Mansfield, De Haven, Lyman K. Swenson, Collett, Gurke and Henderson - will steam up the narrow Flying Fish "
                      "Channel and anchor close off the island as bait. When the batteries open fire they show where they are. Then the destroyers and "
                      "the cruisers Toledo, Rochester, HMS Jamaica and HMS Kenya, waiting further out, knock them out one by one.##Models: Toledo and "
                      "Rochester are shown by the Baltimore-class model (their own class), Jamaica and Kenya (Colony class) by the Leander-class model, "
                      "the destroyers by the Allen M. Sumner and Gearing models (their own classes), the North Korean guns by coastal gun emplacements.",
        'debriefing': "The batteries held their fire until the destroyers opened up, then answered at close range. Collett was hit nine times, Gurke "
                      "three times, and a shell burst killed an officer on Lyman K. Swenson; but no ship was lost, and over two days the guns of Wolmi-do "
                      "were silenced. On the morning of 15 September the Marines took the island in less than an hour, and the landing at Inchon "
                      "turned the Korean War.",
        'p': ['Silence at least six of the eight shore batteries', 'Do not lose more than one destroyer'],
        's': ['Silence all eight shore batteries', 'Lose no ship'],
        'hints': ['The batteries hold their fire until you come close: let the destroyers draw it, then reply with every gun.',
                  'The cruisers outrange the shore guns: bring them in to about eight kilometres of Wolmi-do.',
                  'Damaged destroyers can pull back down the channel to repair.',
                  'Some guns stand on the Inchon shore, west of the island.'],
    },
})
