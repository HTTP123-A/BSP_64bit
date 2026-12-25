#!/bin/bash
# a40_remote.sh start|wait|size RUN_DIR [conf]  - the part of a40_fly.sh that runs ON the A40 (Linux, headless, Vulkan offscreen). Not called by hand.
#   start: RUN_DIR/ov.tar + RUN_DIR/flight.conf are there -> gates (machine, disk, memory, load, package self-test), then the flight detached; returns at once
#   wait : up to 200 s for its end: "RUNNING <last line>" exit 9, or the verdict line of RUN_DIR/done.txt, exit 0
#   run  : (internal) the flight itself
# One flight = one game process (mode ckpt: two, the second on the first one's profile with resume=1 = "continue from checkpoint: yes"), private Xvfb
# (display 200 and up), nice 19, the least loaded A40 card with 11 GB free, silent sound device. Everything stays inside RUN_DIR = /dev/shm/<job folder>/flights/<name>; the package copy lies in the job folder.
place() {   # PKG JOB_FOLDER: prints the path of the job folder's copy, made once. One flight copies, the others wait (25.12.: four starts at once spoilt each other's .part). NOLOCK=1: the plant of place_test.sh
  local k; k=$2/pkg_$(sha256sum < "$1/MANIFEST.tsv" | cut -c1-12); mkdir -p "$2"
  ( [ -n "$NOLOCK" ] || flock 8; [ -x "$k/bsp.sh" ] || { rm -rf "${k:?}.part" "${k:?}"; cp -r "$1" "$k.part" && mv "$k.part" "$k"; } ) 8> "$2/.pkg.lock" >&2 && [ -x "$k/bsp.sh" ] && echo "$k"
}
main() {
[ "$(hostname)" = PowerEdge-R760xa ] && [ "$(nproc --all)" = 112 ] || { echo "REFUSED: this is $(hostname), not the A40"; exit 97; }
[ "$1" != place ] || { place "$2" "$3"; exit $?; }
W=$1; R=$2; [[ $R =~ ^/dev/shm/[A-Za-z0-9_-]+/flights/[A-Za-z0-9_-][A-Za-z0-9_.-]*$ ]] || { echo "INFRA run folder $R is not /dev/shm/<job>/flights/<name>"; exit 2; }
cd "$R" || exit 2; . ./flight.conf                       # ID LOGID PKG DATA PLAY SPEED MODE CKPT PLAY_B SHOT_CLOCK W_ H_ LIMIT EXTRA_TEST EXTRA_D3D9 MAXLOAD
case $W in
wait) for i in $(seq 40); do [ -f done.txt ] && { cat done.txt; exit 0; }; p=$(cat pid.txt 2>/dev/null); [ -n "$p" ] && ! kill -0 "$p" 2>/dev/null && sleep 3 && [ ! -f done.txt ] && { echo "INFRA the runner is gone"; exit 0; }; sleep 5; done
      l=$(ls -d run2/guest64.log run/guest64.log 2>/dev/null | head -1); echo "RUNNING $(grep -a ' MK \| OKT \| MKT ' "$l" 2>/dev/null | tail -1 | cut -c1-200)"; exit 9;;
start) ;;
run) fly; exit $?;;
*) exit 2;; esac
G=${R%/flights/*}
[ -d "$DATA/scripts" ] || { echo "INFRA no game data $DATA"; exit 2; }
[ "$(df --output=avail -BG /E | tail -1 | tr -dc 0-9)" -ge 40 ] || { echo "INFRA /E has less than 40 GB free"; exit 2; }
[ "$(df --output=avail -BG /dev/shm | tail -1 | tr -dc 0-9)" -ge 20 ] || { echo "INFRA /dev/shm has less than 20 GB free"; exit 2; }
# the package: an own copy in /dev/shm, made once per content (another job may clean its folder away while we fly)
[ -x "$PKG/bsp.sh" ] || { echo "INFRA no package $PKG"; exit 2; }
K=$(place "$PKG" "$G") || { echo "INFRA the package copy failed"; exit 2; }
L=$(cut -d. -f1 /proc/loadavg); [ "$L" -lt "${MAXLOAD:-95}" ] || { echo "INFRA load $L of 112: too busy, try later"; exit 2; }      # after the copy: a flight that waits for a free machine keeps its package (T5, 24.12.: the ENGINE job replaced pkg2 meanwhile)
S=$("$K/bsp.sh" --selftest 2>&1 | tail -1); case "$S" in *"SELFTEST PASS"*) ;; *) echo "INFRA package self-test: $S"; exit 2;; esac
echo "PK=$K" >> flight.conf; mkdir -p save shots && tar xf ov.tar -C save && rm -f ov.tar || exit 2
P5=save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' "$W_" "$H_" > $P5/options.txt
{ echo "package $PKG ($(head -1 "$K/BUILD.txt"))"; echo "data $DATA"; echo "load $(cat /proc/loadavg) at the start $(date '+%F %T')"; } > machine.txt
rm -f done.txt; setsid nohup nice -n 19 bash "$0" run "$R" > runner.txt 2>&1 < /dev/null & echo $! > pid.txt; echo "STARTED $(cat pid.txt) $S"
}
card() {   # uuid of the card with the lowest load of three samples among those with 11 GB free
  for i in 1 2 3; do nvidia-smi --query-gpu=index,uuid,utilization.gpu,memory.free --format=csv,noheader,nounits; sleep 0.4; done | tr -d ' ' | awk -F, '{u[$1] = $2; s[$1] += $3; if (!($1 in f) || $4 < f[$1]) f[$1] = $4}
    END {b = -1; for (i in u) if (f[i] > 11000 && (b == -1 || s[i] < s[b])) b = i; if (b != -1) {gsub(/GPU-|-/, "", u[b]); print u[b], b, s[b] / 3, f[b]}}'; }
one() {    # RUNSUB PLAY extra-test-keys stop-pattern grace_s : one game process; ends by itself, or grace_s after the pattern is in the log, or when no log line comes for 240 s
  local run=$1 play=$2 keys=$3 pat=$4 grace=$5 u gp end="" now last=-1 tl s
  read -r u CARD LOADG FREEG <<< "$(card)"; [ -n "$u" ] || { echo "INFRA no card with 11 GB free"; return 2; }
  echo "$run card $CARD (load $LOADG %, free $FREEG MB) $(date '+%T')" >> machine.txt; mkdir -p "$run" "shots/$run"
  env -u G64_GUEST -u G64_INI -u G64_BASE -u G64_OVERLAY -u G64_D3D9_INI -u DISPLAY -u WAYLAND_DISPLAY \
    BSP_GAME_DIR="$DATA" BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json DXVK_FILTER_DEVICE_UUID="$u" \
    DXVK_LOG_LEVEL=warn DXVK_LOG_PATH="$R/$run" CUDA_VISIBLE_DEVICES= G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME="$R/state" BSP_RUN_DIR="$R/$run" BSP_SAVE_DIR="$R/save" \
    BSP_D3D9_EXTRA="shot_clock=$SHOT_CLOCK\nshot_dir=$R/shots/$run${EXTRA_D3D9:+\\n$EXTRA_D3D9}" G64_LIMIT="$LIMIT" G64_ARGS="skipLogos" G64_TEST="mission=$ID;play=$play;end=1;speed=$SPEED${keys:+;$keys}${EXTRA_TEST:+;$EXTRA_TEST}" \
    setsid timeout -k 30 $((LIMIT + 200)) xvfb-run -a -n 200 -s "-screen 0 ${W_}x${H_}x24" "$PK/bsp.sh" > "$run/out.txt" 2>&1 < /dev/null &
  gp=$!; echo $gp > "$run/pid.txt"; tl=$(date +%s)
  while kill -0 $gp 2>/dev/null; do
    sleep 3; now=$(date +%s); s=$(cat "$run/out.txt" "$run/guest64.log" "$run/engine.log" 2>/dev/null | wc -c)
    if [ "$s" != "$last" ]; then last=$s; tl=$now; elif [ $((now - tl)) -gt 240 ]; then echo "no log line for 240 s" > "$run/HANG"; break; fi
    [ -n "$end" ] || { [ -n "$pat" ] && grep -aqE "$pat" "$run/guest64.log" 2>/dev/null && end=$now; }
    [ -z "$end" ] || [ $((now - end)) -lt "$grace" ] || { echo "ended by the runner $grace s after: $(grep -aE -m1 "$pat" "$run/guest64.log" | cut -c1-160)" > "$run/ENDED"; break; }
  done
  if kill -0 $gp 2>/dev/null; then kill -TERM -- -$gp 2>/dev/null; sleep 6; kill -KILL -- -$gp 2>/dev/null; fi      # this flight's own session only
  wait $gp 2>/dev/null; echo "rc=$? card=$CARD end $(date '+%T')" > "$run/rc.txt"
}
fly() {
  local E="MK $LOGID (won|lost)|NEWMIS $ID (won|lost)" T0 G=$(( 30 + 40 / ${SPEED:-1} )); T0=$(date +%s)
  # G: the result page opens about 38 s of GAME time after won / lost (music 35 s, fade, 2 s); 30 s real time alone ended a flight at speed 1 before it
  if [ "$MODE" = ckpt ]; then
    one run "$PLAY" "" "$E|MK $LOGID checkpoint $CKPT saved" 20
    (cd save/user_folders/csidl_5/Battlestations-Pacific && find . -type f -exec sha256sum {} +) > run/profile_files.txt 2>/dev/null
    one run2 "$PLAY_B" "resume=1" "$E" $G
  else one run "$PLAY" "" "$E" $G; fi
  sed -i "s/$(id -un)/user/g" run*/*.log run*/out.txt machine.txt 2>/dev/null        # no account name in logs that are kept
  # the log says everything it has to; pictures as JPEG (a fifth of the PNG), made here because the way home is slow
  python3 -I - "$R/shots" <<'Y' 2>/dev/null || true
import os, sys
try: from PIL import Image
except ImportError: sys.exit(0)
for d, _, fs in os.walk(sys.argv[1]):
    for f in fs:
        if f.endswith('.png'):
            p = os.path.join(d, f)
            try: Image.open(p).convert('RGB').save(p[:-4] + '.jpg', quality=88); os.remove(p)
            except Exception as e: print(p, e)
Y
  python3 -I shots.py "$R" > shots.txt 2>&1                 # one picture per stage + sheet: only these go home
  { echo "load $(cat /proc/loadavg) at the end $(date '+%F %T')"; } >> machine.txt
  echo "FLOWN $ID mode $MODE speed $SPEED in $(( $(date +%s) - T0 )) s, pictures $(find shots -type f | wc -l), $(cat run/rc.txt)$([ -f run/HANG ] && echo ' HANG')$([ -f run/ENDED ] && echo " ($(cat run/ENDED))")" > done.tmp; mv done.tmp done.txt
}
main "$@"
