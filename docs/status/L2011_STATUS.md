# L20.11 (Linux lane, branch l20_11) - status 23.12

## Releases
| name | package | tree | data | state |
|---|---|---|---|---|
| L20.11 | ae6423c46aaa | 5ff487a0d (b20rel 3e61fc78a + StepDiffAny) | game_data_b2011u (B2011 + the B2010 unitlib.lua) | 9/9 flights PASS; installed big (current, previous = L20.10) and pctest (current, previous = L20.10) |
| L20.11b | ca085f92258c | + fix_unitlib f28f97867 + b20rel merges, rows rebuilt | game_data_b2011 (real B2011, id 3305d504a339a0c8) | big m1 / m5 / m3 PASS; m4 + pc_* not re-flown (manifest incident, see below); not installed |
| L20.11c | - | 391a4c1a8 | game_data_b2011 | lane failed on b20rel f3b1b46ad (dlcmap unit, g++); fixed in 391a4c1a8; queued for the train (train_queue.txt), no own build (TRAIN.md) |

L20.11 must run with game_data_b2011u: with game_data_b2011 it stops at the menu with "attempt to index a number value" (the LuaObjectArg leak,
fixed by f28f97867, which L20.11b/c carry). Big has no ~/.local/share/bsp/bsp.conf: start with BSP_GAME_DIR.

## Checks of L20.11 (hidden, Xvfb, audio dummy, nice 10)
| check | big (RTX 3080, GPU shared with other agents) | pctest (RTX 2080 Ti) |
|---|---|---|
| IJN12 smoke | 18.62 ms (54 fps) | 21.03 ms (48 fps) |
| 1080p (IJN11) | 24.09 ms (42 fps) | 19.81 ms (50 fps) |
| 1440p (IJN11) | 22.55 ms (44 fps) | 21.08 ms (47 fps) |
| JM05 x3 (Lua race) | 3/3 PASS | 3/3 PASS |
| IJN01 x3 (Lua race) | 3/3 PASS | 4/5 PASS: 1 "malloc(): smallbin double linked list corrupted" at 0.7 s (exit 134), not reproduced |
| muzzle blast 0/1/2 | PASS (line read, 0 missing effects) | mb1 PASS |
| F5-F8 airgroup keys | weak PASS: 14 key presses reach the game, no scancode error, panel wrap in; presets not proven (panel not opened) | PASS on rerun (first: selftest "bin/bsp_native content differs", transient) |
| release m5 frame | 24.47 ms (L20.10 17.33, GPU shared) | 22.27 ms |
L20.11b m5 on big: 18.65 ms.

## Root causes found
1. B2011 boot STOP (number value): LuaObjectArg by value (fix_unitlib f28f97867, merged 4f02e7553).
2. Stale rows: rows.mk had no header dependencies, so a header change (f28f97867) did not rebuild rows.a (rows_a 3a9fc3b4f5d52489 kept).
   Fix ac8ac4c13: -MMD -MP in rows.mk / boot.mk / core.mk, objects without a .d rebuild once; rows_dep_plant.sh in lane_build
   (touch a header used by one unit -> that unit rebuilt, rows_a changes, back after restore). Windows (player.py) keys units on the
   headers from cl /sourceDependencies: no gap.
3. Debrief STOP (any WIN, ~40 s, debrief 13 -> 5, "attempt to index a nil value"): Profile::requestWriteAgain -> Checkpoints::clear (437C70)
   -> setNil on BSP_Chk_Save which is nil (Checkpoints::refresh never ran: the G64_TEST autostart skips the profile screen). Fix 33ad69da1:
   clear() / save() null-safe. Rows 00437C70 / 00435F40 are on by address line on both platforms (replace.ini), so this is not a parity gap.
   L20.11b (without the fix): IJN01 2/2 and PW02 2/2 STOP. With the fix: not flown yet (train).
4. LANE FAILED host on b20rel trees: the MOD copy of msl/step/step_diff.cpp needed StepDiffAny (removed by tidy 0fe543774).
   Fix 79b244311: the test program lives in the tree (src/x64/clean/linux/msl_step), msl_step_check.py (every msl:: name defined in
   src/shared/msl_*.h, --plant removes StepDiffAny) in lane_build.
5. LANE FAILED host on b20rel f3b1b46ad: dlcmap noteMissingIcon used memory<> before `using namespace plain` (MSVC accepts, g++ not). 391a4c1a8.
6. SpawnNew of Essex (256) crash, C0000005 at 0000000C, last guest call 0000C0DE (from the shimmer agent): not a Linux / LP64 bug.
   MotherShip_InitAll -> AirOps_LoadFromScene (6CADD0) mode 1 reads [Find("NumSlots") + 0xC]; the exe does the same without a null check
   (6CAE48: edi = [eax+0Ch]). A SpawnNew member bag only has the member table's keys (gdb: Name Skill HierarchyMatrix CamoColor Party
   Behaviour Race Type Crew OwnerPlayer); stock scripts give carriers NumSlots / MaxInAirPlanes / PlaneStock n / Slot n (ijn_22_zuiryu.lua).
   Plant (spawn_scene.sh, pctest, L20.11b): 256 alone FAIL, 256 + NumSlots=0, MaxInAirPlanes=0 PASS; 39+256 FAIL, fixed PASS; 93 alone PASS,
   39+93 PASS; all six (23,39,15,814,256,93) FAIL, with the carrier keys PASS. Fix belongs in the test scene (tools/texmip/flicker_scene.py). Same in L20.10 and with B2010 data.

## Parity Windows / Linux
Same replace.ini and clean/replace.cpp on both. Rows counted on the menu: Windows B20.11 30076 on / 169 off / 8 refused, Linux 30059 / 172 / 10.
Linux leaves out the Options units (video_page, options_root, perf_overlay_option, h5f42d0, h5f4c90, options_screen_refresh_game_rows,
render_core) and refuses 00924D20, 00924D30, 00C2F670 in translation. Tool: hidden_run.ps1 writes logs\rows_list.txt (G64_ROWS_LIST),
rows_parity.py WIN LIN [--known] compares (built-in plant). The Windows list was not flown (win4060 queue; now on the train).
linuxopts (23.12, branch linuxopts): the Options units and render_core build on Linux (left_out.txt; h5f4c90 was a stale line, 5F4C90 is
options_screen_refresh_game_rows.cpp); video_caps.inl asks Vulkan on Linux, video_page/perf_overlay_option write their files with POSIX calls, bsp.sh
hands bsp_user.ini [render] and boot.ini perf_overlay= on; left_out_check.py (lane_build.sh) refuses a Windows unit missing on Linux without a
line in linux/left_out_allow.tsv. Per module ("clean C++ on:" lines, Windows B20.11 menu log vs l2011 lane boot) only auto_menu differed (1483 / 1479:
5F42D0, 5F54F0, 5F58F0, 5F7C40). The 3 refused rows are NOT a parity gap: Windows B20.11 (D:\BSP_work\ops\crash_b2011_menu_guest64.log) refuses the
same 8 as the Linux lane boot (00924D20 takeWeakSlot, 00924D30 giveWeakSlot of shared_weak_owner, 00C2F670 function_C2F670 of auto_mixed: "the
translation has no function there"; + 5 Application_* rows "belongs to mark"). Linux core.a is built from the Windows build's game_core/gen and that
gen has no function at 924D20 / 924D30 / C2F670 (its neighbours 924D90 and C2F600 are there): the translator never took them as function starts,
so no row can replace them on either platform and nothing in the translation calls them (a call would stop: "call of X: no C++ there").
Making them rows needs them in the translator's function list (a Windows core build), not a Linux change.

## Open
- Shader cache misses on Linux: flags vs ffb8ae673b8c347e, thin_gs, ship0T3|thin, shipvcindexed0T3|thin, ocean_vertexsampler|wake,
  texturedvcalphatestnomip|thin, shipalphatestindexed|thin, sun post 1953d1a276b20fc8 (every frame in JM05). "GPU flag pass NOT available".
  Needs a Windows shader dump (hidden_run -D3d9Extra 'shader_dump=1').
- pctest: one malloc corruption at 0.7 s and one manifest-hash selftest miss, both 16:06-16:08, not reproduced.
- game_data_b20 is gone from big (removed by someone else); game_data_b2010 / b2011 / b2011u are hard-linked copies and still work.
- Manifest incident (mine): a cp -al copy of the frozen L20.11b had its MANIFEST.tsv rewritten through the hard link; restored
  (package id ca085f92258c, PKG PASS 6884 files). spawn_scene.sh writes the gdb copy's manifest as a new file.

## Scripts (src/x64/clean/linux/boot)
l2011_checks.sh (smoke, jm05_N, ijn01_N, mb0/1/2, fps1080/1440, keys), debrief_fly.sh (WIN -> debrief -> menu), rows_dep_plant.sh,
rows_parity.py, spawn_scene.sh (TRN9 SpawnNew scene, optional gdb).
