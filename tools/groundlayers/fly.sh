#!/bin/bash
# fly.sh NAME JOBDIR - one hidden flight on big (or any Linux host with a package): ground layers. JOBDIR: job.env, head.lua (RW = ..), save/ (overlay).
#   job.env: MISSION SCRIPT(path in the game data) PLAY BURST="clock:secs" [W H LIMIT EVERY ROPT="k=v,.." RENDER="k=v .." PKG GAME TEST_EXTRA KEEP=1]
set -u; N=${1:?name}; J=$(realpath ${2:?jobdir}); H=$(cd "$(dirname "$0")" && pwd); BASE=$(dirname "$H"); O=$BASE/runs/$N
W=3840; HH=2160; LIMIT=600; EVERY=1; ROPT=; RENDER=; PKG=$HOME/bsp_release/current; GAME=$HOME/bsp_ci/game_data; TEST_EXTRA=; BURST=; MSAA=4
. $J/job.env
# may a hidden game run here? Where the owner has a desktop (the playguard folder is there): only if he does not play AND has not touched mouse or keyboard for 10 minutes. No answer = he is there.
idle() { local t; t=$(DBUS_SESSION_BUS_ADDRESS=unix:path=/run/user/$(id -u)/bus gdbus call --session --timeout 5 --dest org.gnome.Mutter.IdleMonitor --object-path /org/gnome/Mutter/IdleMonitor/Core --method org.gnome.Mutter.IdleMonitor.GetIdletime 2>/dev/null | grep -oE '[0-9]+\)?,' | tr -dc 0-9); [ "${t:-0}" -ge 600000 ]; }
guard() { [ -d $HOME/bsp_ci/playguard ] || return 0; idle || return 1; local i; for i in 1 2 3; do python3 -B $HOME/bsp_ci/playguard/playing_linux.py --quiet > /dev/null 2>&1; [ $? = 1 ] && return 0; sleep 0.7; done; return 1; }   # another hidden game that just starts cannot be read for a moment: 0 = free
guard || { echo "RUN REFUSED $N: the owner is at the machine"; exit 75; }
for i in $(seq 120); do [ $(pgrep -xc bsp_native) -lt ${MAXG:-2} ] && break; sleep 5; done; [ $(pgrep -xc bsp_native) -lt ${MAXG:-2} ] || { echo "RUN REFUSED $N: two games run already"; exit 75; }
rm -rf ${O:?}; mkdir -p $O/shots $O/run/boot $O/save; [ -d $J/save ] && cp -r $J/save/. $O/save/
if [ -n "${SCRIPT:-}" ]; then F=$(find $GAME -ipath "$GAME/$SCRIPT" | head -1); [ -f "$F" ] || { echo "no $SCRIPT"; exit 2; }; R=${F#$GAME/}; mkdir -p $O/save/$(dirname $R); { cat "$F"; echo; cat $J/head.lua $H/film.lua; } > $O/save/$R; fi
P5=$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5; : > $O/save/antialias_by_player
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 8\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $HH > $P5/options.txt
[ -z "$RENDER" ] || { printf '[render]\r\n'; for kv in $RENDER; do printf '%s\r\n' "$kv"; done; } > $O/run/boot/bsp_user.ini
SX="msaa=$MSAA${PROBE:+\\nprobe=$PROBE}"; [ -z "$BURST" ] || SX="$SX\nburst_clock=${BURST%:*}\nburst_secs=${BURST#*:}\nburst_every=$EVERY"; SX="$SX\nshot_dir=$O/shots"
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY; T0=$(date +%s)
env BSP_GAME_DIR=$GAME BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 \
  XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save BSP_D3D9_EXTRA="$SX" ${ROPT:+BSP_RENDER_OPTIONS="$ROPT"} G64_LIMIT=$LIMIT G64_ARGS="skipLogos skipTitle" \
  G64_TEST="mission=$MISSION;play=$PLAY;end=1$TEST_EXTRA" ${ENVX:-} \
  setsid nice -n 19 timeout -k 20 $((LIMIT + 100)) xvfb-run -a -n 200 -s "-screen 0 ${W}x${HH}x24" $PKG/bsp.sh > $O/out.txt 2>&1 &
GP=$!
while kill -0 $GP 2>/dev/null; do sleep 4; guard || { echo "the owner is back: flight $N stopped"; kill -TERM -- -$GP; sleep 5; kill -KILL -- -$GP; }; done; wait $GP; RC=$?
rm -rf $O/state
echo "RUN $N rc $RC $(($(date +%s) - T0)) s $(ls $O/shots | wc -l) pictures $(head -1 $PKG/BUILD.txt | cut -c1-30) ropt '$ROPT' render '$RENDER'"
grep -ahE '\] lua: RW|STOP:|guest fault|QUIT: code|frametime session' $O/run/guest64.log $O/run/bsp_r4lib.log $O/out.txt | cut -c1-200 | tail -${TAILN:-14}
