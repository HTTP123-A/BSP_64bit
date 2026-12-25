#!/bin/bash
# player_fly.sh PKG OUT TREE [NAME...] - the flights of flights.txt: a player's way through the game, from the start to the game's OWN end (native Linux, hidden; not for a machine somebody plays on).
#   PKG = a package of m7_pack.sh, started through its bsp.sh; OUT = new folder of each flight OUT/NAME; TREE = the source tree; NAME... = only these (a flight "after:X" needs OUT/X flown before or with it)
#   BSP_GAME_DIR = game data (read only); GPUS="0 1 2"; JOBS=4; STAGGER=4 (seconds between two starts). Then: python3 -B tools/linuxfly/player/player_check.py OUT TREE
# A flight leaves input.txt (its steps), out.txt (the log), rc.txt (exit code, seconds), save/ and run/. Nothing outside OUT is written.
P=$(cd "${1:?package}" && pwd -P) || exit 2; mkdir -p "${2:?out}" && O=$(cd "$2" && pwd) || exit 2; T=$(cd "${3:?tree}" && pwd) || exit 2; shift 3
G=${BSP_GAME_DIR:?game data}; H=$T/tools/linuxfly/player; B=$T/src/x64/clean/linux/boot; read -ra GPU <<< "${GPUS:-0 1 2}"
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY G64_TEST G64_INPUT
trim() { local v="$1"; v="${v#"${v%%[![:space:]]*}"}"; printf %s "${v%"${v##*[![:space:]]}"}"; }
script_of() { (cd "$G" && find . -ipath "./scripts/missions/$1" | head -1); }              # the mission script as the data folder spells it
one() {   # NAME KIND TEST PARTS ARGS LIMIT GPU
    local n=$1 k=" $2 " t=$3 a=$5 s=$6 g=$7 d=$O/$1 t0 x=() sound=0 films=0 screen=1280x720x24 w p j="" rc
    mkdir -p "$d"
    for w in $k; do case $w in after:*) while [ ! -e "$O/${w#after:}/rc.txt" ]; do sleep 2; done; cp -rp "$O/${w#after:}/save" "$O/${w#after:}/run" "$d/"; rm -f "$d/run/running.lock";; esac; done
    local u=$d/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p "$d/run/boot" "$u"
    for p in ${4//+/ }; do cat "$H/steps/$p.txt" || { echo "no part $p" >> "$d/out.txt"; echo "rc=2 sec=0" > "$d/rc.txt"; return; }; done > "$d/input.txt"
    # "first": no options.txt, bsp.sh makes it as at a player's first start; "empty": one of 0 bytes, as a full disk or a crash left it. Every other flight begins with one that is there
    case $k in *' first '*) ;; *' empty '*) : > "$u/options.txt";; *) [ -f "$u/options.txt" ] || printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > "$u/options.txt";; esac
    for w in $k; do case $w in
        sound) sound=2;;  films) sound=2; films=1;;  wide) screen=1920x1080x24;;
        profile) printf '[signin]\r\nmode=alter\r\n' > "$d/save/xlive_stub.ini";;
        script:*) j=$(script_of "${w#script:}"); mkdir -p "$d/save/$(dirname "$j")"; cat "$G/$j" > "$d/save/$j";;   # the mission script the next tail goes behind (without it: Pearl)
        fires) [ -n "$j" ] || { j=$(script_of ijn/ijn_1_pearl.lua); mkdir -p "$d/save/$(dirname "$j")"; cat "$G/$j" > "$d/save/$j"; }; cat "$H/fires_tail.lua" >> "$d/save/$j";;
        ciws) cat "$T/tools/win4060/flights/ciws_tail.lua" >> "$d/save/$j";;    # after script:FILE: a ship with close-in guns is the player's, air raids at 70 and 110 s
        missiles) cat "$H/missiles_tail.lua" >> "$d/save/$j";;    # after script:FILE: two ships of each side with anti-ship missiles, led by the computer
        tail:save) j=$(script_of cotp-ijn/prcpijn/jm05.lua); mkdir -p "$d/save/$(dirname "$j")"; cat "$G/$j" "$B/m6_tail.lua" > "$d/save/$j"; x+=(G64_TEST_ENTER=76,79);;
        tail:continue) j=$(script_of cotp-ijn/prcpijn/jm05.lua); mkdir -p "$d/save/$(dirname "$j")"; cat "$G/$j" "$H/continue_tail.lua" > "$d/save/$j";;
        tail:*) [ -n "$j" ] || { j=$(script_of ijn/ijn_1_pearl.lua); mkdir -p "$d/save/$(dirname "$j")"; cat "$G/$j" > "$d/save/$j"; }; { printf '\nPLAYER_FLIGHT = "%s"\n' "${w#tail:}"; cat "$H/player_tail.lua"; } >> "$d/save/$j";;
    esac; done
    [ -n "$t" ] && x+=("G64_TEST=$t")
    case $k in *' readonly '*) printf '[signin]\r\nmode=auto\r\n' > "$d/save/xlive_stub.ini"; chmod -R a-w "$d/save";; esac
    local sig=""; case $k in *' term '*) sig=TERM;; *' kill '*) sig=KILL;; esac
    [ -z "$sig" ] || ( for _ in $(seq "$s"); do sleep 1; if grep -aq "INPUT mark ready for SIG$sig" "$d/out.txt" 2>/dev/null; then
        sleep 2; for w in /proc/[0-9]*; do [ "$(readlink "$w/exe" 2>/dev/null)" = "$P/bin/bsp_native" ] && tr '\0' '\n' < "$w/environ" 2>/dev/null | grep -qx "BSP_RUN_DIR=$d/run" && kill -$sig "${w#/proc/}"; done; break; fi; done ) &
    local bus; bus=$(nvidia-smi --query-gpu=uuid --format=csv,noheader | sed -n "$((g + 1))p" | sed 's/GPU-//; s/-//g'); t0=$(date +%s)
    env BSP_GAME_DIR="$G" BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json DXVK_FILTER_DEVICE_UUID=$bus CUDA_VISIBLE_DEVICES= \
        SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1 G64_LIVE_window=0 G64_LIVE_films=$films G64_LIVE_sound=$sound XDG_DATA_HOME="$d/state" BSP_RUN_DIR="$d/run" BSP_SAVE_DIR="$d/save" G64_LIMIT=$s G64_ARGS="$a" \
        G64_INPUT="$d/input.txt" "${x[@]}" ${FLY_ENV:-} nice -n 19 timeout -k 20 $((s + 120)) xvfb-run -a -n 200 -s "-screen 0 $screen" "$P/bsp.sh" >> "$d/out.txt" 2>&1; rc=$?
    echo "rc=$rc sec=$(($(date +%s) - t0)) gpu=$g" > "$d/rc.txt"; }
q=0; left=0; flown=" "
while IFS='|' read -r n k t i a s _; do
    n=$(trim "$n"); case $n in ''|'#'*) continue;; esac
    [ $# = 0 ] || case " $* " in *" $n "*) ;; *) continue;; esac
    [ -e "$O/$n" ] && { echo "$O/$n exists: left as it is"; continue; }
    k=$(trim "$k"); b=""; for w in $k; do case $w in after:*) b=${w#after:};; esac; done
    if [ -n "$b" ] && [ ! -e "$O/$b/rc.txt" ]; then case $flown in *" $b "*) ;; *) echo "$n NOT FLOWN: it goes on from $b, which is neither flown now nor finished in $O"; left=1; continue;; esac; fi
    while [ "$(jobs -rp | wc -l)" -ge "${JOBS:-4}" ]; do sleep 1; done
    flown="$flown$n "; one "$n" "$k" "$(trim "$t")" "$(trim "$i")" "$(trim "$a")" "$(trim "$s")" "${GPU[q % ${#GPU[@]}]}" & q=$((q + 1)); sleep "${STAGGER:-4}"
done < "$H/flights.txt"
wait; echo "FLOWN $q"; exit $left
