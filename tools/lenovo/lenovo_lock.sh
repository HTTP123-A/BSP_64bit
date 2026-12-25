# lenovo_lock.sh - source this, then: lenovo_hold "<lane>:<what>" [wait_seconds]   (17/12 lane B; tool: lenovo_lock.py)
# Takes the ONE Lenovo lock for the rest of the script (released on exit); inside a holder (LENOVO_LOCK_TOKEN set) it only refreshes.
# Busy after the wait -> the script exits 3. tour.py takes the lock itself, so a script that runs several tours should hold it around all of them.
# lockfix 24.12: the lock tool of the KIT (TRAIN.md rule 15; other copies are refused); the holder is this script's Windows pid; lease LENOVO_LEASE s
# (default 7200: a tour holds the Lenovo for several flights). A script that holds it calls lenovo_beat after each flight (progress), else it shows STUCK.
LENOVO_LOCK_PY=${LENOVO_LOCK_PY:-${BSP_KIT:-D:/BSP_work/kit}/tools/lenovo/lenovo_lock.py}
lenovo_hold() {
  local tok; tok=$(python -B "$LENOVO_LOCK_PY" acquire "$1" --wait "${2:-3600}" --lease "${LENOVO_LEASE:-7200}" --holder "$(cat /proc/$$/winpid 2>/dev/null || echo $$)" --cmd "$0") || { echo "lenovo_lock: Lenovo busy, $1 not started" >&2; exit 3; }
  if [ "$tok" != "$LENOVO_LOCK_TOKEN" ]; then export LENOVO_LOCK_TOKEN=$tok; trap "python -B '$LENOVO_LOCK_PY' release $tok >/dev/null" EXIT; fi
}
lenovo_beat() { [ -n "$LENOVO_LOCK_TOKEN" ] && python -B "$LENOVO_LOCK_PY" refresh "$LENOVO_LOCK_TOKEN" >/dev/null; }
# lenovo_yield: at a stage boundary of a long holder: if another caller waits, release, give it 60 s to take the lock, then wait for it again.
lenovo_yield() {
  [ -n "$LENOVO_LOCK_TOKEN" ] || return 0
  python -B "$LENOVO_LOCK_PY" waiters "$LENOVO_LOCK_TOKEN" > /tmp/lenovo_waiters.$$ 2>/dev/null || return 0
  local who; who=$(head -1 /tmp/lenovo_waiters.$$ | cut -d' ' -f1)
  case " $LENOVO_YIELDED " in *" $who "*) return 0;; esac      # one turn per waiting owner per holder (a waiter that loops does not starve the gate)
  LENOVO_YIELDED="$LENOVO_YIELDED $who"; export LENOVO_YIELDED
  echo "lenovo_lock: giving way to: $(head -1 /tmp/lenovo_waiters.$$)" >&2
  python -B "$LENOVO_LOCK_PY" release "$LENOVO_LOCK_TOKEN" >/dev/null; unset LENOVO_LOCK_TOKEN; sleep 60
  lenovo_hold "${1:-laneB:after-yield}" "${2:-7200}"
}
