"""units.py - the 12 post-war units of D:\\BSP_work\\models_1222\\mmod as game units (B20.11 pwunits, 23.12).

Every unit: a NEW VehicleClass id cloned from the class of its MMOD's template (README of the mmod folder), the enum name the scenes use,
names + one unitlib line in English and the 4 languages of the loc layer (ja, zh-TW, th with | word breaks, vi), historical weapons on the
template's slot numbers (stock devices only: no new device rows), and for ships the slot positions on the modelled guns (fix_models.py).
PRIVATE units (t34_85, junk_cn: no licence for sharing) are only staged with --private (never into git, never on the web).
Device ids (classtables/arcade/deviceclasses.lua): planes 95 .50 cal US fighter, 96 20 mm Hispano M2, 2012 37 mm (P-63), 102 20 mm type 99-2 (as the NR-23),
59 HVAR, 127 multi HVAR, 78 1000 lb bomb; ships 6 twin 4.5in HA (as the twin 4in Mk XVI), 274 twin 76 mm DP (as the AK-726), 395 76 mm single (3in/50),
302 twin Bofors RN, 301 single Bofors, 40 Oerlikon 20 mm, 43 .50 cal ship MG (as the DShK), 8 Hedgehog (also the RBU-2500), 64 K-gun, 54 DC rack,
65 US five-tube torpedo mount (380 USSR tubes: a row without a model), 67 single torpedo (PT)."""

import os as _os
# built by converter/ (pw_gear 24.12: procedural gear that retracts inside the airframe for MiG-17/MiG-15/F-86F/Sea Fury, junk far LOD in budget; pw_polish 23.12:
# ship damage/wreck parts, RN grey tone, watertight LOD2; that build is D:\BSP_work\pw_polish\m); env overrides for test runs
MMOD_SRC = _os.environ.get('PW_MMOD_SRC') or r'D:\BSP_work\pw_gear\m\mmod'     # converted units (converter/README.md)
MMOD_FIXED = _os.environ.get('PW_MMOD_FIXED') or r'D:\BSP_work\pw_gear\m\fixed' # fix_models.py output (slots on the guns, props at the hull bottom): what the layer installs

PI = 3.141592
# horizontal firing arcs (radians, 0 = bow, + = PORT as the stock classes: their guns "bal" = left have + windows and + rest angles)
ARCS = {
    'fwd':  [(-2.530727, 0), (0, 2.530727)],                      # +-145 deg
    'aft':  [(0.698132, PI), (-PI, -0.698132)],                   # 40 .. 180 deg both sides
    'all':  [(-PI, 0), (0, PI)],
    'port': [(0, PI)],
    'stbd': [(-PI, 0)],                              # + is to PORT (own/weapons/turret.h turnModel turns the node by -yaw); the two were mixed up until 25.12
    'fixed': [(0, 0)],
    'stern': [(PI, PI)],                                         # DC racks: astern only (as the stock racks)
}

# slot: (device, name, arc, main, rest_heading, max_elevation_deg)
UNITS = [
    # ------------------------------------------------------------------ planes (template F86F2.MMOD, class = the commented F-86F-2 425)
    dict(unit='f9f5_panther', kind='plane', id=1950, enum='F9F5_Panther', template=425, mmod='models/planes/us/f9f5_panther.mmod',
         race=2, en='Grumman F9F-5 Panther', short='Panther', unitlib='USA - Grumman F9F-5 Panther', unitlib_after=5, carrier=True,
         guns={1: 96, 2: 96, 3: 96, 4: 96}, equip=[{20: 59, 21: 59, 22: 59, 23: 59, 24: 59, 25: 59}, {50: 78, 51: 78}], default_equip=1,
         d='US Navy carrier jet fighter of the Korean War: four 20 mm cannon, six HVAR rockets or two 1,000 lb bombs under the wings.',
         tr={'ja': ('グラマン F9F-5 パンサー', '朝鮮戦争の米海軍艦上ジェット戦闘機。20mm機関砲4門、翼下にHVARロケット6発または1,000ポンド爆弾2発。'),
             'zh-TW': ('格魯曼 F9F-5 黑豹', '韓戰時期美國海軍艦載噴射戰鬥機：四門20毫米機砲，翼下可掛六枚HVAR火箭或兩枚1,000磅炸彈。'),
             'th': ('กรัมแมน F9F-5 แพนเทอร์', 'เครื่องบิน|ขับไล่|ไอพ่น|ประจำ|เรือ|บรรทุก|เครื่องบิน|ของ|กองทัพ|เรือ|สหรัฐ|ใน|สงคราม|เกาหลี ปืน|ใหญ่ 20 มม. 4 กระบอก จรวด HVAR 6 นัด|หรือ|ระเบิด 1,000 ปอนด์ 2 ลูก|ใต้|ปีก'),
             'vi': ('Grumman F9F-5 Panther', 'Tiêm kích phản lực trên tàu sân bay của Hải quân Mỹ thời Chiến tranh Triều Tiên: bốn pháo 20 mm, sáu rocket HVAR hoặc hai bom 1.000 lb dưới cánh.')}),
    dict(unit='mig15bis', kind='plane', id=1951, enum='MiG15bis', template=425, mmod='models/planes/japan/mig15bis.mmod',
         race=7, en='Mikoyan-Gurevich MiG-15bis', short='MiG-15', unitlib='USSR - Mikoyan-Gurevich MiG-15bis', unitlib_after=5,
         guns={1: 2012, 3: 102, 4: 102}, equip=[], default_equip=0,
         d='Soviet jet fighter flown over Korea by Soviet, Chinese and North Korean pilots: one 37 mm and two 23 mm cannon.',
         tr={'ja': ('ミコヤン・グレヴィッチ MiG-15bis', 'ソ連、中国、北朝鮮のパイロットが朝鮮上空で操縦したソ連製ジェット戦闘機。37mm機関砲1門と23mm機関砲2門。'),
             'zh-TW': ('米高揚-格列維奇 MiG-15bis', '蘇聯噴射戰鬥機，蘇聯、中國與北韓飛行員曾駕駛它在朝鮮上空作戰：一門37毫米與兩門23毫米機砲。'),
             'th': ('มิโคยัน-กูเรวิช MiG-15bis', 'เครื่องบิน|ขับไล่|ไอพ่น|ของ|โซเวียต ที่|นักบิน|โซเวียต จีน|และ|เกาหลี|เหนือ|ใช้|รบ|เหนือ|เกาหลี ปืน|ใหญ่ 37 มม. 1 กระบอก|และ 23 มม. 2 กระบอก'),
             'vi': ('Mikoyan-Gurevich MiG-15bis', 'Tiêm kích phản lực Liên Xô do phi công Liên Xô, Trung Quốc và Triều Tiên lái trên bầu trời Triều Tiên: một pháo 37 mm và hai pháo 23 mm.')}),
    dict(unit='f86f_rocaf', kind='plane', id=1952, enum='F86F_ROCAF', template=425, mmod='models/planes/us/f86f_rocaf.mmod',
         race=2, en='North American F-86F Sabre (ROCAF)', short='Sabre', unitlib='Taiwan - North American F-86F Sabre', unitlib_after=5,
         guns={1: 95, 2: 95, 3: 95, 4: 95, 5: 95, 6: 95}, equip=[{20: 59, 21: 59, 22: 59, 23: 59, 24: 59, 25: 59}, {50: 78, 51: 78}], default_equip=0,
         d='Sabre of the Republic of China Air Force, Taiwan Strait 1958: six .50 cal machine guns, rockets or two 1,000 lb bombs.',
         tr={'ja': ('ノースアメリカン F-86F セイバー (中華民国空軍)', '1958年台湾海峡の中華民国空軍のセイバー。12.7mm機関銃6挺、ロケットまたは1,000ポンド爆弾2発。'),
             'zh-TW': ('北美 F-86F 軍刀 (中華民國空軍)', '1958年台海空戰中的中華民國空軍軍刀機：六挺12.7毫米機槍，可掛火箭或兩枚1,000磅炸彈。'),
             'th': ('นอร์ทอเมริกัน F-86F เซเบอร์ (กองทัพ|อากาศ|สาธารณรัฐ|จีน)', 'เซเบอร์|ของ|กองทัพ|อากาศ|สาธารณรัฐ|จีน ช่องแคบ|ไต้หวัน 1958 ปืน|กล 12.7 มม. 6 กระบอก จรวด|หรือ|ระเบิด 1,000 ปอนด์ 2 ลูก'),
             'vi': ('North American F-86F Sabre (Không quân Trung Hoa Dân Quốc)', 'Sabre của Không quân Trung Hoa Dân Quốc, eo biển Đài Loan 1958: sáu súng máy 12,7 mm, rocket hoặc hai bom 1.000 lb.')}),
    dict(unit='mig17f_plaaf', kind='plane', id=1953, enum='MiG17F_PLAAF', template=425, mmod='models/planes/japan/mig17f_plaaf.mmod',
         race=7, en='Mikoyan-Gurevich MiG-17F (PLAAF)', short='MiG-17', unitlib='China - Mikoyan-Gurevich MiG-17F', unitlib_after=5,
         guns={1: 2012, 3: 102, 4: 102}, equip=[], default_equip=0,
         d='MiG-17F of the Chinese air force over the Taiwan Strait, 1958: one 37 mm and two 23 mm cannon.',
         tr={'ja': ('ミコヤン・グレヴィッチ MiG-17F (中国空軍)', '1958年台湾海峡上空の中国空軍のMiG-17F。37mm機関砲1門と23mm機関砲2門。'),
             'zh-TW': ('米高揚-格列維奇 MiG-17F (解放軍空軍)', '1958年台海上空的解放軍空軍MiG-17F：一門37毫米與兩門23毫米機砲。'),
             'th': ('มิโคยัน-กูเรวิช MiG-17F (กองทัพ|อากาศ|จีน)', 'MiG-17F ของ|กองทัพ|อากาศ|จีน|เหนือ|ช่องแคบ|ไต้หวัน 1958 ปืน|ใหญ่ 37 มม. 1 กระบอก|และ 23 มม. 2 กระบอก'),
             'vi': ('Mikoyan-Gurevich MiG-17F (Không quân Trung Quốc)', 'MiG-17F của không quân Trung Quốc trên eo biển Đài Loan, 1958: một pháo 37 mm và hai pháo 23 mm.')}),
    # template AD2.MMOD, class 339 (AD-2 Skyraider): 4 x 20 mm = wing gun slots 1/2 + two new slots 5/6 inboard (fix_models.py); six single HVAR rockets on new slots 20..25 under the wings like the F9F's (libfix 25.12:
    # device 127, the 8-rocket Corsair launcher, needs the nodes 20..27 of the Corsair's model: its default loadout stopped the game when the plane was placed, guest fault C0000005 at 0x4C)
    dict(unit='seafury_fb11', kind='plane', id=1954, enum='SeaFuryFB11', template=339, mmod='models/planes/raf/seafury_fb11.mmod',
         race=3, en='Hawker Sea Fury FB.11', short='Sea Fury', unitlib='UK - Hawker Sea Fury FB.11', unitlib_after=339, carrier=True,
         guns={1: 96, 2: 96, 5: 96, 6: 96}, equip=[{20: 59, 21: 59, 22: 59, 23: 59, 24: 59, 25: 59}, {50: 78, 51: 78}], default_equip=1,
         add_slots={5: (1, 0.45), 6: (2, -0.45), 20: (50, -0.55), 21: (50, -0.9), 22: (50, -1.25), 23: (51, 0.55), 24: (51, 0.9), 25: (51, 1.25)},
         d='Royal Navy carrier fighter-bomber of the Korean War: four 20 mm cannon, rockets or two 1,000 lb bombs.',
         tr={'ja': ('ホーカー シーフューリー FB.11', '朝鮮戦争の英海軍艦上戦闘爆撃機。20mm機関砲4門、ロケットまたは1,000ポンド爆弾2発。'),
             'zh-TW': ('霍克 海怒 FB.11', '韓戰時期英國皇家海軍艦載戰鬥轟炸機：四門20毫米機砲，可掛火箭或兩枚1,000磅炸彈。'),
             'th': ('ฮอว์กเกอร์ ซีฟิวรี FB.11', 'เครื่องบิน|ขับไล่|ทิ้ง|ระเบิด|ประจำ|เรือ|บรรทุก|เครื่องบิน|ของ|ราช|นาวี|อังกฤษ|ใน|สงคราม|เกาหลี ปืน|ใหญ่ 20 มม. 4 กระบอก จรวด|หรือ|ระเบิด 1,000 ปอนด์ 2 ลูก'),
             'vi': ('Hawker Sea Fury FB.11', 'Tiêm kích-ném bom trên tàu sân bay của Hải quân Hoàng gia Anh thời Chiến tranh Triều Tiên: bốn pháo 20 mm, rocket hoặc hai bom 1.000 lb.')}),
    # ------------------------------------------------------------------ ships (template Vampire.MMOD, class 959)
    dict(unit='black_swan_v2', kind='ship', id=1955, enum='BlackSwan', template=959, mmod='models/ships/rn/black_swan_v2.mmod',
         race=3, en='Black Swan class sloop 1950', unitlib='UK - Black Swan class sloop 1950', unitlib_after=959,
         stats=dict(Length=91, Width=12, Mass=1950, MaxSpeed=10.2, HP=1900, MaxTorpedoStock=0),
         names=['HMS Black Swan', 'HMS Alacrity', 'HMS Hart', 'HMS Modeste', 'HMS Amethyst', 'HMS Mermaid'],
         slots={1: (0.0, 10.45, 25.6), 2: (0.0, 12.55, -13.4), 21: (2.6, 10.4, 21.8), 22: (-2.6, 10.4, 21.8), 23: (4.6, 13.0, 9.0), 24: (-4.6, 13.0, 9.0),
                25: (2.8, 13.4, -15.6), 3: (0.0, 9.3, -33.0), 4: (4.4, 9.3, -38.5), 5: (-4.4, 9.3, -38.5), 10: (1.5, 9.25, -44.0), 11: (-1.5, 9.25, -44.0)},
         platforms={1: (6, 'Mount A', 'fwd', True, 0, 80), 2: (6, 'Mount X', 'aft', True, PI, 80), 21: (302, 'Bofors S', 'stbd', False, -1.57, 85), 22: (302, 'Bofors P', 'port', False, 1.57, 85),
                    23: (40, 'Oerlikon S', 'stbd', False, -1.57, 85), 24: (40, 'Oerlikon P', 'port', False, 1.57, 85), 25: (40, 'Oerlikon aft', 'all', False, PI, 85),
                    3: (301, 'Bofors aft', 'aft', False, PI, 85), 4: (64, 'DC thrower S', 'stbd', False, -1.57, 0), 5: (64, 'DC thrower P', 'port', False, 1.57, 0),
                    10: (54, 'DC rack A', 'stern', False, PI, 0), 11: (54, 'DC rack B', 'stern', False, PI, 0)},
         d='Royal Navy sloop of 1950: three twin 4-inch HA mounts in the model as two (A and X), twin and single Bofors, Oerlikons and depth charges.',
         tr={'ja': ('ブラック・スワン級スループ 1950', '1950年の英海軍スループ艦。連装4インチ高角砲(モデルではA砲とX砲の2基)、連装・単装ボフォース、エリコン、爆雷。'),
             'zh-TW': ('黑天鵝級輕型護衛艦 1950', '1950年英國皇家海軍輕型護衛艦：雙聯裝4英寸高平兩用砲（模型中為A、X兩座）、雙聯與單管波佛斯砲、厄利孔機砲及深水炸彈。'),
             'th': ('เรือ|สลูป|ชั้น|แบล็ก|สวอน 1950', 'เรือ|สลูป|ของ|ราช|นาวี|อังกฤษ 1950 ปืน|ต่อต้าน|อากาศยาน|แฝด 4 นิ้ว (ใน|โมเดล 2 ป้อม A และ X) ปืน|โบฟอร์ส ปืน|เออร์ลิคอน|และ|ระเบิด|น้ำลึก'),
             'vi': ('Tàu hộ tống lớp Black Swan 1950', 'Tàu hộ tống Hải quân Hoàng gia Anh năm 1950: pháo phòng không nòng đôi 4 inch (mô hình có hai bệ A và X), Bofors nòng đôi và nòng đơn, Oerlikon và bom chìm.')}),
    dict(unit='petya', kind='ship', id=1956, enum='PetyaFF', template=959, mmod='models/ships/ussr/petya.mmod',
         race=7, en='Petya class frigate 1964', unitlib='USSR - Petya class frigate 1964', unitlib_after=959,
         stats=dict(Length=82, Width=9, Mass=1150, MaxSpeed=16.5, HP=1700, MaxTorpedoStock=5),
         names=['SKR-1', 'SKR-6', 'SKR-55', 'SKR-73', 'SKR-112'],
         slots={1: (0.0, 6.05, 22.4), 2: (0.0, 3.0, -22.2), 21: (2.9, 6.3, 14.3), 22: (-2.9, 6.3, 14.3), 3: (2.7, 3.0, -33.3), 4: (-2.7, 3.0, -33.3),
                5: (0.0, 3.0, -14.6), 10: (2.8, 3.3, -39.0), 11: (-2.8, 3.3, -39.0), 23: (0.0, 8.6, 4.0), 24: (0.0, 3.0, -9.0), 25: (0.0, 3.0, -30.0)},
         platforms={1: (274, 'AK-726 fwd', 'fwd', True, 0, 85), 2: (274, 'AK-726 aft', 'aft', True, PI, 85),
                    21: (8, 'RBU-2500 S', 'fwd', False, 0, 0), 22: (8, 'RBU-2500 P', 'fwd', False, 0, 0), 3: (8, 'RBU-2500 aft S', 'aft', False, PI, 0), 4: (8, 'RBU-2500 aft P', 'aft', False, PI, 0),
                    5: (65, 'Torpedo tubes', 'all', False, 1.57, 0), 10: (54, 'DC rack S', 'stern', False, PI, 0), 11: (54, 'DC rack P', 'stern', False, PI, 0)},
         d='Soviet anti-submarine frigate: two twin 76 mm AK-726 mounts, four RBU-2500 rocket launchers, a five-tube torpedo mount and depth charges.',
         tr={'ja': ('ペチャ級フリゲート 1964', 'ソ連の対潜フリゲート。76mm連装砲AK-726を2基、RBU-2500対潜ロケット4基、5連装魚雷発射管、爆雷。'),
             'zh-TW': ('佩佳級巡防艦 1964', '蘇聯反潛巡防艦：兩座AK-726雙聯裝76毫米砲、四具RBU-2500反潛火箭發射器、一座五聯裝魚雷發射管及深水炸彈。'),
             'th': ('เรือ|ฟริเกต|ชั้น|เปตยา 1964', 'เรือ|ฟริเกต|ปราบ|เรือ|ดำน้ำ|ของ|โซเวียต ปืน|แฝด 76 มม. AK-726 2 ป้อม เครื่อง|ยิง|จรวด RBU-2500 4 แท่น ท่อ|ตอร์ปิโด 5 ท่อ|และ|ระเบิด|น้ำลึก'),
             'vi': ('Khinh hạm lớp Petya 1964', 'Khinh hạm chống ngầm Liên Xô: hai bệ pháo đôi 76 mm AK-726, bốn giàn rocket RBU-2500, một ống phóng ngư lôi năm nòng và bom chìm.')}),
    dict(unit='admirable_v2', kind='ship', id=1957, enum='AdmirableAM', template=959, mmod='models/ships/us/admirable_v2.mmod',
         race=2, en='Admirable class minesweeper 1950', unitlib='USA - Admirable class minesweeper 1950', unitlib_after=959,
         stats=dict(Length=56, Width=10, Mass=945, MaxSpeed=7.7, HP=1200, MaxTorpedoStock=0),
         names=['USS Pirate', 'USS Pledge', 'USS Incredible', 'USS Admirable', 'USS Partridge'],
         slots={1: (0.0, 5.35, 16.4), 2: (0.0, 11.25, -9.7), 21: (3.6, 8.0, -8.5), 22: (-3.6, 8.0, -8.5), 23: (3.5, 8.6, 5.0), 24: (-3.5, 8.6, 5.0),
                3: (0.0, 5.3, 20.6), 4: (3.6, 5.2, -21.0), 5: (-3.6, 5.2, -21.0), 10: (1.5, 5.2, -27.3), 11: (-1.5, 5.2, -27.3), 25: (0.0, 5.2, -17.0)},
         platforms={1: (395, '3in/50', 'fwd', True, 0, 85), 2: (301, 'Bofors', 'all', False, PI, 85), 21: (40, 'Oerlikon S', 'stbd', False, -1.57, 85), 22: (40, 'Oerlikon P', 'port', False, 1.57, 85),
                    23: (40, 'Oerlikon bridge S', 'stbd', False, -1.57, 85), 24: (40, 'Oerlikon bridge P', 'port', False, 1.57, 85), 3: (8, 'Hedgehog', 'fwd', False, 0, 0),
                    4: (64, 'K-gun S', 'stbd', False, -1.57, 0), 5: (64, 'K-gun P', 'port', False, 1.57, 0), 10: (54, 'DC rack S', 'stern', False, PI, 0), 11: (54, 'DC rack P', 'stern', False, PI, 0)},
         d='US Navy steel-hulled minesweeper, as Pirate and Pledge off Wonsan in 1950: one 3-inch gun, Bofors and Oerlikons, Hedgehog and depth charges.',
         tr={'ja': ('アドミラブル級掃海艇 1950', '1950年元山沖のパイレートやプレッジと同型の米海軍鋼製掃海艇。3インチ砲1門、ボフォース、エリコン、ヘッジホッグ、爆雷。'),
             'zh-TW': ('令人欽佩級掃雷艦 1950', '美國海軍鋼殼掃雷艦，與1950年元山外海的海盜號、誓約號同型：一門3英寸砲、波佛斯砲、厄利孔機砲、刺蝟彈及深水炸彈。'),
             'th': ('เรือ|กวาด|ทุ่น|ระเบิด|ชั้น|แอดมิเรเบิล 1950', 'เรือ|กวาด|ทุ่น|ระเบิด|ตัว|เรือ|เหล็ก|ของ|กองทัพ|เรือ|สหรัฐ แบบ|เดียว|กับ|ไพเรต|และ|เพลดจ์|ที่|วอนซาน 1950 ปืน 3 นิ้ว ปืน|โบฟอร์ส เออร์ลิคอน เฮดจ์ฮอก|และ|ระเบิด|น้ำลึก'),
             'vi': ('Tàu quét mìn lớp Admirable 1950', 'Tàu quét mìn vỏ thép của Hải quân Mỹ, cùng lớp với Pirate và Pledge ở Wonsan năm 1950: một pháo 3 inch, Bofors, Oerlikon, Hedgehog và bom chìm.')}),
    dict(unit='pc461', kind='ship', id=1958, enum='PC461', template=959, mmod='models/ships/us/pc461.mmod',
         race=2, en='PC-461 class submarine chaser', unitlib='USA - PC-461 class submarine chaser', unitlib_after=959,
         stats=dict(Length=53, Width=7, Mass=450, MaxSpeed=10.3, HP=800, MaxTorpedoStock=0),
         names=['PC-461', 'PC-1135', 'PC-1170', 'PC-1546', 'PC-1586'],
         slots={1: (0.0, 4.6, 14.8), 2: (0.0, 3.0, -20.8), 21: (2.8, 5.4, 0.0), 22: (-2.8, 5.4, 0.0), 23: (2.75, 3.5, -9.0), 24: (-2.75, 3.5, -9.0),
                25: (0.0, 6.3, -8.3), 3: (0.0, 4.45, 18.3), 4: (2.6, 3.0, -13.2), 5: (-2.6, 3.0, -13.2), 10: (1.3, 2.75, -25.8), 11: (-1.3, 2.75, -25.8)},
         platforms={1: (395, '3in/50', 'fwd', True, 0, 85), 2: (301, 'Bofors', 'aft', False, PI, 85), 21: (40, 'Oerlikon S', 'stbd', False, -1.57, 85), 22: (40, 'Oerlikon P', 'port', False, 1.57, 85),
                    23: (40, 'Oerlikon aft S', 'stbd', False, -1.57, 85), 24: (40, 'Oerlikon aft P', 'port', False, 1.57, 85), 25: (40, 'Oerlikon', 'all', False, PI, 85),
                    3: (8, 'Mousetrap', 'fwd', False, 0, 0), 4: (64, 'K-gun S', 'stbd', False, -1.57, 0), 5: (64, 'K-gun P', 'port', False, 1.57, 0),
                    10: (54, 'DC rack S', 'stern', False, PI, 0), 11: (54, 'DC rack P', 'stern', False, PI, 0)},
         d='US Navy 173-foot submarine chaser, also used by Korea and Taiwan after the war: one 3-inch gun, a Bofors, Oerlikons and depth charges.',
         tr={'ja': ('PC-461級駆潜艇', '戦後は韓国や台湾でも使われた米海軍173フィート駆潜艇。3インチ砲1門、ボフォース、エリコン、爆雷。'),
             'zh-TW': ('PC-461級獵潛艇', '美國海軍173英尺獵潛艇，戰後亦由韓國與台灣使用：一門3英寸砲、波佛斯砲、厄利孔機砲及深水炸彈。'),
             'th': ('เรือ|ไล่|ล่า|เรือ|ดำน้ำ|ชั้น PC-461', 'เรือ|ไล่|ล่า|เรือ|ดำน้ำ 173 ฟุต|ของ|กองทัพ|เรือ|สหรัฐ หลัง|สงคราม|เกาหลี|และ|ไต้หวัน|ก็|ใช้ ปืน 3 นิ้ว ปืน|โบฟอร์ส เออร์ลิคอน|และ|ระเบิด|น้ำลึก'),
             'vi': ('Tàu săn ngầm lớp PC-461', 'Tàu săn ngầm 173 foot của Hải quân Mỹ, sau chiến tranh còn được Hàn Quốc và Đài Loan dùng: một pháo 3 inch, Bofors, Oerlikon và bom chìm.')}),
    # template jap_pt.mmod, class 77 (Gyoriatei)
    dict(unit='g5_mtb', kind='ship', id=1959, enum='G5_MTB', template=77, mmod='models/ships/ussr/g5_mtb.mmod',
         race=7, en='G-5 class motor torpedo boat', unitlib='USSR - G-5 class motor torpedo boat', unitlib_after=77,
         stats=dict(Length=19, Width=3, Mass=17, HP=350, MaxTorpedoStock=2),   # HP 350 (Gyoriatei 800): plywood-and-duralumin 17 t boat; flight PWU1 (HP 800) sank only 2 of 4 boats in 20 min
         names=['TK-21', 'TK-22', 'TK-23', 'TK-24', 'TK-25', 'TK-26'],
         slots={4: (0.0, 2.35, -3.7), 5: (1.25, 1.66, -6.6), 6: (-1.25, 1.66, -6.6), 3: (0.0, 2.15, 1.0), 7: (1.25, 1.66, -4.6), 8: (-1.25, 1.66, -4.6), 1: (0.0, 1.66, -8.2), 9: (0.0, 1.66, -8.4)},
         platforms={4: (43, 'DShK', 'all', False, PI, 80), 5: (67, 'Torpedo S', 'fixed', False, 0, 0), 6: (67, 'Torpedo P', 'fixed', False, 0, 0)},
         d='Soviet-built planing torpedo boat of the North Korean navy: two torpedoes launched over the stern and a 12.7 mm machine gun.',
         tr={'ja': ('G-5型魚雷艇', '北朝鮮海軍のソ連製滑走型魚雷艇。艇尾から投下する魚雷2本と12.7mm機関銃。'),
             'zh-TW': ('G-5級魚雷快艇', '北韓海軍的蘇製滑行式魚雷快艇：兩枚由艇尾投放的魚雷與一挺12.7毫米機槍。'),
             'th': ('เรือ|ตอร์ปิโด|เร็ว|ชั้น G-5', 'เรือ|ตอร์ปิโด|เร็ว|ที่|โซเวียต|สร้าง|ของ|กองทัพ|เรือ|เกาหลี|เหนือ ตอร์ปิโด 2 ลูก|ปล่อย|ทาง|ท้าย|เรือ|และ|ปืน|กล 12.7 มม.'),
             'vi': ('Xuồng phóng lôi lớp G-5', 'Xuồng phóng lôi lướt do Liên Xô chế tạo của hải quân Triều Tiên: hai ngư lôi thả qua đuôi và một súng máy 12,7 mm.')}),
    # ------------------------------------------------------------------ PRIVATE (no licence for sharing: --private only)
    dict(unit='junk_cn', kind='ship', id=1960, enum='JunkCN', template=92, mmod='models/ships/civil/junk_cn.mmod', private=True,
         race=0, en='Chinese junk', unitlib=None, names=['Junk 1', 'Junk 2', 'Junk 3', 'Junk 4'],
         d='Wooden Chinese sailing junk, used by both sides for supply and landings in the Taiwan Strait.',
         tr={'ja': ('中国のジャンク船', '台湾海峡で双方が補給や上陸に使った木造の中国帆船。'),
             'zh-TW': ('中國帆船', '木造中式帆船，台海兩岸皆用於補給與登陸。'),
             'th': ('เรือ|สำเภา|จีน', 'เรือ|ใบ|ไม้|แบบ|จีน ทั้ง|สอง|ฝ่าย|ใช้|ขน|เสบียง|และ|ยก|พล|ขึ้น|บก|ใน|ช่องแคบ|ไต้หวัน'),
             'vi': ('Thuyền buồm Trung Hoa', 'Thuyền buồm gỗ kiểu Trung Hoa, cả hai bên dùng để tiếp tế và đổ bộ ở eo biển Đài Loan.')}),
    dict(unit='t34_85', kind='vehicle', id=1961, enum='T34_85', template=467, mmod='models/vehicles/t34_85.mmod', private=True,
         race=7, en='T-34-85 medium tank', unitlib=None,
         d='Soviet medium tank with an 85 mm gun, the main tank of the North Korean army in 1950.',
         tr={'ja': ('T-34-85中戦車', '85mm砲を持つソ連の中戦車。1950年の北朝鮮軍の主力戦車。'),
             'zh-TW': ('T-34-85中型坦克', '裝備85毫米砲的蘇聯中型坦克，1950年北韓陸軍的主力戰車。'),
             'th': ('รถ|ถัง|กลาง T-34-85', 'รถ|ถัง|กลาง|ของ|โซเวียต|ติด|ปืน 85 มม. รถ|ถัง|หลัก|ของ|กองทัพ|เกาหลี|เหนือ|ใน 1950'),
             'vi': ('Xe tăng hạng trung T-34-85', 'Xe tăng hạng trung Liên Xô với pháo 85 mm, xe tăng chủ lực của quân đội Triều Tiên năm 1950.')}),
]

ENUM_GROUP = {'plane': 'PlaneClasses', 'ship': 'ShipClasses', 'vehicle': 'LandVehicleClasses'}


def units(private=False):
    return [u for u in UNITS if private or not u.get('private')]
