# fly_queue.sh - a queue of flights and a runner, so that no machine waits for an agent to wake up (20/12).
#   add:    bash fly_queue.sh add OWNER NAME PKGDIR [MISSION] [PLAY_S] [STEPS] [--on win4060|main|lg]      one line in out/w4060_queue/<machine|any>.tsv:  time owner name package mission play steps
#   run:    bash fly_queue.sh run [--once]     the runner (start ONE, e.g. in the background): every 30 s each machine that has a queued flight and a free lock (22/12: one status call, only when something is queued) takes the next flight of its own file, else of any.tsv, and flies it
#                                              (w4060_run.sh, W4060_MACHINE=<machine>, own lock, so the machine is never used twice); results out/w4060/NAME, one line per flight in out/w4060_queue/done.tsv
#   list:   bash fly_queue.sh list
#   win4060 stays hidden as always (w4060_run.sh); main (23.12) = the main PC on a hidden desktop, only while main_gate.py says go; the LG refuses on battery (hidden_run.ps1 -Guard). Lines are taken with mkdir-locking, so two runners cannot take the same flight.
#   Steps with ';' are written with ';' inside the field (no tabs); the runner passes them quoted.
main() {
  HERE=$(cd "$(dirname "$0")" && pwd); G=${G:-C:/BSP/g2d_wt}; Q=$G/out/w4060_queue; mkdir -p "$Q"; . "$HERE/machine.sh"; kit_reexec "$0" "$@"   # lockfix 24.12: kit only
  case "$1" in
  add) shift; OWN=${1:?owner}; NAME=${2:?name}; PK=${3:?package}; shift 3; ON=any; ARGS=(); while [ $# -gt 0 ]; do if [ "$1" = --on ]; then ON=$2; shift 2; else ARGS+=("$1"); shift; fi; done
       printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$(date +%F_%T)" "$OWN" "$NAME" "$PK" "${ARGS[0]:-IJN12}" "${ARGS[1]:-60}" "${ARGS[2]:-}" >> "$Q/$ON.tsv"; echo "queued $NAME on $ON";;
  list) for f in "$Q"/*.tsv; do [ -f "$f" ] && { echo "== $(basename "$f" .tsv)"; cut -f1-3,5,6 "$f"; }; done;;
  run) ONCE=0; [ "$2" = --once ] && ONCE=1
       IDLE=0
       while :; do
         if ls "$Q"/*.tsv >/dev/null 2>&1 && cat "$Q"/win4060.tsv "$Q"/main.tsv "$Q"/lg.tsv "$Q"/any.tsv 2>/dev/null | grep -q .; then IDLE=0; else IDLE=$((IDLE+1)); [ $IDLE -gt ${FLY_QUEUE_IDLE:-60} ] && { echo "queue empty for $((IDLE*30)) s: runner ends"; wait; return; }; fi
         for m in win4060 main lg; do
           cat "$Q/$m.tsv" "$Q/any.tsv" 2>/dev/null | grep -q . || continue     # 22/12 (sshd flood): nothing queued for this machine = no ssh at all
           python -B "$HERE/main_gate.py" $m >/dev/null 2>&1 || continue       # 23.12 main PC: owner playing / product build = leave its flights queued
           [ -f "$Q/busy_$m" ] && [ -n "$(find "$Q/busy_$m" -mmin -60 2>/dev/null)" ] && continue
           st=$(W4060_MACHINE=$m python -B "$HERE/win4060_lock.py" status 2>/dev/null | head -1); case "$st" in FREE*) ;; *) continue;; esac
           [ -f "$Q/busy_$m" ] && [ -n "$(find "$Q/busy_$m" -mmin -60 2>/dev/null)" ] && continue
           line=""; for src in $m any; do f=$Q/$src.tsv; [ -s "$f" ] || continue
             mkdir "$Q/take.lock" 2>/dev/null || continue; line=$(head -1 "$f"); sed -i '1d' "$f"; rmdir "$Q/take.lock"; [ -n "$line" ] && break; done
           [ -n "$line" ] || continue
           IFS=$'\t' read -r T OWN NAME PK MS PL ST <<< "$line"; touch "$Q/busy_$m"
           ( W4060_MACHINE=$m W4060_LOCK_WAIT=600 bash "$HERE/w4060_run.sh" "$NAME" "$PK" "$MS" "$PL" "$ST" > "$Q/$NAME.out" 2>&1; rc=$?; rm -f "$Q/busy_$m"
             printf '%s\t%s\t%s\t%s\trc=%s\t%s\n' "$(date +%F_%T)" "$m" "$OWN" "$NAME" "$rc" "$(tail -1 "$Q/$NAME.out" | cut -c1-200)" >> "$Q/done.tsv" ) &
         done
         [ $ONCE = 1 ] && { wait; return; }; sleep 30
       done;;
  *) sed -n 1,9p "$HERE/fly_queue.sh";;
  esac
}
main "$@"
