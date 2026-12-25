#!/bin/bash
# UNITSEL.sh PACKAGE_DIR RUN MACHINE STEPS_FILE [PLAY_POLL_S]  - hidden menu flight to the pre-mission unit screen (branch unitsel, 23.12).
#   Drives the menus with keys / mouse (menu_mouse.py, the step list STEPS_FILE), one picture after every step: <this tree>/out/w4060/<RUN>_look/NN_<step>.png.
#   MACHINE: lg | win4060 | lenovo only (never the main PC: the owner's rule for this work). Hidden as every w4060_run.sh flight.
#   A step list may start a mission (rows named fight_*: their seconds run at the game clock W4060_SPEED) and stay in it: PLAY_POLL_S = how long
#   the runner keeps polling for steps (default 900).
#   One summary line "UNITSEL PASS|FAIL <RUN> ...": PASS = every step ran, every page check held, the runner's verdict PASS, no STOP / guest fault in guest64.log.
main() {
G=${G:-C:/BSP/g2d_wt}; export G; SELF=$(cd "$(dirname "$0")" && pwd); H=$(cd "$SELF/.." && pwd)
PK=${1:?package dir}; RUN=${2:?run name}; M=${3:?machine lg/win4060/lenovo}; SF=${4:?steps file}; POLL=${5:-900}
case "$M" in lg|win4060|lenovo) ;; *) echo "UNITSEL FAIL $RUN refused: machine $M (only lg, win4060, lenovo)"; exit 2;; esac
O=$G/out/w4060; mkdir -p "$O"; L=$O/${RUN}_runner.txt; P=$O/${RUN}_pages.txt
[ -n "$BSP_TESTDLL" ] || BSP_TESTDLL=$(bash "$H/build_testdll.sh" --if-old 2>/dev/null | tail -1); [ -f "$BSP_TESTDLL" ] || { echo "UNITSEL FAIL $RUN build of the test dll failed"; exit 2; }   # its gui=1 = the mouse steps at:
export W4060_MACHINE=$M BSP_TESTDLL W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10800} MENU_STEPS=$SF
export TMPDIR=${TMPDIR:-D:/BSP_work/tmp} TMP=${TMP:-D:/BSP_work/tmp}
rm -rf "$O/${RUN:?}" "$SELF/../../../out/w4060/${RUN}_look"; : > "$L"; : > "$P"
W4060_HR_ARGS="-Shots 999999999 -ShotClock 20 -D3d9Extra 'shot_every=30'" bash "$H/w4060_run.sh" "$RUN" "$PK" NONE 60 "until:profile: screen open:180;w:2;key:13;until:signed in as:30;w:6;key:13;w:5;poll:$POLL;end" $((POLL + 300)) > "$L" 2>&1 & F=$!
until grep -q "flight $RUN" "$L"; do kill -0 $F 2>/dev/null || break; sleep 3; done
sleep 58; kill -0 $F 2>/dev/null && python -B "$SELF/menu_mouse.py" "$M" "$RUN" > "$P" 2>&1; wait $F
python -B - "$RUN" "$O" "$(cd "$SELF/../../.." && pwd)/out/w4060" <<'Q'
import os, re, sys
run, o, lk = sys.argv[1:4]
t = lambda f: open(f, encoding='utf-8', errors='replace').read().lstrip('\ufeff') if os.path.exists(f) else ''
v, g = t(o + '/' + run + '/VERDICT.txt'), t(o + '/' + run + '/guest64.log'); p = t(o + '/' + run + '_pages.txt')
why = []; l = [x for x in p.splitlines() if x.startswith('PAGES')]
if not l: why.append('the steps did not run to the end: ' + (p.strip().splitlines() or ['nothing'])[-1][:150])
elif not l[0].startswith('PAGES PASS'): why.append(l[0][11:])
if not v.startswith('PASS'): why.append('verdict: ' + (v[:120].strip() or 'none'))
s = re.search(r'.*(STOP:|guest fault).*', g)
if s: why.append(s[0][:150])
n = len(os.listdir(lk + '/' + run + '_look')) if os.path.isdir(lk + '/' + run + '_look') else 0
print('UNITSEL', 'FAIL' if why else 'PASS', run, '| %d pictures |' % n, '; '.join(why)); sys.exit(bool(why))
Q
}
main "$@"
