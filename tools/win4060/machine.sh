# machine.sh - sourced by w4060_run.sh, w4060_sync.sh, fly_any.sh, savetrip: ONE code path for every test machine (win4060 default, lg).
#   mload [NAME]   reads machines/NAME.env (NAME or $W4060_MACHINE or win4060); sets M_NAME M_ROOT (windows) M_RF (same, forward slashes) JUMP ALIAS / TARGET
#   Wr 'powershell text'      runs it on the machine (stdout, CLIXML noise removed)
#   PUT local remote_fwd_path | GET remote_fwd_path local      copies one file (through the jump host when M_MODE=jump)
HERE=${HERE:-$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)}; G=${G:-C:/BSP/g2d_wt}
mload() {
  M_ARG=${1:-${W4060_MACHINE:-win4060}}; local f=$HERE/machines/$M_ARG.env; [ -f "$f" ] || { echo "no machine $M_ARG" >&2; return 2; }
  . "$f"; M_RF=${M_ROOT//\\//}; local c=$G/out/$M_SSHFILE; [ -f "$c" ] || c=$HERE/../../out/$M_SSHFILE; [ -f "$c" ] || { echo "no $M_SSHFILE (user@host, not in git)" >&2; return 2; }
  if [ "$M_MODE" = jump ]; then read JUMP ALIAS < "$c"; else read TARGET < "$c"; fi
  M_WAIT=$G/out/$M_WAITERS; export W4060_MACHINE=$M_NAME
}
_SSHO="-o BatchMode=yes -o ConnectTimeout=15 -o ServerAliveInterval=20"
Wr() { local e; e=$(printf '%s' "$1" | iconv -f utf-8 -t utf-16le | base64 -w0)
  if [ "$M_MODE" = jump ]; then ssh $_SSHO $JUMP "ssh -o BatchMode=yes $ALIAS \"powershell -NoProfile -EncodedCommand $e\"" 2>&1; else ssh $_SSHO $TARGET "powershell -NoProfile -EncodedCommand $e" 2>&1; fi \
  | grep -av '^#< CLIXML\|^<Objs\|post-quantum\|store now, decrypt\|may need to be upgraded\|openssh.com/pq'; }
PUT() { local b; b=$(basename "$1")
  if [ "$M_MODE" = jump ]; then ssh $_SSHO $JUMP "mkdir -p w4060_xfer" && scp -q $_SSHO "$1" $JUMP:w4060_xfer/$b && ssh $_SSHO $JUMP "scp -q -o BatchMode=yes w4060_xfer/$b $ALIAS:$2 && rm -f w4060_xfer/$b"
  else scp -q $_SSHO "$1" "$TARGET:$2" 2>/dev/null; fi; }
GET() { local b; b=$(basename "$2")
  if [ "$M_MODE" = jump ]; then ssh $_SSHO $JUMP "mkdir -p w4060_xfer && scp -q -o BatchMode=yes $ALIAS:$1 w4060_xfer/$b" && scp -q $_SSHO $JUMP:w4060_xfer/$b "$2" && ssh $_SSHO $JUMP "rm -f w4060_xfer/$b"
  else scp -q $_SSHO "$TARGET:$1" "$2" 2>/dev/null; fi; }
