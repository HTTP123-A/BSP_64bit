#!/bin/bash
# PWPOLISH_LX.sh PACKAGE STAGE_DIR RUN [jm05|pw02|both] [--dry]   - the pw_polish flights on Linux: pctest (RTX 2080 Ti), hidden, from the main PC.
#   PACKAGE   folder with bsp.sh ON pctest, relative to its home or absolute (e.g. bsp_ci/lxm1_pkg/pkg): the train's Linux package
#   STAGE_DIR the data stage on this PC (its overlay\ + overlay_md5.tsv, e.g. D:/BSP_work/pw_polish/stage_gear)
#   jm05 = the scene of PWPOLISH.sh (a MiG-17F, or the plane of PWP_PLANE, takes off and lands, a Petya is destroyed, a Black Swan beside it), judged by PWPOLISH.sh's judge
#   pw02 = auto-play of PW02 Chumonchin Chan (newmis_tail.lua) with the camera on the Black Swan and the G-5 boats: must be WON
#   --dry  everything but the game: difference to the game data, upload, Lua syntax on pctest, the package's self-test, then the run folder is removed
#   env: PWPLX_GAME (game data on pctest, default bsp_ci/game_data_b2011), PWPLX_SPEED (2 / 4), PWPLX_PLAY (mission seconds 330 / 1320), PWPLX_SHOT (4 / 20),
#        PWP_PLANE (jm05: 1953 MiG-17F, 1950 F9F-5, 1951 MiG-15bis, 1952 F-86F, 1954 Sea Fury), PWPLX_OUT (results here, default D:/BSP_work/pw_polish/flights_lx)
# The way: tools/linuxfly/pctest.py (ssh through the jump host big, nothing stored or started there; it refuses any other machine). Only the stage files that
# differ from pctest's game data are sent, into the run's own save folder; game data and package are only read. Xvfb from -n 200, never display :99.
# PASS per scene = "PWPOLISH PASS" (jm05) / "PW02 PASS"; then LOOK AT the pictures <PWPLX_OUT>/<run>/shots: no wheel or leg outside the aircraft in the climb
# (MiG-17F; also mig15bis / f86f / seafury where seen), wheels under it on the runway, Petya's bridge replaced by the burnt wreck, Black Swan medium grey.
#   PWPOLISH_LX.sh --selftest = no ssh, no game: both judges, the diff list, the refusals of the remote script (run here with a fake home) on good cases + plants.
HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd); G=$(cd "$HERE/../../.." && pwd); PC=${PCTEST_PY:-$G/tools/linuxfly/pctest.py}
source "$HERE/PWPOLISH.sh" || exit 2   # judge(), good()
pc() { python -B "$PC" "$@"; }
rscript() { sed 's/\r$//' "$HERE/pwpolish_lx_run.sh"; }
remote_in() {   # MODE args..., data on stdin: the script goes ahead of the data in the same stream (its length is in the command; a longer command line than
  local m=$1; shift; { rscript; cat; } | pc run "bash -c \"\$(head -c $(rscript | wc -c))\" pwpolish_lx_run.sh $m $*"; }   # 8191 characters dies on the jump host), nothing is stored
remote() { remote_in "$@" < /dev/null; }
judge_pw02() {   # engine log, runner text, pictures folder
local L=$1 V=$2 SH=$3 w="" le won tmax; won=$(grep -a "NEWMIS PW02 won" "$L" 2>/dev/null | head -1); tmax=$(grep -a "NMA t " "$L" 2>/dev/null | tail -1 | sed 's/.*NMA t \([0-9]*\).*/\1/')
# after the end line the way back to the menu may STOP in the test driver (nm3_fly.sh, XDEB): Lua errors count up to that line
le=$(awk '/NEWMIS PW02 (won|lost)/ {exit} {print}' "$L" 2>/dev/null | grep -aciE "lua error|LUA ERR|NMA ERROR|PWCAM ERROR|attempt to (call|index|compare|perform)")
grep -aq "NEWMIS PW02 start" "$L" 2>/dev/null || w="$w no start line;"; [ "${le:-1}" = 0 ] || w="$w ${le:-?} Lua errors;"; [ "${tmax:-0}" -ge 180 ] || w="$w NMA lines only to ${tmax:-none} s;"
[ -n "$won" ] || w="$w auto-play did not win;"; for k in bs g5; do grep -aq "PWCAM $k" "$L" 2>/dev/null || w="$w camera never on $k;"; done
case "$V" in PASS*) ;; *) [ -n "$won" ] || w="$w runner: $V";; esac
echo "PW02 $([ -z "$w" ] && echo PASS || echo FAIL) |${w:- won, last NMA line t $tmax s, 0 Lua errors: NOW LOOK AT THE PICTURES} | $SH"; [ -z "$w" ]; }
runner() {   # boot.txt -> PASS | FAIL text (what w4060_run.sh's last line is on Windows)
local s; grep -aq "MISSION start" "$1" 2>/dev/null || { echo "CRASH no MISSION start"; return; }
s=$(grep -a -m1 'STOP\|guest fault\|import without shim' "$1" | cut -c1-120); [ -z "$s" ] && echo PASS || echo "STOP $s"; }
script_for() {   # scene, stage -> the flight script on stdout
if [ "$1" = jm05 ]; then cat "$2/overlay/scripts/missions/COTP-IJN/PRCPIJN/jm05.lua" && tail_lua "$HERE"; else
cat "$2/overlay/scripts/missions/newmis/pw_p02_chumonchin_chan.lua"
printf '\n-- ==== NEWMIS flight tail (PWPOLISH_LX.sh) ====\nNMA = { think = "luaP02_think", own = { "Juneau","Jamaica","BlackSwan" }, foe = { "G5_1","G5_2","G5_3","G5_4","Gunboat_1","Gunboat_2","Ammo_1","Ammo_2","Ammo_3","Ammo_4","Ammo_5","Ammo_6" }, prio = { "G5_1","G5_2","G5_3","G5_4" }, stand = 2500 }\n'
cat "$HERE/newmis_tail.lua" "$HERE/pw02_cam_tail.lua"; fi; }
path_of() { [ "$1" = jm05 ] && echo scripts/missions/cotp-ijn/prcpijn/jm05.lua || echo scripts/missions/newmis/pw_p02_chumonchin_chan.lua; }
upload_tar() {   # stage, scene, list of needed files, out tar: names in lower case (as the game data of pctest), the flight script on top
python -B - "$1" "$3" "$4" "$(path_of "$2")" "$5" <<'PY'
import io, os, sys, tarfile
st, need, out, script, flight = sys.argv[1:6]; ov = os.path.join(st, 'overlay')
real = {os.path.relpath(os.path.join(a, f), ov).replace('\\', '/').lower(): os.path.join(a, f) for a, _, fs in os.walk(ov) for f in fs}
want = [l.split(' ', 1)[1].strip().lower() for l in open(need, encoding='utf-8', errors='replace') if l.startswith('NEED ')]
miss = [w for w in want if w not in real]
if miss: sys.exit('not in the stage: %s' % miss[:5])
if script not in real: sys.exit('no %s in the stage' % script)
with tarfile.open(out, 'w') as t:
    for w in sorted(set(want) - {script}): t.add(real[w], w)
    b = open(flight, 'rb').read(); i = tarfile.TarInfo(script); i.size = len(b); t.addfile(i, io.BytesIO(b))
print('upload: %d stage files that differ + the flight script, %.1f MB' % (len(set(want) - {script}), os.path.getsize(out) / 1e6))
PY
}
one() {   # scene
local SC=$1 N=PWPLX_${RUN}_$1 D SP PL SH V; D=${PWPLX_OUT:-D:/BSP_work/pw_polish/flights_lx}/$N
[ "$SC" = jm05 ] && { SP=${PWPLX_SPEED:-2}; PL=${PWPLX_PLAY:-330}; SH=${PWPLX_SHOT:-4}; } || { SP=${PWPLX_SPEED:-4}; PL=${PWPLX_PLAY:-1320}; SH=${PWPLX_SHOT:-20}; }
[ -e "$D" ] && { echo "PWPLX INFRA $D exists: another run name"; return 2; }; mkdir -p "$D"
script_for "$SC" "$ST" > "$D/flight_script.lua" || { echo "PWPLX INFRA no script for $SC in $ST"; return 2; }
awk -F'\t' -v OFS='\t' 'NF >= 2 {print $2, $1}' "$ST/overlay_md5.tsv" | remote_in need "$N" "$SC" "''" "$GD" > "$D/need.txt" 2>&1 || { tail -3 "$D/need.txt"; echo "PWPLX INFRA need"; return 2; }
tail -1 "$D/need.txt"; upload_tar "$ST" "$SC" "$D/need.txt" "$D/ov.tar" "$D/flight_script.lua" || { echo "PWPLX INFRA upload list"; return 2; }
remote_in prep "$N" "$SC" "$PK" "$GD" < "$D/ov.tar" > "$D/prep.txt" 2>&1; rm -f -- "$D/ov.tar"; cat "$D/prep.txt"
grep -q "^PWPLX READY" "$D/prep.txt" || { remote clean "$N" "$SC"; return 2; }
if [ "$DRY" = 1 ]; then remote clean "$N" "$SC"; echo "PWPLX DRY PASS $N: ready to fly (no game was started)"; return 0; fi
remote fly "$N" "$SC" "$PK" "$GD" "$SP" "$PL" "$SH" > "$D/fly.txt" 2>&1; cat "$D/fly.txt"
pc get "bsp_kit/logs/runs/$N" "$D" boot.txt run shots; remote clean "$N" "$SC"; [ -f "$D/run/engine.log" ] || { echo "PWPLX INFRA no engine.log ($D)"; return 2; }
V=$(runner "$D/boot.txt"); if [ "$SC" = jm05 ]; then judge "$D/run/engine.log" "$V" "$N" "$D/shots"; else judge_pw02 "$D/run/engine.log" "$V" "$D/shots"; fi | tee "$D/VERDICT.txt"; grep -q "^\(PWPOLISH\|PW02\) PASS" "$D/VERDICT.txt"; }
lx_selftest() {
local D bad=0 p L o H; D=$(mktemp -d); L=$D/log; ck() { if [ "$2" = "$3" ]; then echo "$1: ok"; else echo "$1: WRONG (got '$2', want '$3')"; bad=1; fi; }
g2() { printf '%s\n' "NEWMIS PW02 start" "PWCAM bs1 BlackSwan t 24" "PWCAM g5a G5_1 t 63" "NMA t 420 own 3/3 foe 0/12 p1 OK" "NEWMIS PW02 won all t=441"; }
g2 > "$L"; judge_pw02 "$L" PASS x > /dev/null; ck "pw02 good log" $? 0
{ g2; echo "attempt to index a nil value"; } > "$L"; judge_pw02 "$L" "STOP x" x > /dev/null; ck "pw02 STOP on the way back after a win" $? 0
for p in 's/won all/lost/' '/PW02 start/d' '/PWCAM g5a/d' 's/NMA t 420/NMA t 60/' '2s/^/Lua error x\n/'; do g2 | sed "$p" > "$L"; judge_pw02 "$L" PASS x > /dev/null; ck "plant pw02 $p" $? 1; done
good > "$L"; judge "$L" PASS x "$D/s" | grep -q "$D/s"; ck "jm05 good log, own pictures folder" $? 0; good | sed 's/dead true/dead false/' > "$L"; judge "$L" PASS x > /dev/null; ck "plant jm05 Petya alive" $? 1
echo "MISSION start" > "$L"; ck "runner good" "$(runner "$L")" PASS; echo "STOP: guest fault" >> "$L"; case "$(runner "$L")" in STOP*) p=0;; *) p=1;; esac; ck "plant runner STOP" $p 0; echo x > "$L"; case "$(runner "$L")" in CRASH*) p=0;; *) p=1;; esac; ck "plant runner no mission" $p 0
# the remote script here with a fake home and a fake package
H=$D/home; mkdir -p "$H/pk" "$H/gd/scripts/a" "$H/st/overlay/scripts/A" "$H/st/overlay/scripts/missions/newmis" "$H/up/scripts/missions/newmis"; printf '#!/bin/bash\necho SELFTEST PASS\n' > "$H/pk/bsp.sh"; chmod +x "$H/pk/bsp.sh"
export PWPLX_HOST=$(hostname); rr() { HOME=$H bash "$HERE/pwpolish_lx_run.sh" "$@" 2>&1; }
command -v python3 > /dev/null 2>&1 && python3 -c 1 2> /dev/null || { mkdir -p "$H/bin"; printf '#!/bin/bash\nexec python "$@"\n' > "$H/bin/python3"; chmod +x "$H/bin/python3"; PATH=$H/bin:$PATH; }
echo same > "$H/gd/scripts/a/x.lua"; echo old > "$H/gd/scripts/a/y.lua"; o=$(printf '%s\t%s\n' "$(printf 'same\n' | md5sum | cut -c1-32)" scripts/A/X.lua "$(printf 'new\n' | md5sum | cut -c1-32)" scripts/A/Y.lua 00 scripts/A/z.lua | rr need PWPLX_T pw02 "" gd)
ck "need: same left out, different + missing listed" "$(echo "$o" | grep '^NEED ' | tr '\n' ' ' | tr -d '\r')" "NEED scripts/A/Y.lua NEED scripts/A/z.lua "
echo new > "$H/st/overlay/scripts/A/Y.lua"; echo z > "$H/st/overlay/scripts/A/z.lua"; echo "print(1)" > "$H/st/overlay/scripts/missions/newmis/pw_p02_chumonchin_chan.lua"; echo "$o" > "$D/need.txt"; echo "print(2)" > "$D/f.lua"
upload_tar "$H/st" pw02 "$D/need.txt" "$D/up.tar" "$D/f.lua" > /dev/null; ck "upload tar" "$(tar -tf "$D/up.tar" | tr '\n' ' ')" "scripts/a/y.lua scripts/a/z.lua scripts/missions/newmis/pw_p02_chumonchin_chan.lua "
o=$(rr prep PWPLX_T pw02 pk gd < "$D/up.tar"); case "$o" in *"PWPLX READY PWPLX_T"*) p=0;; *) p="$o";; esac; ck "prep" "$p" 0
o=$(rr prep PWPLX_T pw02 pk gd < "$D/up.tar"); case "$o" in *INFRA*exists*) p=0;; *) p="$o";; esac; ck "plant prep on an old run" "$p" 0
o=$(rr clean PWPLX_T pw02); ck "clean without a flight removes the run" "$([ -e "$H/bsp_kit/logs/runs/PWPLX_T" ] && echo there || echo gone)" gone
mkdir -p "$H/bsp_kit/logs/runs/PWPLX_U/save"; o=$(rr clean PWPLX_U pw02); ck "plant clean of a foreign folder" "$([ -d "$H/bsp_kit/logs/runs/PWPLX_U/save" ] && echo "$o" | grep -c refused)" 1
for p in "../PWPLX_U" "OTHER" "PWPLX_a/../b"; do o=$(rr clean "$p" pw02); ck "plant run name $p" "$(echo "$o" | grep -c INFRA)" 1; done
o=$(PWPLX_HOST=elsewhere rr clean PWPLX_U pw02); ck "plant other machine" "$(echo "$o" | grep -c "not pctest")" 1
printf '#!/bin/bash\necho FAIL manifest\n' > "$H/pk/bsp.sh"; o=$(rr prep PWPLX_V pw02 pk gd < "$D/up.tar"); ck "plant broken package" "$(echo "$o" | grep -c "INFRA package self-test")" 1
grep -v '^ *#' "$HERE/pwpolish_lx_run.sh" | grep -q 'xvfb-run -a -n 200' && ! grep -v '^ *#' "$HERE/pwpolish_lx_run.sh" "$HERE/PWPOLISH_LX.sh" | grep -v grep | grep -q 'DISPLAY=:\|:99 '; ck "Xvfb from 200, no display :99" $? 0
case "$D" in /tmp/tmp.*) rm -rf -- "$D";; *) echo "selftest folder left: $D";; esac; echo "PWPOLISH_LX selftest $([ $bad = 0 ] && echo PASS || echo FAIL)"; return $bad; }
if [ "$1" = --selftest ]; then lx_selftest; exit; fi
DRY=0; A=(); for a in "$@"; do [ "$a" = --dry ] && DRY=1 || A+=("$a"); done; PK=${A[0]:?package on pctest}; ST=${A[1]:?stage dir}; RUN=${A[2]:?run name}; SCENE=${A[3]:-both}; GD=${PWPLX_GAME:-bsp_ci/game_data_b2011}
case "$PK$GD" in *[!A-Za-z0-9_./-]*) echo "PWPLX INFRA package / game path"; exit 2;; esac; [ -f "$PC" ] || { echo "PWPLX INFRA no $PC (branch newmis3 / the train; PCTEST_PY=<file>)"; exit 2; }; [ -f "$ST/overlay_md5.tsv" ] || { echo "PWPLX INFRA no $ST/overlay_md5.tsv"; exit 2; }
case $SCENE in both) L="jm05 pw02";; jm05|pw02) L=$SCENE;; *) echo "PWPLX INFRA scene $SCENE"; exit 2;; esac
RC=0; for s in $L; do one $s; r=$?; [ $r -gt $RC ] && RC=$r; done; exit $RC
