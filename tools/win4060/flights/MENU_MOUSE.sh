#!/bin/bash
# JUDGE_ONLY=1 in the environment: no flight, judge the files that are there.
# MENU_MOUSE.sh PACKAGE_DIR [MACHINE=lg]  (env MENU_STEPS: other step list; MENU_POLL / MENU_LIMIT: seconds, for long lists)
#  - fixed part of every release: the menus with the mouse, as a player uses them.
#   List rows, SELECT / START / BACK / CHANGE SETTINGS / CANCEL, double click, OPTIONS pages, QUIT box, pause menu, quit mission yes / no; START in Duel, Island Capture and Siege must start a battle.
#   Steps and expected pages: tools/win4060/flights/menu_steps.txt; references: tools/win4060/flights/menu_ref; pictures after each step: out/w4060/MENU_MOUSE_look. One summary line "MENU_MOUSE PASS|FAIL package ...".
#   Why: B10.105b reached the install gate with no bottom button reacting to the mouse; no flight of a release had ever clicked one.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-lg}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights; L=$O/r_menu_mouse.txt; P=$O/r_menu_pages.txt
[ "$M" = win4060 ] && export W4060_SPEED=${W4060_SPEED:-4}   # 21/12: battles on win4060 at 4x (Duel 10 min: same verdict and sinks as 1x; frames over the 50 ms cut do not block, owner 21/12); W4060_SPEED=1 for frame-time runs
[ -n "$BSP_TESTDLL" ] || [ "$JUDGE_ONLY" = 1 ] || bash $H/build_testdll.sh --if-old >/dev/null 2>&1 || { echo "MENU_MOUSE FAIL $(basename "$PK") | build of the test dll failed"; return 1; }   # its gui=1 = the mouse steps at:
export W4060_MACHINE=$M BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000}
# 24.12 (B20.11b): the 50 steps took 922 s; the poll ended at 900 s between the move and the click of the last BACK (50_skirmish_back FAIL,
# "end: stop event" right after "move" in hidden_run.txt). Poll 1500 s / limit 1800 s: the run ends at "done" anyway, the limits only cap a hang.
if [ "$JUDGE_ONLY" != 1 ]; then
rm -rf "$G/out/w4060/MENU_MOUSE" "$G/out/w4060/MENU_MOUSE_look"; : > $L; : > $P
W4060_HR_ARGS="-Shots 999999999 -ShotClock 20 -D3d9Extra 'shot_every=60'" bash $H/w4060_run.sh MENU_MOUSE "$PK" NONE 60 "until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:6;key:13;w:5;poll:${MENU_POLL:-1500};end" ${MENU_LIMIT:-1800} > $L 2>&1 & F=$!
until grep -q "flight MENU_MOUSE" $L; do kill -0 $F 2>/dev/null || break; sleep 3; done
sleep 58; kill -0 $F 2>/dev/null && python -B $FD/menu_mouse.py $M MENU_MOUSE > $P 2>&1; wait $F
fi
python -B - "$PK" <<'Q'
import os,sys,re
t=lambda f: open(f,encoding='utf-8',errors='replace').read().lstrip('\ufeff') if os.path.exists(f) else ''
v,g,e,p=[t('out/w4060/MENU_MOUSE/'+f) for f in('VERDICT.txt','guest64.log','engine.log')]+[t('out/package_test/r_menu_pages.txt')]
why=[]; l=[x for x in p.splitlines() if x.startswith('PAGES')]
if not l: why.append('the steps did not run to the end: '+(p.strip().splitlines() or ['nothing'])[-1][:150])
elif not l[0].startswith('PAGES PASS'): why.append(l[0][11:])
if not v.startswith('PASS'): why.append('verdict: '+(v[:120].strip() or 'none'))
s=re.search(r'.*(STOP:|guest fault).*',g)
if s: why.append(s[0][:150])
n=len(re.findall(r'Loading scene \S*/multi/',e))
sf=os.environ.get('MENU_STEPS') or 'tools/win4060/flights/menu_steps.txt'   # battles expected = rows that press START in the step list flown
k=sum(1 for x in t(sf).splitlines() if x.strip() and x[0]!='#' and x.split('|')[2].strip()=='START')
if n<k: why.append('%d battles started instead of %d'%(n,k))
nt=[x.split('| note: ',1)[1] for x in l[:1] if '| note: ' in x]
print('MENU_MOUSE','FAIL' if why else 'PASS',os.path.basename(sys.argv[1]),'| %d battles started by START |'%n,'; '.join(why),('| note: '+nt[0]) if nt else ''); sys.exit(bool(why))
Q
}
main "$@"
