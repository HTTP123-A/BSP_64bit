# play_guard.sh - sourced by every runner that starts work on big (". play_guard.sh || exit 75"): returns 1 (after printing why) while the
# owner plays the game on big's desktop. 23.12: big is the owner's desktop machine; tools/build/playing_linux.py (deployed to ~/bsp_ci/playguard)
# answers exit 1 only when nobody plays; 0 (plays), 2 (cannot tell), no answer = do not start.
#   on Windows (git bash): asks big over ssh (T= of $MOD/tools/autotest/ub.sh, as the runners name big)
#   on a Linux host: asks the local guard when ~/bsp_ci/playguard exists (big); a host without it (pctest, a40) has no desktop player: go
# PLAY_GUARD_WAIT=MINUTES: wait (one look a minute) up to that long instead of refusing at once. The guard also makes sure big's watcher runs
# (playwatch_linux.py: stops our hidden jobs while the owner plays).
pg_ask() {
  if [ "$(uname -s)" = Linux ]; then
    [ -d "$HOME/bsp_ci/playguard" ] || return 1
    PG_OUT=$(python3 -B "$HOME/bsp_ci/playguard/playing_linux.py" --quiet --ensure-watcher 2>&1); return $?
  fi
  local m="${MOD:-/c/BSP/Battlestation Pacifics/MOD}" t
  t="$(grep -o '^T=[^;]*' "$m/tools/autotest/ub.sh" 2>/dev/null | cut -d= -f2)"
  [ -n "$t" ] || { PG_OUT="no address of big (T= in $m/tools/autotest/ub.sh)"; return 2; }
  PG_OUT=$(ssh -o BatchMode=yes -o ConnectTimeout=15 "$t" "python3 -B ~/bsp_ci/playguard/playing_linux.py --quiet --ensure-watcher" 2>&1 < /dev/null); return $?
}
pg_free() {
  local waited=0 rc
  while :; do
    pg_ask; rc=$?
    [ $rc = 1 ] && return 0
    if [ "$(uname -s)" = Linux ] && [ ! -d "$HOME/bsp_ci/playguard" ]; then return 0; fi
    if [ "${PLAY_GUARD_WAIT:-0}" -gt "$waited" ] 2>/dev/null; then
      echo "PLAY GUARD: the owner plays on big (exit $rc), waiting a minute ($waited of ${PLAY_GUARD_WAIT} min): $(echo "$PG_OUT" | tail -1)" >&2
      sleep 60; waited=$((waited + 1)); continue
    fi
    echo "PLAY GUARD REFUSED $(basename "$0"): the owner plays on big's desktop (guard exit $rc; 0 = plays, else no clean answer). Nothing was started on big."
    echo "$PG_OUT" | tail -3
    return 1
  done
}
pg_free
