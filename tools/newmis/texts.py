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
                      "Atlanta-class cruiser) is shown by the Atlanta-class model, Jamaica (Colony class) by the Leander-class model, the sloop Black "
                      "Swan by the V-class destroyer model, and the Soviet-built G-5 torpedo boats and the gunboats by the Japanese motor torpedo boat model.",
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
