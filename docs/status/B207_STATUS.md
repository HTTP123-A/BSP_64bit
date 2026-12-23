# B20.7 integration - state 22.12 (sub-agent)

Worktree `C:\BSP\w\b207`, branch `b20_7`, from b20rel a28236662 (B20.51 keys). No push, no install, no flight.

## Merged (first-parent order)
| Commit on b20_7 | Source | Conflicts / notes |
|---|---|---|
| e5378c115 | b20_6 12fe42a07 (sea state F2, sub realism C++ + data, hud dial art, attack_ctl 0f07d79ce, bow spray) | clean. b206 agent may still commit sea tuning/sub data after 12fe42a07: NOT in. |
| 2e91e79fe | b20_n1d 9d1dc5f74 (N1 5d part 3: no network console / statistics / XLive network objects alone) | player.py + test_check_pool.py: check pool = union (no_network_console after host_no_sockets, observers once; LINKED/SCOPE kept b20rel's superset lines). test_check_pool selftest ok. |
| ba2a845cb | j1 8203dd6ca (damage slices 4+5) | clean |
| 1847310a5 | j5 fb23025e6 (sonar arc, [realism] sonar_arc/sonar_arc_time) | clean |
| 53288927b | j2 417ac6d24 (shell kind HUD letter, hit effects 953-956, shellkind_layer.py) | clean |
| ef6c0f5e3 | vls3 145b26e30 (lids v2: _r reach, repeated devices, start height, _e launch angle incl. Iowa ABL 35 deg, wrecked-device lids skipped) | clean |
| 4ab369482 | linux_m1 f6d81c268, imp_fmod.cpp only (sound=0 loads the FMOD event project silently, as FMOD NOSOUND) | hunk applied cleanly; fmod_events.h log line and m1_boot.sh not taken (Linux-side). |
| 6cb6dbff3 | fix | bsp_ultra.ini: the b20_6 scale_cpp merge (f91d62016) had split the under-keel comment, leaving a bare `[damage_model] enabled=1). ...` line = a SECOND [damage_model] section, so `torpedo_underkeel` and the underkeel shares were read outside [realism]. Restored as comment. Also wrong on b20_6 itself: tell the b206 agent. |
| 21ed803d0 | j2 a7afcd2f6 (shell trails by kind/calibre, [shell_trails], Effects 957-989) | launch.cpp classOfId: both lines kept (J1 rememberTorpedo + J2 readTrail). Superseded by j2 final below. |
| ef9fdb9e6 | fix | tools/sub/install_sub_fx.py: its kept_effects selftest ran on the bare game, where 953 is undefined, so J2's plant "AP uses the HE particle" was NOT CAUGHT once 953 existed in the data; now runs on the game seen through the overlay. |
| e9d47dfcf | j3 a81c30cd7 ([realism] accel_power: speed by displacement, shaft power, hull form) | bsp_ultra.ini [realism]: both (J5 sonar_arc keys, then J3 accel_* keys, then the under-keel comment); j3's copy of the split `[damage_model] enabled=1)` line dropped. accel_power test 6 plants. |
| 7d09b5994 | j2 4dcdef5fc FINAL (trails + own-ship TravelEfx2 whoosh; Effects 957-1009; feature range 950-1049) | j2 rewrote launch.cpp and shell_trails.h with CRLF (whole-file conflict): kept b20_7's LF launch.cpp and applied j2's content diff on it (ownRow, glog, both J1/J2 lines kept); shell_trails.h back to LF. shell_trails test 5 plants. |
| be6eee1e1 | vls3 7022159e6 (tools/mod/validate/lid_clearance.py + its test) | clean; test_lid_clearance PASS (plant: Iowa boxes as installed = FAIL). |

MOD_CHANGES.tsv regenerated with `port.py changes` after every merge (now 355 rows, 68 open).
Effect rows: 60 numbers 950-1009, each once in kept_effects.h (950/951 sub FX, 952 SeaSprayBow, 953-956 ShellHit*, 957-1009 trails/whoosh); feature range 950-1049. Over all 453 local branches the only other user of 950-1049 is f2's old 950 SeaSprayBow (already moved to 952 on b20_6): no collision.
bsp_ultra.ini: one section per name, no duplicate keys (130 sections).

Not merged:
- 8f080e1bf (judge o4fs55 twin_also): NOT needed. Its content is already on b20rel as 217effe73 (identical patch_twinalso.py, o4fs55 recipe line), and b20rel's judge default moved on to o4fs57 (which includes patch_twinalso). Merging the old commit would only conflict and point build_judge.sh back at o4fs55. Faultsim judge tooling only; nothing in the player.
- b20_n1r (step 6b e4a639317): its build was still running / not reported when B20.7 was built - merge when it lands (next build).
- j2 / b206 work after the heads above.

## Build
`BSP_GAME_EXE=C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe python -B tools/build/player.py --jobs 6 --no-checks` (local.json copied from b206: helpers a40, big, pctest). Log `out/b207_build.log`.
RESULT: OK at be6eee1e1 (17:54). Ignored inputs copied from b206: out/prebuilt (env64.txt, game_core.lib), src/x64/proto/env64.txt, assets/ref.
Core rebuilt (j3 had never finished a full compile: this is its first). modules 3204 / units 3237 failed 0 (2968 compiled on a40/pctest, 35 spot checks equal; big
not used: no MSVC tree after its reboot), runtime 50 failed 0, clean.lib 3237 objects, renderer/films code 0, link code 0. freeze/boot.exe 137,329,152 B md5 5346be33...,
build.json commit be6eee1e1, checks skipped (--no-checks). compare vs the old reference: sizes differ (expected), bsp_guest.exe 49 bytes in 4 places (time stamps masked).
Log out/b207_build.log, out/player/player.log. First tries failed only on missing ignored inputs (env64.txt) and one was restarted to take j3/j2 final.

## Offline tests (b207 tree, log out/b207_offline_tests.log): all pass
sub_realism 27 plants (incl. J5 arc: baffle_off, blind_flat, scan_as_qc), vls_lid PASS 17 plants, damage_model 31 plants, shell_trails 4 plants,
hud_readouts 12 plants, sea_table 0/548 failed + 2 plants, sea_motion + 3 plants, realism 11, torpedo_sight 4, under_keel 5, no_network_console 6,
host_no_sockets 4, observers 4/4, test_check_pool ok, scene_grid --selftest 3 plants; after j3 / j2 final: accel_power 6 plants, shell_trails 5 plants (incl. no whoosh), test_lid_clearance PASS.
kept_effects.py on the bare game reports FAIL by design (950-989 live in the data layers); the judge over game + B20.7 overlay (install_sub_fx check, layer 15 S4) PASSES with all plants caught.

## Data (scale_release_stage, build_release.py --plant: rc 0, every layer PASS, every plant caught; scene_grid.py on game + overlay: 263 scenes, every unit inside its grid)
B20.7 output is built into a SEPARATE folder: `build_release.py --plant --out DIR` (new option; every layer module reads `BSP_STAGE_OUT`, default = its own folder).
Current B20.7 data: `D:\BSP_work\b207\data_overlay` (overlay\ 983 files, built 17:4x with j2 final shelltrail_layer.py (53 trail rows) and layer 18 Iowa; scene_grid 263 scenes OK, before\, files.tsv ...; moved off C: because C: fell under 1 GB free).
Script backups: `*.py.b207pre` (state before this work), models_layer.py.b206, sub_layer.py.b206, files.tsv.b206 (= the 779-row B20.52 state).
WARNING: before the separate-folder rule arrived, two B20.7 runs (15:5x-16:06) rewrote the SHARED `scale_release_stage\overlay` in place (779 -> 950 files). It now holds B20.7 data (without pass 3). Not restored by me (another rewrite could hit a reader again); to restore B20.52's state, rebuild it with the .b206/.b207pre scripts in a separate folder or re-run B20.52's data step.

IN:
- layer 12 models_layer.py: + vls_lids2 saar5, stereg (private, local only) (Iowa: layer 18); ship_audit pass 2: civil (rescuea, yacht, 2 junks + 4 dds), shinyo (suicide_boat + 2 dds), 5 IJN gun devices (flak_open, dual_flak_turret, 25mm_aa, 25mm_triple_aa, 25mm_triple_aa_turret + HD/bump/spec); plane_audit: Zero, Dauntless (+ stat_ parked), jap_truck/jap_aatruck (16 files); structures_audit: 110 meshes (texture names only) + 4 Struct*HD.dds (114 files); ship_audit pass 3: 9 items / 10 US gun devices (aa_28mm, oerlikon_aa, us_triple_torpedo_tube, bofors_aa, deck_gun + deck_gun_jap, browning_ship, flak_gun_us, fletcher_turret, atlanta_turret + HD textures, 31 files). Every source = its overlay_md5.txt; every replaced game file = the audit's before\ (game unchanged since the audits). Layer 12 now 213 files / 294 MB.
- layer 15 sub (b206 agent's sub_layer.py): now takes tools from b207 first (its kept_effects.h keeps 953-989).
- layer 16 NEW shellkind_stage_layer.py (J2): gui_ship.lua = hud layer file + ship_shell_Text widget (files.tsv hud+shellkind), zz_shellkind_fx.lua (953-956), 4 particles shell_hit_*.pes. Checks K1-K4, 4 plants.
- layer 18 NEW iowa_abl_layer.py (owner: "Iowa 1984 boxes cut a platform"): vls_lids2\iowa placement fix: abl_iowa.mmod 5e29b52f (fwd pair 26/27, replaces game file, before\ copy) + abl_iowa_aft.mmod 237a63d4 (new) + NEW device 806 = copy(770) with the aft mesh in classtables/zz_iowa_abl_devices.lua, loaded by autoload/deviceclasses.lua between arcade and one_mode_devices (x0.62 applies); VC 984 platforms 30/31 Gun 770 -> 806 on top of the typhoon_diff vehicleclasses.lua. ID: the source proposed 795, but 795-805 are taken (copy blocks at arcade deviceclasses.lua 36037+, assets/tables too); 806 free everywhere (wave_2012 sources, assets/tables). tables_patch\ notes not copied. Checks I1-I6 incl. lid_clearance.py on Iowa45.MMOD (8 lids, 0 hull inside: PASS), LuaCheck, 6 plants (old mesh on all slots = FAIL caught).
- layer 17 NEW shelltrail_stage_layer.py (J2 a7afcd2f6): zz_shelltrail_fx.lua (957-989, Tracer, game textures), zz_shelltrail_map.lua. Checks T1-T3 + shelltrail_layer.py check/plants.
OUT / pending:  b206 sea tuning after 12fe42a07; structures: cannonplatform-medium homok brightness only checkable in game.

## Flight list B20.7 (prioritised, 14; package = b207 build + D:\BSP_work\b207\data_overlay)
1. win4060 (hidden): boot -> campaign start -> Duel 8/10 -> save/load. N1 5d part 3 (no network console), observers, sound=0 run once (FMOD fix: no fault at 0xA83850).
2. win4060: FRAME_COST.sh USN05 vs the B20.6 reference (same machine) - trails (pools), shell hit effects, sea spray, damage fire cap all on.
3. win4060: DENSEST scene frame time - COTP-USN usn_07 Tarawa (36 craft + shore guns + AA tracers + trails); FRAME_COST-style window, compare [shell_trails] enabled=1 vs 0. Owner rule: stay efficient; refuse if > ~10 % ms/frame.
4. LG: IJN BALANCE ijn_15_midway (Japanese carrier side at 43.5 km): first AI/player strike minute, does the IJN side win with normal play? (win/lose, time, losses).
5. Lenovo: IJN BALANCE ijn_24_def_gaud (night surface, IJN): night lookout + damage slices 4/5 (mount loss, magazine flash, fire cap 3) - winnable?
6. LG: IJN BALANCE ijn_21_tarawa (IJN defends vs landing): assault losses, shore guns vs craft; structures HD look incl. cannonplatform-medium homok brightness.
7. win4060: COTP-IJN jm06 (IJN submarine): sonar arc vs the player boat (US escorts sweep, baffles, depth blind), sub FX 950/951 - IJN sub must still be able to win.
8. win4060: COTP-USN us_asw: sonar arc from the hunter side, CreepRange 1200, escorts hold ~3 min after loss.
9. Lenovo: Community Ships Allied: Iowa 1984 ABLs on their new platforms (layer 18: no box through the deckhouse/tub, closed or raised; aft pair = device 806; Tomahawks leave along the raised box 35 deg), Saar 5 / Burke lids reach; Japan range: Steregushchiy, Kirov lids; a wrecked box never opens.
10. LG: surface gun action (ijn_4_java): J3 accel_power (big ships slow to speed up, coast on a small cut; bsp_ultra.log "accel:"), own-ship whoosh, shell kind HUD letter (B cycles), 4 hit effects by kind, trails by kind/calibre (AP dim white ... HE red), AI shell by worth.
11. win4060: storm scene (ijn_16_aleutians): sea_match ships feel the picture's Hs, bow spray per plunge, no spray spam.
12. Lenovo: JM07 Midway / ijn_15: Zero + Dauntless audit models (flying + parked stat_), US devices pass 3 on Fletcher/Atlanta/Bofors/Oerlikon, IJN devices pass 2 at close range.
13. LG: late-war IJN scene with Shinyo + civil boats/junks (e.g. ijn_30_finale or a jm Okinawa scene): models, sinking, no crash; jap_truck/aatruck on an island.
14. win4060: modern ASW (Community Ships, Burke/Perry vs Akula/Kilo): sonar arc scanning sets (ping 7.75 s), under-keel torpedoes.
Balance rule (owner 22.12): Japanese-side missions must be winnable; if 4/5/6/7 are lost on normal play, add ships or support units as a DATA layer (new layer after 17) and measure frame time before/after (flight 3 method).
