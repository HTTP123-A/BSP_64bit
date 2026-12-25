# B20.11 integration (branch b20_11, worktree C:\BSP\w\b2011)

Base: b20_10 581ee6558. Nothing was pushed, installed or flown, and no game ran.

## Merged
| commit on b20_11 | branch @ head | notes |
|---|---|---|
| 2eea0840b | b20rel 9e6bcc7e3 | bspx install: a hidden test run from D:\BSP_test_main does not block installing into out\game. Clean |
| 406c9bcf9 | pwrow a574f4d08 | Single Player rows "Training" (group 5) and "Post-War Campaign" (key 7 -> page 8 -> group 6). Clean |
| cfdb30c00 | fireteam3 def77cd55 | fire teams round 3 (35 classes). Clean |
| 1db4f7d86 | carrierfix 6ce7bc3a6 | data layer 32: J2M, J6K, Kikka off carriers; A8M and N1K2 stay (owner 23.12). Clean |
| a1079d6dc | newmis 1e9a9a884 | Savo fixes, AI skill by difficulty. Clean |
| 942425046 | l20_10 3922da776 | whole Linux lane branch (flags capability timing, refresh probe SDL2, airgroup rows in the Linux boot, rt_vk link). Clean |
| 954cc8dda | tidy2 17c6b12d5 | dead code passes, dead_code / dup_helpers checks. registry.json: b20rel's file + dead-code / dup-helpers / ini-keys rows (install-pkg path was already tools/mod_tools); out/B20*_STATUS.md -> docs/status |
| 6a29b97df, cd2b6e6fc | fix2311 69b8a1c1a, a292a605a | all-unlocked save loads (sum.trace), airgroup keys F5-F8 through input actions IC_AG_* 104..110, check_keystate, replace.ini airgroup=1. airgroup_panel.cpp: fix2311's version replaces l20_10's SDL2 / Win32 raw key path |
| b0209c1ad, 1fa6f695c | pwunits 32835f8e4, 2c59e4fa7 | post-war units VehicleClass 1950-1959 (data layer 31), PW02 uses G5_MTB / BlackSwan; G-5 HP 350 |
| 5ddbd0f12 | newmis2 6c1518745 | WW2TASS, WW2DMST, PW04. missions.py: newmis2's file + pwunits' 4 edits |
| 96c6d6c6d | vblast3 5cf02c0aa | muzzle blast v2, [fx] muzzle_blast 0/1/2, Video row; data layer 33 |
| c5469f153 | mission_pics_1223 patch | menu pictures tools/newmis/pics (WW2SAVO, WW2RPLT, PW02); picture= fields re-applied by hand |
| 73d1da6ff, ac0773dd7 | fix2010 5a057e7b9, 1a9085048 | B20.10 review crash fixes, JM05 / IJN01 Lua STOP root cause, airgroup g_bases lock. Merged with -Xignore-space-at-eol (line-ending churn in bsp_r4host.cpp / effect_library.cpp) |
| a8b3df3c7 | (this branch) | kept_effects plant "row in no block" 1155 -> 1110 (1150-1159 now muzzle_blast) |
| 2eec69864 | (this branch) | install_sub_fx plant no_oil_pes copies only files of overlay/particles |

hudint 8ad921c55 was already in b20_10; layers 4c (hud_stage make.py) and 16 (shellkind) re-staged from this tree: identical to B2010.

## Build
`BSP_GAME_EXE=C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe BSP_DLSS_SDK=E:/BSP_cold/thirdparty/dlss python -B -u tools/build/player.py --no-checks` at ac0773dd7 (later commits are Python checks only): **EXIT=0** (out/b2011_build.log).
modules 3215, units 3248 failed 0, runtime 51 failed 0, clean.lib left out none, renderer code 0, link code 0, privacy 0 tracked lines. boot.exe 139,681,792. MOD_CHANGES.tsv: `port.py changes` gives no change (378 rows).

## Data
`BSP_REPO=C:\BSP\w\b2011 build_release.py --out D:\BSP_work\b2011\data_B2011 --id B2011 --torpedo-fix --stock-upgrade-v3 --sfx --fireteam --plant` (one run, frozen):
**B2011-5b2454e8b2b0** (1266 files). All layer checks and plants PASS, E1 kept_effects 0 known findings, L1 lua_index_check 300 files 0 findings.
- Coordinator 23.12: PW04 hidden (menu=False: script / scene / texts staged, no missiontree row); stock vehicles v3 (`--stock-upgrade-v3`, overlay_v3, same 16 files as v2). Earlier freeze B2011-f842dd8bf888 (PW04 in the menu, vehicles v2) kept at D:\BSP_work\b2011\data_B2011_withPW04.
- Layers new in the stage: 28 stock_upgrade v3, 31 postwar_units, 32 carrierfix, 33 muzzle_blast (Effects 1150-1159, 30 particles, particles/textures/muzzle_foam.tga), trainrow, newmis with 6 missions staged, 5 in the menu (PW04 hidden) + 3 menu pictures. sfx from C:\BSP\w\sfx f058e12c6.
- Keys: Inputs.lua has IC_AG_PRESET_1..3 / SAVE_1..3 / LAUNCH_ALL (104..110) and Controls rows (keys_patch.py of this tree).
- diff vs data_B2010: 121 differences, 0 unexplained (D:\BSP_work\b2011\diff_vs_B2010.txt/.tsv): 32 muzzle_blast, 24 postwar_units, 16 newmis, 16 stock vehicles v3, 14 loc, 8 carrierfix, 6 loc trainrow rows, 3 keys, 2 trainrow.
- Test save (test profile only, not in the package): D:\BSP_work\b2011\save_all_unlocked\save\0 (make_all_unlocked.py --data of this overlay; 155 missions, 75 achievements; check + 7 plants PASS).
- Private pwunits units (t34_85, junk_cn) are NOT in this stage (no --pw-private).

## Open
- PW04 (Wolmi-do) cannot be won by auto-play: ships engage only the first battery that fires (newmis2 R6). Hidden from the menu in B20.11 (menu=False); fix in B20.12 (separate agent).
- PW02 with G-5 HP 350 not flown yet.

## Flights (hidden; never on the main PC while the owner plays). Everything with `--data D:\BSP_work\b2011\data_B2011\overlay`
- Boot to the main menu; Single Player rows Training (group 5) and Post-War Campaign (group 6: PW02 only); menu pictures of WW2SAVO / WW2RPLT / PW02.
- All-unlocked save at the profile screen: no STOP.
- NEWMIS.sh: PW02 (G-5 HP 350, auto-play should win), WW2SAVO (refly), WW2TASS, WW2DMST. PW04 must NOT be in the menu.
- Stock vehicles v3 (8: jap trucks / AA truck / ambulance / Ka-Chi / Ho-Ki, us jeep / ambulance / apc): an island landing with the camera near them.
- fly_airgroup.sh JM07: "airgroup: 2 of 2 air base steps wrapped", F5-F8 presets / launch all.
- JM05 and IJN01: no Lua STOP (fix2010).
- A gun battle with muzzle_blast=1 (and 0 / 2 from the Video row): blasts at the muzzles, no missing-effect lines.
- Carrier scenes of carrierfix: ijn_14 Hawaii, Cape Engano (prcpus + usn_10): A7M / A6M5 launch, A8M / N1K2 still aboard.
- A fire-team ship of round 3 (Essex, Iowa, Nagato ...): teams on deck.
- Linux lane: the merge of fix2311 removed l20_10's SDL2 key path in airgroup_panel.cpp; the Linux boot must still link (input actions come from the game).
