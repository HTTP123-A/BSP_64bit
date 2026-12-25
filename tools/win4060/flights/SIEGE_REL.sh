#!/bin/bash
# ONLY="siege11 siege1 island" in the environment: only these battles (default all three).
# JUDGE_ONLY=1 in the environment: no flight, judge the files that are there.
# SIEGE_REL.sh PACKAGE_DIR [PLAY_S=370] [MACHINES="lg win4060"]  - fixed part of every release: skirmish battles with AI commanders, started through the menu as a player does.
#   Siege map 11 (Midway Islands, scene11), Siege map 1 (Dreadnought, scene1), Island Capture (first map). Each is a game start of its own, so one crash does not hide the others.
#   PASS needs: the game ended by itself with exit 0, no STOP / fault in guest64.log, the right scene was loaded and the mission clock reached 3/4 of PLAY_S (wall-time wait, slow machines tick slower).
#   One summary line: "SIEGE_REL PASS|FAIL package ...". Results: out/w4060/SREL_<what>. The three flights are spread over the machines given.
#   Why: B10.104b died 3 s after the start of Siege map 11 (coord.cpp called the exe address 00A371A0); no flight of a release had ever started an AI commander battle.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; PLAY=${2:-370}; MA=(${3:-lg win4060}); O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights
export BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000}
d="key:40;w:0.5;"; r="key:39;w:0.7;"
# 23.12 (B20.11b siege 3/3 FAIL, IJN_SeaTraining loaded): the Single Player list has 8 rows since the side campaign pages (Japanese, United States,
# Side Japan & Axis, Side Allies, Post-war, Training, Challenges, Skirmish): SKIRMISH is 7 Down from the top, 5 Down opened TRAINING
BEGIN="until:profile: screen open:300;w:2;key:13;until:signed in as:30;w:14;key:13;w:9;key:13;w:8;$d$d$d$d$d$d$d""w:0.5;key:13;w:7;"     # main menu, SINGLE PLAYER, SKIRMISH
START="move:-5000:-5000;w:0.3;move:300:300;w:0.3;move:-230:130;w:0.4;click:150;w:45;key:13;w:$PLAY;end"                            # click START, load, any key, battle
MAP11="key:39;w:1;key:13;w:3;key:38;w:1;$r$r$r$r$r$r$r$r$r""w:1;key:13;w:3;key:37;w:1;"
ONLY=${ONLY:-siege11 siege1 island}; export ONLY
fly() { # name machine steps
 case " $ONLY " in *" $1 "*) ;; *) return;; esac
 rm -rf "$G/out/w4060/SREL_${1:?}"; local lim=$((PLAY + 360)); W4060_MACHINE=$2 W4060_HR_ARGS="-Shots 999999999 -ShotClock 20 -D3d9Extra 'shot_every=1800'" bash $H/w4060_run.sh SREL_$1 "$PK" NONE 60 "$3" $lim > $O/r_srel_$1.txt 2>&1
 # no battle loaded and no fault: a key was lost in the menu (slow start, 21/12 on the LG). Fly once more; a real menu fault fails twice.
 # 23.12: another scene loaded (a menu row moved) is no lost key: flying again would fail the same way
 if [ -z "$4" ] && ! grep -aq "Loading scene " out/w4060/SREL_$1/engine.log && ! grep -aqE "STOP:|guest fault" out/w4060/SREL_$1/guest64.log; then fly "$1" "$2" "$3" again; fi; }
S11="$BEGIN${d}key:13;w:9;$MAP11$START"; S1="$BEGIN${d}key:13;w:9;$START"; IC="$BEGIN$d$d$d${d}key:13;w:9;$START"
if [ "$JUDGE_ONLY" = 1 ]; then :; elif [ ${#MA[@]} -gt 1 ]; then ( fly siege11 ${MA[0]} "$S11" ) & ( fly siege1 ${MA[1]} "$S1"; fly island ${MA[1]} "$IC" ) & wait
else fly siege11 ${MA[0]} "$S11"; fly siege1 ${MA[0]} "$S1"; fly island ${MA[0]} "$IC"; fi
python -B - "$PK" $PLAY <<'P'
import re,sys,os
play=int(sys.argv[2]); bad=0; out=[]
for n,scene in (('siege11','scene11.scn'),('siege1','scene1.scn'),('island',None)):
    if n not in os.environ['ONLY'].split(): continue
    d='out/w4060/SREL_'+n+'/'; t=lambda f: open(d+f,encoding='utf-8',errors='replace').read() if os.path.exists(d+f) else ''
    g,e,v=t('guest64.log'),t('engine.log'),t('VERDICT.txt').lstrip('\ufeff')
    why=[]; c=[float(x) for x in re.findall(r'mission clock ([\d.]+)',g)]; sc=re.findall(r'Loading scene \S*/multi/(\S+)',e); lua=len(re.findall(r'attempt to (?:index|call|perform|compare|concatenate)',e))
    if not v.startswith('PASS'): why.append('verdict: '+(v[:90].strip() or 'none'))
    s=re.search(r'.*(STOP:|guest fault).*',g)
    if s: why.append(s[0][:150])
    other=re.findall(r'Loading scene (\S+\.scn)',e)
    if not sc and other: why.append('the menu started %s instead of a skirmish battle: a menu row moved, the key steps are out of date'%other[-1].split('/')[-1])
    elif not sc: why.append('the menu never started the battle (keys lost or menu fault, see shots)')
    elif (scene and sc[-1].lower()!=scene): why.append('scene %s loaded'%sc[-1])
    if not c or max(c)<0.75*play: why.append('mission clock only %.0f s of %.0f'%(max(c) if c else 0,play))   # the battle waits PLAY s of WALL time; a slow hidden machine runs the clock slower (21/12: win4060 reached 347 of 370 s, no fault)
    bad+=bool(why); out.append('%s %s (%s, clock %.0f s, lua errors %d)%s'%(n,'FAIL' if why else 'ok',sc[-1] if sc else '-',max(c) if c else 0,lua,(': '+'; '.join(why)) if why else ''))
print('SIEGE_REL',('FAIL' if bad else 'PASS'),os.path.basename(sys.argv[1]),'|',' | '.join(out)); sys.exit(bool(bad))
P
}
main "$@"
