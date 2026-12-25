# w4060_run.sh - lane B tools: one HIDDEN flight on win4060, the second Windows test machine (17/12). Parallel to the Lenovo; its own lock.
# 20/12: the machine is data (tools/win4060/machines/NAME.env, machine.sh): W4060_MACHINE=lg runs the same flight on the LG Gram (own root C:\BSP_hidden, own lock, direct ssh). Default win4060 unchanged. fly_any.sh picks the free one.
#   bash tools/win4060/w4060_run.sh NAME PACKAGE_DIR [MISSION] [PLAY_S] [STEPS] [LIMIT_S]
#     PACKAGE_DIR = folder with BSP64 (e.g. out/package/B10.66). STEPS = hidden_run.ps1 steps ';' separated (empty = smoke: picker, title, MISSION start, RESULT).
#   W4060_HR_ARGS = more hidden_run.ps1 arguments (e.g. "-Shots '' -ShotClock 0 -D3d9Extra 'gpu_file=...'", gpuprof 18/12).
#   Result: out/w4060/NAME/{VERDICT.txt,hidden_run.txt,guest64.log,...,shots/*.png}; one line to g2_status.txt; exit 0 PASS, 1 FAIL, 2 INCONCLUSIVE / INFRA, 3 busy.
# Owner's rule for win4060 (17/12): background only, NOTHING on the screen of the owner (who uses it by remote desktop). So everything runs from an ssh
# session = Windows session 0 (hidden_run.ps1 refuses any other session): window=0, no SendInput, keys posted to the game's own hidden windows (posted=1),
# below-normal priority, sound mixed without a sound card, pictures from the renderer's back buffer (shot_clock), never a screen grab. Only D:\test is used.
# No scheduled task, no install, no admin. The jump host + alias come from out/win4060_ssh.txt ("user@jump alias", not in git).
# 23.12: W4060_MACHINE=main = the main PC itself (machines/main.env, M_MODE=local, no ssh): hidden_run.ps1 -Desk 1 -Prio Idle (a desktop that is never shown);
# main_gate.py (owner playing? product build?) runs before the lock and before the flight. W4060_VISIBLE=1: visible run, refused on every machine but the Lenovo.
set -o pipefail
main() {   # the whole script is one function, called on the last line: bash reads it completely before it runs, so a file saved while a flight runs cannot break it
NAME=${1:?name}; PK=${2:?package dir with BSP64}; MISSION=${3:-IJN12}; PLAY=${4:-60}; STEPS=${5:-}; LIMIT=${6:-900}
HERE=$(cd "$(dirname "$0")" && pwd); G=${G:-C:/BSP/g2d_wt}; . "$HERE/machine.sh"; mload || exit 2
S="${BSP_OPS_ROOT:-$([ -d C:/BSP/ops/agents ] && echo C:/BSP/ops || echo 'C:/BSP/Battlestation Pacifics/MOD')}/agents/sub/g2_status.txt"; O=$G/out/w4060/$NAME; mkdir -p "$O"
W() { Wr "$1"; }
say() { echo "$(date +%T) $*"; }
# 20/12: an unquoted ';' ends the PowerShell command line and silently drops every argument behind it (a flight then ran on the wrong -Data): refuse it before the lock
if printf '%s' "${W4060_HR_ARGS:-}" | sed "s/'[^']*'//g" | grep -q ';'; then say "REFUSED: unquoted ';' in W4060_HR_ARGS, write -D3d9Extra 'a=1;b=2' in single quotes: $W4060_HR_ARGS"; exit 2; fi
# W4060_SPEED=N (21/12): game clock N times faster in missions (test dll key speed=, wraps the game's frame time 004C6E30); menus and loading stay real time. Leave it unset (1x) for fps / frame-time runs; W4060_SPEED=1 keeps the clock and makes the test dll log FRAMES lines (real frame time in battle, frames over the 50 ms clamp).
if [ -n "${W4060_SPEED:-}" ]; then case "${W4060_HR_ARGS:-}" in *-TestIni*) W4060_HR_ARGS=$(printf '%s' "$W4060_HR_ARGS" | sed "s/-TestIni  *'\([^']*\)'/-TestIni '\1;speed=$W4060_SPEED'/");; *) W4060_HR_ARGS="${W4060_HR_ARGS:-} -TestIni 'speed=$W4060_SPEED'";; esac; fi
# W4060_BURST=CLOCK:SECONDS:EVERY (21/12): a short film from that mission second, every EVERY-th frame (6 = ~10 a second), names with the clock; needs a game build whose d3d9 ring knows burst_clock (flights_tools 21/12). Then: python -B tools/win4060/flights/burst.py <shots> <out prefix> --from C --to C+S --delete
if [ -n "${W4060_BURST:-}" ]; then IFS=: read -r _bc _bs _be <<< "$W4060_BURST"; _bx="burst_clock=$_bc;burst_secs=${_bs:-15};burst_every=${_be:-6}"; case "${W4060_HR_ARGS:-}" in *-D3d9Extra*) W4060_HR_ARGS=$(printf '%s' "$W4060_HR_ARGS" | sed "s/-D3d9Extra  *'\([^']*\)'/-D3d9Extra '\1;$_bx'/");; *) W4060_HR_ARGS="${W4060_HR_ARGS:-} -D3d9Extra '$_bx'";; esac; fi
DATA=$(printf '%s' "${W4060_HR_ARGS:-}" | sed -n "s/.*-Data  *'\{0,1\}\([^ ']*\).*/\1/p"); DWARN=""
# W4060_VISIBLE=1 (23.12): a visible run (window on the logged-on user's desktop): only the Lenovo may do that; every other machine stays hidden
VIS=""; if [ "${W4060_VISIBLE:-0}" = 1 ]; then [ "$M_NAME" = lenovo ] || { say "REFUSED: W4060_VISIBLE=1 on $M_NAME: only the Lenovo may fly visible"; exit 2; }; VIS=" -Visible 1"; fi
# M_GATE=1 (23.12, the main PC): main_gate.py before the lock and again before the flight: owner playing / a product build -> no flight here (one line, exit 3 = busy)
gate() { [ "${M_GATE:-0}" = 1 ] || return 0; local t; t=$(python -B "$HERE/main_gate.py" "$M_NAME" 2>&1); case $? in 0) return 0;; 2) say "$t"; exit 2;; *) say "$t"; exit 3;; esac; }
gate
TOK=$(python -B "$HERE/win4060_lock.py" acquire "w4060:$NAME" --wait ${W4060_LOCK_WAIT:-3600}) || { say "$M_NAME busy"; exit 3; }
TV=${M_TOKVAR:-W4060_LOCK_TOKEN}; [ "$TOK" = "${!TV}" ] || trap "python -B '$HERE/win4060_lock.py' release $TOK >/dev/null" EXIT; export $TV=$TOK W4060_LOCK_TOKEN=$TOK
# 1 the package: copied once per content (sha of its SHA256.txt / exe), kept as <root>\pkg_<sha>
[ -f "$PK/BSP64/Battlestations Pacific x64.exe" ] || { say "INFRA: no BSP64 in $PK"; exit 2; }
H=$( (cat "$PK/SHA256.txt" 2>/dev/null || sha256sum "$PK/BSP64/Battlestations Pacific x64.exe") | sha256sum | cut -c1-12); RP="$M_ROOT\\pkg_$H"
# 22/12 (sshd flood): ONE preflight call asks everything the next steps need (package there? data manifest, -Data folder, hash of the test dll and of hidden_run.ps1 on the machine)
# and removes the leftover result tars of earlier flights (that used to be a call of its own after each fetch); files already identical are not copied again.
fact() { printf '%s\n' "$FACTS" | sed -n "s/^$1 //p" | head -1 | tr -d '\r'; }
FACTS=$(W "'PKG ' + (Test-Path '$RP\\BSP64\\Battlestations Pacific x64.exe'); 'MAN ' + (Get-Content $M_ROOT\\game\\_sync_manifest.txt -EA 0 | select -First 1); 'DATA ' + $( [ -n "$DATA" ] && echo "(Test-Path '$DATA\\models')" || echo "'-'" ); 'DLL ' + (Get-FileHash '$M_ROOT\\bsp_test.dll' -EA 0).Hash; 'HR ' + (Get-FileHash '$M_ROOT\\hidden_run.ps1' -EA 0).Hash; Remove-Item '$M_ROOT\\r_*.tar','$M_ROOT\\c_*.tar' -EA 0")
[ -n "$(fact PKG)" ] || { say "INFRA: no answer from $M_NAME (preflight)"; exit 2; }
if [ "$(fact PKG)" != True ]; then
  # 23.12: killed flights left 1.3 GB p.tar folders in the main PC's Temp (C: ran full): the tar goes on D:, and tars older than 2 h from killed runs are removed first
  TT="${BSP_TAR_TMP:-/d/BSP_work/tmp}"; mkdir -p "$TT"; find "$TT" -maxdepth 1 -name "tmp.*" -type d -mmin +120 -exec rm -rf {} + 2>/dev/null; T=$(mktemp -d -p "$TT"); (cd "$PK" && tar -cf $T/p.tar BSP64) && PUT $T/p.tar "$M_RF/p_$H.tar" \
    && W "New-Item -ItemType Directory -Force '$RP' | Out-Null; tar -xf '$M_ROOT\\p_$H.tar' -C '$RP'; Remove-Item '$M_ROOT\\p_$H.tar'; 'unpacked'" | grep -q unpacked \
    || { rm -rf $T; say "INFRA: package copy to $M_NAME failed"; exit 2; }; rm -rf $T; say "package $PK -> $RP"
fi
# 2 the game data must equal the main PC's out\game (manifest md5 written by the sync; resync: tools/win4060/w4060_sync.sh, W4060_MACHINE=$M_NAME)
MH=$(md5sum $G/out/lenovo_sync/main_manifest.tsv 2>/dev/null | cut -c1-32); RH=$(fact MAN)
if [ -n "$DATA" ]; then [ "$(fact DATA)" = True ] || { say "REFUSED: -Data $DATA is no game folder on $M_NAME"; exit 2; }
elif [ -n "$MH" ] && [ "$MH" != "$RH" ]; then DWARN=" | WARNING data at manifest ${RH:0:8}, main at ${MH:0:8}"; fi
[ -n "$MH" ] && [ "$MH" != "$RH" ] && say "WARNING: $M_NAME data at manifest ${RH:-none}, main at $MH (bash tools/win4060/w4060_sync.sh before trusting data-dependent results)"
# 3 the newest test module and driver
# the test module: built from src/x64/test of this tree (build_testdll.sh), never the dll of 15/12; BSP_TESTDLL=path overrides. It must know every key the call sets (-TestIni resume=1 ...)
DLL=${BSP_TESTDLL:-$HERE/../../out/testdll/bsp_test.dll}
if [ -z "$BSP_TESTDLL" ] && { [ ! -f "$DLL" ] || [ -n "$(find "$HERE/../../src/x64/test" -newer "$DLL" -type f 2>/dev/null | head -1)" ]; }; then bash "$HERE/build_testdll.sh" >/dev/null 2>&1 || { say "INFRA: build of the test dll failed (bash $HERE/build_testdll.sh)"; exit 2; }; fi
[ -f "$DLL" ] || { say "INFRA: no test dll $DLL"; exit 2; }
for k in $(printf '%s' "${W4060_HR_ARGS:-}" | sed -n "s/.*-TestIni  *'\{0,1\}\([^ ']*\).*/\1/p" | tr ';' ' ' | sed 's/=[^ ]*//g'); do
  python -B -c "import sys;sys.exit(0 if (sys.argv[2]+'=').encode()+b'\0' in open(sys.argv[1],'rb').read() else 1)" "$(cygpath -w "$DLL" 2>/dev/null || echo "$DLL")" $k || { say "REFUSED: the test dll $DLL does not know the key '$k=' (old dll? bash $HERE/build_testdll.sh)"; exit 2; }; done
DLLH=$(sha256sum "$DLL" | cut -c1-8); PKB=$(basename "$PK"); BN=$(head -1 "$PK/BSP64/bin/build.txt" 2>/dev/null | tr -d '\r' | cut -c1-30); IDW=""
case "$BN" in "$PKB"*|*"$PKB"*) ;; *) IDW=" | WARNING package folder $PKB but build.txt says '${BN:-none}'";; esac
LOV=$(find "$PK/BSP64/user/scripts" -type f 2>/dev/null | wc -l)
_lh() { sha256sum "$1" | cut -c1-64 | tr a-f A-F; }
{ [ "$(fact DLL | tr a-f A-F)" = "$(_lh "$DLL")" ] || PUT "$DLL" "$M_RF/bsp_test.dll"; } && { [ "$(fact HR | tr a-f A-F)" = "$(_lh "$HERE/hidden_run.ps1")" ] || PUT "$HERE/hidden_run.ps1" "$M_RF/hidden_run.ps1"; } || { say "INFRA: copy of the driver failed"; exit 2; }
# 4 the flight (the ssh session waits for it: session 0 ends with it)
gate
say "flight $NAME on $M_NAME ($([ -n "$VIS" ] && echo VISIBLE || echo hidden)), package $RP, mission $MISSION play $PLAY"
GUARD=""; [ "${M_GUARD:-0}" = 1 ] && GUARD=" -Guard 1"
  # pixel probe (renderer dump frame at a mission clock, no key): W4060_PROBE='x,y@clock|x,y@clock' -> -D3d9Extra probe=...; result: out/w4060/NAME/analysis (r4_dump PNGs, bsp_r4host.log lines 'probe x,y after ...')
  # world snapshot for the Linux host: W4060_CAPTURE='snapshot=1;snapshot_after=18' -> -CaptureIni; W4060_FETCH_CAPTURE=1 fetches boot\captures (0.5-3 GB) to out/w4060/NAME/captures.tar and deletes this run's own copy on the machine
  if [ -n "${W4060_CAPTURE:-}" ]; then W4060_HR_ARGS="${W4060_HR_ARGS:-} -CaptureIni '$W4060_CAPTURE'"; fi
  if [ -n "${W4060_PROBE:-}" ]; then case "${W4060_HR_ARGS:-}" in *D3d9Extra*) say "REFUSED: W4060_PROBE with an own -D3d9Extra in W4060_HR_ARGS"; exit 2;; esac; W4060_HR_ARGS="${W4060_HR_ARGS:-} -D3d9Extra 'probe=$W4060_PROBE'"; fi
W "powershell -NoProfile -ExecutionPolicy Bypass -File $M_ROOT\\hidden_run.ps1 -Name '$NAME' -Pkg '$RP' -Mission '$MISSION' -Play '$PLAY' -Limit $LIMIT${STEPS:+ -Steps '$STEPS'}$GUARD$VIS ${M_HR:-} ${W4060_HR_ARGS:-}" > "$O"/ssh_out.txt
# 5 results back (one tar)
R="$M_ROOT\\runs\\$NAME"; T=$(mktemp -d)
W "\$i = @('VERDICT.txt','hidden_run.txt','logs','shots','analysis') | ? { Test-Path ('$R\\'+\$_) }; if (\$i) { tar -cf '$M_ROOT\\r_$NAME.tar' -C '$R' \$i }; 'packed'" | grep -q packed && GET "$M_RF/r_$NAME.tar" $T/r.tar && tar -xf $T/r.tar -C "$O"; rm -rf $T   # the tar on the machine is removed by the next flight's preflight (22/12, one call less)
if [ "${W4060_FETCH_CAPTURE:-0}" = 1 ]; then
    W "if (Test-Path '$R\\BSP64\\boot\\captures') { tar -cf '$M_ROOT\\c_$NAME.tar' -C '$R\\BSP64\\boot' captures; 'cpacked' }" | grep -q cpacked && GET "$M_RF/c_$NAME.tar" "$O"/captures.tar && W "Remove-Item '$M_ROOT\\c_$NAME.tar' -EA 0; Remove-Item -Recurse -Force '$R\\BSP64\\boot\\captures' -EA 0" >/dev/null
  fi
cp "$O"/logs/*.log "$O"/logs/*.txt "$O"/ 2>/dev/null
V=$(head -1 "$O"/VERDICT.txt 2>/dev/null | tr -d '\r\357\273\277'); [ -n "$V" ] || V="INCONCLUSIVE $NAME : INFRA no VERDICT.txt (see $O/ssh_out.txt)"
RDATA=$(sed -n 's/.* data \(.*\) mission .*/\1/p' "$O/hidden_run.txt" 2>/dev/null | head -1 | tr -d '\r')   # the data folder the run really used
[ -n "$DATA" ] && [ "$RDATA" != "$DATA" ] && V="INCONCLUSIVE $NAME : the run used data '$RDATA', asked was '$DATA' | $V"
ROV=$(sed -n 's/.*overlay files: \([0-9]*\).*/\1/p' "$O/hidden_run.txt" 2>/dev/null | head -1)
[ -n "$ROV" ] && [ "$ROV" != "$LOV" ] && V="INCONCLUSIVE $NAME : the run saw $ROV overlay files, the package has $LOV | $V"
V="$V$DWARN$IDW | dll $DLLH pkg $PKB/${BN:-?}/${H:0:6} overlay $LOV"; V=$(echo "$V" | sed "s/^\(PASS\|FAIL\|INCONCLUSIVE\) /\1 [$M_NAME] /")   # the machine's name in the verdict line
say "$V"; echo "  [$M_NAME $NAME $(date +%H:%M)] $(echo "$V" | cut -c1-220)$([ ${#V} -gt 220 ] && echo "$DWARN")" >> "$S"
case "$V" in PASS*) exit 0;; FAIL*) exit 1;; *) exit 2;; esac
}
main "$@"
