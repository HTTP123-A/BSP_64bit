#!/bin/bash
# linux_sim.sh ["COMMANDS"]: builds the Linux test host (bsp_linux_sim, MOD\docs\LINUX_TEST_HOST.md) on the Ubuntu machine big (~/bsp_ci/agents/linuxhost)
# from this tree and runs COMMANDS there (default: the ship pilot and the Lua stage). Same .cpp files as the Windows build; only linux/ is Linux-only.
#   bash src/x64/clean/linux/linux_sim.sh                     (from the repo root; GAME=<game folder> defaults to <repo>/out/game)
#   bash src/x64/clean/linux/linux_sim.sh gate                (the fault-sim gate stage: PASS/FAIL line, exit 0/1/2; under a minute)
#   bash src/x64/clean/linux/linux_sim.sh nightly             (the same with the long captain run)
#   bash src/x64/clean/linux/linux_sim.sh "./sim ships Fletcher"      (setarch -R: about 1 run in 8 the exe image cannot be mapped at 0x7C000000 with ASLR)
# LH_HOST=judge|big|small (judge = the judge machine of the fault-sim gate, tools/faultsim/gate/judge_host.py: what the gate uses, 25.12; small = pctest; default big), LH_ORA=folder of the oracle next to the agent folder (default fn_ora; pctest: fn_ora_big = a copy of big's)
# LH_CORE=path: the translation archive to link (default fn_ora o/core.a), e.g. ~/bsp_ci/agents/faultsim/core_g2e6daa8a7b7_1216/core.a
# LH_NAME=agent folder on the host (default linuxhost; a second lane builds in its own folder, snapshots stay in ../linuxhost/snaps), LH_J=make jobs (default 8)
# LH_EXTRA="own/planes own/ai ... own/x.cpp" adds every .cpp of those folders (with subfolders) or those files to the host (trying the next subsystems).
# Programs there:  ./sim ships|captain|gunnery|integrate|lead|snap [CLASS]   (snap: SNAP=<snapshot> SNAP_WORLD SNAP_TOL SNAP_SHIPS)
#                  ./sim ships|captain|gunnery [CLASS]   env TICKS DT SWELL HEEL2 HULL=box STUB_YAW SHOW_SPLIT
#                  ./msl_step game/scripts/global/smartweapons.lua msl/step_world.lua SEEDS TICKS
H="$(cd "$(dirname "$0")" && pwd)"; C="$H/.."; R="$(cd "$C/../../.." && pwd)"; OUT="$R/out/linux/sim"; mkdir -p "$OUT"
GAME="${GAME:-$R/out/game}"; if [ -z "$MOD" ]; then
  common=$(git -C "$R" rev-parse --path-format=absolute --git-common-dir) || { echo "INFRA: no git common dir"; exit 2; }
  MOD="$(dirname "$(dirname "$common")")/Battlestation Pacifics/MOD"
fi
MSL="$H/msl_step"   # L20.11: step_diff.cpp / step_world.lua live in the tree beside the msl_*.h they include (src/shared); the MOD copy (native/test/msl/step) drifted from them (StepDiffAny). msl_step_check.py keeps them together
[ -f "$GAME/scripts/datatables/autoload/vehicleclasses.lua" ] || { echo "INFRA: no game data in $GAME"; exit 2; }
# LH_EXTRA=player: every unit of the player's game (linux/player_sources.py from modules.json, minus linux/left_out.txt) with its module's include folders
python -I -B "$H/player_sources.py" "$OUT" > /dev/null || exit 1
cd "$C" && { for f in geometry library_arrays library_objects library_trees memory observers strings tick_order; do echo own/shared/$f.cpp; done
             for f in own/physics/*.cpp; do echo $f; done; for f in ship_drive helm_law ship_steering ship_neighbours path_nodes; do echo own/ai/$f.cpp; done; echo own/weapon_cpp.cpp; echo own/weapons/gun_bridge.cpp; echo own/weapons/projectile_bridge.cpp; echo own/weapons/projectile/projectile.cpp; echo own/native64/twin.cpp; echo own/gui_call.cpp; echo own/weapons/shots/flight.cpp; echo own/ships/hydro.cpp; echo own/ships/damage.cpp; echo own/ships/turning.cpp; echo own/ships/motion.cpp; echo own/units/power_ups.cpp; echo own/ocean/spectrum.cpp; echo own/ocean/coverage.cpp; echo own/ocean/field.cpp; echo own/ocean/heights.cpp; echo own/ships/heel.cpp; echo own/ships/helm.cpp; echo own/hot_math.cpp; echo own/hot_pose.cpp; echo own/hot_tick.cpp; echo own/scene/step_jobs.cpp; echo own/ai/ship_avoidance.cpp; echo own/ships/repair.cpp; echo own/ships/leaks.cpp; echo tests/writer/harness.cpp; echo ultra_x64.cpp; echo gen_src/dll/settings.cpp; echo gen_src/dll/features/lift_lab.cpp; echo linux/bsp_linux_sim.cpp; echo linux/host_left_out.cpp; echo linux/snapshot.cpp; for d in $LH_EXTRA; do if [ "$d" = player ]; then cat "$OUT/player_sources.txt"; elif [ -f "$d" ]; then echo $d; else find $d -name '*.cpp' | sort | grep -vxF -f <(grep -v '^#' "$H/left_out.txt" | cut -f1); fi; done; } | awk '!seen[$0]++' > "$OUT/linux_sources.txt"
python -I -B "$H/settings_keys.py" own/generated_script/xscript83b5e0l_01.cpp > "$H/settings_keys.tsv" || exit 1
[ -s "$H/settings_keys.tsv" ] || { echo "LINUXHOST INFRA: settings_keys.py found no keys in the settings reader (generated file changed form?)"; exit 2; }
rm -rf "$OUT/stage" && mkdir -p "$OUT/stage/game/scripts/datatables/autoload" "$OUT/stage/game/scripts/global" "$OUT/stage/msl" "$OUT/stage/shared"
S="$GAME/scripts"; cp "$S/fundamentals.lua" "$OUT/stage/game/scripts/"; cp "$S/datatables/shipglobals.lua" "$S/datatables/scriptoptions.lua" "$OUT/stage/game/scripts/datatables/"
cp "$S/datatables/autoload/vehicleclasses.lua" "$OUT/stage/game/scripts/datatables/autoload/"; mkdir -p "$OUT/stage/game/scripts/datatables/classtables/realistic"; cp "$S/datatables/classtables/realistic/"*.lua "$OUT/stage/game/scripts/datatables/classtables/realistic/"; cp "$S/global/smartweapons.lua" "$OUT/stage/game/scripts/global/"
cp "$MSL/step_diff.cpp" "$MSL/step_world.lua" "$OUT/stage/msl/"; mkdir -p "$OUT/stage/mmod" "$OUT/stage/game/universe/scenes/missions/bsm"; cp "$GAME/universe/scenes/missions/bsm/bsm_01_stationed_at_pearl.scn" "$OUT/stage/game/universe/scenes/missions/bsm/"; cp "$R"/src/game/mmod/mmod.* "$OUT/stage/mmod/"
python -I -B - "$S/datatables/autoload/vehicleclasses.lua" "$GAME" "$OUT/stage/game" <<'PY'
import os, re, shutil, sys
text = open(sys.argv[1], encoding='latin1').read()
wanted = ["Fletcher 1943", "Atlanta 1942", "Iowa 1944", "Yamato 1945", "Hornet 1942", "Elco PT 80'"]
for name in wanted:
    at = text.find('["Comment"] = "%s"' % name)
    start = text.rfind('VehicleClass[', 0, at)
    mesh = re.search(r'\["Mesh"\] = Platform\(\s*"([^"]+)"', text[start:]).group(1)
    folder, base = os.path.split(mesh.replace('\\', '/'))
    src = next((os.path.join(sys.argv[2], folder, f) for f in os.listdir(os.path.join(sys.argv[2], folder)) if f.lower() == base.lower()), None)
    os.makedirs(os.path.join(sys.argv[3], folder), exist_ok=True)
    shutil.copy(src, os.path.join(sys.argv[3], folder, os.path.basename(src)))
PY
cp "$R"/src/shared/*.h "$OUT/stage/shared/"; cp "$H/linux_sim.mk" "$OUT/linux_sources.txt" "$OUT/player_units.mk" "$OUT/stage/"; case " $LH_EXTRA " in *" player "*) cp "$R/config/game/replace.ini" "$R/config/game/bsp_ultra.ini" "$OUT/stage/";; esac   # all of src/shared: msl_aam.h includes player_text.h since locleft (msl_step_check.py). A player build picks rows as the player does (bsp_linux_sim.cpp SERVE_INI)
# lua/: the Lua and GUI headers of this tree: $GS/gen_src/modules (generated under out/) when present, else the tracked src/game/script/lua_cpp and src/game/ui/gui
# (a fresh worktree such as the pre-flight's has no gen_src)
# gen_src/: port.py overlay = the player build's clean/gen_src (src/game through vendor_map.tsv with the inline asm replaced, untracked); own/ai/ports, gun_fire.h,
# motion.cpp and the Lua headers include it. overlay needs no MSVC (no env64.txt).
# wrap/: the wrap modules are written on the host (linux/wraps_gen.py: port.py wrap_text over g++ -E), so port.py, its tables and
# modules.json go along; nothing is borrowed from a player tree.
# train 2 (24.12): the overlay is laid under out/ (port.py overlay --lay), never src/x64/clean/gen_src: a stray gen_src in the train tree made k2gen.py read
# src/game as our C++ and the Windows build STOPped in K2. tools/checks/gen_in_src.py stops here if one lies in src/ (its plant first)
GS="$OUT/port_lay"; python -B "$R/tools/checks/gen_in_src.py" --plant | grep -q '^GEN IN SRC PLANT CAUGHT' || { echo "LINUXHOST INFRA: gen_in_src.py plant missed"; exit 2; }
# train 3 (24.12): gen.tgz + clean.tgz (port.py overlay and two big tars: ~14 min on a busy main PC) are made again only when their inputs change.
# Key = stage_key.sh: everything the two are made from (its plant first); kept in out/linux/sim/stage_cache. LS_NO_CACHE=1: always make them.
SC="$OUT/stage_cache"; HKEY=
if [ -z "$LS_NO_CACHE" ]; then
  bash "$H/stage_key.sh" "$R" --plant | grep -q '^STAGE KEY PLANT CAUGHT' || { echo "LINUXHOST INFRA: stage_key.sh plant missed"; exit 2; }
  HKEY=$(bash "$H/stage_key.sh" "$R"); fi
if [ -n "$HKEY" ] && [ "$(cat "$SC/key.txt" 2>/dev/null)" = "$HKEY" ] && [ -s "$SC/gen.tgz" ] && [ -s "$SC/clean.tgz" ]; then
  cp "$SC/gen.tgz" "$SC/clean.tgz" "$OUT/stage/" || exit 1; echo "host stage: sources unchanged (key $HKEY), gen.tgz + clean.tgz reused"
else
(cd "$C" && python -B port.py overlay --lay "$(cygpath -m "$GS" 2>/dev/null || echo "$GS")" > /dev/null) || { echo "LINUXHOST INFRA: port.py overlay failed"; exit 2; }
[ "$(find "$GS/gen_src" -type f | head -1000 | wc -l)" -ge 1000 ] || { echo "LINUXHOST INFRA: port.py overlay laid no sources (BSP_SRC=${BSP_SRC:-unset})"; exit 2; }   # 25.12: an empty overlay ended as FAIL build
(cd "$GS" && find gen_src -type f | sort | tar --transform='s,^gen_src/,clean_gen/,' -czf "$OUT/stage/gen.tgz" -T -) || exit 1
if [ -d "$GS/gen_src/modules/lua_cpp" ]; then LUAHDR=(-C "$GS/gen_src/modules" lua_cpp gui); else LUAHDR=(-C "$R/src/game/script" lua_cpp -C "$R/src/game/ui" gui -C "$R/src/game" ui/gui); fi   # ui/gui once more: lua_cpp reaches it as ../../ui/gui
[ -d "${LUAHDR[1]}/lua_cpp" ] || { echo "LINUXHOST INFRA: no Lua headers (gen_src/modules or src/game/script)"; exit 2; }
tar --transform='s,^\(lua_cpp\|gui\)/,lua/\1/,' -czf "$OUT/stage/clean.tgz" *.h *.py ultra_x64.cpp modules.json asm_manual.txt own x64 tests/writer linux "${LUAHDR[@]}" || exit 1
[ -n "$HKEY" ] && { mkdir -p "$SC" && cp "$OUT/stage/gen.tgz" "$OUT/stage/clean.tgz" "$SC/" && echo "$HKEY" > "$SC/key.txt"; echo "host stage: gen.tgz + clean.tgz made (key $HKEY)"; }
fi
GI=$(python -B "$R/tools/checks/gen_in_src.py" "$R") || { echo "$GI"; echo "LINUXHOST INFRA: generated folder in the source tree (above)"; exit 2; }
# d3d9/: headers of src/x64/d3d9 that sources of own/ include as ../../d3d9/x.h (hot_tick.cpp: frame_audit.h). Without them the gate of B10.105 could not build (U4, 21.12)
mkdir -p "$OUT/stage/d3d9" && cp "$R"/src/x64/d3d9/*.h "$OUT/stage/d3d9/"
# patches/: generated headers of src/x64/patches (image_id.h: own/generated_mixed/xshared8f7d00e_01.cpp, since d35a17ed1; without it the player build failed, 21.12)
# src_x64_files.txt: the PC's file list of src/x64, for linux/staged_includes.py on the host (an include that is on the PC but not staged = INFRA line)
# imports/: the audio mixer (audio/, fsb.h) and the film decoder (films/) for bsp_native (native.mk includes media/media.mk; plan P3/P4, linux_p)
mkdir -p "$OUT/stage/imports/linux" && cp "$R"/src/x64/imports/linux/user_sdl.* "$R"/src/x64/imports/linux/x11_desk.h "$OUT/stage/imports/linux/" || exit 1   # L5: user32 on SDL2 (input_test links it)
# hostrt/: the headers of src/x64/runtime that own/ and d3d9/ include (../../../runtime/x.h; the hitch line, train 8). runtime/ on the host is the oracle's own guest.h: these are laid beside it
RTL=$(grep -rhoE '#include "[./]+/runtime/[^"]+"' "$C/own" "$R/src/x64/d3d9" "$C"/*.h --include=*.h --include=*.cpp --include=*.inl | sed 's/.*runtime\///; s/"$//' | sort -u)
mkdir -p "$OUT/stage/hostrt" && for h in $RTL; do [ "$h" = guest.h ] || cp "$R/src/x64/runtime/$h" "$OUT/stage/hostrt/" || { echo "LINUXHOST INFRA: runtime/$h is included, not in the tree"; exit 1; }; done
mkdir -p "$OUT/stage/boot" && cp "$R/src/x64/boot/engine_log.cpp" "$OUT/stage/boot/" || exit 1
# L20.2: the ring senders of own/fx include the renderer's packet headers (../../../renderer/src/host_dx11/*_packet.h, flag_wave.h);
# without them the host build fails those units (B20.8 night_light / splash_foam / hull_decals). LS_PLANT_NO_RHDR=1: plant, leave them out
# (lane_build.sh must then stop at "host").
# Train 5: the list is read from the #include lines of own/ (the options menu took temporal/temporal_core.h and the fixed list did not have it).
RH="$R/src/x64/renderer/src/host_dx11"; RL=$(grep -rhoE '#include "[./]*renderer/src/host_dx11/[^"]+"' "$C/own" "$C/x64" --include=*.h --include=*.cpp --include=*.inl | sed 's/.*host_dx11\///; s/"$//' | sort -u)
mkdir -p "$OUT/stage/renderer/src/host_dx11" && { [ -n "$LS_PLANT_NO_RHDR" ] || { cp "$RH"/*_packet.h "$RH/flag_wave.h" "$OUT/stage/renderer/src/host_dx11/" && for h in $RL; do mkdir -p "$(dirname "$OUT/stage/renderer/src/host_dx11/$h")" && cp "$RH/$h" "$OUT/stage/renderer/src/host_dx11/$h" || { echo "LINUXHOST INFRA: own/ includes $h, not in the renderer"; exit 1; }; done; }; } || exit 1
mkdir -p "$OUT/stage/imports" && cp -r "$R"/src/x64/imports/audio "$R"/src/x64/imports/fsb.h "$R"/src/x64/imports/films "$OUT/stage/imports/" && rm -rf "$OUT/stage/imports/films/bink64/obj" || exit 1
mkdir -p "$OUT/stage/patches" && cp "$R"/src/x64/patches/*.h "$OUT/stage/patches/" && git -C "$R/src/x64" ls-files > "$OUT/stage/src_x64_files.txt" || exit 1
# gate: the stage of the fault-sim pre-flight gate (tools/faultsim/gate/gate.py). Fresh binaries; ships + captain + gunnery against the exe, r4null on the
# reference trace (must be CLEAN with the recorded draw-list hash). Last line "LINUXHOST PASS|FAIL ... (N s)"; exit 0 / 1, 2 = could not run.
# nightly: the same with the slow lengths (captain 2400 ticks = 2 min of sea); gate keeps every build under a minute (captain 1200 ticks).
GATE=0; PRE=":"; CAPT="TICKS=1200"; SEEDS=6   # 6 seeds: the gate stays <= 45 s on a loaded big (8 took 14 s)
# snap: the world snapshot of the gate on big (linux/snapshot.cpp): GSNAP, the atomic snapshot of B10.30 (IJN12, 60 s, threads parked at the
# fixed step, collision testers filled); snaps/gate.snp.gz links to it for hand runs. 8 ships x 100 ticks of 0x825F20 + the engine step 0xC5C540
# (LINUX_TEST_HOST.md 6c). The older B1025 snapshot is torn (broken physics lists) and has no testers.
GSNAP=snaps/snap_B1030_ijn12_60s_atomic.bin.gz
SNAPW="TICKS=100 SNAP_TOL=0.05"   # B1030: resting ships differ by up to 2e-2 m/s, rudders by 2e-3 (positions equal); behaviour, not bits
# snapframe: the game's whole fixed step 0x875BB0 for 25 frames from the same snapshot, key X first (combat AI on the player's target):
# ships, planes, AI, weapons; our C++ below the exe's step on our side (about 3 s)
SNAPF="SNAP_MODE=frame SNAP_X=1 TICKS=25 SNAP_TOL=0.05"
[ "$1" = nightly ] && { CAPT="TICKS=2400"; SEEDS=20; set -- gate; }
# against the exe with the settings and rows of the gate (gate_settings.ini, gate_rows.ini), not the player's bsp_ultra.ini: [realism], [helm] and
# the other features change the behaviour on purpose, and a gate that compares them with the exe is red for ever
if [ "$1" = gate ]; then
  GATE=1; PRE="rm -f sim r4null"
  set -- "t0=\$(date +%s); bad=; rm -f rows_player.txt; [ -x ./sim ] || { bad=\" build\"; echo \"sim was not linked: \$(grep -oE 'undefined reference to .*|error: .*' make.log | sort -u | head -3 | tr '\n' ' ')\"; }; for g in ships captain gunnery integrate lead snap snapframe; do s0=\$(date +%s); o=\$( export G64_INI=\$PWD/clean/linux/gate_settings.ini SERVE_INI=\$PWD/clean/linux/gate_rows.ini; [ \$g = captain ] && export $CAPT; case \$g in snap*) export SERVE_INI=\$PWD/replace.ini;; esac; [ \$g = snap ] && export SNAP=$GSNAP $SNAPW ROWS_LIST=\$PWD/rows_player.txt; [ \$g = snapframe ] && export SNAP=$GSNAP $SNAPF; nice -n 19 setarch -R ./sim \${g%frame} 2>&1); l=\$(echo \"\$o\" | tail -1); f=\$(echo \"\$o\" | grep -c ' FAIL'); echo \"\$g: \$l, \$f FAIL verdicts (\$((\$(date +%s)-s0)) s)\"; { echo \"\$l\" | grep -qE '^[1-9][0-9]* tests, 0 not equal, 0 without' && [ \$f = 0 ]; } || bad=\"\$bad \$g\"; done
[ -f traces/trace.rec ] || bad=\"\$bad r4null-no-trace\"; l=\$(nice -n 19 ./r4null traces/trace.rec 2>&1 | tail -1); echo \"r4null: \$l\"; [ \"\$l\" = 'draw list $(cat "$H/r4null_expected.txt"), CLEAN' ] || bad=\"\$bad r4null\"
s0=\$(date +%s); m=\$(nice -n 19 ./msl_step game/scripts/global/smartweapons.lua msl/step_world.lua $SEEDS 600 2>&1); x=\$(echo \"\$m\" | grep -o 'C++ vs Lua: [0-9]*' | grep -o '[0-9]*\$'); d=\$(echo \"\$m\" | grep -oE '(SAM|AAM|torpedo) ticks differ [0-9]*' | tr '\\n' ' '); echo \"lua smartweapons ($SEEDS seeds, shipped script vs src/shared/msl_*.h): \$d missile \$x (\$((\$(date +%s)-s0)) s)\"; { [ \"\$x\" = 0 ] && ! echo \"\$d\" | grep -qE 'differ [1-9]' && echo \"\$m\" | grep -qx PASS; } || bad=\"\$bad lua\"
echo \"LINUXHOST \$( [ -z \"\$bad\" ] && echo PASS || echo FAIL\$bad ) (run \$((\$(date +%s)-t0)) s)\""
fi
CMD="${1:-for g in ships captain gunnery; do nice -n 19 setarch -R ./sim \$g | tail -1; done; nice -n 19 ./msl_step game/scripts/global/smartweapons.lua msl/step_world.lua 20 600 | tail -6}"
LH_HOST="${LH_HOST:-big}"; ORA="${LH_ORA:-fn_ora}"
on_host() { if [ "$LH_HOST" = judge ]; then printf '%s\n' "$2" | python -I -B "$R/tools/faultsim/gate/judge_host.py" job "$1" "$3"; else bash "$MOD/tools/autotest/ub.sh" "$LH_HOST" "$1" "$2" "$3"; fi; }
on_host "${LH_NAME:-linuxhost}" "export PATH=\$HOME/bsp_ci/ccwrap:\$PATH; exec 9>.run.lock; flock 9; renice -n \${NICE:-19} \$\$ >/dev/null; rm -f replace.ini bsp_ultra.ini; cp -r stage/. . && rm -rf stage
rm -rf runtime; mkdir runtime; cp -p hostrt/* runtime/; sed 's,../../rt/,../../$ORA/rt/,' ../$ORA/bodies/runtime/guest.h > runtime/guest.h; touch -r ../$ORA/bodies/runtime/guest.h runtime/guest.h; mkdir -p clean new && rm -rf new/* && tar -xzf clean.tgz -C new && tar -xzf gen.tgz -C new && mv new/clean_gen new/gen_src && rsync -rc new/ clean/
python3 -B clean/linux/staged_includes.py linux_sources.txt src_x64_files.txt | head -20
[ -f lua51/liblua.a ] || { rm -rf lua51 && cp -r ~/lua51src/lua-5.1.5/src lua51 && sed -i \"s/^#define LUA_COMPAT_LSTR\t\t1/#define LUA_COMPAT_LSTR\t\t2/\" lua51/luaconf.h && make -C lua51 -j8 liblua.a CFLAGS=\"-O2 -DLUA_USE_LINUX\" > lua51.log 2>&1; }
$PRE; [ \"$LH_CORE\" = \"\$(cat core_used.txt 2>/dev/null)\" ] || rm -f sim sim_static bspserver; echo \"$LH_CORE\" > core_used.txt; BSP_SRC=/unused python3 -B clean/linux/wraps_gen.py ../$ORA > wraps.log 2>&1 || { echo BUILD FAILED; tail -20 wraps.log; }; CORE=\"${LH_CORE:-o/core.a}\" make -k -j${LH_J:-8} -f linux_sim.mk R=../$ORA all > make.log 2>&1 || echo BUILD FAILED; grep -E 'error|undefined|multiple' make.log | sort -u | head -40 | cut -c1-260
[ -f bsp_ultra.ini ] && export G64_INI=\$PWD/bsp_ultra.ini; export ORA_EXE=\$PWD/../$ORA/bsp_hybrid.exe GAME=\$PWD/game/scripts KEYS=\$PWD/clean/linux/settings_keys.tsv LC_ALL=C; $CMD" "$OUT/stage" | tee "$OUT/last.txt"
if [ $GATE = 1 ]; then grep -q '^LINUXHOST PASS' "$OUT/last.txt" && exit 0; grep -q '^LINUXHOST FAIL' "$OUT/last.txt" && exit 1; echo "LINUXHOST INFRA (no verdict)"; exit 2; fi
