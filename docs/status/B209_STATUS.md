# B20.9 integration (branch b20_9, worktree C:\BSP\w\b209)

Base: b20rel 47125c905 (B20.8 + privacy fix); b20rel fca550e83 and relkit merged at the end. Nothing was pushed, installed or flown, and the game was not run on the main PC. The coordinator runs release.py build/fly/install.

## Merged (first-parent order, one commit per branch)
| commit on b20_9 | branch @ head | conflicts / resolution |
|---|---|---|
| e69a89f6a | rt_vk e6856a34b (RT phase 5) | renderer/build.py: kept ONE rt_vk.cpp stub link (b20_8's 58b9cffb3); rt_vk's duplicate dropped |
| 9778d4a0b | aaaudio 643e6bfad (AAMIX v3) | fmod_events.h: whole-file EOL conflict (LF vs CRLF). Kept the LF text and applied v3's 2-line hunk (plantContinuous, 12 s bed) |
| 9f8a52ad6 | arrest 1f60210c7 + Video row | bsp_ultra.ini: [carrier] goes after the b20 sections. player.py: arrest scope added. NEW Realism row "Arresting wires" Off/Simple/Detailed -> carrier.wires_visual 0/1/2 (default 1 = shipped; presets leave it). video_menu: 41 rows, 51 keys, 0 failed |
| 1449d5440 | airgroup 2c94a810f (carrier-only plane filter) | modules.json: airgroup + airgroup_panel beside b20's torpedo_sight (with fix23 includes) and ship_deckcrew. player.py / test_check_pool: airgroup check |
| 2ae77df60 | vsink b8e89021a | bsp_ultra.ini: b20's spray=1 + [island_life] kept, [sinking] physics=0 added. heel.cpp: green-water rows and kFloodSlew both kept |
| 1e01648b6 | trainrow ad2f37608 (includes 1d236da27) | clean |
| 991be4f18 | crewaa 05f5c2e8f (gun crews) | bsp_ultra.ini: the gun-crew keys go at the end of [crew], before [carrier] |
| bd197e1dc | ringops 74bf3284f (C:\BSP\w\lring) | **includes linux_m1 625a4838b** (ringops is built on it), so linux_m1 came in through this merge. ring.cpp: whole-file EOL hunks. Took ringops' ops counter (g_opsOn) and kept b20's fpscap sync_hook line. au_limiter.h / au_engine.h: ONE copy, b20's (it has the AAMIX meter fields and AddPcmSound), so au_limiter is de-duplicated. m2_build.sh: links the input-script object. m5_gpu.sh: b20's M5_OPT_EXTRA + ringops' replace.ini fallback. THIRD_PARTY_NOTICES: both (bink64 Linux + DXVK) |
| c096fd9f0 | stockup 754b3fd5d | tools only (tools/mod_tools/model_fix/stock_upgrade), no models |
| eb66ac874 | sfx 18e284750 (C:\BSP\w\sfx; already includes aaaudio 643e6bfad) | fmod_events.h: took sfx's load_bank/load_aliases refactor. b20's M4 plant G64_PLANT_FMOD_NOBANKS (linux_m1) moved into load_bank. privacy_check now flags audio/sound_layer paths; the tree passes |
| 48939623e | coordinator request | binding_guard.h: Searchlight fallback {25, 52} -> {26, 52}. 25 = P is the default of FE_pc.cs_command / cs_pause. keys_patch check --selftest on D:\BSP_work\b209\data_B209 overlay tables: 172 rows, 7 mod actions, 12 plants caught (with 25 it FAILs) |
| 2b0dce213 | rt_vk 956f80caf (RT 23.12: smaller snapshots + early flush, rt_dyn=1 option, off by default) | clean |
| f0d653bc9 | usn06fix 07ccc9bf8 (Lua arg-slot, 7 generated sites, a Windows fix too; LP64) | bsp_r4host.cpp: usn06fix's `0x%08X, (unsigned)hr` + b20's syncpace::probe. First MSVC compile of these changes is the build below |
| cf9a8561c | fireteam 3881144d2 (fire teams, Fletcher first + Northampton, Hornet) | **The hose effects moved from 1131/1132 (fire_fx's reserved rows) to 1170 FireHoseSegment / 1171 FireHoseSpray**, in the fire-team block 1170-1179 (fire_team.h, fireteam_layer.py, kept_effects.h, ini text, plan doc). Feature range: kept the larger (b20's 1169), now 1179. ini: fire-team keys at the end of [crew]. .gitignore: both tool folders |
| 0df5ac9cc | usn05fix b3431fc5d (USN05 load crash) | mesh.cpp: whole-file CRLF on the branch, applied as an EOL-insensitive patch (lastStreamLeftOut: the packing block of a dropped stream is skipped whole). split_flaps.py / mesh_streams_check.py the same, kept LF |
| 8ecf3dd37 | loc 3a4166e75 (boot crash with a saved bsp_* language; agent a13c27dabc2e1acfb) | engine_log.cpp: loc's failed_open/log_ kept inside b20's Windows/Linux split |
| 3eb0bbec1 | fireteam2 c06eb4d14 (fire teams for 21 classes; agent a132b68df75a84632) | clean (generated fire_team_classes.h, stations.py, test, plan doc; ids 1170/1171 and caps unchanged). fire_team --plant 9+3 |

## Not merged
- **vblast2** (Codex): the branch head is still c9210ac32 (B20.7). Its muzzle_blast work is uncommitted, and there is no switch, cost measurement or checks yet.
- linux_m1: not merged separately (it came in through ringops, see above).
- **mslgrp** (missile groups): it had sent no head by the time the build ran. Per the coordinator, it goes to B20.10.
- **b20rel fca550e83 / cdf18a008 and relkit**: these are merged AFTER the product build (tooling only, see the end). relkit's player.py conflict is resolved by keeping both.

## Fixes in this branch
1. **kept_effects** (249a8e448): clean PASS with the B20.9 data overlay.
   - A `kFirstEffect/kLastEffect` block counts every row in it as asked for, so 16 reserved rows were reported as holes. fire_fx.h kLastEffect is now 1130 (1131-1139 reserved; fire_layer.py LAST follows) and night_light.h kLastEffect is 1142 (1143-1149 reserved).
   - air_fx.h asks for the 6 contrail rows by name: kEffectNames, with a static_assert of one name per Row.
   - New plant: a C++ range that holds a reserved row is caught.
   - `kept_effects --selftest --overlay=D:/BSP_work/b209/data_B209/overlay`: 12 plants caught, all kept. Run it through python, not the Git Bash command line, which mangled `--overlay=D:/...`.
2. **exe_names** (48c03976b): fixed the raw addresses.
   - birds.cpp uses fn::effect::startOnNode and fn::shot::endEffect.
   - flags.cpp uses fn::flagModel::updateWave, fn::effects::FlagCloth_LockVertexBuffer and fn::render::FlagModel_Render.
   - In localization_resolve_key.cpp, `yes * 0x1000000` was a flag value, not an address; it is now `1u << 24`.
   - Result: "raw addresses none new".
   - Still open (bookkeeping, warn only): the second ratchet (address definitions / hex numbers in own, value_baseline) lists about 30 files from B20.8/B20.9 branches (night_light.cpp, deck_crew.cpp, text_lines.cpp ...). It was hidden behind the raw-address failure before. I did not run `count`, because that would let new hex numbers in.
3. **Heavy-build lock** (0266d8c0b), root cause of 22.12 23:25:
   - unit_boundary() ran only before modules cl runs. The arrest experiment took the lock at 23:23:15 and went into its core step, which is a single core_c.py run (gen, k2, compile, lib, compare, 10-40 min) with no boundary. So B20.8 waited 808 s.
   - Fix: heavy_run() for core_c.py, renderer/build.py, bink64 and link. An experiment build checks the waiters every 2 s. When a product build waits, it suspends the step's process tree (children too), gives up the lock, takes it back later and resumes. No work is lost. Every step start is a boundary too.
   - waiters(): a second bug. A file is now a live waiter only if its pid lives AND it is locked on 3 looks. Before, stale waiter files from 17-21.12 were read as product builds, because another process's waiters() scan held byte 0 at the same moment.
   - Test: `player.py --selftest-yield` runs a 12 s step against a fake product waiter. The product gets the lock in the middle of the step, and the step pauses and then finishes whole. Plant (old behaviour) caught.
   - Seen live tonight: other worktrees' experiment builds still run the old player.py (trainrow held the lock 01:36-02:39 in its 43-min core step). They get the fix once they merge B20.9.
4. **LP64 / Lua arg-slot** (d8dd9a5c5):
   - lp64_check found 4 sites in branches merged after usn06fix's base. airgroup.h now uses strtoll; rt_test.cpp uses long long with %lld; glibc235_shim.c is marked lp64-ok (the glibc ABI uses long).
   - Results: LP64 OK (9962 files, plant caught) and LUA ARG SLOT OK (3179 files, plant caught). Both are now in the Windows check pool.
   - test_check_pool EXPECTED was stale since B20.8, so its selftest failed. It is refreshed and the selftest passes now.
5. **Run-time shader cache in the package** (661894281):
   - thin_aa cso_thin, cso_v4 misses and cso_int variants are now written to userCache() (BSP_RUNTIME_CACHE > %LOCALAPPDATA%\BSP\shader_cache > ~/.cache/bsp/shader_cache). Reads look in the package first.
   - g_out no longer falls back to g_analysis, and the whiterect dumps follow it.
   - New pool check tools/checks/runtime_writes.py (4 plants caught). On the old tree it finds all 4 writes.
6. **Effect row blocks** (fe0200cb6):
   - kEffectBlocks in kept_effects.h says who owns each block of feature rows. kept_effects.py checks that blocks do not overlap and that every row number C++ names lies in its own file's block, reserved rows included. A row in no block fails.
   - Plants caught: a fireteam-style kHoseRow = 1131, and a row 1155 in no block.
   - fire_team --plant and fireteam_layer plants are in the pool.
   - fire_team.h asks for its rows by name (kEffectNames, 4c7034fcf), so `kept_effects --overlay=D:/BSP_work/b209/data_B209/overlay` is a clean PASS: 201 effects asked in 309 scripts and 1347 C++ files, all kept, no kept_known exceptions.
7. **mesh_streams_check in the pool** (6e4fbc734, e563b8859): with no folder given it checks assets/models and the source models (BSP_MODEL_DIRS replaces the list). The frozen B20.9 data overlay passes (Val has 6 streams). The old D:/BSP_work/flaps/overlay (not shipped) still has a 7-stream d3a_val_enemy, so it is no longer a default target.
8. **MSVC fallout of usn06fix's LP64 change** (the first Windows build of it):
   - f1f94f462: WinLong moved into src/x64/clean/win_long.h (runtime units had no pre_x64.h). frame_packet_core.cpp uses PacketWord for its Interlocked word.
   - bfd4368a3: deck_crew.cpp (from fireteam) used `long*` for two Interlocked counts; now WinLong.
   - b40503216: paths.cpp's Windows path_miss returned DWORD, while the LP64 declaration says uint32_t. That is another mangled name: boot.exe LNK2019.
9. **My own mistakes in 661894281, fixed:** two runtime-write-ok notes were put after a `{` or before a `}`, so the comment hid code. That gave renderer C2267/C1075 (9c8dee0fd shader_cache.inl, 2e5db877b bsp_r4host_wrg.inl). The source checks cannot see this, because only the renderer compile catches it.
10. MOD_CHANGES.tsv regenerated as the last commit (see the end).

## Checks run
- arrest_check --selftest: ok, 6 plants
- sinking --plant: 9 plants
- airgroup --plant: 6 plants
- deck_crew --plant: 14 plants + 1 site plant
- ring_ids --selftest: 3 plants
- guest_off --selftest: 0 faults
- ini_sections --selftest: 3 plants
- hud_readouts --plant: 14 plants
- realism --plant: 11 plants
- aa_ab build + check: AAMIX CHECK PASS
- video_menu: 41 rows, 51 keys, 0 failed
- kept_effects --selftest with the frozen B20.9 overlay: clean PASS, 14 plants (with the block ownership plants)
- fire_fx: 6 plants; fire_layer plants: 9; night_light: 9/9; air_fx: pass
- keys_patch check --selftest (B20.9 data and default): pass
- lp64 + plant: pass; lua_arg_slot + plant: pass
- runtime_writes --plant: pass
- fire_team --plant: 9 + 3 site plants (also after fireteam2); fireteam_layer plants: 8
- mesh_streams_check: PASS on the default list and on the frozen B20.9 overlay (2465 subsets)
- native64_unit: 71/82 tests compile, 0 faults; 11 open as before (listed in the tool)
- player.py --selftest-yield: pass, plant caught
- test_check_pool selftest: ok
- privacy_check: 0 tracked lines (also after sfx's new rules)
- retired_network: see Build (it needs BSP_GAME_EXE and a fresh out/k2gen)

## Build
Full product build: `BSP_GAME_EXE=C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe BSP_DLSS_SDK=E:/BSP_cold/thirdparty/dlss python -B tools/build/player.py --no-checks` at b40503216, 05:39-06:04 (it waited 24 min for the sfx worktree's experiment, which runs the old player.py). **EXIT=0** (log out/b209_build.log).
- modules: 3215, units 3248, failed 0. runtime: 51 units, failed 0. clean.lib: left out none. renderer code 0 (bsp_r4lib.lib, bsp_r4.dll, bsp_r4static.lib, replay.exe). bink64 up to date. link code 0. privacy 0.
- compare (information only): boot.exe 139,632,128 against B10.13's 122,248,192; bsp_r4.dll 3,002,368. bsp_guest.exe differs in 49 bytes in .ultra2 (the ultra ini defaults of the new sections).
- Earlier attempts and why (each fixed at the root): 1-3 stopped to take usn06fix / fireteam / usn05fix. 4: WinLong / LONG in runtime units (f1f94f462). 5 and 6: my own runtime-write-ok comments hid code (9c8dee0fd, 2e5db877b). 7: path_miss DWORD vs uint32_t, LNK2019 (b40503216).
- After the build: retired_network --selftest with BSP_GAME_EXE: 7 plants rejected, 45 rows closed.
- Merged AFTER the build, tooling only (no src/assets change; `git diff b40503216 HEAD -- src assets` is empty):
  - ac91db400 b20rel fca550e83 (wf + cdf18a008 bspx install): clean.
  - 00648564f relkit 25ae87362: player.py had a whole-file EOL conflict. Kept b20_9's (mid-step yield) and added relkit's `release_kit` job (test_release.py --quick: 21 cases ok). test_check_pool inventory updated, selftest ok. --selftest-yield ok.

## Flights for B20.9 (hidden; win4060 / LG / Lenovo / Linux; never on the main PC)
- **Arresting wires:** tools/win4060/flights/ARREST.sh on JM07. grep `arrest:`. Every landing should stop within 15-77 m, and none should end at the barrier unless it missed every wire. Also run once with Video > Arresting wires Off / Detailed.
- **Air group:** a carrier mission. Support Manager panel: only carrier-capable planes on a carrier, presets/loadouts, rearm time, launch all. Also an airfield mission to check that every type is still there.
- **Sinking:** `[sinking] physics=1` on a sinking mission (flight SINK1): list toward the flooded side, counter-flooding, then capsize or sink by bow/stern. It ships with physics=0.
- **Training row and Kate:** Single Player menu "Training" row (key 6, 7 rows -> page 8 group 5), mouse flight with the all-unlocked profile; a Kate (B5N) mission must show level bombing, no dives.
- **Gun crews and deck crew:** IJN12, camera close at AA mounts and open gun mounts, in peace and at battle stations (`deck_crew:` log).
- **Sound layer A/B:** a carrier AA mission + a Fletcher gun duel with sfx_layer=1 vs 0. AAMIX v3 bursts are in the same run.
- **RT:** pctest IJN11 with rt=1 q0/q1, rt_worker and rt_dyn=0/1; renderer-thread CPU on B20.9 data (rt_vk 956f80caf). RT inside the release lane.
- **Linux:** USN06 (usn06fix: was the Lua arg-slot fault seen there) + a long session with many StationaryClass props. Same on **Windows USN06** (the stale Lua slot exists there too). Linux package start twice, to check the second start's self-test (no cso_thin in the package now).
- **Fire teams:** a Fletcher mission with fires (B20.9 data has Effects 1170/1171); then one of fireteam2's classes (Fubuki or Yamato). The hose strips must lie flat (fire_axis=2; a flight sets 1 if they stand upright). `deck_crew:` / fire team log lines.
- **USN05:** load and fly (usn05fix; and USN05 with the re-split flap models).
- **L20.2 (ringops):** win4060 once with -D3d9Extra "ops_file=ring_ops.txt;shader_dump=1" on IJN11, IJN01, IJN15, IJN06 and USN06 (60 s each), then `LB_NAME=<lane> M7_SHADER_DUMP=<run>/analysis/shader_cache m7_pack.sh build`.
- Keys: Controls menu rows Star shell / Searchlight (fallback 26 = "[").
- **Language boot (loc):** start with a saved bsp_* language and the .lanx companions in the overlay (lockit). Plant: remove one companion -> "STOP: missing game file" instead of a crash.
- Everything flies with `--data D:\BSP_work\b209\data_B209\overlay` (B209-22b37d1feea8).
