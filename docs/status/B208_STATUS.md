# B20.8 integration (branch b20_8, worktree C:\BSP\w\b208)

The base is b20rel c9210ac32 (B20.7). Nothing has been pushed, released or installed; the coordinator runs release.py build/fly/install.
The batch was frozen at 22.12 ~23:10. airgroup 2c94a810f and arrest go to B20.9.

## Merged (first-parent order)
| commit on b20_8 | branch @ hash | conflicts / notes |
|---|---|---|
| 5083e099c | vsea c6dcc515f | OPT ocean_v5_region=1,ocean_v5_shore=1 |
| 377d3b2a7 | taa 48a14f339 | upscaler default off; taa's upscaler word reserved[36] |
| 31c0da4c8 | vglare 1159e8037 (Codex diff reviewed + committed) | Review fix: scissor rect in sunpost::draw. post_sun=1 in OPT (estimated cost under 0.3 ms) |
| 5d423e1ad | vfoam 453b37d22 | CRLF/LF whole-file conflicts: applied as a CR-insensitive patch |
| 0b861c63b | b20_n1r 1fc53a1a8 | flights had already passed |
| e1d757b77 | vrain cebd4ec56 | ocean_ps_cost bounds set to the measured values (vfoam's wake variant had never raised them) |
| 30dab5a79, d7b212e64 | b20_6 727c4a2bf, then b1b2c2cfb | ini: spray=1 then [island_life]. heel.cpp: returns only when spray and green water are both off, then b20_6's summary. sub_realism test: testArc + the E1 block. install_sub_fx: restage rule (EOL) |
| 976d7f88f + 521ca12c9 | visland c548852ca | OP_SEA_SCENE 0x1B3 -> 0x1B5 (0x1B3 = OP_HOST_STATE) |
| 97f7bed4d | vfire 690abeb05 | kept_effects range = highest |
| d9c5baa0c | vflak a67a38999 | cap 256 collision fixed |
| a656ea054 | thinaa 714c4df40 | thin=2 |
| 1a8cf9d80, dbafd44c7 | hudint 61881fd87, then 8ad921c55 | hud_layout matches the current hud_stage overlay |
| d9a9879da | vdecal bdc1074d7 | cap 256 -> 0x20000. NEW tools/checks/ring_ids.py (d29e06bb0, aa7dea096) |
| 0be9354b7 | tidy1 807e2c206 | EOL conflicts in k2gen.py / pack_player.py |
| 877e83ec5 + fab6f722d | vmenu a4b8f2579 | kBuilt bits for every merged branch, upscaler word, Thin and Hull decals rows |
| c9a4d9810 + 90ce0a9f6 | vlight 0dd39c16e | Night lights row (Off/Low/Med/High, presets 1 2 3 3) |
| 3e66d0204 | vflag 3266502c2 | OP 0x1BD/0x1BE, cap 0x1000; Flags row -> flags_gpu + flags_quality |
| 52cea688e | vgreen 7a7ce72ae (reviewed, committed) | |
| 1af5c3ff9 | vcontrail ba273c2f3 (reviewed, committed) | rows moved out of kOlderFeatureEffects |
| 5b91a8f57 | mt2 4b79d2305 (part) | only the ring.cpp stand-ins and the "ocean rings:" counter |
| bcbf9662f + 4d9be393d | rt_vk 5e3001ec8 | RT row "(experimental)", no preset selects it |
| 58b9cffb3 | fix | The renderer now links rt_vk.cpp's Windows stubs. Without it, bsp_r4.dll failed to link with 11 unresolved rtvk:: externals (rt_vk had built rt_vk.cpp only in the Linux scripts) |
| c27703b86, a7a866694 | aaaudio 057d670b0, then a83f2ca59 | fmod_events.h EOL: b20_8 text + v2 bed / DistMakeup |
| a63d24d0b + 2a071ef27 | fpscap cab4e17ee | Launcher: [video] plus the pass-through keys. New Frame cap and VSync rows (live through x32::video::set(cap, vsync, true); caps above the refresh greyed with VSync on; monitor Hz shown; "uneven with VSync" when !plan().matched). The game's own Vsync checkbox goes through ring::game_vsync_hook to set(). Hull decals row moved to Realism and Night lights to Sea (the Graphics page holds 14 rows) |
| 1484cdf32, c6305e3f5, d375ed4ac | loc fa9616322, then 2d9bb22d7, then 7d514e2d2 | [loc] language= (empty = English) |
| eb13e1505 + fab326fd0 + c1c5eedba | deckcrew ed1fd19fb | Deck crew row (Off/Sparse/Full -> [crew] deck). Added [turnloss] enabled=0 log=0 so ini_sections S3 passes |
| 26fe9db80 | flaps d8617b928 | flaps keys at the end of [realism] |
| 617d40f90 | torpcrash 181a45aaa | USNAS crash fix (long-setting torpedo class finished through BulletClass_AcquireAndFinalise) |
| 5313d6a65 + bc154b592, then d82703c6d merge | fix23 e2f04f814, then d82703c6d (6e: 15 more bodies retired, 3 generated modules gone, 8E24F0 out of eh/resume.tsv; core step regenerates out/gen) | modules.json torpedo_sight includes + ship_deckcrew; hud_readouts rules->killHeight; heel seedOf; k2gen EOL; sub_realism site text follows the offTheBow lambda |

| d3ff62543 | fix + packaging | (1) Build fix: hits.cpp markHull now looks up the shell class by pointer. fix23 changed damage_model::known to take a const void*, and vdecal's u32 call gave C2664, failing ship_hits. (2) NEW tools/build/test_save.py, used by pack_player.py and make_package.py: the test save is the newest backup by name in D:\BSP_backup\saves\* or E:\BSP_backup\saves\* (the one copy is now E:\...\20261221_211914_PRE_PROPS4). `--test-save all_unlocked` (or BSP_TEST_SAVE=all_unlocked) puts the all-unlocked profile over save\0 for menu / mission-list flights. With no save found, PLAYERCHECK now FAILS with "no test save" instead of packing a package that stalls at PRESS ENTER. --selftest passes, 3 plants caught. bspx install.py and install_pkg.sh only write backups (saves_x64), so they are unchanged. |

| (after the build) | loc 3324dec3d | data / tools only (zh-TW / vi option text shortened, W1 widget checks); data_loc already holds it, so no rebuild |

## Rejected / not merged
- **vblast aa2c8e398: rejected** (committed on vblast, not merged). Reasons:
  - It has no ini switch, no default-off and no renderer cap gate.
  - The cbV5 constant buffer grows from 192 to 336, and an 8-ring loop runs per sea pixel. This cost is unmeasured, and ocean_ps_cost was not raised.
  - The dent darkens the whole disc inside the ring (up to 137 m).
  - readShell makes Lua lookups for every shell class even with the damage model off.
  - It conflicts with the vsea/vrain shader changes.
- Arrived after the freeze, for B20.9: arrest 1f60210c7 (+ Video row arrest_wires Off/Simple/Detailed -> carrier.wires_visual; flight ARREST.sh JM07); rt_vk e6856a34b (RT phase 5 worker thread; its build.py rt_vk.cpp link duplicates b20_8 58b9cffb3 - keep one); aaaudio 643e6bfad (v3 clean bursts); 
- Not merged: linux_m1; airgroup 2c94a810f and arrest (both B20.9); newmis data (B20.9).

## Checks run (all pass unless noted)
- Sea: sea_presets --selftest; temporal_test (WARP, 32); sun_post (3 plants); ocean_ps_check (+plant); ocean_ps_cost (new bounds)
- Effects and HUD: test_notices_check; weather_fx; island_life; splash_foam_check; flak_splash; fire_fx; fire_layer; thin_aa; hud_readouts; hud_layout_check; hull_decals; night_light; check_flags; air_fx; check_green_water
- Game logic: retired_network (30 rows, 7 plants); ini_sections (PASS, 3 plants); ring_ids (58 ops / 13 bits, 3 plants); shot_class_finish --selftest (4 plants); plane_flaps --plant (6); deck_crew --plant (8+1); sub_realism (0 failed)
- Menu, audio and build pool: video_menu (40 rows, 50 keys, 0 failed); aa_ab check (AAMIX PASS); test_check_pool rc 0
- **kept_effects: FAIL until the data layers are staged.** The new rows for fire, flak, night, contrail, green and flags are not in the installed effects.lua yet.

## Build
- First run at d375ed4ac: renderer link failed (11 unresolved rtvk::), fixed in 58b9cffb3.
- Second run at bc154b592: ship_hits failed with C2664, fixed in d3ff62543.
- **Final build at 2e531afae (fix23 d82703c6d): EXIT 0.** Log: out/b208_build.log.
  - modules: 3245 units, failed 0
  - runtime: 51 units, failed 0
  - clean.lib: 3245 objects
  - renderer: code 0 (rt_vk.cpp stubs linked); bsp_r4.dll, bsp_r4static.lib, replay.exe
  - link: code 0, out/player/freeze/boot.exe (139.1 MB)
  - compare: the .ultra2 differs from the reference, as expected for new code
- After the build: retired_network reports 45 rows closed (fresh out/k2gen).
- The build ran with --no-checks. The checks were run one at a time (see above); the coordinator's release.py build runs the full check pool.

## Coordinator-owned
- Data for B20.8: D:\BSP_work\b208\data_loc (= data_menu + layer 22) plus D:\BSP_work\flaps\overlay (flap models, incl. HD Zero).
- Other data layers still to stage: 4c, 16, green_water, air_fx rows, fire, flak, night, flags, the airgroup layer (B20.9). Layer 20 (objective texts) must use englishauthentic.lan1.
- Keys: re-stage Inputs.lua, keyboardsetup.lua and controlpresets.lua from the CLEAN copies, then run `keys_patch.py check --selftest`.
- Linux:
  - run rt_vk/gen_temporal_headers.sh before staging
  - night_light_update() needs the Linux host loop (a680a0aef)
  - de-duplicate au_limiter when linux_m1 lands
  - RT free() abort still open

## Flights needed (hidden; spread over win4060 / LG / Lenovo; never on the main PC)
- **IJN12:**
  - sea and islands (sway / birds)
  - flags_gpu=0 vs 1
  - with the data overlay on win4060 (crash check)
  - deck crew: camera within 300 m before contact and about 10 s after "battle stations"
  - fix23 6d
- **Torpedo crash:** USNAS x2 + JM06 (IJN sub). Watch for UNFINISHED_SHOT / "BSPCHECK shot class unfinished".
- **Sea:**
  - USN05 (no birds over open sea)
  - IJN16 (also vgreen)
  - USN08 (vgreen)
  - SPRAY: Fiji IJN23
- **Graphics:**
  - a sunset mission (glare)
  - one flight with upscaler=taa and one with upscaler=fsr2
  - fpscap: cap 120 with VSync on and off, plus the game-speed judge
- **Night and audio:** IJN11 night lights and star shells; IJN11 or Ten-Go audio capture with aa_mix=0/1
- **Effects:** a contrail bomber mission; fire; hull decals (hull_decals=1)
- **Flaps:** one carrier mission and one airfield mission. grep `plane_flaps:` and compare landing success with B20.7. If landings suffer, find the root cause; do not just set flap_flight=0.
- **Language:** [loc] language=bsp_ja and =bsp_vi (menu + a mission with objectives / subtitles; screenshots)
- **HUD and menus:**
  - hud_after_all.sh: IJN12 / IJN01 / JM05 at 1024x768
  - MENU_MOUSE with tools/win4060/flights/menu_video_steps.txt (new rows: Frame cap, VSync, Deck crew)
  - mission menu with the all-unlocked test profile (C:\BSP\BSP_Source\tools\save\out\all_unlocked)
- **Balance layer 19:** winnable check of the 6 changed IJN missions: Pearl, Ten-Go, chg_8, chg_9, Java, Tarawa / Port Moresby
- **n1r:** Duel (already passed)
- B20.9 tooling: experiment builds must yield between steps when a product build waits for the heavy-build lock (with a plant); B20.8 waited ~15 min behind an experiment.
