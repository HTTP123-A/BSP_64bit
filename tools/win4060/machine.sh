# machine.sh - sourced by w4060_run.sh, w4060_sync.sh, fly_any.sh, savetrip: ONE code path for every test machine (win4060 default, lg).
#   mload [NAME]   reads machines/NAME.env (NAME or $W4060_MACHINE or win4060); sets M_NAME M_ROOT (windows) M_RF (same, forward slashes) JUMP ALIAS / TARGET
#   Wr 'powershell text'      runs it on the machine (stdout, CLIXML noise removed)
#   PUT local remote_fwd_path | GET remote_fwd_path local      copies one file (through the jump host when M_MODE=jump)
#   M_MODE=local (23.12, machines/main.env): the machine is this PC: Wr runs PowerShell here (no window), PUT/GET are cp; no ssh, no rate limit.
#     System32 first in PATH: 'tar' in the PowerShell text is Windows tar as on the other machines (Git's GNU tar reads 'D:\x.tar' as host D)
HERE=${HERE:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)}; G=${G:-C:/BSP/g2d_wt}
mload() {
  M_ARG=${1:-${W4060_MACHINE:-win4060}}; local f=$HERE/machines/$M_ARG.env; [ -f "$f" ] || { echo "no machine $M_ARG" >&2; return 2; }
  unset M_GATE M_HR; . "$f"; M_RF=${M_ROOT//\\//}; M_WAIT=$G/out/$M_WAITERS; export W4060_MACHINE=$M_NAME
  [ "$M_MODE" = local ] && return 0   # 23.12 main PC: this PC itself, no ssh (Wr = local PowerShell, PUT/GET = copy)
  local c=$G/out/$M_SSHFILE; [ -f "$c" ] || c=$HERE/../../out/$M_SSHFILE; [ -f "$c" ] || { echo "no $M_SSHFILE (user@host, not in git)" >&2; return 2; }
  if [ "$M_MODE" = jump ]; then read JUMP ALIAS < "$c"; else read TARGET < "$c"; fi
  M_WAIT=$G/out/$M_WAITERS; export W4060_MACHINE=$M_NAME
}
_SSHO="-o BatchMode=yes -o ConnectTimeout=15 -o ServerAliveInterval=20"
# 22/12 (sshd flood on the Lenovo: ~2000 connections in 12 h from our own tools): EVERY ssh/scp below first takes a slot from the shared rate limit
# (tools/lenovo/sshguard.py: <= 30 connections a minute per machine for all processes on this PC, counted in out/ssh_rate/NAME.log). Copies are tried at most 3 times
# (5 s, 15 s apart), then they fail (the caller says INFRA). Several remote commands go into ONE Wr call (join them with ';'). No ControlMaster: it does not work with Windows ssh.
SSHG=${SSHG:-$HERE/../lenovo/sshguard.py}
_rl() { python -B "$SSHG" take "${M_NAME:-win4060}" "$1" 2>/dev/null; }
_retry() { local n=0 d; while :; do "$@" && return 0; n=$((n+1)); [ $n -ge 3 ] && return 1; d=$((n*n*5)); echo "ssh copy failed ($n of 3), again in $d s" >&2; sleep $d; done; }
Wr() { local e; e=$(printf '%s' "$1" | iconv -f utf-8 -t utf-16le | base64 -w0)
  if [ "$M_MODE" = local ]; then PATH="/c/Windows/System32:$PATH" powershell -NoProfile -NonInteractive -EncodedCommand $e 2>&1 < /dev/null | sed '/^#< CLIXML\r\{0,1\}$/d; s/#< CLIXML//g' | grep -av '^<Objs'; return; fi; _rl wr
  if [ "$M_MODE" = jump ]; then ssh $_SSHO $JUMP "ssh -o BatchMode=yes $ALIAS \"powershell -NoProfile -EncodedCommand $e\"" 2>&1; else ssh $_SSHO $TARGET "powershell -NoProfile -EncodedCommand $e" 2>&1; fi \
  | sed '/^#< CLIXML\r\{0,1\}$/d; s/#< CLIXML//g' | grep -av '^<Objs\|post-quantum\|store now, decrypt\|may need to be upgraded\|openssh.com/pq'; }   # 22.12: through the jump host the CLIXML marker can land at the END of an answer line (B20.51 menu_mouse: '<md5>#< CLIXML' never equalled the main PC's md5)
# jump mode: flat names in the jump host's home (no mkdir call): scp to the jump, ONE ssh there that copies on and removes
_put1() { local b; b=$(basename "$1")
  if [ "$M_MODE" = jump ]; then _rl put; scp -q $_SSHO "$1" $JUMP:w4060_x_$b && { _rl put; ssh $_SSHO $JUMP "scp -q -o BatchMode=yes w4060_x_$b $ALIAS:$2; r=\$?; rm -f w4060_x_$b; exit \$r"; }
  else _rl put; scp -q $_SSHO "$1" "$TARGET:$2" 2>/dev/null; fi; }
_get1() { local b; b=$(basename "$2")
  if [ "$M_MODE" = jump ]; then _rl get; ssh $_SSHO $JUMP "scp -q -o BatchMode=yes $ALIAS:$1 w4060_x_$b" && { _rl get; scp -q $_SSHO $JUMP:w4060_x_$b "$2"; r=$?; _rl get; ssh $_SSHO $JUMP "rm -f w4060_x_$b"; return $r; }
  else _rl get; scp -q $_SSHO "$TARGET:$1" "$2" 2>/dev/null; fi; }
PUT() { [ "$M_MODE" = local ] && { cp -f "$1" "$2"; return; }; _retry _put1 "$@"; }
GET() { [ "$M_MODE" = local ] && { cp -f "$1" "$2"; return; }; _retry _get1 "$@"; }
