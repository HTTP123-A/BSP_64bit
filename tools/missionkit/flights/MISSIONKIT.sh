#!/bin/bash
# MISSIONKIT.sh PACKAGE_DIR STAGE_DIR TREE_ID [MODES="loss win soak"] [RUN=RUN]  - hidden flights of a rebuilt mission (tools/missionkit), Windows test PCs.
#   PACKAGE_DIR: a game package with BSP64 (exe). STAGE_DIR: the data stage WITH layer missionkit (build_release.py), or the scratch stage of
#   `mk.py compile --out` (then the package's own data must be the stage it was compiled from). TREE_ID: missiontree id, e.g. IJN20.
#   JSON=missions/<file>.json is found by its tree_id. The mission's script in the test package gets mkt_head.lua + MKT.mode + flights/mk_tail.lua.
#   Linux: DRY=1 only builds the test package (kept, path printed); fly it with the train's Linux runner, copy engine.log back, then
#   JUDGE=<engine.log> MISSIONKIT.sh - - TREE_ID <mode>.
# PASS (each mode): 0 Lua errors, 0 "MK .. ERROR" / "MKT ERROR", "MK <id> init" seen, and
#   win   "MK <id> won", never lost; stages 1..n started in order; every wave due came once; at least 1 base captured by a landing
#         (bases given by the script are named "forced"); a mission without bases is won by the guns alone, nothing is helped
#   loss  "MK <id> lost", never won, after the last transport (no transports: after the ships of the protect objectives are sunk)
#   careful, average, careless   a mission with its own bot (flights/bot_<name>.lua): a whole mission played with orders only, nothing is helped; ends, careful wins
#   soak  600 s of mission clock at normal speed, the runner sees no crash / stop; own and enemy strength at the end is reported (not judged)
main() {
HERE=$(cd "$(dirname "$0")" && pwd); KIT=$(dirname "$HERE"); G=${G:-C:/BSP/g2d_wt}; export G
PK=${1:?package dir or -}; ST=${2:?stage dir or -}; ID=${3:?missiontree id}; MODES=${4:-loss win soak}; RUN=${5:-RUN}; PY=${PY:-python}
info=$($PY -B - "$KIT" "$ID" <<'P'
import glob, json, os, sys
for p in sorted(glob.glob(os.path.join(sys.argv[1], 'missions', '*.json'))):
    m = json.load(open(p, encoding='utf-8'))
    if m.get('format') == 'missionkit/1' and m.get('tree_id') == sys.argv[2] and m.get('mk'):
        print(p.replace('\\', '/')); print(m['mk']['log_id']); print(m['source']['lua']); print(len(m['stages'])); print(sum(len(s.get('waves', [])) for s in m['stages'])); print(sum(1 for b in m.get('bases', []) if b.get('capturable'))); break
P
)
{ read -r JS; read -r MID; read -r LUA; read -r NST; read -r NWV; read -r NBS; } <<< "$(echo "$info" | tr -d '\r')"
[ -n "$JS" ] || { echo "MISSIONKIT: no mission with tree_id $ID"; exit 2; }
judge() {                                      # engine.log mode runner-line -> PASS / FAIL line
  local E=$1 md=$2 V=$3 w="" hd le mk st wv won lost cap forced last tmax
  [ -f "$E" ] || { echo "MISSIONKIT $ID $md FAIL | no log $E"; return 1; }
  le=$(grep -aci "lua error\|LUA ERR\|attempt to \(call\|index\|compare\|perform\)" "$E"); mk=$(grep -ac "MK $MID ERROR\|MKT ERROR" "$E")
  won=$(grep -ac "MK $MID won" "$E"); lost=$(grep -ac "MK $MID lost" "$E"); cap=$(grep -ac "MKT captured" "$E"); forced=$(grep -a "MKT FORCED" "$E" | sed 's/.*FORCED //' | sort -u | tr -d '\r' | tr '\n' ' ')
  st=$(grep -a "MK $MID stage [0-9]* start" "$E" | sed 's/.*stage \([0-9]*\) start.*/\1/' | tr -d '\r' | tr '\n' ' '); last=$(grep -a "MKT t " "$E" | tail -1 | sed 's/.*MKT t/t/' | tr -d '\r'); tmax=$(echo "$last" | awk '{print $2}')
  wv=$(grep -a "MK $MID wave [^ ]* [0-9]* units\|MK $MID wave [^ ]* skipped" "$E" | sed 's/.* wave \([^ ]*\) .*/\1/' | sort | uniq -c | awk '{n++; if ($1 > 1) d = 1} END {print n + 0, d + 0}')
  grep -aq "MK $MID init" "$E" || w="$w no init line;"; [ "$le" = 0 ] || w="$w $le Lua errors;"; [ "$mk" = 0 ] || w="$w $mk MK/MKT ERROR lines;"
  hd=$(grep -a -m1 "OKT holds " "$E" | tr -d '\r' | sed 's/.*OKT holds //')          # the unit the mission gave the player, before the tail selects one (as R14 of pace_judge.py)
  [[ $hd =~ ^(.+)\ party\ ([^\ ]+)\ player\ ([^\ ]+)\ t ]] && [ "${BASH_REMATCH[1]}" != none ] && [ "${BASH_REMATCH[2]}" = "${BASH_REMATCH[3]}" ] || w="$w the player holds no unit of his side when play begins (${hd:-no line OKT holds});"
  case $md in
    win) [ "$won" = 1 ] && [ "$lost" = 0 ] || w="$w won $won lost $lost (last: ${last:-none});"; [ "$st" = "$(seq -s ' ' 1 "$NST") " ] || w="$w stages started: ${st:-none};"
         [ "$wv" = "$NWV 0" ] || w="$w waves (count, twice) $wv, want $NWV 0;"; [ "$NBS" = 0 ] || [ "$cap" -ge 1 ] || w="$w no base captured by a landing;";;
    loss) [ "$lost" = 1 ] && [ "$won" = 0 ] || w="$w won $won lost $lost (last: ${last:-none});";;
    careful|average|careless)          # the mission's own bot plays a whole mission: it must come to an end, the careful player must win; what it was like is in the line
         [ $((won + lost)) = 1 ] || w="$w no end (won $won lost $lost);"; [ "$md" != careful ] || [ "$won" = 1 ] || w="$w the careful player does not win;"
         [ "$(grep -ac "BOT ERROR" "$E")" = 0 ] || w="$w BOT ERROR;"; [ "$(grep -ac "BOT $md t" "$E")" -ge 3 ] || w="$w the bot gave no orders;"
         last="$([ "$won" = 1 ] && echo WON || echo LOST) $(grep -a "NORM end\|TRUK end\|BOT count" "$E" | tail -1 | tr -d '\r' | cut -c1-200)";;
    soak) [ "${tmax:-0}" -ge 600 ] 2>/dev/null || w="$w clock only to ${tmax:-none} s;";;
    *) w="$w unknown mode;";;
  esac
  case "$V" in ""|*PASS*) ;; *INFRA*|*STOP*|*CRASH*) w="$w runner: $V;";; *"mission start=1 loaded=1"*) ;; *) w="$w runner: $V;";; esac
  echo "MISSIONKIT $ID $md $([ -z "$w" ] && echo PASS || echo FAIL) |${w:- stages $st; waves $wv; captured $cap, forced ${forced:-none}; $last}"; [ -z "$w" ]
}
tail_of() { case $1 in careful|average|careless) echo "$HERE/bot_$(basename "$JS" .json).lua";; *) echo "$HERE/mk_tail.lua";; esac; }
if [ -n "$JUDGE" ]; then judge "$JUDGE" "$MODES" ""; exit $?; fi
cd "$G" || exit 2; H=$G/tools/win4060; O=${MISSIONKIT_O:-out/package_test}; mkdir -p "$O" out/w4060; RC=0
for md in $MODES; do
  T=$O/mk_pkg_${ID}_${md}_$RUN; rm -rf "${T:?}"; cp -r "$PK" "$T" && cp -r "$ST/overlay/." "$T/BSP64/user/" || exit 2
  [ -f "$(tail_of "$md")" ] || { echo "MISSIONKIT: $JS has no bot of its own ($md)"; exit 2; }
  S="$T/BSP64/user/$LUA"; [ -f "$S" ] || { echo "MISSIONKIT: no $S"; exit 2; }
  HEAD=$O/mkt_head_$ID.lua; $PY -B "$KIT/mk_compile.py" "$JS" --head "$HEAD" || exit 2
  { printf '\n'; cat "$HEAD"; printf 'MKT.mode = "%s"\n' "$md"; cat "$(tail_of "$md")"; } >> "$S"
  # the package is cached on the machine by the hash of SHA256.txt: hash every overlay file
  echo "missionkit $md $(cd "$T/BSP64/user" && find . -type f -print0 | sort -z | xargs -0 sha256sum | sha256sum | cut -c1-16)" >> "$T/SHA256.txt"
  [ -z "$DRY" ] || { echo "MISSIONKIT package $T"; continue; }
  case $md in soak) SP=1; W=${MK_WAIT:-660};; careful|average|careless) SP=2; W=${MK_WAIT:-1500};; loss) SP=4; W=${MK_WAIT:-180};; *) SP=4; W=${MK_WAIT:-1200};; esac
  STEPS="until:MISSION start:180;w:20;key:13;w:3;key:13;w:$W;end"; N=MISSIONKIT_${ID}_${md}_$RUN; rm -rf "out/w4060/${N:?}"
  W4060_SPEED=$SP FLY_ANY_WAIT=${FLY_ANY_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 30" \
    bash "$H/fly_any.sh" "$N" "$T" "$ID" 3000 "$STEPS" $((W + 600)) > "$O/r_$N.txt" 2>&1
  judge "out/w4060/$N/engine.log" "$md" "$(tail -n1 "$O/r_$N.txt" | cut -c1-200)" || RC=1
  rm -rf "${T:?}"
done
exit $RC
}
main "$@"
