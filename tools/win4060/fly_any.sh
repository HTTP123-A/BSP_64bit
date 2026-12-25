# fly_any.sh [--on win4060|win4060_2|main|lg] NAME PACKAGE_DIR [MISSION] [PLAY_S] [STEPS] [LIMIT_S]   - the same arguments as w4060_run.sh; takes the machine that is free first.
#   Order of looking: win4060, main (23.12: the main PC, hidden desktop, only while main_gate.py says go), then lg. A machine counts as free when its lock is free and nobody waits in its queue (out/<machine>_waiters); then the flight starts there
#   (w4060_run.sh with W4060_MACHINE=<machine>, its own lock, so two agents can never fly on the same machine). Nothing free: look again with backoff (10 s up to 2 min) for FLY_ANY_WAIT s (default 3600), then exit 3.
#   Result: out/w4060/NAME as with w4060_run.sh; the verdict line has the machine's name:  PASS [lg] NAME : ...   Exit codes as w4060_run.sh.
#   --probe "x,y@clock" (repeatable): pixel probe, see w4060_run.sh W4060_PROBE.
#   --on win4060|lg: only that machine (flights that compare frame times or pictures pixel by pixel: keep them all on ONE machine, the Arc and the other GPU differ).
#   win4060 is flown STRICTLY hidden (the owner works there); the LG too today (same driver), battery / RAM guard on the LG (machines/lg.env M_GUARD=1).
set -o pipefail; HERE=$(cd "$(dirname "$0")" && pwd); G=${G:-C:/BSP/g2d_wt}
main() {   # the whole script is one function, called on the last line: bash reads it completely before it runs, so a file saved while a flight runs cannot break it
ON=""; while :; do case "$1" in --on) ON=$2; shift 2;; --probe) W4060_PROBE="${W4060_PROBE:+$W4060_PROBE|}$2"; export W4060_PROBE; shift 2;; *) break;; esac; done
NAME=${1:?name}; PK=${2:?package dir}; shift 2
. "$HERE/machine.sh"; kit_reexec "$0" ${ON:+--on "$ON"} "$NAME" "$PK" "$@"   # lockfix 24.12: flights only from the kit (TRAIN.md rule 15)
if [ -n "$ON" ]; then W4060_MACHINE=$ON exec bash $HERE/w4060_run.sh "$NAME" "$PK" "$@"; fi
T0=$(date +%s); WAIT=${FLY_ANY_WAIT:-3600}
NP=0   # 22/12 (sshd flood): the look every 10 s became a look with backoff 10 s -> 120 s (+-20 % jitter); each look is 1 ssh per machine
while :; do
  for m in win4060 win4060_2 main lg; do   # slots 24.12: win4060_2 = the second slot of win4060 (two flights at once there)
    python -B "$HERE/main_gate.py" $m >/dev/null 2>&1 || continue   # 23.12 main: owner playing / product build = not this machine now
    st=$(W4060_MACHINE=$m python -B "$HERE/win4060_lock.py" status 2>/dev/null | head -1)
    case "$st" in FREE*) ;; *) continue;; esac
    wd=$(W4060_MACHINE=$m python -B -c "import sys;sys.path.insert(0,'$HERE');import win4060_lock as w,os;print(len([f for f in os.listdir(w.L.WAITERS) if f.endswith('.txt')]) if os.path.isdir(w.L.WAITERS) else 0)" 2>/dev/null)
    [ "${wd:-0}" = 0 ] || continue
    W4060_MACHINE=$m W4060_LOCK_WAIT=30 bash $HERE/w4060_run.sh "$NAME" "$PK" "$@"; rc=$?; [ $rc = 3 ] && continue; exit $rc
  done
  [ $(( $(date +%s) - T0 )) -gt $WAIT ] && { echo "fly_any: no machine free after $WAIT s"; exit 3; }; sleep $(python -B -c "import sys;sys.path.insert(0,'$HERE/../lenovo');import sshguard;print(round(sshguard.backoff($NP)))" 2>/dev/null || echo 30); NP=$((NP+1))
done
}
main "$@"
