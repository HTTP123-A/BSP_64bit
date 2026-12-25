#!/bin/bash
# linux_fly.sh PKG OUT TREE [NAME...] - the flights of linux_flights.txt with the call counter, hidden, many at once (A40, native Linux; not for a machine somebody plays on).
#   PKG = a package of m7_pack.sh, TREE = the source tree (for the input scripts and the checks), OUT = new folder of each flight OUT/NAME, NAME... = only these.
#   BSP_GAME_DIR = game data (read only); COUNT = count_calls.txt to use (made by linux_coverage.py count-list); GPUS="0 1 2"; JOBS=12; STAGGER=4 (seconds between two starts)
#   GCDA=1 with the package of linux_gcov.sh: the .gcda files of the flight go to OUT/NAME/gcda
# A hidden window (G64_LIVE_window=0, since lxparity) never has the focus, and SDL drops the pad then (R_m3 "right trigger never seen", 25.12): hence SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS.
# Every flight: run/boot/count_calls.txt is there before the start -> run/boot/calls.txt at the end; G64_ROWS_LIST -> rows_list.txt; out.txt = the log, rc.txt = its end.
P=$(cd "${1:?package}" && pwd) || exit 2; mkdir -p "${2:?out}" && O=$(cd "$2" && pwd) || exit 2; T=$(cd "${3:?tree}" && pwd) || exit 2; shift 3
G=${BSP_GAME_DIR:?game data}; C=$(readlink -f "${COUNT:?count_calls.txt}"); H=$T/src/x64/clean/linux/boot; R=$T/tools/retire; read -ra GPU <<< "${GPUS:-0 1 2}"
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY G64_TEST G64_INPUT
trim() { local v="$1"; v="${v#"${v%%[![:space:]]*}"}"; printf %s "${v%"${v##*[![:space:]]}"}"; }
one() {   # NAME KIND TEST INPUT ARGS LIMIT GPU
    local n=$1 k=$2 t=$3 i=$4 a=$5 s=$6 g=$7 d=$O/$1 t0=$(date +%s) x=() sound=0
    mkdir -p "$d/run/boot" "$d/save"; cp "$C" "$d/run/boot/count_calls.txt"
    if [ "$k" = load ]; then   # the profile of the save flight, once that is over
        while [ ! -e "$O/S_SAVE/rc.txt" ]; do sleep 2; done; cp -r "$O/S_SAVE/save/." "$d/save/"; fi
    if [ "$k" = save ]; then local j; j=$(cd "$G" && find . -ipath './scripts/missions/cotp-ijn/prcpijn/jm05.lua' | head -1); mkdir -p "$d/save/$(dirname "$j")"; cat "$G/$j" "$H/m6_tail.lua" > "$d/save/$j"; fi
    case $k in save|load) x+=(G64_TEST_ENTER=76,79);; esac
    [ -n "$t" ] && x+=("G64_TEST=$t"); [ "$n" = R_m4 ] && sound=2
    if [ -n "$i" ]; then [ -f "$R/$i" ] && x+=("G64_INPUT=$R/$i") || x+=("G64_INPUT=$H/$i"); fi
    case $n in X_*) mkdir -p "$d/shots"; x+=("BSP_D3D9_EXTRA=shot_every=120\nshot_dir=$d/shots");; esac
    [ -n "$GCDA" ] && x+=("GCOV_PREFIX=$d/gcda")
    local bus; bus=$(nvidia-smi --query-gpu=uuid --format=csv,noheader | sed -n "$((g + 1))p" | sed 's/GPU-//; s/-//g')
    env BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json DXVK_FILTER_DEVICE_UUID=$bus CUDA_VISIBLE_DEVICES= \
        SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1 G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=$sound XDG_DATA_HOME=$d/state BSP_RUN_DIR=$d/run BSP_SAVE_DIR=$d/save G64_ROWS_LIST=$d/rows_list.txt G64_LIMIT=$s G64_ARGS="$a" "${x[@]}" ${FLY_ENV:-} \
        nice -n 19 timeout -k 20 $((s + 120)) xvfb-run -a -n 200 -s "-screen 0 1280x720x24" "$P/bsp.sh" > "$d/out.txt" 2>&1
    echo "rc=$? sec=$(($(date +%s) - t0)) gpu=$g" > "$d/rc.txt"; }
q=0; saved=; left=0
[ -e "$O/S_SAVE/rc.txt" ] && saved=1
while IFS='|' read -r n k t i a s _; do
    n=$(trim "$n"); case $n in ''|'#'*) continue;; esac
    [ $# = 0 ] || case " $* " in *" $n "*) ;; *) continue;; esac
    [ -e "$O/$n" ] && { echo "$O/$n exists: left as it is"; continue; }
    [ "$(trim "$k")" = load ] && [ -z "$saved" ] && { echo "$n NOT FLOWN: it loads the save of S_SAVE, which is neither flown now nor finished in $O"; left=1; continue; }
    [ "$(trim "$k")" = save ] && saved=1
    while [ "$(jobs -rp | wc -l)" -ge "${JOBS:-12}" ]; do sleep 1; done
    one "$n" "$(trim "$k")" "$(trim "$t")" "$(trim "$i")" "$(trim "$a")" "$(trim "$s")" "${GPU[q % ${#GPU[@]}]}" & q=$((q + 1)); sleep "${STAGGER:-4}"
done < "$R/linux_flights.txt"
wait; echo "FLOWN $q"; exit $left
