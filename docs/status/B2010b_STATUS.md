# B20.10b pwrow: Training + Post-War rows in the Single Player menu (branch pwrow from b20_10, worktree C:\BSP\w\pwrow)

## Code (commit b0983f3da)
- Row key 7 "Post-War Campaign" -> page 8 -> mission group 6, same mechanism as key 6 Training -> group 5:
  hints_loading_menu.h (8 rows: IJN, USN, Side Japan & Axis, Side Allies, Post-War, Training, Challenges, Skirmish; a row is hidden when its group is empty),
  mainmenu_map/main_menu.h chooseSinglePlayerRow case 7, last3_list.h TrainingPageGroup key 7 -> group 6 + title FE.main_postwar_title,
  menu_parts/main_menu.h publishMissionSelection kind 6 -> page 8 / key 7, xmenu5966f0c help line FE.main_postwar_help, tools/checks/main_menu.py.
- Build `BSP_GAME_EXE=.../bsp_hybrid.exe BSP_DLSS_SDK=E:/BSP_cold/thirdparty/dlss player.py --no-checks`: --experiment EXIT 0, then product EXIT 0
  (modules 3248 failed 0, runtime 51 failed 0, renderer 0, link 0, privacy 0). boot.exe sha256 8d3083d80fb7cbaa...
  The first --experiment try failed in the renderer step (code 120) when C: was full (0 bytes free at 08:57); the retry passed.

## Data D:\BSP_work\b2010\data_B2010b, id **B2010b-69cf56a94622** (1199 files), EXIT 0
`BSP_REPO=C:\BSP\w\pwrow TEMP=D:\BSP_work\b2010\tmp build_release.py --out D:\BSP_work\b2010\data_B2010b --id B2010b --torpedo-fix --stock-upgrade-v2 --sfx --fireteam --plant`
- New step trainrow (scale_release_stage\trainrow_stage_layer.py) after 21 mission_menu, before 23 newmis: TRN* -> group 5 "Training ranges",
  FE.main_training* records, "Training & Challenges" labels -> "Challenges"; translations as trainrow_loc_rows for layer 22.
  With 6 groups newmis puts PW02 in group 6 "Post-War Campaign" (its own mission_group rule).
- Checks T1-T6 PASS, 11 plants caught. T4 menu check on the final overlay vs the C++ of pwrow: every non-empty group has a row, every row's
  group exists and has missions, texts / titles / help in the lockit (plants group_without_row, row_without_group, row_group_missing,
  postwar_unreachable, no_page_group, lockit_no_postwar caught).
- layer 21, newmis N1-N8, loc (G1 W1 F1 R1 T1 V1 E1 L1 S1 X1), O1/O2 (28 steps, 22 constraints), E1, S1, X1-X3, L1 lua_index_check (294 files, 0): PASS.
- diff vs data_B2010: 6 files, 0 unexplained: missiontree.lua, englishauthentic.lan, bsp_ja/th/vi/zh_tw.lan; the .lan files differ in exactly
  the 7 records FE.main_training, _title, _help, FE.main_training_grounds, _title, _help, FE.training_grounds.
  (D:\BSP_work\b2010\diff_B2010b_vs_B2010.txt / .tsv)

## Flight (win4060, hidden): MENU_MOUSE PASS
Package D:\BSP_work\b2010\flights\pkg\B2010b_pw = B20.10 package + this exe + data B2010b, the package's own save.
Steps D:\BSP_work\b2010\flights\pwrow_steps.txt; pictures D:\BSP_work\b2010\flights\pwrow_menu\ (03 Single Player page with both rows,
08 Post-War page: Chumonchin Chan, 12 Training page, 15 Challenges page); 0 STOP, 0 Lua errors.
- Open: the PW02 map point sits in the Yellow Sea near Shanghai; Chumonchin Chan is on the east coast of Korea (newmis map position).
- With the all_unlocked test save (BSP_Source\tools\save\out\all_unlocked) the game STOPs while reading the profile
  (MissionProgress::read, "attempt to index a nil value"). NOT from this branch: the plain B20.10 exe + data B2010 + that save STOPs the same way
  (isolation flight, D:\BSP_work\b2010\flights\iso_unlocked_B2010). The all_unlocked save (tools/save/make_all_unlocked.py) needs fixing; the
  pwrow flight used the package's own save.
