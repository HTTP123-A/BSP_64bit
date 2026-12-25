#!/bin/bash
# GUNSOUND.sh PACKAGE_DIR DATA_OVERLAY|- [MACHINE=lg] [RUN=RUN] [SETS="ww2 jet"] [--dry]     |     GUNSOUND.sh --selftest
#   How loud each weapon really is in the game (owner 24.12: the 5-inch is hardly heard, some machine guns sound like the jets' 30 mm). TRN9
#   (Community Ships - Allied) as a sound stage, tools/win4060/flights/gunsound_tail.lua: one weapon at a time at a known distance from the listener,
#   music out, then a melee. ww2: 5-inch, 40 mm, 20 mm, F6F, Hurricane, Zero, Ki-84, Kikka; jet: F-86F (1952), MiG-15bis (1951), F9F-5 (1950).
#   The sound is the game's own mix without a sound card (hidden flights run sound=2): levels from the "sound meter" lines of guest64.log.
#   PACKAGE_DIR: a package with BSP64 and the exe; DATA_OVERLAY: copied over its BSP64\user (sound_layer, scripts\datatables), "-" = the package has
#   its data already. The post-war classes 1950-1952 must be in the data (B20.11 data or newer).
#   GSND_LOG=3: also "snd ev" lines (event, bank, distance, gain) and sound_mix.wav: only a build with the sound_log addition; the judge then wants them.
#   GSND_BEFORE=<run>: the judge shows each level against that earlier run. --dry: builds and checks the package, flies nothing, takes no lock.
#   GSND_G = the runner's state (ssh files, test dll, results; default this tree, else C:/BSP/g2d_wt); GSND_O = scratch. Hidden, not on the main PC.
#   Clock x1 always: the mixer runs in real time. One flight = load + 8 min (ww2) or 6 min (jet). Results: out/w4060/GUNSOUND_<RUN>_<set>/ .
#   sound_mix.wav holds the private sound pack: never in git, never uploaded.
main() {
TREE=$(cd "$(dirname "$0")/../../.." && { pwd -W 2>/dev/null || pwd; }); H=$TREE/tools/win4060; FD=$H/flights; LUA=${GSND_LUA:-D:/BSP_work/missionkit/lua/lua_vm64.exe}
[ "$1" = --selftest ] && { python -B "$FD/gunsound_judge.py" --selftest; exit $?; }
DRY=; A=(); for x in "$@"; do [ "$x" = --dry ] && DRY=1 || A+=("$x"); done; set -- "${A[@]}"
PK=${1:?package dir}; DATA=${2:?data overlay or -}; M=${3:-lg}; RUN=${4:-RUN}; SETS=${5:-ww2 jet}
[ "$M" = main ] && { echo "GUNSOUND: not on the main PC"; exit 2; }
[ -f "$H/machines/$M.env" ] || { echo "GUNSOUND: no machine $M"; exit 2; }
case "$RUN" in *[!A-Za-z0-9_.-]*) echo "GUNSOUND: run name $RUN"; exit 2;; esac
PK=$(cd "$PK" && { pwd -W 2>/dev/null || pwd; }) || exit 2; [ "$DATA" = - ] || DATA=$(cd "$DATA" && { pwd -W 2>/dev/null || pwd; }) || exit 2
[ -f "$PK/BSP64/Battlestations Pacific x64.exe" ] || { echo "GUNSOUND: no exe in $PK/BSP64"; exit 2; }
G=${GSND_G:-$TREE}; ls "$G"/out/*_ssh.txt >/dev/null 2>&1 || { echo "GUNSOUND: $G has no out/*_ssh.txt (runner state): using C:/BSP/g2d_wt"; G=C:/BSP/g2d_wt; }
cd "$G" || exit 2; export G; O=${GSND_O:-D:/BSP_work/gunsound2/fly}; mkdir -p "$O" out/w4060
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/traininggrounds/community_allied.lua; DLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll}
[ -f "$DLL" ] || { echo "GUNSOUND: no test module $DLL"; exit 2; }
rc=0
for SET in $SETS; do
  N=GUNSOUND_${RUN}_$SET; T=$O/pkg_$N; U=$T/BSP64/user
  PLAY=$("$LUA" -e "GSND_SET='$SET'; AirTargets={}; assert(loadfile('$FD/gunsound_tail.lua'))(); print(GSNDPlan() + 15)" 2>&1 | tr -d '\r'); case "$PLAY" in ''|*[!0-9]*) echo "GUNSOUND $SET: the stage script does not load: $PLAY"; exit 2;; esac
  # hard links to the package (a real copy of it took > 10 min on the busy D:); every file written below is REMOVED first, so the package itself never changes
  rm -rf "${T:?}"; cp -al "$PK" "$T" 2>/dev/null || { rm -rf "${T:?}"; cp -r "$PK" "$T" || exit 2; }; mkdir -p "$U" || exit 2
  [ "$DATA" = - ] || cp -r --remove-destination "$DATA/." "$U/" || exit 2
  { cp "$T/SHA256.txt" "$T/sha.new" 2>/dev/null || : > "$T/sha.new"; } && mv -f "$T/sha.new" "$T/SHA256.txt" || exit 2
  B=$GAME/$S; [ -f "$U/$S" ] && B=$U/$S                                    # the mission script: the data's own when it has one
  mkdir -p "$(dirname "$U/$S")"; { cat "$B"; printf '\nGSND_SET = "%s"\n' "$SET"; cat "$FD/gunsound_tail.lua"; } > "$T/stage.lua" && mv -f "$T/stage.lua" "$U/$S" || exit 2
  SV="$U/user_folders/csidl_5/Battlestations-Pacific/save"; UNL=${GSND_SAVE:-C:/BSP/BSP_Source/tools/save/out/all_unlocked/save/0}   # a release package has no profile
  [ -f "$SV/0/player" ] || { mkdir -p "$SV/0" && cp -r --remove-destination "$UNL/." "$SV/0/" || exit 2; }
  # what must be true before a machine is taken
  w=""; e=$("$LUA" -e "assert(loadfile('$U/$S'))" 2>&1) || w="$w the stage does not compile: $e;"
  L=$U/sound_layer; [ -f "$L/layer.tsv" ] || L=$GAME/sound_layer; n=$(tr -d '\r' < "$L/layer.tsv" 2>/dev/null | grep -c '^[^#]'); [ "${n:-0}" -gt 0 ] || w="$w no sound_layer/layer.tsv;"
  while IFS=$'\t' read -r b p; do case "$b" in ''|'#'*) continue;; esac; [ -f "$L/$p" ] || w="$w bank file $p is missing beside layer.tsv (an older one of the game folder would play);"; done < <(tr -d '\r' < "$L/layer.tsv" 2>/dev/null)
  VC=$U/scripts/datatables/autoload/vehicleclasses.lua; [ -f "$VC" ] || VC=$GAME/scripts/datatables/autoload/vehicleclasses.lua
  [ "$SET" = ww2 ] || for c in 1950 1951 1952; do grep -q "\[$c\]" "$VC" || w="$w class $c is not in vehicleclasses.lua;"; done
  { echo "gunsound stage $(sha256sum < "$U/$S" | cut -c1-16)"; echo "gunsound layer $(cd "$L" && find . -type f | sort | xargs -d '\n' sha256sum | sha256sum | cut -c1-16) $n banks"; for t in effects deviceclasses vehicleclasses; do f=$U/scripts/datatables/autoload/$t.lua; [ -f "$f" ] && echo "gunsound $t $(sha256sum < "$f" | cut -c1-16)"; done; } >> "$T/SHA256.txt"
  [ -z "$w" ] || { echo "GUNSOUND $SET NOT READY:$w"; [ -n "${GSND_KEEP:-}" ] || rm -rf "${T:?}"; exit 2; }
  if [ -n "$DRY" ]; then echo "GUNSOUND $SET READY (dry): $(basename "$PK") for $M, mission TRN9, play $PLAY s, $n banks, layer $L"; grep gunsound "$T/SHA256.txt" | tail -5 | sed 's/^/  /'; [ -n "${GSND_KEEP:-}" ] || rm -rf "${T:?}"; continue; fi
  STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180;until:MISSION RESULT:$((PLAY * 2 + 120))"
  X="-Shots 999999999 -ShotClock 5"; [ -n "${GSND_LOG:-}" ] && X="$X -Extra 'sound_log=$GSND_LOG'"
  rm -rf "out/w4060/${N:?}"; W4060_SPEED=1 W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=$DLL W4060_HR_ARGS="$X" bash "$H/w4060_run.sh" "$N" "$T" TRN9 "$PLAY" "$STEPS" $((PLAY * 2 + 900)) > "$O/r_$N.txt" 2>&1
  D=out/w4060/$N; V=$(tail -n1 "$O/r_$N.txt" | cut -c1-200); J=(--set "$SET" --banks "$n"); [ "${GSND_LOG:-0}" = 3 ] && J+=(--need-log); [ -n "${GSND_BEFORE:-}" ] && J+=(--before "out/w4060/GUNSOUND_${GSND_BEFORE}_$SET")
  python -B "$FD/gunsound_judge.py" "$D" "${J[@]}"; j=$?
  case "$V" in *PASS*) ;; *) echo "  - runner: $V"; [ $j = 0 ] && j=1;; esac
  [ $j -gt $rc ] && rc=$j; echo "GUNSOUND $SET $([ $j = 0 ] && echo PASS || echo FAIL) $(basename "$PK") [$M] | $G/$D | pictures $D/shots"; rm -rf "${T:?}"
done
exit $rc
}
main "$@"
