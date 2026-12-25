# Mission balance

Overlay paths replace matching game scenes. Source rows use the current newmis definitions.
The ratio is enemy score divided by player score (Allied / Japanese for unknown players).
Score = non-cargo hulls + class mass / 5000 + broadside kg / 500 + tubes / 8 + aircraft / 6.
This screening estimate cannot predict victory. BALANCE means Japanese player, ratio above 1.5 and no detected wave or support.
Instead of BALANCE: 'off menu' = the mission tree cannot start this scene; 'won n/m flights' = hidden auto-play flights of exactly this
scene and script (docs/balance_flights.tsv, tools/balance/prove.py), at least 3 with 2 of 3 won. An edited mission loses its proof.
Preserve the historical roster first. Consider support units if testing confirms excessive difficulty.

Each side lists visible hulls by VehicleClass type, Mass as displacement proxy, estimated largest-calibre salvo,
torpedo tubes, squadron aircraft and finite stocks by role, waves and support (coastal batteries or explicitly labelled ships).
Salvos use one_mode shell mass and the heavier beam of the largest calibre, assuming unrestricted fire for missing angles. Barrel and tube counts
use device labels, defaulting to one. Missing data contributes zero. ? marks unresolved types.
Waves count distinct Lua functions spawning named hidden units. Tables of hidden units spawned in a loop count; other dynamic references and repeated calls are unresolved.
OOB checks cover selected roster passages in newmis English backgrounds and the catalogue-linked USN06 and USN10 battleship claims.
Counts show deployed vs brief. Historical names take precedence over substitute models. Other briefs are unverified.

| Mission | Player | Ratio | Flags | J ships | J t | J kg | J TT | J air | J waves | J support | A ships | A t | A kg | A TT | A air | A waves | A support |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| bsm/bsm_01_stationed_at_pearl | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 2 | 0 | BB×8 CA/CL×3 Cargo×4 DD×3 LS×10 PT×1 SS×1 | 322078 | 36436 | 48 | ?×64 Fighter×4 | 3 | 0 |
| bsm/bsm_02_defense_of_the_philippines | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 2 | 0 | Cargo×5 PT×3 | 6649 | 0 | 12 | ?×32 | 0 | 5 |
| bsm/bsm_03_running_the_palawan_passage | Allied | 8.48 |  | Cargo×9 DD×1 LS×3 PT×2 SS×2 | 37997 | 488 | 29 | – | 3 | 0 | DD×1 | 1308 | 60 | 8 | – | 0 | 0 |
| bsm/bsm_04_vengance_at_luzon | Allied | 19.39 |  | CA/CL×1 Cargo×8 DD×2 PT×3 | 49472 | 1307 | 42 | ?×32 | 1 | 1 | – | 0 | 0 | 0 | ?×3 Fighter×1 LevelBomber×5 | 2 | 0 |
| bsm/bsm_05_raid_on_balikpapan | Allied | 2.97 |  | Cargo×7 DD×1 PT×2 | 43910 | 184 | 16 | – | 3 | 0 | DD×2 | 2616 | 120 | 16 | – | 0 | 0 |
| bsm/bsm_06_holding_lombok | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 2 | 0 | Cargo×1 DD×1 | 7308 | 60 | 8 | Fighter×42 | 0 | 4 |
| bsm/bsm_07_rand_java_sea | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 3 | 0 | CA/CL×1 DD×2 | 14218 | 1247 | 16 | – | 2 | 0 |
| bsm/bsm_08_strike_on_tulagi | Allied | 1.31 |  | CA/CL×1 Cargo×4 DD×2 | 34741 | 275 | 20 | DiveBomber×40 Fighter×92 TorpedoBomber×40 | 2 | 2 | CV×1 DD×2 | 35938 | 250 | 20 | ?×43 DiveBomber×33 LevelBomber×3 TorpedoBomber×33 | 1 | 0 |
| bsm/bsm_09_battle_of_the_coral_sea | Allied | 1.11 |  | CA/CL×1 CV×2 DD×3 | 77325 | 735 | 35 | DiveBomber×31 Fighter×46 TorpedoBomber×31 | 1 | 0 | CA/CL×1 CV×2 DD×2 | 94457 | 1130 | 20 | ?×23 DiveBomber×23 Fighter×1 LargeReconPlane×1 TorpedoBomber×26 | 0 | 0 |
| bsm/bsm_10_turning_point_at_midway | Allied | 0.22 |  | – | 0 | 0 | 0 | DiveBomber×21 Fighter×3 | 4 | 0 | Cargo×9 | 6620 | 30 | 0 | DiveBomber×20 Fighter×39 LargeReconPlane×1 LevelBomber×21 TorpedoBomber×20 | 1 | 4 |
| bsm/bsm_11_endgame_at_midway | Allied | 1.26 |  | CA/CL×3 CV×2 DD×2 SS×1 | 80757 | 3912 | 60 | DiveBomber×24 Fighter×18 TorpedoBomber×12 | 2 | 4 | CA/CL×1 CV×2 DD×2 | 81202 | 1262 | 20 | ?×6 DiveBomber×22 Fighter×22 LargeReconPlane×2 TorpedoBomber×22 | 0 | 0 |
| chg/ac_escape | Allied | 227.87 |  | CA/CL×2 DD×6 PT×5 | 37767 | 2203 | 92 | – | 0 | 0 | Cargo×1 | 800 | 0 | 0 | – | 0 | 0 |
| chg/chg_1_monster | Japanese | 0.00 |  | BB×1 | 31396 | 8082 | 0 | – | 0 | 0 | – | 0 | 0 | 0 | – | 1 | 0 |
| chg/chg_2_java | Japanese | 0.00 |  | CA/CL×1 DD×4 | 20656 | 1090 | 48 | – | 0 | 0 | – | 0 | 0 | 0 | – | 1 | 0 |
| chg/chg_3_hunt | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 0 | 0 | DD×3 | 4738 | 285 | 28 | LargeReconPlane×1 LevelBomber×3 | 0 | 0 |
| chg/chg_4_might | Japanese | 1.35 |  | BB×1 CA/CL×1 DD×2 | 81003 | 13443 | 26 | – | 0 | 0 | CA/CL×4 CV×2 DD×4 SS×2 | 119850 | 4722 | 54 | DiveBomber×55 TorpedoBomber×40 | 0 | 0 |
| chg/chg_5_tulagi | Japanese | 0.00 |  | – | 0 | 0 | 0 | DiveBomber×40 Fighter×92 TorpedoBomber×40 | 0 | 2 | – | 0 | 0 | 0 | – | 0 | 0 |
| chg/chg_6_forcez | Japanese | 1.74 | won 3/3 flights | – | 0 | 0 | 0 | Fighter×60 LevelBomber×150 | 0 | 0 | BB×2 CV×1 DD×2 | 105350 | 12921 | 2 | Fighter×52 | 0 | 0 |
| chg/chg_7_cargo | Allied | 18.67 |  | CA/CL×2 Cargo×12 DD×2 PT×2 | 92337 | 1688 | 78 | – | 0 | 0 | SS×1 | 1200 | 12 | 6 | – | 0 | 0 |
| chg/chg_8_persicope | Japanese | 4.10 | won 10/12 flights | SS×4 | 4800 | 152 | 24 | – | 0 | 0 | BB×1 CA/CL×1 DD×3 | 43466 | 7728 | 38 | – | 0 | 0 |
| chg/chg_9_coup | Japanese | 5.03 | won 2/3 flights | SS×3 | 3600 | 114 | 18 | – | 0 | 0 | CA/CL×1 CV×1 DD×2 PT×3 | 50762 | 729 | 30 | ?×23 DiveBomber×13 LargeReconPlane×1 TorpedoBomber×16 | 0 | 0 |
| chg/hrv_mission | Japanese | 1.76 |  | BB×1 CA/CL×1 DD×2 | 35942 | 5663 | 26 | – | 1 | 0 | DD×10 | 18000 | 1250 | 100 | DiveBomber×15 Fighter×86 | 1 | 20 |
| chg/pc_cargo | Japanese | 15.80 | off menu | – | 0 | 0 | 0 | Fighter×5 | 0 | 0 | Cargo×10 | 60000 | 0 | 0 | Fighter×7 | 0 | 0 |
| chg/usn_finale | Allied | – |  | – | 0 | 0 | 0 | – | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| chg/yamato | Japanese | 0.00 |  | BB×1 CA/CL×1 Cargo×9 DD×8 | 145825 | 14568 | 70 | – | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 2 |
| cotp-ijn/empires_fall | Japanese | 0.48 |  | CA/CL×5 CV×1 Cargo×4 DD×12 | 99701 | 7774 | 148 | DiveBomber×43 Fighter×43 TorpedoBomber×43 | 0 | 0 | CA/CL×4 CV×1 Cargo×4 DD×6 | 115321 | 3502 | 30 | – | 0 | 3 |
| cotp-ijn/hawaii | Japanese | 1.03 |  | BB×4 CA/CL×12 CV×4 Cargo×4 DD×30 | 975180 | 100405 | 360 | DiveBomber×172 Fighter×187 TorpedoBomber×172 | 2 | 0 | BB×11 CA/CL×17 DD×37 SS×4 | 713612 | 161354 | 410 | ?×64 LevelBomber×15 | 2 | 24 |
| cotp-ijn/ijn_01_attack_on_pearl_harbor | Japanese | 3.12 | off menu | – | 0 | 0 | 0 | DiveBomber×15 Fighter×30 SmallReconPlane×1 TorpedoBomber×15 | 0 | 0 | ?×14 DD×2 PT×1 | 4907 | 151 | 22 | ?×64 | 0 | 0 |
| cotp-ijn/ijn_02_force_z | Japanese | 9.28 | off menu | – | 0 | 0 | 0 | LevelBomber×21 | 0 | 0 | ?×1 BB×1 DD×3 | 48574 | 7390 | 24 | – | 0 | 0 |
| cotp-ijn/ijn_03_battle_of_the_java_sea | Japanese | 0.45 |  | ?×5 CA/CL×4 DD×14 | 58322 | 3989 | 166 | – | 0 | 0 | ?×13 CA/CL×3 | 35057 | 2096 | 12 | – | 0 | 0 |
| cotp-ijn/ijn_04_coral_sea | Japanese | 0.08 |  | CA/CL×4 CV×1 DD×1 | 58544 | 5224 | 57 | DiveBomber×3 Fighter×26 TorpedoBomber×9 | 0 | 0 | PT×2 | 198 | 0 | 8 | LargeReconPlane×1 | 0 | 0 |
| cotp-ijn/ijn_05_invasion_of_port_moresby | Japanese | 1.65 | off menu | ?×5 CA/CL×3 DD×5 | 31486 | 1901 | 73 | Fighter×3 | 0 | 0 | DD×3 PT×1 | 4515 | 245 | 30 | ?×108 DiveBomber×82 TorpedoBomber×80 | 0 | 14 |
| cotp-ijn/ijn_06_prelude_to_midway | Japanese | 2.35 | off menu | ?×3 SS×3 | 3600 | 114 | 18 | – | 0 | 0 | ?×4 Cargo×6 DD×2 SS×2 | 42000 | 268 | 36 | LargeReconPlane×1 | 0 | 0 |
| cotp-ijn/ijn_07_invasion_of_midway | Japanese | 0.54 |  | BB×1 CA/CL×2 CV×2 DD×2 | 116560 | 11060 | 42 | DiveBomber×66 Fighter×86 TorpedoBomber×66 | 0 | 0 | CA/CL×1 PT×1 SS×1 | 9772 | 362 | 16 | ?×109 DiveBomber×43 Fighter×3 LargeReconPlane×1 LevelBomber×60 TorpedoBomber×43 | 0 | 21 |
| cotp-ijn/ijn_08_defend_guadalcanal | Japanese | 1.30 |  | PT×1 | 99 | 23 | 4 | Fighter×72 LevelBomber×9 | 0 | 0 | ?×2 CA/CL×1 DD×2 LS×2 PT×2 | 17400 | 1324 | 28 | Fighter×6 | 0 | 0 |
| cotp-ijn/ijn_09_guadalcanal | Japanese | 0.87 |  | CA/CL×3 DD×1 | 24286 | 1533 | 37 | – | 0 | 0 | DD×6 | 7848 | 360 | 48 | SmallReconPlane×1 | 0 | 0 |
| cotp-ijn/ijn_10_sydney | Japanese | 3.13 | off menu | SS×4 | 3800 | 114 | 20 | – | 0 | 0 | Cargo×9 DD×1 PT×8 | 44792 | 125 | 42 | – | 0 | 0 |
| cotp-ijn/ijn_11_invasion_of_fiji | Japanese | 1.26 |  | ?×4 BB×1 CA/CL×2 CV×1 DD×4 | 99910 | 11184 | 60 | DiveBomber×43 Fighter×83 TorpedoBomber×43 | 0 | 0 | BB×1 CA/CL×1 Cargo×4 DD×1 PT×4 SS×1 | 111367 | 11612 | 38 | DiveBomber×80 Fighter×86 LargeReconPlane×3 LevelBomber×80 TorpedoBomber×80 | 0 | 2 |
| cotp-ijn/ijn_12_havaii_2 | Japanese | 1.43 |  | SS×2 | 2400 | 76 | 11 | SmallReconPlane×1 | 0 | 0 | Cargo×3 DD×1 | 19308 | 60 | 8 | – | 0 | 0 |
| cotp-ijn/ijn_13 | Japanese | 0.52 |  | ?×2 CV×1 | 41300 | 136 | 0 | DiveBomber×13 Fighter×34 TorpedoBomber×13 | 0 | 0 | Cargo×3 PT×5 | 18495 | 0 | 20 | – | 0 | 7 |
| cotp-ijn/ijn_14_invasion_of_havaii | Japanese | 1.34 |  | BB×1 CA/CL×2 CV×2 DD×4 | 168932 | 15342 | 56 | DiveBomber×33 Fighter×51 Kamikaze×132 TorpedoBomber×33 | 0 | 0 | BB×3 CA/CL×3 CV×1 DD×12 SS×2 | 216369 | 35887 | 158 | ?×23 DiveBomber×13 TorpedoBomber×13 | 0 | 0 |
| cotp-ijn/ijn_16_ambushed_at_wake_island | Japanese | 0.00 |  | Cargo×1 DD×1 | 7800 | 92 | 9 | – | 0 | 6 | – | 0 | 0 | 0 | – | 2 | 0 |
| cotp-ijn/prcpijn/ijn_01_attack_on_pearl_harbor | Japanese | 21.53 | off menu | – | 0 | 0 | 0 | DiveBomber×15 Fighter×30 SmallReconPlane×1 TorpedoBomber×15 | 0 | 0 | BB×9 CA/CL×5 Cargo×7 DD×10 LS×4 PT×1 | 403244 | 40809 | 136 | ?×64 | 0 | 0 |
| cotp-ijn/prcpijn/ijn_02_force_z | Japanese | 0.00 |  | – | 0 | 0 | 0 | LevelBomber×30 | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| cotp-ijn/prcpijn/ijn_03_battle_of_the_java_sea | Japanese | 0.76 |  | CA/CL×4 Cargo×5 DD×14 | 97722 | 3511 | 154 | – | 0 | 0 | CA/CL×6 DD×10 | 82074 | 4976 | 50 | – | 0 | 0 |
| cotp-ijn/prcpijn/ijn_04_coral_sea | Japanese | 0.00 |  | CA/CL×4 CV×1 DD×1 | 44850 | 2452 | 37 | DiveBomber×3 Fighter×26 TorpedoBomber×9 | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| cotp-ijn/prcpijn/ijn_05_invasion_of_port_moresby | Japanese | 1.30 |  | CA/CL×6 CV×2 Cargo×5 DD×11 | 174338 | 4842 | 130 | DiveBomber×46 Fighter×49 TorpedoBomber×46 | 0 | 0 | CA/CL×8 CV×2 DD×10 PT×1 | 188297 | 8754 | 106 | ?×108 DiveBomber×82 TorpedoBomber×80 | 2 | 11 |
| cotp-ijn/prcpijn/ijn_06_prelude_to_midway | Japanese | 1.37 |  | SS×10 | 12000 | 380 | 60 | – | 0 | 0 | Cargo×10 DD×2 SS×2 | 95864 | 528 | 32 | LargeReconPlane×1 | 1 | 0 |
| cotp-ijn/prcpijn/ijn_07_invasion_of_midway | Japanese | 0.30 |  | BB×1 CA/CL×4 CV×4 DD×7 | 208478 | 13212 | 107 | DiveBomber×132 Fighter×172 TorpedoBomber×132 | 0 | 0 | CA/CL×1 PT×1 SS×1 | 9772 | 362 | 16 | ?×109 DiveBomber×43 Fighter×3 LargeReconPlane×1 LevelBomber×60 TorpedoBomber×43 | 0 | 21 |
| cotp-ijn/prcpijn/ijn_08_defend_guadalcanal | Japanese | 4.44 |  | PT×1 | 99 | 23 | 4 | Fighter×72 LargeReconPlane×4 LevelBomber×18 | 0 | 5 | ?×2 BB×1 CA/CL×1 Cargo×6 DD×6 LS×3 | 154569 | 12547 | 60 | – | 0 | 0 |
| cotp-ijn/prcpijn/ijn_09_guadalcanal | Japanese | 0.78 |  | CA/CL×3 DD×2 | 25457 | 1637 | 41 | – | 0 | 0 | DD×6 | 7848 | 360 | 48 | SmallReconPlane×1 | 0 | 0 |
| cotp-ijn/prcpijn/ijn_10_sydney | Japanese | 2.19 | off menu | BB×1 CA/CL×2 | 62282 | 7404 | 24 | – | 0 | 0 | CA/CL×2 Cargo×14 DD×6 LS×12 PT×8 | 141667 | 2186 | 96 | – | 0 | 0 |
| cotp-ijn/prcpijn/ijn_11_invasion_of_fiji | Japanese | 1.10 |  | BB×1 CA/CL×2 CV×2 Cargo×4 DD×7 | 170610 | 11780 | 87 | DiveBomber×86 Fighter×86 TorpedoBomber×86 | 1 | 0 | BB×1 CA/CL×2 Cargo×4 DD×6 PT×4 SS×3 | 136632 | 12875 | 98 | DiveBomber×80 Fighter×87 LargeReconPlane×3 LevelBomber×80 TorpedoBomber×80 | 4 | 2 |
| cotp-ijn/prcpijn/ijn_12_havaii_2 | Japanese | 0.00 |  | SS×1 | 6560 | 38 | 8 | SmallReconPlane×1 | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| cotp-ijn/prcpijn/ijn_13 | Japanese | 0.01 |  | BB×2 CA/CL×5 CV×3 Cargo×6 DD×8 | 257377 | 16783 | 95 | DiveBomber×39 Fighter×69 TorpedoBomber×39 | 0 | 0 | Cargo×1 | 6000 | 0 | 0 | – | 0 | 7 |
| cotp-ijn/prcpijn/ijn_14_invasion_of_havaii | Japanese | 1.03 |  | BB×4 CA/CL×12 CV×8 DD×18 | 681080 | 59912 | 316 | DiveBomber×132 Fighter×150 Kamikaze×528 TorpedoBomber×132 | 1 | 0 | BB×10 CA/CL×15 CV×6 DD×36 SS×8 | 812411 | 107351 | 460 | – | 0 | 0 |
| cotp-ijn/prcpijn/ijn_15_strike_on_the_monster | Japanese | 0.00 |  | BB×1 | 31396 | 8160 | 0 | – | 1 | 0 | – | 0 | 0 | 0 | – | 7 | 0 |
| cotp-ijn/prcpijn/ijn_16_ambushed_at_wake_island | Japanese | 0.00 |  | Cargo×1 DD×1 | 7800 | 92 | 9 | – | 0 | 6 | – | 0 | 0 | 0 | – | 0 | 0 |
| cotp-ijn/prcpijn/prcpijn_02_force_z | Japanese | 0.00 |  | – | 0 | 0 | 0 | LevelBomber×15 | 1 | 0 | – | 0 | 0 | 0 | – | 2 | 0 |
| cotp-ijn/prcpijn/prcpijn_04_coral_sea | Japanese | 0.00 |  | CA/CL×4 CV×1 DD×1 | 44850 | 2452 | 37 | DiveBomber×3 Fighter×26 TorpedoBomber×9 | 1 | 0 | – | 0 | 0 | 0 | – | 1 | 0 |
| cotp-ijn/prcpijn/prcpijn_07_invasion_of_midway | Japanese | 0.30 |  | BB×1 CA/CL×4 CV×4 DD×7 | 209790 | 13216 | 100 | DiveBomber×132 Fighter×172 TorpedoBomber×132 | 0 | 0 | CA/CL×1 PT×1 SS×1 | 9772 | 362 | 16 | ?×109 DiveBomber×43 Fighter×3 LargeReconPlane×1 LevelBomber×60 TorpedoBomber×43 | 0 | 21 |
| cotp-ijn/prcpijn/prcpijn_08_defend_guadalcanal | Japanese | 3.54 |  | PT×1 | 99 | 23 | 4 | Fighter×72 LargeReconPlane×4 LevelBomber×45 | 1 | 5 | BB×1 CA/CL×1 Cargo×6 DD×6 LS×5 | 156569 | 12612 | 60 | – | 2 | 0 |
| cotp-ijn/prcpijn/prcpijn_12_havaii_2 | Japanese | 0.00 |  | SS×1 | 6560 | 38 | 8 | SmallReconPlane×1 | 1 | 0 | – | 0 | 0 | 0 | – | 2 | 0 |
| cotp-ijn/prcpijn/prcpijn_13 | Japanese | 0.01 |  | BB×2 CA/CL×5 CV×3 Cargo×6 DD×8 | 257377 | 16783 | 95 | DiveBomber×39 Fighter×69 TorpedoBomber×39 | 0 | 0 | Cargo×1 | 6000 | 30 | 0 | – | 1 | 7 |
| cotp-ijn/prcpijn/prcpijn_midway | Japanese | 0.30 |  | BB×1 CA/CL×3 CV×4 DD×7 | 194042 | 9241 | 78 | DiveBomber×132 Fighter×172 TorpedoBomber×132 | 0 | 0 | CA/CL×1 | 8473 | 350 | 6 | ?×109 DiveBomber×40 LevelBomber×60 TorpedoBomber×40 | 0 | 21 |
| cotp-ijn/prcpijn/prcpijn_solomons | Japanese | 3.32 |  | CA/CL×3 | 21857 | 1441 | 28 | – | 1 | 0 | BB×1 DD×6 | 48348 | 11385 | 48 | LargeReconPlane×1 | 0 | 0 |
| cotp-ijn/prelude | Japanese | 0.15 |  | BB×1 CA/CL×5 CV×2 Cargo×4 DD×18 | 266408 | 23171 | 192 | DiveBomber×86 Fighter×116 TorpedoBomber×86 | 1 | 0 | Cargo×7 DD×6 | 75936 | 825 | 60 | – | 5 | 7 |
| cotp-ijn/shogo_four | Japanese | 0.85 |  | BB×6 CA/CL×16 DD×13 | 609187 | 91182 | 224 | – | 0 | 0 | BB×6 CA/CL×5 CV×11 Cargo×10 DD×10 | 731724 | 57242 | 160 | – | 0 | 0 |
| cotp-ijn/shogo_one | Japanese | 0.00 |  | BB×4 CA/CL×13 DD×13 | 464369 | 63138 | 208 | – | 0 | 0 | – | 0 | 0 | 0 | – | 1 | 0 |
| cotp-ijn/shogo_three | Japanese | 0.53 |  | BB×2 CA/CL×5 CV×7 DD×11 | 449267 | 32114 | 88 | DiveBomber×231 Fighter×231 TorpedoBomber×231 | 2 | 0 | BB×3 CV×2 Cargo×10 DD×15 | 301848 | 28486 | 192 | – | 1 | 0 |
| cotp-ijn/shogo_two | Japanese | 3.12 | won 3/3 flights | BB×3 CA/CL×5 DD×9 | 227554 | 34836 | 108 | – | 0 | 0 | BB×8 CA/CL×18 DD×33 PT×50 | 528699 | 75379 | 716 | – | 0 | 0 |
| cotp-ijn/sydney | Japanese | 0.51 |  | BB×4 CA/CL×4 CV×2 Cargo×6 DD×20 | 347528 | 42654 | 200 | Fighter×86 TorpedoBomber×86 | 0 | 0 | BB×2 CA/CL×6 Cargo×9 DD×10 LS×11 | 241966 | 19276 | 46 | – | 0 | 0 |
| cotp-usn/bulls_run | Allied | 1.57 |  | BB×4 CA/CL×5 DD×11 | 234319 | 37019 | 147 | – | 2 | 0 | BB×2 CA/CL×3 DD×8 | 146771 | 24681 | 80 | – | 2 | 0 |
| cotp-usn/convoy_chase | Allied | 0.97 |  | BB×3 CA/CL×9 | 280775 | 35501 | 72 | DiveBomber×40 Fighter×80 LevelBomber×80 TorpedoBomber×40 | 2 | 0 | BB×2 CA/CL×10 DD×12 | 223576 | 49336 | 220 | – | 1 | 0 |
| cotp-usn/convoychase_two | Allied | 1.13 |  | BB×1 CA/CL×5 CV×2 Cargo×5 DD×6 | 171915 | 14849 | 78 | – | 0 | 0 | CA/CL×3 CV×1 DD×9 PT×8 | 85715 | 2897 | 162 | Fighter×83 | 1 | 5 |
| cotp-usn/def_aleutians | Allied | 6.62 |  | BB×7 CA/CL×7 CV×5 Cargo×2 DD×27 | 511590 | 59620 | 205 | ?×12 Fighter×25 LevelBomber×15 | 0 | 0 | CA/CL×3 DD×3 | 53874 | 7255 | 45 | ?×12 Fighter×40 | 0 | 0 |
| cotp-usn/def_sydney | Allied | 0.73 |  | BB×1 CA/CL×2 LS×13 PT×7 | 63625 | 7565 | 52 | – | 1 | 0 | CA/CL×2 CV×2 Cargo×10 DD×4 LS×12 PT×8 | 181051 | 2084 | 80 | – | 2 | 0 |
| cotp-usn/iwojima | Allied | 1.53 |  | CA/CL×6 CV×9 DD×13 | 453150 | 44098 | 267 | DiveBomber×387 Fighter×593 LevelBomber×132 TorpedoBomber×387 | 1 | 0 | BB×1 CA/CL×6 CV×8 DD×13 | 385053 | 18545 | 150 | DiveBomber×320 Fighter×320 TorpedoBomber×320 | 1 | 0 |
| cotp-usn/midway | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 0 | 0 | BB×2 CA/CL×7 DD×15 | 184050 | 36463 | 170 | ?×9 DiveBomber×40 Fighter×60 LevelBomber×100 TorpedoBomber×80 | 0 | 21 |
| cotp-usn/prcp_13_iwojima | Allied | 0.37 |  | – | 0 | 0 | 0 | Fighter×206 LevelBomber×132 | 8 | 0 | ?×10 BB×4 CA/CL×4 DD×12 LS×6 | 181498 | 32511 | 116 | – | 1 | 0 |
| cotp-usn/prcpus/prcp_01_eastern | Allied | inf |  | CA/CL×1 CV×1 DD×2 | 21993 | 1422 | 28 | DiveBomber×18 Fighter×18 TorpedoBomber×18 | 3 | 0 | – | 0 | 0 | 0 | – | 3 | 0 |
| cotp-usn/prcpus/prcp_04_defend | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 3 | 0 | – | 0 | 0 | 0 | ?×3 | 1 | 0 |
| cotp-usn/prcpus/prcp_07_tarawa | Allied | 0.09 |  | DD×1 PT×1 | 1899 | 115 | 13 | Fighter×66 SmallReconPlane×3 | 21 | 15 | BB×3 CA/CL×2 CV×3 Cargo×7 DD×4 LS×36 | 300558 | 14122 | 38 | ?×69 DiveBomber×39 Fighter×3 TorpedoBomber×39 | 3 | 0 |
| cotp-usn/prcpus/prcp_08_philsea | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 0 | 0 | CA/CL×6 CV×6 DD×12 SS×2 | 295073 | 7329 | 140 | Fighter×60 LargeReconPlane×2 | 1 | 0 |
| cotp-usn/prcpus/prcp_11_patrol | Allied | 42.58 |  | Cargo×4 PT×6 | 24594 | 138 | 24 | – | 3 | 0 | – | 0 | 0 | 0 | LargeReconPlane×2 | 4 | 0 |
| cotp-usn/prcpus/prcp_13_iwojima | Allied | 0.14 |  | – | 0 | 0 | 0 | Fighter×206 LevelBomber×132 | 0 | 0 | BB×6 CA/CL×10 CV×4 Cargo×10 DD×20 LS×6 | 631505 | 61110 | 208 | DiveBomber×160 Fighter×160 LevelBomber×36 TorpedoBomber×160 | 1 | 0 |
| cotp-usn/prcpus/prcp_14_okinawa | Allied | 6.32 |  | DD×6 | 9900 | 490 | 36 | DiveBomber×80 Fighter×166 TorpedoBomber×80 | 1 | 10 | DD×2 LS×4 | 7600 | 350 | 20 | – | 0 | 0 |
| cotp-usn/prcpus/prcpus_engano | Allied | 0.51 |  | CA/CL×1 CV×2 Cargo×4 DD×2 PT×2 | 61973 | 554 | 22 | DiveBomber×86 Fighter×86 TorpedoBomber×86 | 0 | 0 | BB×4 DD×1 | 176250 | 44225 | 10 | – | 0 | 0 |
| cotp-usn/prcpus/usn_01_battle_of_eastern_solomons | Allied | inf |  | CA/CL×1 CV×1 DD×2 | 21993 | 1422 | 28 | DiveBomber×18 Fighter×18 TorpedoBomber×18 | 3 | 0 | – | 0 | 0 | 0 | – | 3 | 0 |
| cotp-usn/prcpus/usn_02_battle_of_cape_esperance | Allied | 0.26 |  | CA/CL×1 DD×2 | 9525 | 562 | 24 | – | 1 | 4 | CA/CL×4 DD×5 | 62661 | 3650 | 50 | – | 0 | 0 |
| cotp-usn/prcpus/usn_03_battle_of_santa_cruz | Allied | 0.06 |  | – | 0 | 0 | 0 | DiveBomber×9 | 3 | 0 | CV×1 DD×3 | 38060 | 350 | 40 | ?×39 LargeReconPlane×1 | 2 | 0 |
| cotp-usn/prcpus/usn_04_defend_guadalcanal | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 3 | 0 | – | 0 | 0 | 0 | ?×3 | 1 | 0 |
| cotp-usn/prcpus/usn_05_guadalcanal_1st_battle | Allied | 1.11 | OOB Allied us battleships 0 vs 2 | CA/CL×2 DD×9 | 33897 | 2606 | 88 | – | 0 | 0 | CA/CL×4 DD×4 | 49433 | 2942 | 54 | – | 0 | 0 |
| cotp-usn/prcpus/usn_06_guadalcanal_2nd_battle | Allied | 1.83 |  | Cargo×3 | 18000 | 46 | 0 | – | 0 | 7 | SS×1 | 1200 | 12 | 6 | – | 1 | 0 |
| cotp-usn/prcpus/usn_07_invasion_of_tarawa | Allied | 0.09 |  | DD×1 PT×1 | 1899 | 115 | 13 | Fighter×66 SmallReconPlane×3 | 21 | 15 | BB×3 CA/CL×2 CV×3 Cargo×7 DD×4 LS×36 | 300558 | 14077 | 38 | ?×69 DiveBomber×39 Fighter×3 TorpedoBomber×39 | 3 | 0 |
| cotp-usn/prcpus/usn_08_battle_of_philippine_sea | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 0 | 0 | CA/CL×6 CV×6 DD×12 SS×2 | 295073 | 7329 | 140 | Fighter×60 LargeReconPlane×2 | 1 | 0 |
| cotp-usn/prcpus/usn_09_leyte | Allied | 0.13 |  | Cargo×1 | 50 | 0 | 0 | Fighter×86 Kamikaze×22 | 0 | 2 | CV×7 DD×6 | 200500 | 1268 | 60 | DiveBomber×174 Fighter×123 TorpedoBomber×141 | 0 | 0 |
| cotp-usn/prcpus/usn_10_battle_of_cape_engano | Allied | 0.58 |  | CA/CL×1 CV×2 Cargo×4 DD×2 PT×2 SS×4 | 62773 | 554 | 30 | DiveBomber×98 Fighter×86 TorpedoBomber×95 | 0 | 0 | BB×4 DD×1 | 176250 | 44225 | 10 | – | 0 | 0 |
| cotp-usn/prcpus/usn_11_protecting_iowa | Allied | 42.58 |  | Cargo×4 PT×6 | 24594 | 138 | 24 | – | 3 | 0 | – | 0 | 0 | 0 | LargeReconPlane×2 | 4 | 0 |
| cotp-usn/prcpus/usn_12_indochina | Allied | 13.42 |  | CA/CL×5 Cargo×6 DD×7 PT×13 | 83323 | 2470 | 164 | – | 0 | 2 | – | 0 | 0 | 0 | Fighter×30 | 0 | 0 |
| cotp-usn/prcpus/usn_13_battle_of_iwo_jima | Allied | 0.33 |  | – | 0 | 0 | 0 | Fighter×206 LevelBomber×132 | 8 | 0 | BB×4 CA/CL×4 Cargo×10 DD×12 LS×6 | 318618 | 32761 | 116 | – | 1 | 0 |
| cotp-usn/prcpus/usn_14_battle_of_okinawa | Allied | 6.32 |  | DD×6 | 9900 | 490 | 36 | DiveBomber×80 Fighter×166 TorpedoBomber×80 | 1 | 10 | DD×2 LS×4 | 7600 | 350 | 20 | – | 0 | 0 |
| cotp-usn/prcpus/usn_15_battle_of_surigao_strait | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 1 | 0 | BB×6 CA/CL×8 DD×28 PT×1 | 324441 | 29347 | 281 | – | 0 | 0 |
| cotp-usn/prcpus/usn_16_endgame_at_kure | Allied | 0.75 |  | CV×5 Cargo×1 PT×2 | 65992 | 750 | 8 | ?×104 DiveBomber×80 Kamikaze×660 TorpedoBomber×80 | 0 | 0 | BB×5 CA/CL×10 DD×10 | 352576 | 63497 | 112 | – | 1 | 0 |
| cotp-usn/sol_strike | Allied | 1.06 |  | BB×2 CA/CL×11 CV×2 Cargo×28 DD×29 | 475286 | 25452 | 263 | – | 1 | 0 | CA/CL×11 CV×2 Cargo×4 DD×16 | 314188 | 19578 | 180 | DiveBomber×86 Fighter×86 TorpedoBomber×172 | 0 | 0 |
| cotp-usn/us_asw | Allied | 0.25 |  | Cargo×2 PT×3 | 12297 | 115 | 12 | – | 3 | 0 | Cargo×6 DD×5 | 83560 | 665 | 50 | – | 4 | 0 |
| cotp-usn/us_fiji | Allied | 4.81 |  | BB×3 CA/CL×4 CV×2 Cargo×15 DD×18 PT×26 | 398669 | 44474 | 218 | DiveBomber×80 Fighter×172 LevelBomber×80 TorpedoBomber×80 | 1 | 2 | CA/CL×1 CV×3 DD×6 LS×1 PT×11 | 126246 | 1900 | 104 | Fighter×6 TorpedoBomber×6 | 1 | 0 |
| cotp-usn/us_osumi | Allied | 0.78 |  | BB×4 CA/CL×4 Cargo×21 DD×9 | 334866 | 62160 | 161 | Fighter×86 | 2 | 0 | BB×1 CA/CL×4 CV×6 Cargo×6 DD×18 | 379916 | 30054 | 180 | DiveBomber×245 Fighter×250 TorpedoBomber×240 | 3 | 0 |
| cotp-usn/us_southpac | Allied | inf |  | BB×1 CA/CL×2 CV×4 DD×14 | 211596 | 20266 | 56 | DiveBomber×172 Fighter×172 TorpedoBomber×172 | 3 | 0 | – | 0 | 0 | 0 | – | 4 | 0 |
| cotp-usn/usn_01_battle_of_eastern_solomons | Allied | 0.11 |  | – | 0 | 0 | 0 | DiveBomber×21 Fighter×6 TorpedoBomber×6 | 2 | 0 | ?×1 CV×1 DD×8 | 45432 | 950 | 84 | ?×71 DiveBomber×26 TorpedoBomber×13 | 2 | 0 |
| cotp-usn/usn_02_battle_of_cape_esperance | Allied | 0.26 |  | CA/CL×1 DD×2 | 9525 | 562 | 24 | – | 0 | 4 | CA/CL×4 DD×5 | 62661 | 3650 | 50 | – | 0 | 0 |
| cotp-usn/usn_03_battle_of_santa_cruz | Allied | 0.06 |  | – | 0 | 0 | 0 | DiveBomber×9 | 3 | 0 | CV×1 DD×3 | 38060 | 350 | 40 | ?×39 LargeReconPlane×1 | 2 | 0 |
| cotp-usn/usn_04_defend_guadalcanal | Allied | 1.87 |  | CA/CL×1 CV×1 DD×2 | 39293 | 1492 | 20 | DiveBomber×46 Fighter×46 TorpedoBomber×40 | 0 | 0 | ?×3 Cargo×4 DD×1 | 25800 | 125 | 10 | ?×62 | 0 | 0 |
| cotp-usn/usn_05_guadalcanal_1st_battle | Allied | 1.61 |  | CA/CL×2 DD×9 | 33897 | 2606 | 88 | – | 0 | 0 | CA/CL×2 DD×4 | 26603 | 1912 | 48 | – | 0 | 0 |
| cotp-usn/usn_06_guadalcanal_2nd_battle | Allied | 1.83 |  | Cargo×3 | 18000 | 46 | 0 | – | 0 | 7 | SS×1 | 1200 | 12 | 6 | – | 0 | 0 |
| cotp-usn/usn_07_invasion_of_tarawa | Allied | 0.12 |  | DD×1 PT×1 | 1899 | 115 | 13 | Fighter×66 SmallReconPlane×3 | 0 | 15 | ?×36 BB×3 CA/CL×2 CV×1 Cargo×7 DD×3 | 241486 | 13804 | 30 | ?×23 DiveBomber×13 Fighter×3 TorpedoBomber×13 | 0 | 0 |
| cotp-usn/usn_08_battle_of_philippine_sea | Allied | 0.12 |  | – | 0 | 0 | 0 | Fighter×9 TorpedoBomber×12 | 0 | 0 | CA/CL×1 CV×2 DD×3 | 73973 | 799 | 36 | Fighter×20 | 0 | 0 |
| cotp-usn/usn_09_leyte | Allied | 0.12 |  | Cargo×1 | 100 | 0 | 0 | ?×4 Divebomber×1 Fighter×86 Kamikaze×10 | 0 | 2 | CA/CL×1 CV×4 | 116873 | 646 | 6 | DiveBomber×235 Fighter×282 TorpedoBomber×122 | 0 | 0 |
| cotp-usn/usn_10_battle_of_cape_engano | Allied | 1.05 |  | CA/CL×1 CV×2 Cargo×4 DD×4 | 65075 | 805 | 30 | DiveBomber×92 Fighter×86 TorpedoBomber×89 | 0 | 0 | BB×2 DD×1 | 91100 | 22175 | 10 | – | 0 | 0 |
| cotp-usn/usn_11_protecting_iowa | Allied | 42.58 |  | Cargo×4 PT×6 | 24594 | 138 | 24 | – | 3 | 0 | – | 0 | 0 | 0 | LargeReconPlane×2 | 4 | 0 |
| cotp-usn/usn_12_indochina | Allied | 36.53 |  | CA/CL×3 Cargo×6 DD×2 PT×7 | 62479 | 1765 | 68 | – | 0 | 2 | – | 0 | 0 | 0 | Fighter×6 | 0 | 0 |
| cotp-usn/usn_13_battle_of_iwo_jima | Allied | 0.37 |  | – | 0 | 0 | 0 | Fighter×206 LevelBomber×132 | 8 | 0 | ?×10 BB×4 CA/CL×4 DD×12 LS×6 | 181498 | 32511 | 116 | – | 1 | 0 |
| cotp-usn/usn_14_battle_of_okinawa | Allied | 0.68 |  | DD×3 | 5400 | 276 | 27 | DiveBomber×83 Fighter×166 LevelBomber×3 TorpedoBomber×80 | 0 | 10 | ?×8 BB×1 CA/CL×1 CV×1 DD×5 LS×1 | 96850 | 12937 | 50 | DiveBomber×43 Fighter×43 LevelBomber×19 TorpedoBomber×43 | 0 | 0 |
| cotp-usn/usn_final_battle | Allied | 0.05 |  | SS×8 | 9600 | 304 | 48 | ?×24 LargeReconPlane×1 | 1 | 0 | BB×4 CA/CL×10 CV×6 DD×36 | 537376 | 79116 | 400 | Fighter×240 | 0 | 0 |
| ijn/alt_coral | Japanese | 1.00 |  | CA/CL×5 CV×1 Cargo×3 DD×8 SS×2 | 92129 | 6217 | 116 | DiveBomber×43 Fighter×43 TorpedoBomber×43 | 1 | 0 | BB×3 CA/CL×2 Cargo×1 DD×5 | 122166 | 21529 | 44 | – | 3 | 0 |
| ijn/esmp/01_coral_sea | Japanese | 0.03 |  | CA/CL×9 CV×3 DD×13 | 180521 | 5574 | 167 | DiveBomber×64 Fighter×62 TorpedoBomber×63 | 0 | 0 | Cargo×1 DD×1 | 7800 | 100 | 10 | – | 1 | 0 |
| ijn/esmp/02_mi | Japanese | 0.27 |  | BB×2 CA/CL×3 CV×4 DD×12 | 242925 | 15272 | 124 | DiveBomber×72 Fighter×73 TorpedoBomber×82 | 1 | 0 | – | 0 | 0 | 0 | ?×109 DiveBomber×40 LevelBomber×60 TorpedoBomber×40 | 3 | 2 |
| ijn/esmp/03_south_pacific | Japanese | 1.10 |  | CA/CL×1 CV×3 DD×8 | 110136 | 2790 | 72 | Fighter×9 LargeReconPlane×2 | 3 | 0 | CA/CL×4 CV×1 DD×6 | 81548 | 3803 | 72 | ?×38 DiveBomber×19 TorpedoBomber×13 | 4 | 0 |
| ijn/esmp/04_solomon_sea | Japanese | 1.09 |  | BB×1 CA/CL×2 DD×7 | 51567 | 6319 | 69 | – | 1 | 0 | BB×1 Cargo×1 DD×4 | 57510 | 11480 | 48 | – | 0 | 7 |
| ijn/esmp/05_philippine_sea | Japanese | 0.00 |  | BB×5 CA/CL×13 CV×9 DD×21 | 610760 | 61949 | 310 | ?×200 | 0 | 0 | – | 0 | 0 | 0 | – | 1 | 0 |
| ijn/esmp/06_sibuyan_dash | Japanese | 0.00 |  | BB×5 CA/CL×12 DD×15 | 395606 | 58379 | 263 | – | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| ijn/esmp/07_surigao | Japanese | 2.26 |  | BB×2 CA/CL×1 DD×4 | 82640 | 17976 | 44 | – | 1 | 0 | BB×6 CA/CL×8 DD×9 | 290482 | 26965 | 96 | – | 1 | 0 |
| ijn/esmp/08_engano | Japanese | 1.64 | won 2/3 flights | BB×2 CA/CL×3 CV×4 DD×8 | 169967 | 12878 | 52 | Fighter×12 | 0 | 0 | BB×3 CA/CL×4 DD×8 | 193547 | 36903 | 98 | – | 0 | 0 |
| ijn/esmp/09_samar | Japanese | 0.53 |  | BB×4 CA/CL×8 DD×11 | 270405 | 40547 | 183 | – | 0 | 0 | CV×6 DD×7 | 175200 | 1319 | 70 | DiveBomber×18 Fighter×115 TorpedoBomber×90 | 1 | 0 |
| ijn/esmp/10_san_jose | Japanese | 0.24 |  | CA/CL×2 DD×6 | 31995 | 1960 | 54 | – | 0 | 0 | Cargo×1 PT×2 | 6198 | 30 | 8 | Fighter×6 LevelBomber×5 | 0 | 5 |
| ijn/esmp/11_tengo | Japanese | 0.04 |  | BB×1 CA/CL×1 DD×11 SS×1 | 101597 | 14736 | 87 | – | 0 | 0 | Cargo×1 | 13712 | 30 | 0 | LargeReconPlane×1 | 1 | 8 |
| ijn/ijn_10_port | Japanese | 0.28 |  | BB×1 CA/CL×5 CV×3 Cargo×6 DD×14 | 233611 | 19626 | 232 | DiveBomber×129 Fighter×129 TorpedoBomber×129 | 1 | 0 | Cargo×8 DD×12 | 131296 | 1700 | 120 | – | 7 | 17 |
| ijn/ijn_11_operation_to | Japanese | 1.06 |  | BB×2 CA/CL×4 CV×1 DD×7 | 118660 | 15710 | 78 | Fighter×2 | 0 | 0 | CA/CL×2 DD×23 PT×9 | 59705 | 4929 | 225 | – | 3 | 0 |
| ijn/ijn_12_panama | Japanese | 8.31 |  | SS×3 | 19680 | 114 | 24 | – | 1 | 0 | CA/CL×2 CV×1 Cargo×29 DD×4 PT×8 | 269044 | 2924 | 72 | LargeReconPlane×2 SmallReconPlane×3 | 2 | 0 |
| ijn/ijn_13_yorktown | Japanese | 1.73 |  | CV×1 DD×2 SS×2 | 40520 | 536 | 28 | – | 2 | 0 | Cargo×6 DD×6 SS×1 | 62744 | 887 | 74 | – | 3 | 0 |
| ijn/ijn_14_prelude_mid | Japanese | 6.54 |  | – | 0 | 0 | 0 | Fighter×15 LevelBomber×40 | 7 | 0 | Cargo×12 DD×6 PT×11 | 127209 | 510 | 92 | Fighter×30 | 4 | 7 |
| ijn/ijn_15_midway | Japanese | 0.13 |  | BB×4 CA/CL×12 CV×4 Cargo×6 DD×22 | 724436 | 67576 | 324 | DiveBomber×172 Fighter×172 TorpedoBomber×172 | 1 | 0 | Cargo×8 | 63424 | 50 | 0 | ?×109 DiveBomber×40 Fighter×15 LevelBomber×60 TorpedoBomber×40 | 4 | 21 |
| ijn/ijn_16_aleutians | Japanese | 12.19 |  | CA/CL×1 Cargo×2 DD×2 | 21525 | 456 | 26 | Fighter×5 | 1 | 0 | BB×1 CA/CL×6 DD×23 PT×9 | 156885 | 19120 | 272 | ?×24 Fighter×20 | 1 | 0 |
| ijn/ijn_17_gaud | Japanese | 46.00 |  | – | 0 | 0 | 0 | LargeReconPlane×3 | 2 | 0 | Cargo×5 | 30000 | 0 | 0 | Fighter×36 LevelBomber×33 TorpedoBomber×33 | 3 | 22 |
| ijn/ijn_18_solomons | Japanese | 1.46 |  | CA/CL×3 DD×4 SS×1 | 30534 | 2955 | 130 | – | 1 | 0 | CA/CL×5 Cargo×10 DD×6 | 127569 | 2378 | 90 | LargeReconPlane×2 | 2 | 0 |
| ijn/ijn_19_coral_two | Japanese | 0.00 |  | – | 0 | 0 | 0 | DiveBomber×40 Fighter×80 LevelBomber×80 TorpedoBomber×40 | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| ijn/ijn_1_pearl | Japanese | inf |  | – | 0 | 0 | 0 | – | 5 | 0 | BB×11 CA/CL×3 CV×1 Cargo×10 DD×3 LS×11 PT×4 SS×2 | 524119 | 64173 | 60 | ?×87 DiveBomber×25 Fighter×2 TorpedoBomber×26 | 1 | 0 |
| ijn/ijn_20_fiji | Japanese | 1.16 |  | BB×2 CA/CL×12 CV×3 Cargo×2 DD×22 LS×4 PT×10 SS×1 | 371352 | 35266 | 410 | DiveBomber×129 Fighter×132 LevelBomber×6 TorpedoBomber×129 | 0 | 0 | BB×5 CA/CL×10 CV×2 Cargo×24 DD×23 | 558035 | 58604 | 244 | DiveBomber×80 Fighter×172 LevelBomber×80 TorpedoBomber×80 | 0 | 4 |
| ijn/ijn_21_tarawa | Japanese | 0.21 |  | CA/CL×2 Cargo×8 DD×9 | 112200 | 2538 | 75 | – | 0 | 15 | SS×4 | 4800 | 24 | 40 | – | 0 | 0 |
| ijn/ijn_22_zuiryu | Japanese | 0.18 |  | CA/CL×1 Cargo×6 DD×4 PT×8 | 49917 | 752 | 88 | – | 0 | 0 | Cargo×5 | 30000 | 120 | 0 | – | 3 | 0 |
| ijn/ijn_23_def_fiji | Japanese | 0.01 |  | BB×6 CA/CL×6 DD×22 | 295771 | 48164 | 134 | DiveBomber×80 Fighter×172 LevelBomber×80 TorpedoBomber×80 | 1 | 2 | – | 0 | 0 | 0 | Fighter×3 LevelBomber×12 | 0 | 0 |
| ijn/ijn_24_def_gaud | Japanese | 0.67 |  | CA/CL×4 Cargo×3 DD×7 | 106697 | 9790 | 94 | – | 1 | 7 | CA/CL×3 DD×6 | 49782 | 8073 | 60 | – | 3 | 0 |
| ijn/ijn_25_def_port | Japanese | 0.01 |  | BB×2 CA/CL×7 CV×2 DD×12 PT×10 | 199310 | 31647 | 166 | DiveBomber×86 Fighter×86 TorpedoBomber×86 | 0 | 0 | Cargo×1 | 6000 | 0 | 0 | – | 0 | 7 |
| ijn/ijn_26_phil_sea | Japanese | inf |  | – | 0 | 0 | 0 | – | 1 | 0 | CA/CL×1 CV×4 DD×7 | 152610 | 2912 | 70 | – | 0 | 0 |
| ijn/ijn_27_kantai | Japanese | 0.26 |  | CA/CL×2 CV×4 DD×6 | 122118 | 2381 | 74 | DiveBomber×172 Fighter×172 LargeReconPlane×1 TorpedoBomber×172 | 3 | 0 | CV×3 DD×5 | 102100 | 625 | 50 | – | 0 | 0 |
| ijn/ijn_28_prelude | Japanese | 1.20 |  | BB×7 CA/CL×12 CV×4 DD×22 SS×1 | 752084 | 88370 | 318 | DiveBomber×172 Fighter×184 SmallReconPlane×1 TorpedoBomber×172 | 0 | 0 | BB×15 CA/CL×12 CV×2 DD×24 | 846301 | 173914 | 240 | – | 1 | 0 |
| ijn/ijn_29_hawaii | Japanese | 0.41 |  | BB×5 CA/CL×4 CV×4 Cargo×5 DD×15 | 625268 | 59111 | 111 | DiveBomber×172 Fighter×172 TorpedoBomber×172 | 2 | 0 | BB×2 CA/CL×2 Cargo×15 DD×9 LS×6 | 270900 | 28117 | 102 | ?×64 | 1 | 29 |
| ijn/ijn_2_force | Japanese | 3.75 |  | Cargo×9 PT×10 | 54990 | 644 | 40 | Fighter×5 LevelBomber×30 | 2 | 0 | BB×5 CA/CL×3 DD×5 | 200771 | 34055 | 23 | – | 3 | 0 |
| ijn/ijn_30_finale | Japanese | 0.00 |  | CA/CL×2 Cargo×3 | 45000 | 2154 | 12 | ?×24 Fighter×40 | 1 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| ijn/ijn_3_philippines | Japanese | 5.76 |  | Cargo×6 | 36000 | 276 | 0 | – | 2 | 0 | Cargo×5 PT×10 | 69550 | 125 | 40 | Fighter×93 | 4 | 2 |
| ijn/ijn_4_java | Japanese | 2.01 |  | – | 0 | 0 | 0 | LevelBomber×30 TorpedoBomber×30 | 1 | 0 | CA/CL×3 DD×3 | 41310 | 1902 | 16 | – | 2 | 0 |
| ijn/ijn_5_adamans | Japanese | 0.82 |  | BB×1 CA/CL×5 CV×2 Cargo×2 DD×14 | 209508 | 20471 | 128 | DiveBomber×86 Fighter×86 TorpedoBomber×86 | 0 | 0 | BB×2 CA/CL×4 Cargo×8 DD×15 PT×3 | 216193 | 17110 | 156 | Fighter×43 TorpedoBomber×40 | 2 | 0 |
| ijn/ijn_6_indian | Japanese | 0.00 |  | BB×6 CA/CL×4 CV×6 DD×8 | 413859 | 43782 | 84 | DiveBomber×258 Fighter×258 TorpedoBomber×258 | 0 | 0 | – | 0 | 0 | 0 | – | 4 | 0 |
| ijn/ijn_7_germans | Japanese | 0.00 |  | CA/CL×2 Cargo×1 DD×4 | 72036 | 7813 | 32 | – | 0 | 0 | – | 0 | 0 | 0 | – | 2 | 0 |
| ijn/ijn_8_north_sol | Japanese | 13.71 |  | SS×3 | 3600 | 114 | 18 | – | 1 | 0 | BB×1 Cargo×11 DD×4 | 148698 | 11625 | 40 | ?×3 Fighter×86 TorpedoBomber×43 | 4 | 2 |
| ijn/ijn_9_coral | Japanese | 0.15 |  | CA/CL×7 CV×5 Cargo×7 DD×14 | 283805 | 12504 | 200 | DiveBomber×215 Fighter×215 TorpedoBomber×215 | 0 | 0 | Cargo×10 DD×5 PT×2 | 91484 | 700 | 68 | – | 6 | 0 |
| ijn/jm/ijn_01_attack_on_pearl_harbor | Japanese | 14.95 | off menu | – | 0 | 0 | 0 | DiveBomber×15 Fighter×30 SmallReconPlane×1 TorpedoBomber×15 | 0 | 0 | BB×8 CA/CL×2 Cargo×3 DD×3 PT×1 | 280981 | 33294 | 36 | ?×64 | 0 | 0 |
| ijn/jm/ijn_02_force_z | Japanese | 13.56 | off menu | – | 0 | 0 | 0 | LevelBomber×21 | 0 | 0 | BB×2 DD×3 | 80050 | 13029 | 3 | – | 0 | 0 |
| ijn/jm/ijn_03_battle_of_the_java_sea | Japanese | 0.75 |  | CA/CL×4 Cargo×5 DD×14 | 95225 | 4519 | 154 | – | 0 | 0 | CA/CL×6 DD×10 | 77575 | 5019 | 57 | – | 0 | 0 |
| ijn/jm/ijn_04_coral_sea | Japanese | 0.08 |  | CA/CL×4 CV×1 DD×1 | 58544 | 5224 | 57 | DiveBomber×3 Fighter×26 TorpedoBomber×9 | 0 | 0 | PT×2 | 198 | 0 | 8 | LargeReconPlane×1 | 0 | 0 |
| ijn/jm/ijn_05_invasion_of_port_moresby | Japanese | 1.56 | off menu | CA/CL×3 Cargo×5 DD×5 | 61376 | 2361 | 73 | Fighter×3 | 0 | 0 | DD×3 PT×1 | 4515 | 245 | 30 | ?×108 DiveBomber×82 TorpedoBomber×80 | 0 | 14 |
| ijn/jm/ijn_06_prelude_to_midway | Japanese | 2.32 | off menu | SS×6 | 7200 | 228 | 36 | – | 0 | 0 | Cargo×10 DD×2 SS×2 | 96848 | 368 | 36 | LargeReconPlane×1 | 0 | 0 |
| ijn/jm/ijn_07_invasion_of_midway | Japanese | 0.37 |  | BB×2 CA/CL×2 CV×2 DD×2 | 188016 | 24274 | 42 | DiveBomber×66 Fighter×86 TorpedoBomber×66 | 0 | 0 | CA/CL×1 PT×1 SS×1 | 9772 | 362 | 16 | ?×109 DiveBomber×43 Fighter×3 LargeReconPlane×1 LevelBomber×60 TorpedoBomber×43 | 0 | 21 |
| ijn/jm/ijn_08_defend_guadalcanal | Japanese | 1.53 | off menu | PT×1 | 99 | 23 | 4 | Fighter×72 LevelBomber×9 | 0 | 0 | CA/CL×1 Cargo×2 DD×2 LS×2 PT×2 | 44322 | 1374 | 28 | Fighter×6 | 0 | 0 |
| ijn/jm/ijn_09_guadalcanal | Japanese | 0.87 |  | CA/CL×3 DD×1 | 24286 | 1533 | 37 | – | 0 | 0 | DD×6 | 7848 | 360 | 48 | SmallReconPlane×1 | 0 | 0 |
| ijn/jm/ijn_10_sydney | Japanese | 3.13 | off menu | SS×4 | 3800 | 114 | 20 | – | 0 | 0 | Cargo×9 DD×1 PT×8 | 44792 | 125 | 42 | – | 0 | 0 |
| ijn/jm/ijn_11_invasion_of_fiji | Japanese | 1.15 |  | BB×1 CA/CL×2 CV×1 Cargo×4 DD×4 | 133860 | 13948 | 57 | Fighter×83 TorpedoBomber×86 | 0 | 0 | BB×1 CA/CL×1 Cargo×4 DD×1 PT×4 SS×1 | 111367 | 11612 | 38 | DiveBomber×80 Fighter×86 LargeReconPlane×3 LevelBomber×80 TorpedoBomber×80 | 0 | 2 |
| ijn/jm/ijn_12_havaii_2 | Japanese | 1.43 |  | SS×2 | 2400 | 76 | 11 | SmallReconPlane×1 | 0 | 0 | Cargo×3 DD×1 | 19308 | 60 | 8 | – | 0 | 0 |
| ijn/jm/ijn_13 | Japanese | 0.51 |  | CV×1 Cargo×2 | 53300 | 228 | 0 | DiveBomber×13 Fighter×34 TorpedoBomber×13 | 0 | 0 | Cargo×3 PT×5 | 18495 | 0 | 20 | – | 0 | 7 |
| ijn/jm/ijn_14_invasion_of_havaii | Japanese | 1.34 |  | BB×1 CA/CL×2 CV×2 DD×4 | 168932 | 15342 | 56 | DiveBomber×33 Fighter×51 Kamikaze×132 TorpedoBomber×33 | 0 | 0 | BB×3 CA/CL×3 CV×1 DD×12 SS×2 | 216369 | 35887 | 158 | ?×23 DiveBomber×13 TorpedoBomber×13 | 0 | 0 |
| ijn/lm/ijn_14_prelude_mid | Japanese | 6.54 | off menu | – | 0 | 0 | 0 | Fighter×15 LevelBomber×40 | 0 | 0 | Cargo×12 DD×6 PT×11 | 127209 | 510 | 92 | Fighter×30 | 0 | 7 |
| ijn/lm/java_charge | Japanese | 0.21 |  | BB×7 CA/CL×14 DD×13 | 893752 | 126325 | 149 | – | 0 | 0 | CA/CL×8 DD×14 | 123604 | 18570 | 140 | – | 2 | 0 |
| ijn/lm/kan_kes | Japanese | 0.13 |  | BB×1 CA/CL×5 CV×4 DD×8 | 462208 | 32288 | 76 | DiveBomber×172 Fighter×172 TorpedoBomber×172 | 1 | 0 | ?×1 CA/CL×2 CV×2 DD×3 | 89800 | 2974 | 30 | – | 1 | 0 |
| ijn/lm/mg_final | Japanese | 0.00 |  | BB×1 CA/CL×9 CV×10 DD×14 | 899500 | 61913 | 140 | Fighter×860 TorpedoBomber×430 | 1 | 0 | – | 0 | 0 | 0 | – | 2 | 0 |
| ijn/lm/mt_rng | Japanese | 0.29 |  | BB×5 CA/CL×19 CV×10 DD×26 | 1396388 | 141627 | 226 | DiveBomber×444 Fighter×444 TorpedoBomber×444 | 0 | 0 | BB×2 CA/CL×10 DD×6 | 322750 | 81090 | 90 | – | 1 | 0 |
| ijn/lm/sf_dash | Japanese | 0.22 |  | BB×4 CA/CL×5 CV×4 Cargo×4 DD×15 LS×4 | 723684 | 62471 | 99 | DiveBomber×174 Fighter×174 TorpedoBomber×174 | 0 | 0 | CV×6 DD×10 | 227050 | 3200 | 150 | – | 1 | 0 |
| ijn/lm/strike | Japanese | 0.51 |  | BB×3 CA/CL×2 CV×3 DD×11 | 293982 | 25908 | 134 | DiveBomber×99 Fighter×99 TorpedoBomber×99 | 0 | 0 | BB×3 CV×1 Cargo×12 DD×4 | 223248 | 21100 | 40 | – | 2 | 0 |
| ijn/real_prelude | Japanese | 5.57 |  | – | 0 | 0 | 0 | Fighter×15 LevelBomber×40 | 7 | 0 | Cargo×6 DD×6 PT×11 | 91209 | 510 | 92 | Fighter×20 | 2 | 7 |
| ijn/test_mission | Japanese | 0.45 |  | BB×1 CV×1 Cargo×1 DD×4 | 146700 | 13908 | 16 | DiveBomber×43 Fighter×43 TorpedoBomber×43 | 0 | 0 | BB×1 CA/CL×1 DD×1 | 56487 | 11719 | 10 | – | 1 | 2 |
| multi/duelone | ? | 1.61 |  | CV×2 | 40500 | 276 | 0 | DiveBomber×20 Fighter×40 TorpedoBomber×20 | 0 | 0 | CV×3 | 109500 | 200 | 0 | ?×40 DiveBomber×20 TorpedoBomber×20 | 0 | 6 |
| multi/scene1 | ? | 1.61 |  | CV×2 | 40500 | 276 | 0 | DiveBomber×20 Fighter×40 TorpedoBomber×20 | 0 | 0 | CV×3 | 109500 | 200 | 0 | ?×40 DiveBomber×20 TorpedoBomber×20 | 0 | 6 |
| multi/scene10 | ? | 24.85 |  | – | 0 | 0 | 0 | ?×32 | 0 | 0 | BB×3 CA/CL×2 CV×1 DD×4 | 192973 | 34633 | 52 | ?×23 DiveBomber×13 TorpedoBomber×13 | 0 | 0 |
| multi/scene11 | ? | 0.58 |  | BB×2 CV×2 DD×4 | 105513 | 14300 | 16 | DiveBomber×20 Fighter×40 TorpedoBomber×20 | 0 | 0 | CA/CL×2 CV×2 | 94538 | 1235 | 6 | ?×46 DiveBomber×26 TorpedoBomber×26 | 0 | 0 |
| multi/scene12 | ? | 2.01 |  | CV×6 DD×4 | 146600 | 1056 | 16 | DiveBomber×60 Fighter×120 TorpedoBomber×60 | 0 | 5 | BB×1 CV×7 Cargo×12 DD×5 | 373422 | 12170 | 50 | ?×146 DiveBomber×76 TorpedoBomber×76 | 0 | 12 |
| multi/scene13 | ? | 0.93 |  | CV×6 DD×3 | 194350 | 1343 | 14 | DiveBomber×78 Fighter×128 TorpedoBomber×78 | 0 | 18 | CA/CL×2 CV×5 DD×1 | 205522 | 2019 | 8 | ?×69 DiveBomber×39 Fighter×86 TorpedoBomber×39 | 0 | 36 |
| multi/scene14 | ? | 0.95 |  | BB×2 CV×6 Cargo×6 | 256342 | 17356 | 0 | DiveBomber×33 Fighter×63 TorpedoBomber×33 | 0 | 0 | BB×2 CV×5 | 254300 | 22050 | 0 | ?×23 DiveBomber×13 TorpedoBomber×13 | 0 | 0 |
| multi/scene160 | ? | – |  | – | 0 | 0 | 0 | – | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| multi/scene175 | ? | 0.34 |  | CA/CL×3 CV×1 Cargo×2 DD×7 | 80086 | 2361 | 91 | – | 0 | 0 | ?×1 Cargo×2 DD×4 | 19200 | 500 | 40 | – | 0 | 16 |
| multi/scene2 | ? | 1.72 |  | CA/CL×3 | 32004 | 2359 | 32 | – | 0 | 0 | Cargo×5 DD×6 | 79360 | 875 | 60 | – | 0 | 7 |
| multi/scene3 | ? | 0.47 |  | BB×1 DD×2 | 75100 | 13330 | 8 | – | 0 | 0 | CA/CL×1 Cargo×4 LS×2 PT×2 | 71403 | 694 | 8 | – | 0 | 0 |
| multi/scene4 | ? | 3.28 |  | CA/CL×2 CV×4 DD×4 | 133486 | 2984 | 48 | DiveBomber×26 Fighter×46 TorpedoBomber×26 | 0 | 0 | BB×4 CA/CL×4 CV×4 Cargo×5 DD×4 | 395778 | 39346 | 44 | ?×144 DiveBomber×26 LevelBomber×8 TorpedoBomber×26 | 0 | 7 |
| multi/scene5 | ? | 3.62 |  | CV×3 | 102850 | 410 | 0 | DiveBomber×13 Fighter×23 TorpedoBomber×62 | 0 | 6 | CA/CL×1 CV×9 DD×11 | 335773 | 1925 | 116 | ?×115 DiveBomber×65 TorpedoBomber×65 | 0 | 0 |
| multi/scene501 | ? | 0.76 |  | CV×4 DD×8 | 150250 | 1564 | 32 | DiveBomber×132 Fighter×132 TorpedoBomber×132 | 0 | 0 | CV×4 DD×8 | 146400 | 1600 | 80 | ?×92 DiveBomber×52 TorpedoBomber×52 | 0 | 0 |
| multi/scene6 | ? | 1.11 |  | BB×2 CV×1 | 99113 | 13606 | 0 | – | 0 | 0 | BB×2 CV×1 | 118150 | 14378 | 0 | – | 0 | 0 |
| multi/scene7 | ? | 3.04 |  | CA/CL×2 CV×1 Cargo×2 DD×1 | 80550 | 2588 | 33 | DiveBomber×13 Fighter×23 TorpedoBomber×13 | 0 | 0 | BB×1 CA/CL×3 CV×2 Cargo×3 DD×8 LS×6 | 193982 | 14242 | 86 | ?×46 DiveBomber×26 TorpedoBomber×26 | 0 | 18 |
| multi/scene8 | ? | 0.77 |  | BB×10 CA/CL×9 CV×7 Cargo×24 DD×2 | 729802 | 86951 | 92 | DiveBomber×13 Fighter×23 TorpedoBomber×13 | 0 | 0 | BB×9 CV×4 DD×2 | 525000 | 80324 | 20 | – | 0 | 0 |
| multi/scene9 | ? | 0.03 |  | CV×1 Cargo×4 DD×5 PT×3 | 73847 | 613 | 42 | DiveBomber×13 Fighter×26 TorpedoBomber×13 | 0 | 0 | – | 0 | 0 | 0 | LevelBomber×8 | 0 | 0 |
| multi/scene901 | ? | 1.28 |  | BB×1 CA/CL×1 DD×8 | 91825 | 14430 | 106 | – | 0 | 0 | BB×1 CA/CL×2 CV×2 DD×2 | 151554 | 21697 | 20 | DiveBomber×32 TorpedoBomber×10 | 0 | 0 |
| multi/scene902 | ? | 12.63 |  | SS×4 | 4800 | 152 | 24 | – | 0 | 0 | BB×2 CV×1 DD×4 | 129500 | 22750 | 40 | ?×43 DiveBomber×43 TorpedoBomber×40 | 0 | 10 |
| multi/scene903 | ? | 0.00 |  | – | 0 | 0 | 0 | LevelBomber×15 | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| multi/scene904 | ? | 2.13 |  | CA/CL×1 Cargo×6 DD×4 | 49125 | 735 | 44 | – | 0 | 0 | CA/CL×5 DD×9 | 70618 | 3814 | 86 | – | 0 | 0 |
| multi/scene905 | ? | inf |  | – | 0 | 0 | 0 | – | 0 | 19 | BB×2 CA/CL×4 CV×2 DD×2 | 161116 | 18181 | 18 | – | 0 | 0 |
| multi/scene906 | ? | 1.45 |  | CV×3 | 88500 | 412 | 0 | Fighter×86 | 0 | 2 | CV×3 | 103600 | 474 | 0 | DiveBomber×40 Fighter×43 LevelBomber×40 TorpedoBomber×40 | 0 | 3 |
| multi/scene907 | ? | 1.30 |  | BB×2 CV×4 DD×8 | 190184 | 12187 | 69 | – | 0 | 0 | CA/CL×7 CV×3 DD×14 | 198841 | 8017 | 132 | ?×43 DiveBomber×20 TorpedoBomber×20 | 0 | 14 |
| multi/scene908 | ? | – |  | – | 0 | 0 | 0 | – | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| multi/scene909 | ? | 1.10 |  | CV×3 | 94550 | 458 | 0 | ?×32 | 0 | 0 | CV×3 | 109500 | 400 | 0 | ?×32 | 0 | 0 |
| multi/scene921 | ? | 0.92 |  | BB×4 CA/CL×4 | 157637 | 30559 | 44 | – | 0 | 0 | BB×4 CA/CL×4 | 175532 | 26426 | 12 | – | 0 | 0 |
| multi/scene922 | ? | 0.86 |  | CA/CL×5 Cargo×2 DD×7 SS×2 | 78447 | 3273 | 116 | – | 0 | 0 | CA/CL×4 CV×1 Cargo×1 DD×6 PT×2 | 78698 | 2699 | 74 | – | 0 | 0 |
| multi/scene923 | ? | 1.57 |  | CV×1 DD×4 SS×1 | 28328 | 707 | 36 | – | 0 | 0 | CV×2 DD×4 SS×1 | 72924 | 537 | 40 | – | 0 | 0 |
| multi/scene925 | ? | 0.77 |  | BB×1 CA/CL×2 CV×1 DD×4 | 140326 | 16217 | 52 | – | 0 | 0 | BB×2 CV×2 DD×4 | 128632 | 10020 | 32 | – | 0 | 0 |
| multi/scene926 | ? | 0.74 |  | BB×2 CA/CL×2 DD×4 | 91176 | 19236 | 60 | – | 0 | 0 | BB×2 CA/CL×2 DD×4 | 82670 | 11618 | 46 | – | 0 | 3 |
| multi/scene927 | ? | 1.00 |  | CA/CL×2 CV×2 DD×4 SS×2 | 91444 | 2347 | 68 | – | 0 | 0 | CA/CL×2 CV×2 DD×4 SS×2 | 104699 | 2071 | 52 | – | 0 | 0 |
| multi/scene929 | ? | 0.50 |  | Cargo×8 DD×8 | 63492 | 1242 | 73 | – | 0 | 0 | SS×8 | 9600 | 94 | 48 | – | 0 | 0 |
| multi/scene950 | ? | – |  | – | 0 | 0 | 0 | – | 0 | 0 | – | 0 | 0 | 0 | – | 0 | 0 |
| newmis/pw_p02_chumonchin_chan | Allied | 1.29 |  | Cargo×6 PT×6 | 36102 | 0 | 12 | – | 0 | 0 | CA/CL×2 DD×1 | 24780 | 994 | 12 | – | 0 | 0 |
| newmis/pw_p04_wolmido | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 0 | 8 | CA/CL×4 DD×6 | 57574 | 4111 | 72 | – | 0 | 0 |
| newmis/ww2_denmark_strait | Japanese | 1.84 | won 3/3 flights | BB×1 CA/CL×1 | 60636 | 7376 | 12 | – | 0 | 0 | BB×2 CA/CL×2 | 95350 | 15594 | 12 | – | 0 | 0 |
| newmis/ww2_river_plate | Allied | 0.28 |  | CA/CL×1 | 5925 | 600 | 10 | – | 0 | 0 | CA/CL×3 | 39064 | 1795 | 18 | – | 0 | 0 |
| newmis/ww2_savo_island | Japanese | 1.38 |  | CA/CL×7 DD×1 | 53115 | 3735 | 56 | – | 0 | 0 | CA/CL×5 DD×6 | 65202 | 5681 | 82 | – | 0 | 0 |
| newmis/ww2_tassafaronga | Japanese | 2.07 | won 5/6 flights | DD×8 | 18604 | 1104 | 64 | – | 0 | 0 | CA/CL×5 DD×6 | 67479 | 5982 | 72 | – | 0 | 0 |
| usn/lomp/01_saving_force_z | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 0 | 0 | BB×2 DD×4 | 81358 | 13089 | 5 | – | 1 | 0 |
| usn/lomp/02_holding_ceylon | Allied | 5.04 |  | BB×4 CA/CL×3 CV×5 DD×9 | 312779 | 25866 | 100 | Fighter×15 | 0 | 0 | Cargo×7 DD×4 | 103184 | 657 | 31 | – | 3 | 7 |
| usn/lomp/03_defending_midway | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 3 | 0 | – | 0 | 0 | 0 | ?×9 | 3 | 2 |
| usn/lomp/04_hunt_for_cruiser | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 0 | 0 | DD×3 | 4738 | 285 | 28 | – | 0 | 0 |
| usn/lomp/05_santa_cruz | Allied | 3.59 |  | BB×2 CA/CL×5 CV×3 DD×15 | 228097 | 17946 | 168 | Fighter×9 LargeReconPlane×2 | 1 | 0 | CA/CL×1 CV×1 DD×6 | 54552 | 1787 | 76 | ?×18 DiveBomber×3 TorpedoBomber×3 | 2 | 0 |
| usn/lomp/06_crucial_cargo | Allied | 20.12 |  | CA/CL×2 Cargo×12 DD×2 PT×2 | 107783 | 1605 | 78 | – | 0 | 0 | SS×1 | 1200 | 12 | 6 | – | 0 | 0 |
| usn/lomp/07_komandorski | Allied | 1.82 |  | CA/CL×4 Cargo×3 DD×5 | 62137 | 2809 | 81 | – | 0 | 0 | CA/CL×2 DD×4 | 23889 | 2202 | 42 | – | 0 | 0 |
| usn/lomp/08_lightning_strike | Allied | 4.06 |  | Cargo×3 DD×3 SS×1 | 24578 | 406 | 33 | ?×52 DiveBomber×120 Fighter×86 LevelBomber×80 TorpedoBomber×120 | 1 | 0 | CA/CL×1 Cargo×7 DD×1 | 78538 | 1367 | 10 | ?×3 | 1 | 0 |
| usn/lomp/09_samar | Allied | 0.03 |  | – | 0 | 0 | 0 | Fighter×18 | 2 | 0 | CV×6 DD×7 | 175200 | 1319 | 70 | DiveBomber×18 Fighter×115 TorpedoBomber×90 | 0 | 0 |
| usn/lomp/10_san_jose | Allied | 4.20 |  | CA/CL×2 DD×6 | 31995 | 1960 | 54 | – | 0 | 0 | Cargo×1 PT×2 | 6198 | 30 | 8 | Fighter×8 LevelBomber×2 | 0 | 5 |
| usn/lomp/11_onslaught | Allied | 1.85 |  | – | 0 | 0 | 0 | Kamikaze×60 | 0 | 0 | DD×1 LS×2 | 3800 | 200 | 10 | – | 0 | 0 |
| usn/usn_12_augusta | Allied | 0.18 |  | DD×3 | 5136 | 414 | 24 | – | 2 | 0 | CA/CL×4 DD×8 | 71828 | 3174 | 80 | – | 0 | 4 |
| usn/usn_13_truk | Allied | 0.62 |  | CA/CL×3 Cargo×52 DD×7 | 346149 | 1108 | 64 | Fighter×40 LevelBomber×80 | 0 | 0 | CA/CL×8 CV×9 DD×25 | 407917 | 9442 | 262 | – | 2 | 0 |
| usn/usn_14_phil_sea | Allied | 0.79 |  | BB×1 CA/CL×9 CV×9 DD×19 | 358430 | 19613 | 245 | ?×180 | 0 | 0 | CA/CL×13 CV×12 DD×31 SS×1 | 568363 | 13441 | 338 | ?×144 | 1 | 0 |
| usn/usn_17_engano | Allied | 0.31 |  | BB×2 CA/CL×3 CV×4 Cargo×4 DD×11 | 198917 | 13123 | 70 | Fighter×12 | 0 | 0 | BB×5 CA/CL×8 CV×7 DD×21 | 554560 | 65093 | 222 | – | 0 | 0 |
| usn/usn_19_coralus | Allied | inf |  | – | 0 | 0 | 0 | DiveBomber×3 | 2 | 0 | – | 0 | 0 | 0 | – | 1 | 0 |
| usn/usn_1_marshall | Allied | 0.33 |  | CA/CL×1 Cargo×6 | 41925 | 76 | 4 | LargeReconPlane×5 | 1 | 0 | CA/CL×2 CV×1 DD×4 | 60832 | 2903 | 60 | – | 3 | 0 |
| usn/usn_2_java | Allied | 1.02 |  | CA/CL×2 DD×12 | 44697 | 2377 | 116 | – | 1 | 0 | CA/CL×5 DD×9 | 65917 | 4115 | 49 | – | 0 | 0 |
| usn/usn_5_midway | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 1 | 0 | – | 0 | 0 | 0 | ?×9 | 1 | 2 |
| usn/usn_6_guad | Allied | 0.19 | OOB Allied South Dakota ×0, OOB Allied Washington ×0 | PT×10 | 990 | 230 | 40 | Fighter×69 LevelBomber×9 | 1 | 0 | BB×1 CA/CL×8 CV×2 Cargo×6 DD×13 | 293874 | 19403 | 176 | DiveBomber×36 Fighter×10 | 0 | 0 |
| usn/usn_8_cape | Allied | 0.79 |  | CA/CL×3 Cargo×4 DD×4 | 51550 | 1880 | 56 | – | 0 | 0 | CA/CL×4 DD×5 | 57504 | 4387 | 50 | – | 0 | 0 |
| usn/usn_9_santa | Allied | 0.71 |  | CA/CL×1 CV×3 DD×8 | 110136 | 2790 | 72 | Fighter×9 | 1 | 0 | CA/CL×5 CV×2 DD×10 | 132500 | 5365 | 128 | – | 1 | 0 |
| usn/usn_ormoc | Allied | 32.86 |  | Cargo×9 DD×4 | 62720 | 564 | 35 | ?×32 | 3 | 0 | – | 0 | 0 | 0 | LevelBomber×5 | 6 | 0 |
| usn/usn_sibuyan | Allied | 52.11 |  | BB×5 CA/CL×12 DD×15 | 395606 | 58379 | 263 | – | 2 | 0 | SS×2 | 2400 | 12 | 20 | – | 1 | 0 |
| usn/usnrm/usn_1_pearl | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 5 | 0 | BB×9 CA/CL×3 Cargo×8 DD×11 LS×10 SS×2 | 397851 | 39659 | 152 | ?×64 | 2 | 0 |
| source/newmis/pw_p02_chumonchin_chan | Allied | 1.29 |  | Cargo×6 PT×6 | 36102 | 0 | 12 | – | 0 | 0 | CA/CL×2 DD×1 | 24780 | 994 | 12 | – | 0 | 0 |
| source/newmis/pw_p04_wolmido | Allied | 0.00 |  | – | 0 | 0 | 0 | – | 0 | 8 | CA/CL×4 DD×6 | 57574 | 4111 | 72 | – | 0 | 0 |
| source/newmis/ww2_cape_esperance | Allied | 0.50 |  | CA/CL×3 DD×2 | 23950 | 1696 | 38 | – | 0 | 0 | CA/CL×4 DD×5 | 57504 | 4387 | 50 | – | 0 | 0 |
| source/newmis/ww2_denmark_strait | Japanese | 1.84 | won 6/6 flights | BB×1 CA/CL×1 | 60636 | 7376 | 12 | – | 0 | 0 | BB×2 CA/CL×2 | 95350 | 15594 | 12 | – | 0 | 0 |
| source/newmis/ww2_java_sea | Japanese | 0.80 | OOB Japanese transports 4 vs 41 | CA/CL×4 Cargo×4 DD×10 | 83122 | 2821 | 120 | – | 0 | 0 | CA/CL×5 DD×9 | 64933 | 3872 | 51 | – | 0 | 0 |
| source/newmis/ww2_komandorski | Allied | 1.63 |  | CA/CL×4 Cargo×2 DD×4 | 54337 | 2671 | 72 | – | 0 | 0 | CA/CL×2 DD×4 | 23889 | 2202 | 42 | – | 0 | 0 |
| source/newmis/ww2_river_plate | Allied | 0.28 |  | CA/CL×1 | 5925 | 600 | 10 | – | 0 | 0 | CA/CL×3 | 39064 | 1795 | 18 | – | 0 | 0 |
| source/newmis/ww2_river_plate_spee | Japanese | 3.59 | won 6/6 flights | CA/CL×1 | 5925 | 600 | 10 | – | 0 | 0 | CA/CL×3 | 39064 | 1795 | 18 | – | 0 | 0 |
| source/newmis/ww2_savo_island | Japanese | 1.38 |  | CA/CL×7 DD×1 | 53115 | 3735 | 56 | – | 0 | 0 | CA/CL×5 DD×6 | 65202 | 5681 | 82 | – | 0 | 0 |
| source/newmis/ww2_tassafaronga | Japanese | 2.07 | won 5/6 flights | DD×8 | 18604 | 1104 | 64 | – | 0 | 0 | CA/CL×5 DD×6 | 67479 | 5982 | 72 | – | 0 | 0 |
