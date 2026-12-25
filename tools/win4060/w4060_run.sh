# w4060_run.sh - lane B tools: one HIDDEN flight on win4060, the second Windows test machine (17/12). Parallel to the Lenovo; its own lock.
# 20/12: the machine is data (tools/win4060/machines/NAME.env, machine.sh): W4060_MACHINE=lg runs the same flight on the LG Gram (own root C:\BSP_hidden, own lock, direct ssh). Default win4060 unchanged. fly_any.sh picks the free one.
#   bash tools/win4060/w4060_run.sh NAME PACKAGE_DIR [MISSION] [PLAY_S] [STEPS] [LIMIT_S]
#     PACKAGE_DIR = folder with BSP64 (e.g. out/package/B10.66). STEPS = hidden_run.ps1 steps ';' separated (empty = smoke: picker, title, MISSION start, RESULT).
#   W4060_HR_ARGS = more hidden_run.ps1 arguments (e.g. "-Shots 999999999 -ShotClock 0 -D3d9Extra 'gpu_file=...'", gpuprof 18/12).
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
HERE=$(cd "$(dirname "$0")" && pwd); G=${G:-C:/BSP/g2d_wt}; . "$HERE/machine.sh"; kit_reexec "$0" "$@"; mload || exit 2   # lockfix 24.12: a worktree copy runs the kit's copy (TRAIN.md rule 15)
S="${BSP_OPS_ROOT:-$([ -d C:/BSP/ops/agents ] && echo C:/BSP/ops || echo 'C:/BSP/Battlestation Pacifics/MOD')}/agents/sub/g2_status.txt"; O=$G/out/w4060/$NAME; mkdir -p "$O"
W() { Wr "$1"; }
say() { echo "$(date +%T) $*"; }
# slots 24.12 (two slots of one PC fly at once): out/w4060/NAME belongs to ONE running flight; a second flight of the same name (other slot / machine) is refused
CLM="$O/.flying"; if ! mkdir "$CLM" 2>/dev/null; then _op=$(cat "$CLM/pid" 2>/dev/null); if [ -n "$_op" ] && kill -0 "$_op" 2>/dev/null; then say "REFUSED: a flight named $NAME is already running (pid $_op on $(cat "$CLM/machine" 2>/dev/null)): both would write $O"; exit 2; fi; rm -rf "$CLM"; mkdir -p "$CLM"; fi
echo $$ > "$CLM/pid"; echo "$M_NAME" > "$CLM/machine"; trap "rm -rf '$CLM'" EXIT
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
# lockfix 24.12 NARROW LOCK: the lock covers only what must not overlap on this machine: the driver / dll copy, the flight, packing its results. The package,
# the overlay and the test dll are staged BEFORE it, the results fetched AFTER it (the tar has this run's own name, nobody else removes it). No sleep, no
# retry loop inside it. LEASE = the flight's limit (or play) seconds + 10 min. The heartbeat is the flight's progress: hidden_run.ps1 -Beat writes it while
# the game lives or its log grows; there is no beat loop here any more. A holder that stops making progress shows STUCK (bsp.py lock machines) after
# 10 min and, being a flight of this PC (kind F), is reclaimed by the next acquire.
_n() { case $1 in ''|*[!0-9]*) echo 0;; *) echo "$1";; esac; }
LEASE=$(( $(_n "$LIMIT") > $(_n "$PLAY") ? $(_n "$LIMIT") : $(_n "$PLAY") )); LEASE=$((LEASE + 600))
TV=${M_TOKVAR:-W4060_LOCK_TOKEN}; TOK=""; MYLOCK=""
rel_lock() { [ -n "$MYLOCK" ] || return 0; python -B "$HERE/win4060_lock.py" release "$MYLOCK" >/dev/null 2>&1; say "lock of $M_NAME released (held $(( $(date +%s) - LOCKT0 )) s)"; MYLOCK=""; }
take_lock() { [ -n "$TOK" ] && return 0
  TOK=$(python -B "$HERE/win4060_lock.py" acquire "w4060:$NAME" --wait ${W4060_LOCK_WAIT:-3600} --lease $LEASE --kind F --holder "$(cat /proc/$$/winpid 2>/dev/null || echo $$)" \
        --cmd "w4060_run.sh $NAME $M_NAME $MISSION $(basename "$PK")") || { say "$M_NAME busy"; exit 3; }
  LOCKT0=$(date +%s); LOCKDIR=$(python -B "$HERE/win4060_lock.py" where | tr -d '\r')
  if [ "$TOK" != "${!TV}" ]; then MYLOCK=$TOK; OWNL=1; trap "rel_lock; rm -rf '$CLM'" EXIT; fi       # re-entrant (an outer script holds it): the outer one releases
  export $TV=$TOK W4060_LOCK_TOKEN=$TOK
  plant_in_lock; }
# plants (test_lockfix.py, only on a plant machine: machines file named plant*): W4060_PLANT_SLEEP_IN_LOCK=S sleeps with the lock held (a retry loop);
# W4060_PLANT_STAGE_IN_LOCK=1 takes the lock before the staging (the old order of t3prep / carrier4); W4060_PLANT_HR=FILE flies a fake driver
plant_ok() { case "$M_NAME" in plant*) return 0;; esac; [ -z "${W4060_PLANT_SLEEP_IN_LOCK:-}${W4060_PLANT_STAGE_IN_LOCK:-}${W4060_PLANT_HR:-}${W4060_PLANT_SWAP_TAR:-}${W4060_PLANT_RELAY_FLAT:-}${W4060_PLANT_SWAP_PKG_TAR:-}" ] || { say "REFUSED: plant settings on a real machine ($M_NAME)"; exit 2; }; return 1; }
plant_in_lock() { plant_ok || return 0; [ -n "${W4060_PLANT_SLEEP_IN_LOCK:-}" ] && { say "PLANT: sleeping ${W4060_PLANT_SLEEP_IN_LOCK} s with the lock held"; sleep "$W4060_PLANT_SLEEP_IN_LOCK"; }; return 0; }
plant_ok && [ -n "${W4060_PLANT_STAGE_IN_LOCK:-}" ] && { say "PLANT: lock taken BEFORE the staging"; take_lock; }
# 1 the package: copied once per content (sha of its SHA256.txt / exe), kept as <root>\pkg_<sha>
[ -f "$PK/BSP64/Battlestations Pacific x64.exe" ] || { say "INFRA: no BSP64 in $PK"; exit 2; }
# 24.12 harness (HRES720 / HRES1080, train1 package: 'the run saw 1 overlay files, the package has 0'): LG and Lenovo held pkg_61fb966fa56e = the shimmer
# flicker-scene variant (D:/BSP_work/train1/shimmer/base: the train1 package + user/scripts/.../community_allied.lua + saves, the same SHA256.txt), so every
# later train1 flight there flew the flicker scene. The key now also covers every file of BSP64/user and the ini / boot files of bin (variant packages)
H=$(python -B "$HERE/pkg_key.py" "$PK" | tr -d '\r'); [ ${#H} = 12 ] || { say "INFRA: no package key for $PK"; exit 2; }; RP="$M_SHARE\\pkg_$H"   # review4: name and content of each file, one rule with the release kit; test_pkg_key.py
# 22/12 (sshd flood): ONE preflight call asks everything the next steps need (package there? data manifest, -Data folder, hash of the test dll and of hidden_run.ps1 on the machine)
# and removes the leftover result tars of earlier flights (that used to be a call of its own after each fetch); files already identical are not copied again.
# 1b W4060_OVERLAY=DIR (24.12, train 2 shimmer: the texmip_all textures are 6.6 GB; tar + copy through the jump host took 60 min with the lock held): a big data overlay
#   for BSP64\user (DIR = what goes under user\, e.g. models\textures\*.dds) is staged ONCE per content on the machine as <root>\overlays\ov_<sha12>
#   (sha of DIR\OVERLAY_SHA.txt if there, else of the file list: path size mtime) and linked into each run's BSP64\user by hidden_run.ps1 -Overlay
#   (hard links; a file the package itself has stays the package's). Any package can use it, nothing is copied again. Old folders: remove them by hand.
OV=""; OH=""; if [ -n "${W4060_OVERLAY:-}" ]; then
  [ -d "$W4060_OVERLAY" ] || { say "INFRA: W4060_OVERLAY $W4060_OVERLAY is no folder"; exit 2; }
  OH=$( (cat "$W4060_OVERLAY/OVERLAY_SHA.txt" 2>/dev/null || (cd "$W4060_OVERLAY" && find . -type f ! -name OVERLAY_SHA.txt -printf '%P %s %T@\n' | LC_ALL=C sort)) | sha256sum | cut -c1-12); OV="$M_SHARE\\overlays\\ov_$OH"
fi
fact() { printf '%s\n' "$FACTS" | sed -n "s/^$1 //p" | head -1 | tr -d '\r'; }
# slots 24.12: the package / overlay part runs BEFORE the lock (staging of the next flight overlaps the flight that holds the machine; win4060 and win4060_2
# share pkg_* / overlays (M_SHARE)). A package is ready when its exe is there and nobody unpacks it any more: _staged.txt (written before the rename that
# completes a staging), or no p_<sha>.tar of an older w4060_run.sh (which unpacked in place) left in the shared root.
facts() { FACTS=$(W "New-Item -ItemType Directory -Force '$M_ROOT' | Out-Null; if (Test-Path '$RP') { (Get-Item '$RP').LastWriteTime = Get-Date }; 'PKG ' + ((Test-Path '$RP\\BSP64\\Battlestations Pacific x64.exe') -and ((Test-Path '$RP\\_staged.txt') -or -not (Test-Path '$M_SHARE\\p_$H.tar'))); 'OVL ' + $( [ -n "$OV" ] && echo "(Test-Path '$OV\\_staged.txt')" || echo "'-'" ); 'FREEGB ' + [int]((Get-PSDrive ${M_SHARE:0:1}).Free / 1GB); 'MAN ' + (Get-Content $M_SHARE\\game\\_sync_manifest.txt -EA 0 | select -First 1); 'DATA ' + $( [ -n "$DATA" ] && echo "(Test-Path '$DATA\\models')" || echo "'-'" ); 'FREE ' + (Get-Item '$M_SHARE').PSDrive.Free"); }; facts
[ -n "$(fact PKG)" ] || { say "INFRA: no answer from $M_NAME (preflight)"; exit 2; }
# kitv 24.12: the key above may come from pkg_key's cache (size + mtime of big files). Before a package is staged on a machine, ONE full check: a file
# changed with its old size and mtime gives another key here, and that key is the one flown
if [ "$(fact PKG)" != True ]; then HF=$(python -B "$HERE/pkg_key.py" --full "$PK" | tr -d '\r')
  if [ ${#HF} = 12 ] && [ "$HF" != "$H" ]; then say "package key: the full check gives $HF, the cache gave $H (a file changed with its old size and mtime): $HF flies"; H=$HF; RP="$M_SHARE\\pkg_$H"; facts; fi; fi
if [ "$(fact PKG)" != True ]; then
  # 24.12 (B20.11c msl3: the Lenovo's C: was full, tar -xf left 61 files of the package at 0 bytes, the game crashed as a "new player"):
  # no staging without room for the tar and its unpacked copy plus a margin (stage_room.py, plants: --selftest); W4060_PLANT_FULL=1 says 0 bytes free
  FREE=$(fact FREE); [ "${W4060_PLANT_FULL:-0}" = 1 ] && FREE=0
  # kitv 24.12: du -sb over the whole package took minutes on the main PC's busy disk for EVERY staging: the size is kept beside the package
  # (PK/.bsp64_size = "<bytes> <package key>"; written when first measured, or by the tool that makes the package), measured again when the key differs
  pk_size() { local f="$PK/.bsp64_size" s k; read -r s k < "$f" 2>/dev/null; [ "$k" = "$H" ] && [ -n "$s" ] && { echo "$s"; return; }
    s=$(du -sb "$PK/BSP64" | cut -f1); echo "$s $H" > "$f" 2>/dev/null; echo "$s"; }
  ROOM=$(python -B "$HERE/stage_room.py" "${FREE:-unknown}" "$(pk_size)") || { say "INFRA: $M_NAME $M_ROOT: $ROOM"; exit 2; }
  # 23.12: killed flights left 1.3 GB p.tar folders in the main PC's Temp (C: ran full): the tar goes on D:, and tars older than 2 h from killed runs are removed first
  # 24.12: on C: (SSD) when it has >= 20 GB free (D: and E: are one HDD, saturated by copies / QNAP moves: a 1.4 GB tar took 15 min there); BSP_TAR_TMP overrides
  TT="${BSP_TAR_TMP:-$( [ "$(df -Pm /c 2>/dev/null | awk 'NR==2{print $4}')" -ge 20480 ] 2>/dev/null && echo /c/BSP/tmp_w4060 || echo /d/BSP_work/tmp)}"; mkdir -p "$TT"; find "$TT" -maxdepth 1 -name "tmp.*" -type d -mmin +120 -exec rm -rf {} + 2>/dev/null; T=$(mktemp -d -p "$TT"); PT="p_${H}_${M_NAME}_$$.tar"; PART="$RP.part_${M_NAME}_$$"   # slots 24.12: own tar name, unpacked aside, renamed when complete (the other slot may stage the same package)
  # kitv 24.12: the relay name of EVERY package was w4060_x_p.tar, so two stagings at once through the jump host could unpack one package under the
  # other's key. Now the machine hashes the tar that ARRIVED and unpacks it only when it is the tar sent (PSHA); _staged.txt records that hash.
  # W4060_PLANT_SWAP_PKG_TAR=FILE (plant machines): another tar is sent in its place and must be refused
  (cd "$PK" && tar -cf $T/p.tar BSP64) && PSHA=$(sha256sum $T/p.tar | cut -c1-64) \
    && { [ -z "${W4060_PLANT_SWAP_PKG_TAR:-}" ] || ! plant_ok || { say "PLANT: $W4060_PLANT_SWAP_PKG_TAR is sent in place of the package tar"; cp -f "$W4060_PLANT_SWAP_PKG_TAR" $T/p.tar; }; } \
    && PUT $T/p.tar "$M_RF/$PT" \
    && SO=$(W "\$hs = (Get-FileHash '$M_ROOT\\$PT' -Algorithm SHA256 -EA 0).Hash; if (\$hs -ne '$PSHA') { Remove-Item '$M_ROOT\\$PT' -EA 0; 'ARRIVED tar ' + \$hs + ' is not the tar sent ($PSHA)' } else {
      New-Item -ItemType Directory -Force '$PART' | Out-Null; tar -xf '$M_ROOT\\$PT' -C '$PART'; \$x = \$LASTEXITCODE; Remove-Item '$M_ROOT\\$PT'
      if (\$x -ne 0) { Remove-Item -Recurse -Force '$PART' -EA 0; 'tar exit ' + \$x } else { 'staged by $M_NAME ' + (Get-Date -Format s) + ' tar sha256 $PSHA' | Set-Content '$PART\\_staged.txt'; \$m = ''
        for (\$i = 0; \$i -lt 6 -and -not (Test-Path '$RP'); \$i++) { try { Rename-Item '$PART' 'pkg_$H' -EA Stop; \$m = 'unpacked' } catch { Start-Sleep 5 } }
        if (-not \$m) { Remove-Item -Recurse -Force '$PART' -EA 0; \$n = 0; while ((Test-Path '$M_SHARE\\p_$H.tar') -and \$n -lt 360) { Start-Sleep 5; \$n++ }
          \$m = if (Test-Path '$RP\\BSP64\\Battlestations Pacific x64.exe') { 'unpacked (another flight staged it first)' } else { 'rename failed' } }; \$m } }") && echo "$SO" | grep -q unpacked \
    || { rm -rf $T; say "INFRA: package copy to $M_NAME failed ($(echo "$SO" | tail -1))"; exit 2; }; rm -rf $T; say "package $PK -> $RP ($(echo "$SO" | grep unpacked | tail -1))"
fi
if [ -n "$OV" ]; then
  if [ "$(fact OVL)" != True ]; then
    OB=$(du -sb "$W4060_OVERLAY" | cut -f1); [ $(( OB / 1073741824 * 2 + 5 )) -lt "$(fact FREEGB)" ] || { say "INFRA: $M_NAME has $(fact FREEGB) GB free, the overlay needs $(( OB / 1073741824 + 1 )) GB twice (tar + folder)"; exit 2; }
    TT="${BSP_TAR_TMP:-/d/BSP_work/tmp}"; mkdir -p "$TT"; T=$(mktemp -d -p "$TT"); OT="o_${OH}_${M_NAME}_$$.tar"; OP="$OV.part_${M_NAME}_$$"   # slots 24.12: unpacked aside, renamed when complete; an overlay half there (no _staged.txt, older tools) is replaced
    (cd "$W4060_OVERLAY" && tar -cf $T/o.tar --exclude=./OVERLAY_SHA.txt .) && PUT $T/o.tar "$M_RF/$OT" \
      && W "New-Item -ItemType Directory -Force '$OP' | Out-Null; tar -xf '$M_ROOT\\$OT' -C '$OP'; Remove-Item '$M_ROOT\\$OT'; 'overlay $W4060_OVERLAY' | Set-Content '$OP\\_staged.txt'
        if (Test-Path '$OV\\_staged.txt') { Remove-Item -Recurse -Force '$OP' } else { Remove-Item -Recurse -Force '$OV' -EA 0; Rename-Item '$OP' 'ov_$OH' }; if (Test-Path '$OV\\_staged.txt') { 'unpacked' }" | grep -q unpacked \
      || { rm -rf $T; say "INFRA: overlay copy to $M_NAME failed"; exit 2; }; rm -rf $T; say "overlay $W4060_OVERLAY -> $OV (staged once)"
  else say "overlay $W4060_OVERLAY: already staged on $M_NAME as $OV"; fi
  W4060_HR_ARGS="${W4060_HR_ARGS:-} -Overlay '$OV'"
fi
# 3 the newest test module (lockfix 24.12: prepared BEFORE the lock, a dll build of minutes held the machine; only its copy to the machine is inside)
# the test module: built from src/x64/test of this tree (build_testdll.sh), never the dll of 15/12; BSP_TESTDLL=path overrides. It must know every key the call sets (-TestIni resume=1 ...)
TT=${BSP_TESTDLL_TREE:-$HERE/../..}; DLL=${BSP_TESTDLL:-$TT/out/testdll/bsp_test.dll}   # lockfix: the CALLER's tree (kit_reexec)
if [ -z "$BSP_TESTDLL" ] && { [ ! -f "$DLL" ] || [ -n "$(find "$TT/src/x64/test" -newer "$DLL" -type f 2>/dev/null | head -1)" ]; }; then bash "$TT/tools/win4060/build_testdll.sh" >/dev/null 2>&1 || { say "INFRA: build of the test dll failed (bash $HERE/build_testdll.sh)"; exit 2; }; fi
[ -f "$DLL" ] || { say "INFRA: no test dll $DLL"; exit 2; }
# 24.12 harness (train1 ddshore: the train tree's dll was rebuilt by someone between flight A and flight B): this flight takes its OWN copy now
# (out/w4060/NAME/test_dll/bsp_test.dll + test_dll.txt: sha256, where from, the .info); everything below sends and judges that copy. hidden_run.ps1 keeps
# the copy it got in the run folder and names its hash in the verdict ('dll <8 hex>'); a different hash there = INCONCLUSIVE. (sha256sum < file: a path
# with a backslash made sha256sum print '\<hash>', and the verdict showed 7 hex digits.)
mkdir -p "$O/test_dll"; cp -f "$DLL" "$O/test_dll/bsp_test.dll.part" && mv -f "$O/test_dll/bsp_test.dll.part" "$O/test_dll/bsp_test.dll" || { say "INFRA: copy of the test dll $DLL failed"; exit 2; }
DLL0=$DLL; DLL=$O/test_dll/bsp_test.dll; DLLS=$(sha256sum < "$DLL" | cut -c1-64)
{ echo "sha256 $DLLS"; echo "from $DLL0"; echo "taken $(date '+%F %T')"; sed 's/^/info /' "$DLL0.info" 2>/dev/null; } > "$O/test_dll.txt"
for k in $(printf '%s' "${W4060_HR_ARGS:-}" | sed -n "s/.*-TestIni  *'\{0,1\}\([^ ']*\).*/\1/p" | tr ';' ' ' | sed 's/=[^ ]*//g'); do
  python -B -c "import sys;sys.exit(0 if (sys.argv[2]+'=').encode()+b'\0' in open(sys.argv[1],'rb').read() else 1)" "$(cygpath -w "$DLL" 2>/dev/null || echo "$DLL")" $k || { say "REFUSED: the test dll $DLL does not know the key '$k=' (old dll? bash $HERE/build_testdll.sh)"; exit 2; }; done
DLLH=${DLLS:0:8}; PKB=$(basename "$PK"); BN=$(head -1 "$PK/BSP64/bin/build.txt" 2>/dev/null | tr -d '\r' | cut -c1-30); IDW=""
case "$BN" in "$PKB"*|*"$PKB"*) ;; *) IDW=" | WARNING package folder $PKB but build.txt says '${BN:-none}'";; esac
LOV=$(find "$PK/BSP64/user/scripts" -type f 2>/dev/null | wc -l)
_lh() { sha256sum < "$1" | cut -c1-64 | tr a-f A-F; }
take_lock
FACTS="$FACTS
$(W "'DLL ' + (Get-FileHash '$M_ROOT\\bsp_test.dll' -EA 0).Hash; 'HR ' + (Get-FileHash '$M_ROOT\\hidden_run.ps1' -EA 0).Hash; Get-ChildItem '$M_ROOT\\r_*.tar','$M_ROOT\\c_*.tar' -EA 0 | ? { \$_.LastWriteTime -lt (Get-Date).AddHours(-6) } | Remove-Item -EA 0")"
# 2 the game data must equal the main PC's out\game (manifest md5 written by the sync; resync: tools/win4060/w4060_sync.sh, W4060_MACHINE=$M_NAME)
MH=$(md5sum $G/out/lenovo_sync/main_manifest.tsv 2>/dev/null | cut -c1-32); RH=$(fact MAN)
if [ -n "$DATA" ]; then [ "$(fact DATA)" = True ] || { say "REFUSED: -Data $DATA is no game folder on $M_NAME"; exit 2; }
elif [ -n "$MH" ] && [ "$MH" != "$RH" ]; then DWARN=" | WARNING data at manifest ${RH:0:8}, main at ${MH:0:8}"; fi
[ -n "$MH" ] && [ "$MH" != "$RH" ] && say "WARNING: $M_NAME data at manifest ${RH:-none}, main at $MH (bash tools/win4060/w4060_sync.sh before trusting data-dependent results)"
{ [ "$(fact DLL | tr a-f A-F)" = "$(_lh "$DLL")" ] || PUT "$DLL" "$M_RF/bsp_test.dll"; } && { [ -z "${W4060_PLANT_DLL:-}" ] || { say "PLANT: $W4060_PLANT_DLL goes to $M_NAME in place of the flight's dll (must end INCONCLUSIVE 'the run used test dll')"; PUT "$W4060_PLANT_DLL" "$M_RF/bsp_test.dll"; }; } && HRF=$HERE/hidden_run.ps1; plant_ok && [ -n "${W4060_PLANT_HR:-}" ] && HRF=$W4060_PLANT_HR; { [ "$(fact HR | tr a-f A-F)" = "$(_lh "$HRF")" ] || PUT "$HRF" "$M_RF/hidden_run.ps1"; } || { say "INFRA: copy of the driver failed"; exit 2; }
# 4 the flight (the ssh session waits for it: session 0 ends with it)
gate
say "flight $NAME on $M_NAME ($([ -n "$VIS" ] && echo VISIBLE || echo hidden)), package $RP, mission $MISSION play $PLAY"
GUARD=""; [ "${M_GUARD:-0}" = 1 ] && GUARD=" -Guard 1"
  # pixel probe (renderer dump frame at a mission clock, no key): W4060_PROBE='x,y@clock|x,y@clock' -> -D3d9Extra probe=...; result: out/w4060/NAME/analysis (r4_dump PNGs, bsp_r4host.log lines 'probe x,y after ...')
  # world snapshot for the Linux host: W4060_CAPTURE='snapshot=1;snapshot_after=18' -> -CaptureIni; W4060_FETCH_CAPTURE=1 fetches boot\captures (0.5-3 GB) to out/w4060/NAME/captures.tar and deletes this run's own copy on the machine
  if [ -n "${W4060_CAPTURE:-}" ]; then W4060_HR_ARGS="${W4060_HR_ARGS:-} -CaptureIni '$W4060_CAPTURE'"; fi
  if [ -n "${W4060_PROBE:-}" ]; then case "${W4060_HR_ARGS:-}" in *D3d9Extra*) say "REFUSED: W4060_PROBE with an own -D3d9Extra in W4060_HR_ARGS"; exit 2;; esac; W4060_HR_ARGS="${W4060_HR_ARGS:-} -D3d9Extra 'probe=$W4060_PROBE'"; fi
rm -f "$O"/VERDICT.txt "$O"/hidden_run.txt "$O"/retention.txt   # no verdict of an earlier run of the same name can stand for this one
# kitv 24.12: RID = this flight's own id (machine, start time, pid, random). hidden_run.ps1 writes it in the first line of hidden_run.txt, the result tars
# carry it in their names, and step 5 refuses a result that is not this flight's (ng2_lookrender: an Off flight got the pictures and verdict of SLT_OFF1)
RID="${M_NAME}_$(date +%Y%m%d_%H%M%S)_$$_${RANDOM}"; rm -rf "$O/refused_result"
WR_T=$((LIMIT + 600)) W "powershell -NoProfile -ExecutionPolicy Bypass -File $M_ROOT\\hidden_run.ps1 -Name '$NAME' -Pkg '$RP' -Mission '$MISSION' -Play '$PLAY' -Limit $LIMIT${STEPS:+ -Steps '$STEPS'}$GUARD$VIS${M_SLOT:+ -Slot '$M_SLOT'}$( [ -z "$DATA" ] && [ "$M_SHARE" != "$M_ROOT" ] && echo " -Data '$M_SHARE\\game'") ${M_HR:-} ${W4060_HR_ARGS:-} -Beat '$LOCKDIR|$TOK' -RunId '$RID'" > "$O"/ssh_out.txt
# 24.12 storage: post-flight retention, AFTER the lock is released (the LG had refilled to 29 GB free: 108 GB of BSP64 copies in finished runs + 22 pkg_*):
# kit\current\log_retention.py --light slims finished runs (their BSP64 copy, after slim_hours) and removes pkg_* beyond the 4 newest (never one in use, one
# younger than 3 h or one being staged: *.part_*; the preflight above touches the package it will fly, so a flight waiting for the lock keeps it newest).
# It never deletes a run (that stays with the after-train pass). M_KIT (machines/*.env; default the kit next to the root: C:\BSP_old\kit for the Lenovo,
# D:\test\kit for both win4060 slots); config name without the slot (win4060_2 -> win4060). The kit's python first (the LG has none), else python.
# Output: out/w4060/NAME/retention.txt. W4060_RETENTION=0 skips it; bounded (WR_T 900 s); it never changes the verdict.
KIT=${M_KIT:-${M_ROOT%\\*}\\kit}
post_retention() { WR_T=900 W "\$k='$KIT'; if (Test-Path \"\$k\\current\\log_retention.py\") { \$py = if (Test-Path \"\$k\\py\\python.exe\") { \"\$k\\py\\python.exe\" } else { 'python' }; & \$py -B \"\$k\\current\\log_retention.py\" --machine ${M_NAME%_[0-9]*} --light --apply 2>&1 | % { \"\$_\" } | Select-String 'SLIM|DEL-BUILD| END |ERROR|FAIL|BUSY' | % { \$_.Line } } else { 'no kit at ' + \$k }" >> "$O"/retention.txt 2>&1 || true; }
# 5 results (lockfix 24.12): packed on the machine while the lock is still ours (the run folder is complete), into tars named for THIS run; then the
# lock goes, and the fetch (bounded: CP_T per try, 3 tries) happens outside it. A fetch that fails = INFRA in the verdict; the machine was free meanwhile.
# kitv 24.12: the tars are named for this flight's id, and the machine gives the SHA256 of each tar it made (RSHA / CSHA): a tar that arrives with
# another hash, or whose hidden_run.txt names another run or id, is REFUSED (take_result) and nothing of it goes into out/w4060/NAME
R="$M_ROOT\\runs\\$NAME"; T=$(mktemp -d); RT="r_${NAME}_${RID}.tar"; CT="c_${NAME}_${RID}.tar"
PK2=$(WR_T=600 W "\$i = @('VERDICT.txt','hidden_run.txt','logs','shots','analysis') | ? { Test-Path ('$R\\'+\$_) }; if (\$i) { tar -cf '$M_ROOT\\$RT' -C '$R' \$i; 'RSHA ' + (Get-FileHash '$M_ROOT\\$RT' -Algorithm SHA256).Hash }; 'packed'
  $( [ "${W4060_FETCH_CAPTURE:-0}" = 1 ] && echo "if (Test-Path '$R\\BSP64\\boot\\captures') { tar -cf '$M_ROOT\\$CT' -C '$R\\BSP64\\boot' captures; Remove-Item -Recurse -Force '$R\\BSP64\\boot\\captures' -EA 0; 'CSHA ' + (Get-FileHash '$M_ROOT\\$CT' -Algorithm SHA256).Hash; 'cpacked' }")")
plant_ok && [ -n "${W4060_PLANT_RET_IN_LOCK:-}" ] && { say "PLANT: retention with the lock held"; post_retention; }   # test_lockfix retention: must be caught
rel_lock
sha_of() { printf '%s\n' "$PK2" | tr -d '\r' | sed -n "s/^$1 \([0-9A-Fa-f]\{64\}\)\$/\1/p" | head -1 | tr A-F a-f; }
take_result() {   # $1 = the fetched tar: 'ok' and its files in out/w4060/NAME when it is THIS flight's result, else the reason (nothing goes into $O)
  local x=$T/x got l1; got=$(sha256sum "$1" | cut -c1-64); RSHA=$(sha_of RSHA)
  [ -n "$RSHA" ] || { echo "result refused: $M_NAME gave no hash of the result tar"; return; }
  [ "$got" = "$RSHA" ] || { echo "SWAPPED RESULT refused: the fetched tar has hash ${got:0:12}, $M_NAME made ${RSHA:0:12} for $NAME id $RID"; return; }
  mkdir -p "$x" && tar -xf "$1" -C "$x" || { echo "the result tar does not unpack"; return; }
  if [ -f "$x/hidden_run.txt" ]; then l1=$(head -1 "$x/hidden_run.txt" | tr -d '\r\357\273\277')
    case "$l1" in *" run $NAME "*"; id $RID") ;; *) mkdir -p "$O/refused_result"; cp -r "$x"/. "$O/refused_result/"
      echo "SWAPPED RESULT refused: its hidden_run.txt begins '$(echo "$l1" | cut -c1-90)...', this flight is $NAME id $RID (kept in $O/refused_result)"; return;; esac; fi
  cp -r "$x"/. "$O/" && echo ok; }
FETCH="results not packed on $M_NAME"; if echo "$PK2" | grep -q packed; then
  if CP_T=${W4060_FETCH_T:-600} GET "$M_RF/$RT" $T/r.tar; then [ -z "${W4060_PLANT_SWAP_TAR:-}" ] || ! plant_ok || { say "PLANT: the fetched result is replaced by $W4060_PLANT_SWAP_TAR"; cp -f "$W4060_PLANT_SWAP_TAR" $T/r.tar; }
    FETCH=$(take_result $T/r.tar); else FETCH="the result fetch failed (bounded, 3 tries)"; fi; fi
if echo "$PK2" | grep -q cpacked; then if CP_T=${W4060_FETCH_T:-1800} GET "$M_RF/$CT" $T/c.tar && [ "$(sha256sum $T/c.tar | cut -c1-64)" = "$(sha_of CSHA)" ]; then mv -f $T/c.tar "$O"/captures.tar
  else FETCH="$FETCH; capture fetch failed or its hash is not the machine's"; fi; fi
WR_T=120 W "Remove-Item '$M_ROOT\\$RT','$M_ROOT\\$CT' -EA 0" >/dev/null; rm -rf $T
cp "$O"/logs/*.log "$O"/logs/*.txt "$O"/ 2>/dev/null
[ "${W4060_RETENTION:-1}" = 1 ] && [ "${OWNL:-0}" = 1 ] && [ -z "$MYLOCK" ] && post_retention   # only a flight that took the lock itself, after it released it
V=$(head -1 "$O"/VERDICT.txt 2>/dev/null | tr -d '\r\357\273\277'); [ -n "$V" ] || V="INCONCLUSIVE $NAME : INFRA no VERDICT.txt$(grep -a -m1 'REFUSED' "$O"/ssh_out.txt | tr -d '\r' | sed 's/^/: /') (see $O/ssh_out.txt)"
[ "$FETCH" = ok ] || V="INCONCLUSIVE $NAME : INFRA $FETCH | $V"
RDLL=$(sed -n 's/.*test dll: .* sha256 \([0-9a-f]\{64\}\).*/\1/p' "$O/hidden_run.txt" 2>/dev/null | head -1)   # the dll the run really loaded (older hidden_run.ps1: no line)
[ -n "$RDLL" ] && [ "$RDLL" != "$DLLS" ] && V="INCONCLUSIVE $NAME : the run used test dll ${RDLL:0:8}, this flight sent $DLLH | $V"
RDATA=$(sed -n 's/.* data \(.*\) mission .*/\1/p' "$O/hidden_run.txt" 2>/dev/null | head -1 | tr -d '\r')   # the data folder the run really used
[ -n "$DATA" ] && [ "$RDATA" != "$DATA" ] && V="INCONCLUSIVE $NAME : the run used data '$RDATA', asked was '$DATA' | $V"
ROV=$(sed -n 's/.*overlay files: \([0-9]*\).*/\1/p' "$O/hidden_run.txt" 2>/dev/null | head -1)
[ -n "$ROV" ] && [ "$ROV" != "$LOV" ] && V="INCONCLUSIVE $NAME : the run saw $ROV overlay files, the package has $LOV | $V"
V="$V$DWARN$IDW | dll $DLLH pkg $PKB/${BN:-?}/${H:0:6} overlay $LOV"; V=$(echo "$V" | sed "s/^\(PASS\|FAIL\|INCONCLUSIVE\) /\1 [$M_NAME] /")   # the machine's name in the verdict line
say "$V"; echo "  [$M_NAME $NAME $(date +%H:%M)] $(echo "$V" | cut -c1-220)$([ ${#V} -gt 220 ] && echo "$DWARN")" >> "$S"
case "$V" in PASS*) exit 0;; FAIL*) exit 1;; *) exit 2;; esac
}
main "$@"
