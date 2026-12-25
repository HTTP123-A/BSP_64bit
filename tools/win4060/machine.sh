# machine.sh - sourced by w4060_run.sh, w4060_sync.sh, fly_any.sh, savetrip: ONE code path for every test machine (win4060 default, lg).
#   mload [NAME]   reads machines/NAME.env (NAME or $W4060_MACHINE or win4060); sets M_NAME M_ROOT (windows) M_RF (same, forward slashes) JUMP ALIAS / TARGET
#   Wr 'powershell text'      runs it on the machine (stdout, CLIXML noise removed)
#   PUT local remote_fwd_path | GET remote_fwd_path local      copies one file (through the jump host when M_MODE=jump)
#   M_MODE=local (23.12, machines/main.env): the machine is this PC: Wr runs PowerShell here (no window), PUT/GET are cp; no ssh, no rate limit.
#     System32 first in PATH: 'tar' in the PowerShell text is Windows tar as on the other machines (Git's GNU tar reads 'D:\x.tar' as host D)
HERE=${HERE:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)}; G=${G:-C:/BSP/g2d_wt}
mload() {
  M_ARG=${1:-${W4060_MACHINE:-win4060}}; local f=${W4060_MACHINES_DIR:-$HERE/machines}/$M_ARG.env; [ -f "$f" ] || { echo "no machine $M_ARG" >&2; return 2; }
  unset M_GATE M_HR M_SHARE M_RATE M_SLOT M_LOCK_ROOT; . "$f"; M_RF=${M_ROOT//\\//}; M_WAIT=$G/out/$M_WAITERS; export W4060_MACHINE=$M_NAME
  # slots 24.12: M_SHARE = where the staged packages (pkg_*), overlays and game data live (default the root itself; win4060_2 shares win4060's)
  M_SHARE=${M_SHARE:-$M_ROOT}
  # W4060_PLANT_ROOT=DIR (plant): fly in DIR but keep this machine's own lock, as a slot file copied without changing M_ROOT would; rootclash must refuse it
  if [ -n "${W4060_PLANT_ROOT:-}" ]; then M_LOCK_ROOT=${M_LOCK_ROOT:-$M_ROOT}; M_ROOT=$W4060_PLANT_ROOT; M_RF=${M_ROOT//\\//}; fi
  rootclash "$f" || return 2
  [ "$M_MODE" = local ] && return 0   # 23.12 main PC: this PC itself, no ssh (Wr = local PowerShell, PUT/GET = copy)
  local c=$G/out/$M_SSHFILE; [ -f "$c" ] || c=$HERE/../../out/$M_SSHFILE; [ -f "$c" ] || { echo "no $M_SSHFILE (user@host, not in git)" >&2; return 2; }
  if [ "$M_MODE" = jump ]; then read JUMP ALIAS < "$c"; else read TARGET < "$c"; fi
  M_WAIT=$G/out/$M_WAITERS; export W4060_MACHINE=$M_NAME
}
# slots 24.12: two machine files of one PC (same transport) with the same root but different locks would let two flights share a root (runs, dll, driver,
# result tars): refused here before anything starts. (Same root + same lock = one slot under two names: they take turns.) hidden_run.ps1 also refuses a second flight in a root.
_envv() { sed -n "s/^$2=['\"]\{0,1\}\([^'\" #]*\).*/\1/p" "$1" | head -1; }
rootclash() { local f o r l me=${M_LOCK_ROOT:-$M_ROOT}
  for o in "${W4060_MACHINES_DIR:-$HERE/machines}"/*.env; do [ "$o" -ef "$1" ] && continue
    [ "$(_envv "$o" M_MODE)" = "$M_MODE" ] && [ "$(_envv "$o" M_SSHFILE)" = "${M_SSHFILE:-}" ] || continue
    r=$(_envv "$o" M_ROOT); l=$(_envv "$o" M_LOCK_ROOT); l=${l:-$r}
    if [ "${r,,}" = "${M_ROOT,,}" ] && [ "${l,,}" != "${me,,}" ]; then echo "REFUSED: $M_NAME flies in $M_ROOT, which is also the root of $(basename "$o" .env) with another lock ($l, ours $me): two flights would share one root" >&2; return 2; fi
  done; return 0; }
# review4: a slot (win4060_2, M_SHARE) flies on the game data of ANOTHER machine file's root, under a lock of its own. Who moves those files (w4060_sync.sh)
# holds the locks of all such slots too: share_locks OWNER (3 = one stays busy for W4060_LOCK_WAIT s), free_share_locks. Test: test_lock_rules.py
_SHL=""
share_locks() { local o n t
  for o in "${W4060_MACHINES_DIR:-$HERE/machines}"/*.env; do n=$(basename "$o" .env); t=$(_envv "$o" M_SHARE)
    [ "$n" != "$M_NAME" ] && [ "${t,,}" = "${M_ROOT,,}" ] || continue
    t=$(W4060_LOCK_TOKEN= LENOVO_LOCK_TOKEN= W4060_MACHINE=$n python -B "$HERE/win4060_lock.py" acquire "$1" --wait "${W4060_LOCK_WAIT:-3600}" --lease 7200 --holder "$(cat /proc/$$/winpid 2>/dev/null || echo $$)" --cmd "$1") || { echo "$n flies on the game data of $M_NAME and its lock is busy" >&2; free_share_locks; return 3; }
    _SHL="$_SHL $n:${t%$'\r'}"; done; return 0; }
free_share_locks() { local x; for x in $_SHL; do W4060_MACHINE=${x%%:*} python -B "$HERE/win4060_lock.py" release "${x#*:}" >/dev/null 2>&1; done; _SHL=""; }
_SSHO="-o BatchMode=yes -o ConnectTimeout=15 -o ServerAliveInterval=20 -o ServerAliveCountMax=3"
# lockfix 24.12 (LG held 1 h 25 min: 'scp r_TRN_3.tar' hung with no limit, was tried again and hung again): EVERY ssh / scp has a HARD time limit
# (coreutils timeout, the process is killed 15 s after TERM). Wr: WR_T s (default 300; the flight call and the unpacking set their own), PUT / GET:
# CP_T s per try (default 1800), at most 3 tries. A limit that runs out = the call failed (exit 124): the caller says INFRA. SSH_BIN / SCP_BIN: plants.
SSH_BIN=${W4060_SSH_BIN:-ssh}; SCP_BIN=${W4060_SCP_BIN:-scp}
_T() { local t=$1; shift; /usr/bin/timeout -k 15 "$t" "$@"; }   # /usr/bin: System32 (first in PATH for local mode) has its own timeout.exe
# 22/12 (sshd flood on the Lenovo: ~2000 connections in 12 h from our own tools): EVERY ssh/scp below first takes a slot from the shared rate limit
# (tools/lenovo/sshguard.py: <= 30 connections a minute per machine for all processes on this PC, counted in out/ssh_rate/NAME.log). Copies are tried at most 3 times
# (5 s, 15 s apart), then they fail (the caller says INFRA). Several remote commands go into ONE Wr call (join them with ';'). No ControlMaster: it does not work with Windows ssh.
SSHG=${SSHG:-$HERE/../lenovo/sshguard.py}
_rl() { python -B "$SSHG" take "${M_RATE:-${M_NAME:-win4060}}" "$1" 2>/dev/null; }   # M_RATE (slots 24.12): the slots of one PC share its sshd's budget
_retry() { local n=0 d; while :; do "$@" && return 0; n=$((n+1)); [ $n -ge 3 ] && return 1; d=$((n*n*5)); echo "ssh copy failed ($n of 3), again in $d s" >&2; sleep $d; done; }
Wr() { local e; e=$(printf '%s' "$1" | iconv -f utf-8 -t utf-16le | base64 -w0)
  if [ "$M_MODE" = local ]; then PATH="/c/Windows/System32:$PATH" _T "${WR_T:-300}" powershell -NoProfile -NonInteractive -EncodedCommand $e 2>&1 < /dev/null | sed '/^#< CLIXML\r\{0,1\}$/d; s/#< CLIXML//g' | grep -av '^<Objs'; return; fi; _rl wr
  if [ "$M_MODE" = jump ]; then _T "${WR_T:-300}" $SSH_BIN $_SSHO $JUMP "ssh -o BatchMode=yes -o ServerAliveInterval=20 $ALIAS \"powershell -NoProfile -EncodedCommand $e\"" 2>&1; else _T "${WR_T:-300}" $SSH_BIN $_SSHO $TARGET "powershell -NoProfile -EncodedCommand $e" 2>&1; fi \
  | sed '/^#< CLIXML\r\{0,1\}$/d; s/#< CLIXML//g' | grep -av '^<Objs\|post-quantum\|store now, decrypt\|may need to be upgraded\|openssh.com/pq'; }   # 22.12: through the jump host the CLIXML marker can land at the END of an answer line (B20.51 menu_mouse: '<md5>#< CLIXML' never equalled the main PC's md5)
# jump mode: flat names in the jump host's home (no mkdir call): scp to the jump, ONE ssh there that copies on and removes
# kitv 24.12 (ng2_lookrender: its Off flight got the pictures and verdict of SLT_OFF1): the relay name was w4060_x_<local basename> = w4060_x_r.tar for
# EVERY result (w4060_x_p.tar for every package), so two copies at the same time through the jump host took each other's file. Now each copy has its
# own name on every hop: machine, time in ns, this shell, random (_relay_name); the receiver also checks the run's id and hash (w4060_run.sh step 5).
# W4060_PLANT_RELAY_FLAT=1 (plant machines only, test_lockfix.py relay): the OLD flat name (basename of the local file: r.tar for every result)
_relay_name() { case "${W4060_PLANT_RELAY_FLAT:-}:${M_NAME:-}" in 1:plant*) basename "$2"; return;; esac; echo "${M_NAME:-m}_$(date +%s%N)_${BASHPID}_${RANDOM}${RANDOM}_$(basename "$1")"; }
_put1() { local b; b=$(_relay_name "$1" "$1")
  if [ "$M_MODE" = jump ]; then _rl put; _T "${CP_T:-1800}" $SCP_BIN -q $_SSHO "$1" $JUMP:w4060_x_$b && { _rl put; _T "${CP_T:-1800}" $SSH_BIN $_SSHO $JUMP "timeout ${CP_T:-1800} scp -q -o BatchMode=yes w4060_x_$b $ALIAS:$2; r=\$?; rm -f w4060_x_$b; exit \$r"; }
  else _rl put; _T "${CP_T:-1800}" $SCP_BIN -q $_SSHO "$1" "$TARGET:$2" 2>/dev/null; fi; }
_get1() { local b; b=$(_relay_name "$1" "$2")
  if [ "$M_MODE" = jump ]; then _rl get; _T "${CP_T:-1800}" $SSH_BIN $_SSHO $JUMP "timeout ${CP_T:-1800} scp -q -o BatchMode=yes $ALIAS:$1 w4060_x_$b" && { _rl get; _T "${CP_T:-1800}" $SCP_BIN -q $_SSHO $JUMP:w4060_x_$b "$2"; r=$?; _rl get; _T 60 $SSH_BIN $_SSHO $JUMP "rm -f w4060_x_$b"; return $r; }
  else _rl get; _T "${CP_T:-1800}" $SCP_BIN -q $_SSHO "$TARGET:$1" "$2" 2>/dev/null; fi; }
PUT() { [ "$M_MODE" = local ] && { cp -f "$1" "$2"; return; }; _retry _put1 "$@"; }
GET() { [ "$M_MODE" = local ] && { cp -f "$1" "$2"; return; }; _retry _get1 "$@"; }
# lockfix 24.12 ONE KIT (TRAIN.md rule 15): kit_reexec "$0" "$@" at the top of a runner. Started from any other copy (a worktree's tools/win4060), it runs
# the kit's copy of the same script instead (exec), with BSP_TESTDLL_TREE = the caller's tree (its test dll is still built from the caller's source).
# No kit copy of that script -> REFUSED. BSP_KIT = the kit (default D:/BSP_work/kit); plants point it at a test tree.
kit_reexec() { local me=$1; shift; local kit=${BSP_KIT:-D:/BSP_work/kit} here kt rel tgt; here=$(cd "$(dirname "$me")" && (pwd -W 2>/dev/null || pwd))
  kt=$(cd "$kit/tools/win4060" 2>/dev/null && (pwd -W 2>/dev/null || pwd)) || { echo "REFUSED: no kit at $kit (TRAIN.md rule 15: flights run only from the kit)" >&2; exit 2; }
  [ "${here,,}" = "${kt,,}" ] && return 0
  # kitv 24.12: a VERSION of the kit (<kit>/v/<commit>, started by the kit's entry stub) is the kit: never re-exec it
  local kr; kr=$(cd "$kit" && (pwd -W 2>/dev/null || pwd)); case "${here,,}" in "${kr,,}"/v/*) return 0;; esac
  case "${here,,}" in "${kt,,}"/*) return 0;; esac
  rel=${here#*/tools/win4060}; [ "$rel" = "$here" ] && rel=""; tgt="$kt$rel/$(basename "$me")"
  [ -f "$tgt" ] || { echo "REFUSED: $me is not the kit's copy and the kit has no $tgt (TRAIN.md rule 15)" >&2; exit 2; }
  [ -z "${BSP_KIT_REEXEC:-}" ] || { echo "REFUSED: kit re-exec loop ($me)" >&2; exit 2; }
  echo "kit: $me is a worktree copy: running the kit's $tgt" >&2
  export BSP_TESTDLL_TREE=${BSP_TESTDLL_TREE:-$(cd "$here/../.." && pwd)} BSP_KIT_REEXEC=1; exec bash "$tgt" "$@"; }
