# AA guns: practical rate of fire per barrel (AARATE_1217)

Arcade device table (the one `gamemode.lua` loads). The game fires at most one shot per gun per 0.05 s step (20 shots/s a mount) and has no clip-change pause, so the practical rate (clip and magazine changes included) is put into `ReloadTime` as `{min, max}` (random each shot, the average gives the rate). Barrels = fire points of the mount's model; `BarrelDelayTime` spaces them. Rates below are simulated with the game's own step (`aa_rates.py table`). Damage, accuracy and bullets are unchanged.

## Sources

| gun | used rpm/barrel | cyclic | practical (source) | source |
|---|---|---|---|---|
| type96 | 115 | 200-260 (220 std) | 110-120 effective; 15-round magazine | https://navweaps.com/Weapons/WNJAP_25mm-60_mg.php |
| oerlikon | 285 | 450 | 250-320; 60-round drum | https://navweaps.com/Weapons/WNUS_2cm-70_mk234.php |
| flak30 | 120 | 280 | 120; 20-round magazine | https://navweaps.com/Weapons/WNGER_20mm-65_c30.php |
| flak38 | 220 | 420-480 | 220 (Wikipedia: 180); 20-round magazine | https://navweaps.com/Weapons/WNGER_20mm-65_c30.php |
| bofors | 90 | 120 (140-160 horizontal) | 80-90; 4-round clips | https://navweaps.com/Weapons/WNUS_4cm-56_mk12.php |
| pompom | 115 | 115 auto gear (96-98 controlled) | 96-115 | https://navweaps.com/Weapons/WNBR_2pounder_m8.php |
| us11 | 100 | 150 | about 100 | https://navweaps.com/Weapons/WNUS_1-1-75_mk1.php |
| skc30 | 30 | (semi-automatic, hand loaded) | 30 | https://en.wikipedia.org/wiki/3.7_cm_SK_C/30 |
| flak43 | 180 | 250 | 180 (army Flak 43; naval M42: 60) | https://en.wikipedia.org/wiki/3.7_cm_Flak_43 |
| breda37 | 60 | 60/90/120 selectable | ~60 (6-round clips loaded in turn; no practical figure given) | https://navweaps.com/Weapons/WNIT_37mm-54_m1932.php |
| breda20 | 120 | 240 | 120 | https://navweaps.com/Weapons/WNIT_20mm-65.php |
| type98 | 120 | 300 | 120 | https://en.wikipedia.org/wiki/Type_98_20_mm_AA_machine_cannon |
| 70k | 150 | 160-180 | 150 | https://navweaps.com/Weapons/WNRussian_37mm-67_70-K.php |
| 2m3 | 285 | 450-480 | 270-300; 65-round belt | https://navweaps.com/Weapons/WNRussian_25mm-79_2m-3.php |
| sm20 | 135 | 135-160 per barrel (540-640 mount) | no practical figure: lower cyclic used | https://www.weaponsystems.net/system/1254-45mm%20SM-20-ZIF |
| zif75 | 100 | - | 100 | https://navweaps.com/Weapons/WNRussian_57mm-78_zif-31.php |
| fr57 | 120 | 130 | 120-130 | https://en.wikipedia.org/wiki/Bofors_57_mm_Naval_Automatic_Gun_L/60 |
| gerat58 | 120 | 120-150 (planned gun) | lower cyclic used | https://navweaps.com/Weapons/WNGER_55_Gerat58.php |
| mk103 | 250 | 400 | 250; belt | https://navweaps.com/Weapons/WNGER_30mm-53_m103.php |
| mk38 | 180 | 180 | up to 180 (semi, burst, auto) | https://en.wikipedia.org/wiki/Mark_38_25_mm_machine_gun_system |
| typhoon | 200 | 200 | 200 | https://www.navy.gov.au/weapon/typhoon |

## Rows

| device | gun | name (model note) | barrels | before rpm/barrel | after rpm/barrel |
|---|---|---|---|---|---|
| 36 | type96 | japan triple AA land based (JP land triple) | 3 | 100 | 115 |
| 39 | oerlikon | Elco oerlikon (Elco PT) | 1 | 240 | 282 |
| 40 | oerlikon | AA cannon 20mm (single) | 1 | 240 | 282 |
| 41 | us11 | 28mm quad AA (28 mm (1.1") quad) | 4 | 100 | 100 |
| 42 | bofors | 40mm Bofors (US twin) | 2 | 100 | 90 |
| 45 | type96 | 25mm single kis AA ("25(13)mm" single: 25 mm bullet and Type 96 model) | 1 | 400 | 115 |
| 46 | type96 | 25mm single AA (single) | 1 | 109 | 115 |
| 47 | type96 | 25mm triple AA (triple) | 3 | 100 | 115 |
| 48 | type96 | 25mm AA turret (triple turret) | 3 | 100 | 115 |
| 132 | type96 | JP PT AA (JP patrol boat triple) | 3 | 100 | 115 |
| 226 | bofors | 40mm Bofors (RN twin) | 2 | 109 | 90 |
| 228 | pompom | 40mm Vickers octuple (Hood octuple) | 8 | 75 | 115 |
| 242 | flak30 | 2 cm Flak 30 (2 cm Flak 30 model) | 1 | 172 | 120 |
| 243 | flak38 | 2 cm Flak 30 Flakvierling (Flakvierling 38 model) | 4 | 150 | 221 |
| 245 | skc30 | 3.7 cm SK C30 (twin) | 2 | 30 | 30 |
| 254 | type96 | 25mm AA turret (Yamato triple) | 3 | 100 | 115 |
| 264 | bofors | 40mm Double Bofors (US quad) | 4 | 75 | 90 |
| 271 | bofors | 40mm Bofors (IJN Bofors) | 2 | 100 | 90 |
| 277 | type96 | japan double AA land based (land twin) | 2 | 109 | 115 |
| 278 | type96 | japan Single AA land based (land "single" (model has 2 barrels)) | 2 | 109 | 115 |
| 282 | type96 | 25mm AA Quad turret (quad turret) | 4 | 75 | 115 |
| 286 | oerlikon | AA cannon 20mm (twin) | 2 | 240 | 284 |
| 289 | type96 | 25mm AA turret ("25mm AA turret" (40mm_turret model, 40 mm bullet kept)) | 2 | 109 | 115 |
| 301 | bofors | 40mm Bofors (RN single) | 1 | 109 | 90 |
| 302 | bofors | 40mm Bofors (RN twin) | 2 | 100 | 90 |
| 303 | bofors | 40mm Bofors (STAAG twin) | 2 | 100 | 90 |
| 307 | breda37 | 40mm Bofors (Breda 37) | 1 (model missing) | 109 | 60 |
| 315 | breda20 | 40mm Bofors (20mm RM) | 1 (model missing) | 109 | 120 |
| 320 | type96 | 25mm AA turret (shielded triple) | 3 | 100 | 115 |
| 323 | type96 | 25mm AA turret (shielded single) | 1 | 109 | 115 |
| 324 | type96 | 25mm AA turret (shielded twin) | 2 | 109 | 115 |
| 327 | flak38 | 40mm Bofors (20mm KMS single) | 1 | 109 | 222 |
| 328 | skc30 | 40mm Bofors (37mm KMS twin) | 2 | 100 | 30 |
| 357 | fr57 | 40mm Bofors (57mm French) | 1 (model missing) | 600 | 120 |
| 360 | zif75 | 40mm Bofors (57mm USSR) | 1 (model missing) | 600 | 100 |
| 365 | bofors | 40mm Bofors (Swedish single) | 1 (model missing) | 109 | 90 |
| 366 | 2m3 | AA cannon 20mm (25mm USSR) | 1 (model missing) | 600 | 282 |
| 372 | flak38 | AA cannon 20mm (20mm GER quad) | 4 | 300 | 221 |
| 373 | skc30 | 40mm Bofors (37mm KMS twin) | 2 | 100 | 30 |
| 377 | gerat58 | 40mm Bofors (5.5 cm Gerät 58 twin) | 2 | 300 | 121 |
| 379 | 70k | 40mm Bofors (37mm USSR) | 4 | 150 | 151 |
| 386 | type98 | 40mm Bofors (JP 20 mm single) | 1 | 109 | 120 |
| 391 | type98 | 40mm Bofors (JP 20 mm quad) | 4 | 50 | 120 |
| 400 | skc30 | GrafZeppelinAATurretB (Graf Zeppelin twin (SK C/30 twins)) | 2 | 100 | 30 |
| 402 | 70k | 40mm Bofors (37mm (Irian)) | 1 (model missing) | 600 | 151 |
| 405 | bofors | 40mm Bofors (RN Mk I single) | 1 | 600 | 90 |
| 406 | bofors | 40mm Bofors (RN sextuple) | 6 | 100 | 90 |
| 411 | pompom | 40mm Bofors (RN pom-pom quad) | 4 | 150 | 115 |
| 414 | breda37 | 40mm Bofors (RM single) | 1 (model missing) | 600 | 60 |
| 502 | type96 | 25mm single AA (single (model 2 barrels)) | 2 | 240 | 115 |
| 507 | breda37 | 40mm Bofors (Breda 37 quad) | 4 (model missing) | 50 | 60 |
| 518 | type96 | 25mm AA turret (shielded quad) | 4 | 150 | 115 |
| 534 | mk103 | 40mm Double Bofors (3 cm Flak M44 quad model) | 4 | 75 | 250 |
| 535 | mk103 | 40mm Double Bofors (twin) | 2 | 109 | 249 |
| 567 | gerat58 | 40mm Bofors (5.5 cm Gerät 58 single) | 1 | 600 | 120 |
| 576 | bofors | 40mm Bofors (4 cm Flak 28) | 1 | 109 | 90 |
| 578 | flak38 | 2 cm Flak 30 (name Flak 30, model 20mmFlak38M2) | 2 | 172 | 219 |
| 605 | flak38 | 2 cm Flak 30 (name Flak 30, model 20mmFlak38) | 1 | 172 | 222 |
| 606 | flak38 | 2 cm Flak 30 Flakvierling (Flakvierling) | 4 | 150 | 221 |
| 610 | sm20 | 40mm Bofors (model 45mmSM20 (named Bofors)) | 4 | 150 | 135 |
| 611 | 2m3 | AA cannon 20mm (25mm 4M-120 quad) | 4 | 300 | 286 |
| 628 | flak38 | 2 cm Flak 30 (name Flak 30, model 20mmFlak38) | 1 | 172 | 222 |
| 629 | flak38 | AA cannon 20mm (kms/20mm quad) | 4 | 300 | 221 |
| 630 | skc30 | 3.7 cm SK C30 (twin) | 2 | 100 | 30 |
| 633 | breda37 | 40mm Bofors (Breda 37/54 twin) | 2 | 100 | 60 |
| 635 | breda20 | 40mm Bofors (Breda 20 twin) | 2 | 100 | 121 |
| 638 | flak43 | 40mm Bofors (model 20mmFlakM43U = 3.7 cm Flak M43U) | 2 | 100 | 179 |
| 642 | fr57 | 40mm Bofors (57mm French) | 2 | 300 | 121 |
| 655 | mk103 | 40mm Double Bofors (quad) | 4 | 75 | 250 |
| 656 | mk103 | 40mm Double Bofors (twin) | 2 | 109 | 249 |
| 657 | bofors | 40mm Bofors (4 cm Flak 28) | 1 | 109 | 90 |
| 783 | typhoon | Typhoon 25mm (Sa'ar 5) (Sa'ar 5 Typhoon) | 1 | 109 | 202 |
| 785 | mk38 | Mk 38 25mm (Burke Mk 38) | 1 | 75 | 180 |

## Left as they are

- 381: "20mm USSR": no model in the game data, gun unknown
- 569: BBRTT test row
- 570: BBRTT test row
- 675: Phalanx: 3,000-4,500 rpm real, game limit 20 shots/s (1,200 rpm) already reached
- 684: 30 mm CIWS: AK-630 4,000-5,000 rpm real, at the 20/s limit
- 697: decoy launcher (script)
- 787: AK-630M: at the 20/s limit
- 788: H/PJ-11: ~10,000 rpm real, at the 20/s limit
- machine guns (.50, .30, 7.7, 13 mm), plane turrets: not part of this change
