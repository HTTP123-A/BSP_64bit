# w4060_run.sh - lane B tools: one HIDDEN flight on win4060, the second Windows test machine (17/12). Parallel to the Lenovo; its own lock.
#   bash tools/win4060/w4060_run.sh NAME PACKAGE_DIR [MISSION] [PLAY_S] [STEPS] [LIMIT_S]
#     PACKAGE_DIR = folder with BSP64 (e.g. out/package/B10.66). STEPS = hidden_run.ps1 steps ';' separated (empty = smoke: picker, title, MISSION start, RESULT).
#   W4060_HR_ARGS = more hidden_run.ps1 arguments (e.g. "-Shots '' -ShotClock 0 -D3d9Extra 'gpu_file=...'", gpuprof 18/12).
#   Result: out/w4060/NAME/{VERDICT.txt,hidden_run.txt,guest64.log,...,shots/*.png}; one line to g2_status.txt; exit 0 PASS, 1 FAIL, 2 INCONCLUSIVE / INFRA, 3 busy.
# Owner's rule for win4060 (17/12): background only, NOTHING on the screen of the owner (who uses it by remote desktop). So everything runs from an ssh
# session = Windows session 0 (hidden_run.ps1 refuses any other session): window=0, no SendInput, keys posted to the game's own hidden windows (posted=1),
# below-normal priority, sound mixed without a sound card, pictures from the renderer's back buffer (shot_clock), never a screen grab. Only D:\test is used.
# No scheduled task, no install, no admin. The jump host + alias come from out/win4060_ssh.txt ("user@jump alias", not in git).
set -o pipefail
NAME=${1:?name}; PK=${2:?package dir with BSP64}; MISSION=${3:-IJN12}; PLAY=${4:-60}; STEPS=${5:-}; LIMIT=${6:-900}
HERE=$(cd "$(dirname "$0")" && pwd); G=${G:-C:/BSP/g2d_wt}; CFG=$G/out/win4060_ssh.txt; [ -f "$CFG" ] || CFG=$HERE/../../out/win4060_ssh.txt
read JUMP ALIAS < "$CFG"; S="${BSP_OPS_ROOT:-$([ -d C:/BSP/ops/agents ] && echo C:/BSP/ops || echo 'C:/BSP/Battlestation Pacifics/MOD')}/agents/sub/g2_status.txt"; O=$G/out/w4060/$NAME; mkdir -p $O
J() { ssh -o BatchMode=yes -o ConnectTimeout=15 $JUMP "$@"; }
W() { local e; e=$(printf '%s' "$1" | iconv -f utf-8 -t utf-16le | base64 -w0); J "ssh -o BatchMode=yes $ALIAS \"powershell -NoProfile -EncodedCommand $e\"" 2>&1 | grep -av '^#< CLIXML\|^<Objs'; }
say() { echo "$(date +%T) $*"; }
TOK=$(python -B $HERE/win4060_lock.py acquire "w4060:$NAME" --wait ${W4060_LOCK_WAIT:-3600}) || { say "win4060 busy"; exit 3; }
[ "$TOK" = "$W4060_LOCK_TOKEN" ] || trap "python -B $HERE/win4060_lock.py release $TOK >/dev/null" EXIT; export W4060_LOCK_TOKEN=$TOK
# 1 the package: copied once per content (sha of its SHA256.txt / exe), kept as D:\test\w4060\pkg_<sha>
[ -f "$PK/BSP64/Battlestations Pacific x64.exe" ] || { say "INFRA: no BSP64 in $PK"; exit 2; }
H=$( (cat "$PK/SHA256.txt" 2>/dev/null || sha256sum "$PK/BSP64/Battlestations Pacific x64.exe") | sha256sum | cut -c1-12); RP="D:\\test\\w4060\\pkg_$H"
if ! W "Test-Path '$RP\\BSP64\\Battlestations Pacific x64.exe'" | grep -q True; then
  T=$(mktemp -d); (cd "$PK" && tar -cf $T/p.tar BSP64) && J "mkdir -p w4060_xfer" && scp -q -o BatchMode=yes $T/p.tar $JUMP:w4060_xfer/p_$H.tar \
    && J "scp -q -o BatchMode=yes w4060_xfer/p_$H.tar $ALIAS:D:/test/w4060/p_$H.tar && rm -f w4060_xfer/p_$H.tar" \
    && W "New-Item -ItemType Directory -Force '$RP' | Out-Null; tar -xf 'D:\\test\\w4060\\p_$H.tar' -C '$RP'; Remove-Item 'D:\\test\\w4060\\p_$H.tar'; 'unpacked'" | grep -q unpacked \
    || { rm -rf $T; say "INFRA: package copy to win4060 failed"; exit 2; }; rm -rf $T; say "package $PK -> $RP"
fi
# 2 the game data must equal the main PC's out\game (manifest md5 written by the sync; resync: tools/win4060/w4060_sync.sh)
MH=$(md5sum $G/out/lenovo_sync/main_manifest.tsv 2>/dev/null | cut -c1-32); RH=$(W "Get-Content D:\\test\\w4060\\game\\_sync_manifest.txt -EA 0" | tr -d '\r' | head -1)
[ -n "$MH" ] && [ "$MH" != "$RH" ] && say "WARNING: win4060 data at manifest ${RH:-none}, main at $MH (bash tools/win4060/w4060_sync.sh before trusting data-dependent results)"
# 3 the newest test module and driver
J "mkdir -p w4060_xfer" && scp -q -o BatchMode=yes "${BSP_TESTDLL:-${BSP_OPS_ROOT:-$([ -d C:/BSP/ops/agents ] && echo C:/BSP/ops || echo 'C:/BSP/Battlestation Pacifics/MOD')}/agents/sub/autotrain_x/obj/test_module/bsp_test.dll}" $HERE/hidden_run.ps1 $JUMP:w4060_xfer/ \
  && J "scp -q -o BatchMode=yes w4060_xfer/bsp_test.dll w4060_xfer/hidden_run.ps1 $ALIAS:D:/test/w4060/" || { say "INFRA: copy of the driver failed"; exit 2; }
# 4 the flight (the ssh session waits for it: session 0 ends with it)
say "flight $NAME on win4060 (hidden), package $RP, mission $MISSION play $PLAY"
W "powershell -NoProfile -ExecutionPolicy Bypass -File D:\\test\\w4060\\hidden_run.ps1 -Name '$NAME' -Pkg '$RP' -Mission '$MISSION' -Play '$PLAY' -Limit $LIMIT${STEPS:+ -Steps '$STEPS'} ${W4060_HR_ARGS:-}" > $O/ssh_out.txt
# 5 results back
R="D:/test/w4060/runs/$NAME"; J "rm -rf w4060_xfer/r_$NAME && mkdir -p w4060_xfer/r_$NAME && scp -q -r -o BatchMode=yes '$ALIAS:$R/VERDICT.txt' '$ALIAS:$R/hidden_run.txt' '$ALIAS:$R/logs' '$ALIAS:$R/shots' w4060_xfer/r_$NAME/" ; scp -q -r -o BatchMode=yes "$JUMP:w4060_xfer/r_$NAME/*" $O/; J "rm -rf w4060_xfer/r_$NAME"
cp $O/logs/*.log $O/logs/*.txt $O/ 2>/dev/null
V=$(head -1 $O/VERDICT.txt 2>/dev/null | tr -d '\r\357\273\277'); [ -n "$V" ] || V="INCONCLUSIVE $NAME : INFRA no VERDICT.txt (see $O/ssh_out.txt)"
say "$V"; echo "  [w4060 $NAME $(date +%H:%M)] $(echo "$V" | cut -c1-220)" >> "$S"
case "$V" in PASS*) exit 0;; FAIL*) exit 1;; *) exit 2;; esac
