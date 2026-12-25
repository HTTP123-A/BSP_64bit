#!/bin/bash
# bsp.sh - starts the Linux player of this folder.
#   ./bsp.sh [arguments of bsp_native]   first start: the self-test runs once and must pass; then bsp_native starts
#   ./bsp.sh --monitor N [arguments]     this start on monitor N (0 = the main one); for every start: the line monitor=N of ~/.local/share/bsp/run/boot.ini
#   ./bsp.sh --selftest                  lists what is missing here (package files, glibc, SDL2, Vulkan, Pulse), exit 1 if a FAIL line
# Needs python3 for the self-test (plain Ubuntu has it). Saves and logs of the player go to ~/.local/share/bsp (plan M6).
ROOT="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" && pwd)"
PY=""; for c in python3 python; do "$c" -c "" >/dev/null 2>&1 && { PY="$c"; break; }; done   # first one that really runs
export LD_LIBRARY_PATH="$ROOT/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export BSP_SHADER_CACHE_DIR="$ROOT/shader_cache"
export DXVK_WSI_DRIVER="${DXVK_WSI_DRIVER:-SDL2}"
# NGX looks for the DLSS runtime (libnvidia-ngx-dlss.so.<version>) in this folder, the renderer passes it as NGX's feature path: lib/ of the package
# is what the folder beside the exe is on Windows (nvngx_dlss.dll). Missing file = DLSS unavailable, the renderer falls back (FSR 2 / TAA).
export BSP_DLSS_PATH="${BSP_DLSS_PATH:-$ROOT/lib}"
selftest() {
    [ -n "$PY" ] || { echo "FAIL python3 not found (apt: python3); the self-test needs it"; return 1; }
    "$PY" -B -I "$ROOT/check/bsppkg.py" selftest "$ROOT"
}
if [ "$1" = "--selftest" ]; then selftest; exit $?; fi
MONITOR=""; case "$1" in --monitor) MONITOR="${2:-?}"; shift; [ $# -gt 0 ] && shift;; --monitor=*) MONITOR="${1#*=}"; [ -n "$MONITOR" ] || MONITOR='?'; shift;; esac
STATE="${XDG_DATA_HOME:-$HOME/.local/share}/bsp"
MARK="$STATE/selftest_ok_$(sha256sum "$ROOT/MANIFEST.tsv" 2>/dev/null | cut -c1-16)"
if [ ! -f "$MARK" ]; then
    selftest || { echo "bsp.sh: the self-test found problems (above); fix them and start again"; exit 1; }
    mkdir -p "$STATE" && : > "$MARK"
fi
[ -d "$ROOT/game" ] || exec "$ROOT/bin/bsp_native" "$@"
# the real package (linux_m1 M7): bsp_native is the Linux boot of the game. The game folder (the player's own, read only, never in the package):
# BSP_GAME_DIR, else game_dir= in ~/.local/share/bsp/bsp.conf. Profile and saves: BSP_SAVE_DIR (default ~/.local/share/bsp/save).
# Run folder (PATCHES.tsv, clean/replace.ini, logs): BSP_RUN_DIR (default ~/.local/share/bsp/run). Game command line: the arguments ("skipLogos ...").
# d3d9.ini: G64_D3D9_INI if set, else written into the run folder: renderer on, BSP_OFFSCREEN=1 for runs without a screen, BSP_D3D9_EXTRA (lines),
# BSP_RENDER_OPTIONS (more renderer options, e.g. rt=shadows,upscaler=dlss). The player's settings: G64_USER_INI (default $RUN/boot/bsp_user.ini,
# written by the Options menu; its [render] keys go into options=, see below).
# lxparity 24.12: this script does the work of the Windows launcher (src/x64/boot/launcher.cpp): it reads the player's $RUN/boot.ini the same way and hands
# every key of it to the game. Written reasons for each difference: tools/checks/lx_parity.tsv; check: tools/checks/lx_parity.py (runs this script).
GAME="${BSP_GAME_DIR:-$(sed -n 's/^game_dir=//p' "$STATE/bsp.conf" 2>/dev/null | tail -1)}"
if [ -z "$GAME" ] || [ ! -d "$GAME/scripts" ]; then
    echo "bsp.sh: no game folder${GAME:+ ($GAME has no scripts/)}: start with BSP_GAME_DIR=<folder of Battlestations Pacific's data> or put game_dir=<folder> in $STATE/bsp.conf"; exit 1
fi
RUN="${BSP_RUN_DIR:-$STATE/run}"; SAVE="${BSP_SAVE_DIR:-$STATE/save}"
mkdir -p "$RUN/clean" "$RUN/boot" "$SAVE/user_folders/csidl_5/Battlestations-Pacific" || exit 1   # boot/: bsp_user.ini of the Options menu
# a folder of ours nobody may write in: the game waited for ever at its title, without "press Enter" (player flight of 25.12)
for d in "$RUN" "$SAVE"; do NOW="$(find "$d" -type d ! -writable -print -quit 2>/dev/null)"; [ -z "$NOW" ] || { echo "bsp.sh: the game cannot write into $NOW: give yourself the right to write there (chmod -R u+w \"$d\") and start again"; exit 1; }; done
# one game per run folder (launcher.cpp: the mutex "The game is already running."): two would write the same d3d9.ini, saves and logs. The game keeps fd 9
# open, so the lock holds as long as it runs, however it was started
exec 9>"$RUN/running.lock"
if command -v flock >/dev/null 2>&1 && ! flock -n 9; then echo "bsp.sh: the game is already running (run folder $RUN)."; exit 1; fi
PLAYER=1; if [ "${BSP_OFFSCREEN:-0}" != 0 ] || [ "$G64_LIVE_window" = 0 ]; then PLAYER=0; fi   # 0: a hidden run of a test: no sound, no films, no VSync, no message box
BOOT="$RUN/boot.ini"
if [ $PLAYER = 1 ] && [ ! -f "$BOOT" ]; then cat > "$BOOT" <<'END'
; Settings of the Linux game (the lines of the Windows boot.ini). Edit with a text editor, then start the game again.
; The game folder is not set here but in bsp.conf, one folder up (game_dir=).
; 1 = on, 0 = off
window=1
input=1
pad=1
sound=1
films=1
; monitor: the screen the game opens on. 0 = the main one, 1, 2 ... = the others; bsp.sh prints the list at every start.
; For one start only: ./bsp.sh --monitor 1
monitor=0
; sync: 1 = wait for the display (no tearing). msaa: anti-aliasing 1, 2, 4
renderer=2
sync=1
msaa=4
; 1 = show a line of numbers at the top right: build, speed, frames per second, CPU, graphics card. 0 = off (default).
; The game writes this line itself: Options > Game > Performance Overlay. Scroll Lock shows / hides it for one run.
perf_overlay=0
; Frame rate (the game speed is the same at every frame rate; also in the game: Options > Video).
; fps_cap: 60, 75, 120, 144, 165 or 0 = no cap. vsync: 0 = off, 1 = on (no tearing), 2 = adaptive (on, but a late frame is shown at once).
; Without a vsync= line the line sync= above decides (1 = on). The game's Video menu writes both lines here.
[video]
fps_cap=60
END
fi
# a boot.ini from before 25.12 gets the line of the monitor, with its comment, behind films= (or at the end); nothing else of the file changes
if [ $PLAYER = 1 ] && ! grep -q '^[[:space:]]*monitor[[:space:]]*=' "$BOOT"; then
    M1='; monitor: the screen the game opens on. 0 = the main one, 1, 2 ... = the others; bsp.sh prints the list at every start.'
    M2='; For one start only: ./bsp.sh --monitor 1'; E=""; grep -q $'\r$' "$BOOT" && E=$'\r'
    if awk -v a="$M1$E" -v b="$M2$E" -v c="monitor=0$E" '{ print } !d && /^films=/ { print a; print b; print c; d = 1 } END { if (!d) { print a; print b; print c } }' "$BOOT" > "$BOOT.new"; then cat "$BOOT.new" > "$BOOT"; fi
    rm -f "$BOOT.new"
fi
# boot.ini as ini() of launcher.cpp reads it: sections do not count, the last line of a key wins, blanks round key and value (and the CR) go
declare -A K=()
if [ -f "$BOOT" ]; then
    trim() { T="${1#"${1%%[![:space:]]*}"}"; T="${T%"${T##*[![:space:]]}"}"; }
    while IFS= read -r l || [ -n "$l" ]; do
        case "$l" in ';'*|'['*) continue;; *=*) ;; *) continue;; esac
        trim "${l%%=*}"; k="$T"; trim "${l#*=}"; [ -n "$k" ] && K["$k"]="$T"
    done < <(sed $'1s/^\xEF\xBB\xBF//' "$BOOT")
fi
has() { [ -n "${K[$1]+x}" ]; }                          # the line is there
get() { G="${K[$1]:-$2}"; }                             # G = the value, or $2 when the line is missing or empty
# the monitor: --monitor of this start, else boot.ini's line. The list as SDL has it (the game asks the same SDL): number, name, size, corner on the desktop
get monitor 0; [ -n "$MONITOR" ] && G="$MONITOR"; MON="$G"; MSIZE=""
if [ $PLAYER = 1 ]; then
    LIST=$([ -n "$PY" ] && "$PY" -I -c 'import ctypes as c
s = c.CDLL("libSDL2-2.0.so.0"); m = (c.c_int * 8)(); b = (c.c_int * 4)(); s.SDL_GetDisplayName.restype = c.c_char_p
if s.SDL_Init(0x20) == 0:
    for i in range(s.SDL_GetNumVideoDisplays()):
        if s.SDL_GetDesktopDisplayMode(i, m) == 0 and s.SDL_GetDisplayBounds(i, b) == 0: print(i, m[1], m[2], b[0], b[1], (s.SDL_GetDisplayName(i) or b"?").decode("utf-8", "replace"))' 2>/dev/null)
    if [ -n "$LIST" ]; then
        if ! grep -q "^$MON " <<< "$LIST" || ! [[ "$MON" =~ ^[0-9]+$ ]]; then echo "bsp.sh: monitor $MON is not there, the game opens on the main one (0)"; MON=0; fi
        while read -r i w h x y name; do echo "MONITOR $i  $name, $w x $h at $x,$y$([ "$i" = 0 ] && echo ', the main one')$([ "$i" = "$MON" ] && echo '   <- the game')"; done <<< "$LIST"
        MSIZE=$(awk -v m="$MON" '$1 == m && $2 >= 640 && $3 >= 480 { print $2, $3 }' <<< "$LIST")
    fi
fi
[[ "$MON" =~ ^[0-9]+$ ]] || MON=0
# live switches (imports/live.h): the launcher's lines. sound=0 -> 2: the mixer runs without a device, as on Windows. A G64_LIVE_<key> variable wins
{ echo own_folders=1
  for n in window input pad sound films posted; do
    d=1; [ $n = posted ] && d=0; get $n $d; [ $n = sound ] && [ "$G" = 0 ] && G=2
    case $PLAYER$n in 0window|0sound|0films) G=0;; esac
    echo "$n=$G"; done
  echo "monitor=$MON"
  has sound_log && echo "sound_log=${K[sound_log]}"; } > "$RUN/boot/live.ini"
# writable copies, whatever the package's files are: a package of read-only files (0444) gave a read-only copy, and the second start ended here (until 25.12)
cp -f --no-preserve=mode "$ROOT/game/PATCHES.tsv" "$RUN/" && cp -f --no-preserve=mode "$ROOT/game/clean/replace.ini" "$RUN/clean/" || exit 1
OPTS="$SAVE/user_folders/csidl_5/Battlestations-Pacific/options.txt"   # first start: the game asks a 0 x 0 device without one
# lxmsaa 23.12: "Antialias N" is the samples the game asks for its surfaces; the player's choice is Options > Graphics > Anti-aliasing (bsp_user.ini msaa=)
# and the renderer takes the smaller, so the game asks 8 as on Windows. Before 23.12 this script wrote "Antialias 0" for everybody: such a file is moved
# to 8 once; antialias_by_player marks that from then on the line is the player's (Off in the game's own Video page stays off).
AABY="$SAVE/antialias_by_player"
# 0 bytes (a crash, or the disk was full while this script wrote it): begin anew; the game would take its bare defaults, 640 x 480 without anti-aliasing
[ -s "$OPTS" ] || rm -f "$OPTS"
if [ -f "$OPTS" ] && [ ! -f "$AABY" ]; then sed -i 's/^Antialias 0\(\r\{0,1\}\)$/Antialias 8\1/' "$OPTS" && : > "$AABY"; fi
# full screen in the desktop's size, as the Windows launcher sets it (there at every start; here once, so that a size or a window the player picks in the
# game's Video page stays). An options.txt with this script's old default (a 1280 x 720 window for everybody, until 24.12) is moved once; screen_by_player
# marks that. Without a screen to ask: the old default. Hidden runs keep their options.txt and make the old one.
SCBY="$SAVE/screen_by_player"; FULL=0; SIZE="1280 720"
# another monitor than at the last start: the size of that one (the size the player last had there, else the monitor's own); the other's is kept in the
# mark: a line "<monitor> <width> <height>" each, "last <monitor>". An empty mark (until 25.12): the size of monitor 0
if [ $PLAYER = 1 ] && [ -n "$MSIZE" ]; then
    size() { sed -n 's/\r*$//;s/^Resolution \([0-9]* [0-9]*\)$/\1/p' "$OPTS" 2>/dev/null | tail -1; }
    FULL=1; SIZE="$MSIZE"   # for an options.txt made below: at the first start, and after the player deleted it
    if [ ! -f "$SCBY" ]; then
        if [ -f "$OPTS" ] && grep -q $'^Fullscreen 0\r*$' "$OPTS" && grep -q $'^Resolution 1280 720\r*$' "$OPTS"; then sed -i "s/^Fullscreen 0/Fullscreen 1/;s/^Resolution 1280 720/Resolution $MSIZE/" "$OPTS"; fi
        echo "last $MON" > "$SCBY"
    else
        WAS=$(sed -n 's/^last \([0-9]*\)$/\1/p' "$SCBY" | tail -1); WAS="${WAS:-0}"
        if [ "$WAS" != "$MON" ]; then
            NOW=$(size); NEW=$(sed -n "s/^$MON \([0-9]* [0-9]*\)$/\1/p" "$SCBY" | tail -1); NEW="${NEW:-$MSIZE}"; KEEP=$(grep -E '^[0-9]+ [0-9]+ [0-9]+$' "$SCBY" | grep -v "^$WAS ")
            { [ -n "$KEEP" ] && echo "$KEEP"; [ -n "$NOW" ] && echo "$WAS $NOW"; echo "last $MON"; } > "$SCBY"
            [ -n "$NOW" ] && sed -i "s/^Resolution [0-9]* [0-9]*/Resolution $NEW/" "$OPTS"; SIZE="$NEW"
        fi
    fi
fi
# bsp_ultra.ini as on Windows (clean/own/ultra_x64.cpp PortIniPath): the player's own in the save folder, else the game folder's, else the package's
INI=""; for d in "$SAVE" "$GAME"; do [ -n "$INI" ] || INI=$(find -L "$d" -maxdepth 1 -type f -iname bsp_ultra.ini 2>/dev/null | sort | head -1); done
# its [loc] language= is the language of a new player (on Windows the first options.txt names none, and the game takes the first of its list, which is that one)
LOC=$(sed -n '/^\[loc\]/I,/^\[/s/^[[:space:]]*language[[:space:]]*=[[:space:]]*\([[:alnum:]_]*\).*/\1/Ip' "${INI:-$ROOT/game/bsp_ultra.ini}" 2>/dev/null | head -1)
[ -f "$OPTS" ] || { : > "$AABY"; printf 'Language '"${LOC:-englishauthentic}"'\r\nFullscreen '$FULL'\r\nResolution '"$SIZE"'\r\nVsync 0\r\nShaderModel 2\r\nAntialias 8\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > "$OPTS.new" 2>/dev/null && mv -f "$OPTS.new" "$OPTS" || rm -f "$OPTS.new"; }   # whole or not at all
# who plays: the profile screen at "press Enter", as on Windows (imp_xlive.cpp). Until 24.12 this script wrote mode=auto for everybody (no screen, one
# profile): its own file goes away for a player, the saves of then (save/0) are the first profile on the screen. Runs without a hand sign in by themselves
STUB="$SAVE/xlive_stub.ini"
if [ $PLAYER = 1 ] && [ -z "$G64_TEST$G64_INPUT" ]; then printf '[signin]\r\nmode=auto\r\n' | cmp -s - "$STUB" 2>/dev/null && rm -f "$STUB"
else [ -f "$STUB" ] || printf '[signin]\r\nmode=auto\r\n' > "$STUB"; fi
if [ -z "$G64_D3D9_INI" ]; then
    OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,ocean_v5_region=1,ocean_v5_shore=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1,thin=2,post_sun=1,ocean_v5_look=0,look_smoke=0,look_terrain=0"
    # linuxopts 23.12: the player's picture settings of Options > Graphics / Sea and weather ([render] of G64_USER_INI or $RUN/boot/bsp_user.ini, which the game's menu
    # writes: clean/own/menu/options/video_page.cpp) follow OPT, as d3d9/ring.cpp user_render_options() does on Windows (no value with a comma);
    # BSP_RENDER_OPTIONS after them (a later key wins). Options > Game > Performance Overlay: perf_overlay=1 in $RUN/boot.ini -> overlay=1 (the
    # Windows launcher's rule, clean/own/menu/options/perf_overlay_option.cpp writes the line)
    UOPT=$(sed -n '/^\[render\]/I,/^\[/{s/\r$//;/^\[/d;/^[;#]/d;s/[[:space:]]//g;/^[^,]*=[^,]*$/p}' "${G64_USER_INI:-$RUN/boot/bsp_user.ini}" 2>/dev/null | paste -sd, -)
    POV=$(sed -n 's/\r$//;s/^perf_overlay=//p' "$RUN/boot.ini" 2>/dev/null | tail -1)
    # msaa= is a cap over the menu's Anti-aliasing: written only when the player put msaa=N in $RUN/boot.ini (the Windows launcher's line), never by this
    # script (msaa=1 stood here until 23.12, copied from the hidden picture checks m2_boot.sh, and made the menu row do nothing; check: clean/tests/msaa)
    CAP=$(sed -n 's/\r$//;s/^msaa=\([0-9][0-9]*\)$/\1/p' "$RUN/boot.ini" 2>/dev/null | tail -1)
    # the other lines are the launcher's, with its defaults. A line of BSP_D3D9_EXTRA wins over the same key written here (the game reads the first one).
    # Hidden runs: no VSync and no [video], so that a measurement is not held at the frame cap's rate by a screen
    EX=$(printf '%b' "$BSP_D3D9_EXTRA"); put() { grep -q "^$1=" <<< "$EX" || printf '%s=%s\n' "$1" "$2"; }
    get sync 1; get vsync "$G"; VS="$G"; [ $PLAYER = 1 ] || VS=0; get options "$OPT${UOPT:+,$UOPT}"; ALLOPT="$G"
    { echo '[d3d9]'; get renderer 2; put renderer "$G"; put offscreen "${BSP_OFFSCREEN:-0}"; if [ "$VS" = 0 ]; then put sync 0; else put sync 1; fi
      put analysis "$ROOT/game/analysis"; put options "$ALLOPT${BSP_RENDER_OPTIONS:+,$BSP_RENDER_OPTIONS}"
      [ -n "$CAP" ] && put msaa "$CAP"; [ "$POV" = 1 ] && put overlay 1
      # the renderer beside the game on its own thread, no frame packet (no renderer of today opens one: every draw was offered in vain), as on Windows.
      # short_path / short_many (the launcher: 1 and 5) only when the player writes them: no Linux flight has compared them yet (short_many_check=1)
      get render_thread 1; put render_thread "$G"; get packet 0; put packet "$G"
      for n in short_path short_many short_many_check same_sets lose_frame upscaler upscaler_quality post_sun sun_glare sun_rays sun_sea; do has $n && put $n "${K[$n]}"; done
      [ -n "$EX" ] && printf '%s\n' "$EX"
      if [ $PLAYER = 1 ] && ! grep -q '^\[video\]' <<< "$EX"; then get fps_cap 60; printf '[video]\nfps_cap=%s\nvsync=%s\n' "$G" "$VS"; fi
      true; } > "$RUN/d3d9.ini"
    export G64_D3D9_INI="$RUN/d3d9.ini"
fi
# DXVK of the package (stock 3.2.1 + two BSP patches, inert without their variables): DXVK_BSP_RT=1 only when the renderer options ask ray tracing
# (rt= not off), DXVK_NATIVE_NVX=1 + dxvk.conf dxgi.hideNvidiaGpu = False (NVIDIA only) only when they ask DLSS (upscaler=dlss or 4, or dlss= a level
# the renderer takes: quality|balanced|performance|1..3, temporal_core.h parseDlss). Otherwise none of them is set and DXVK makes the device stock
# DXVK makes (m7 frame hash check). A key's LAST value counts, as in the renderer (the player's dlss=quality, then BSP_RENDER_OPTIONS dlss=off: off).
RO="$(sed -n 's/^options=//p' "$G64_D3D9_INI" 2>/dev/null | tr '\n' ','),$(grep -E '^(rt|upscaler|dlss)=' "$G64_D3D9_INI" 2>/dev/null | tr -d '\r' | tr '\n' ',')"
last() { tr ',' '\n' <<< "$RO" | sed -n "s/^$1=//p" | tail -1 | tr 'A-Z' 'a-z' | tr -d ' \t'; }
case "$(last rt)" in ''|off|0) ;; *) export DXVK_BSP_RT="${DXVK_BSP_RT:-1}";; esac
case "$(last upscaler),$(last dlss)" in dlss,*|4,*|*,quality|*,balanced|*,performance|*,[123]) export DXVK_NATIVE_NVX="${DXVK_NATIVE_NVX:-1}"
    if [ -e /proc/driver/nvidia/version ] && [ -z "$DXVK_CONFIG_FILE" ]; then printf 'dxgi.hideNvidiaGpu = False\n' > "$RUN/dxvk.conf"; export DXVK_CONFIG_FILE="$RUN/dxvk.conf"; fi;; esac
[ -f "$ROOT/game/clean/replace.ini" ] && [ -f "$ROOT/game/bsp_guest.exe" ] || { echo "bsp.sh: the package's game/ files are missing (bsp.sh --selftest)"; exit 1; }
# G64_HOME = the run folder, never the package: the program writes beside "its exe" (bsp_r4lib.log, shots, traces) and a written package
# fails its own selftest at the next start (22.12, found by the release flights). The package files it needs are named one by one below.
export G64_HOME="$RUN/" G64_GUEST="$ROOT/game/bsp_guest.exe" G64_INI="${INI:-$ROOT/game/bsp_ultra.ini}" G64_BASE="$GAME" G64_OVERLAY="$SAVE"
# the module switches a player may set in boot.ini, behind the package's (the later line wins; launcher.cpp writes the same)
if has less_draws; then printf '\r\nless_draws=%s\r\n' "${K[less_draws]}" >> "$RUN/clean/replace.ini"; fi
if has flags_gpu || has flags_quality; then
    { printf '\r\n[flags]\r\n'; for n in flags_gpu flags_quality; do has $n && printf '%s=%s\r\n' $n "${K[$n]}"; done; true; } >> "$RUN/clean/replace.ini"; fi
if [ $# -gt 0 ]; then export G64_ARGS="$*"; elif [ -z "${G64_ARGS+x}" ] && has args; then export G64_ARGS="${K[args]}"; fi
if [ -z "$G64_LIMIT" ] && has limit; then export G64_LIMIT="${K[limit]}"; fi
# the build's name for the performance overlay (overlay_lib.inl; pack_player.py writes bin\build.txt): the package folder (L20.11) and the tree it came from
echo "$(basename "$ROOT") $(sed -n 's/^tree \([0-9a-f]\{8\}\).*/\1/p' "$ROOT/BUILD.txt" 2>/dev/null)" > "$RUN/build.txt"
cd "$RUN" || exit 1
for f in guest64.log engine.log out.txt; do   # the logs of the last 5 runs stay: this one and .previous1 (the one before) to .previous4
    for i in 3 2 1; do [ -f "$f.previous$i" ] && mv -f "$f.previous$i" "$f.previous$((i + 1))"; done; [ -f "$f" ] && mv -f "$f" "$f.previous1"; done
if [ $PLAYER = 0 ] || [ -n "$G64_TEST" ]; then exec "$ROOT/bin/bsp_native"; fi
# a player's start: stdout to out.txt, and what went wrong is said (launcher_main): on the terminal and in a box, unless boot.ini has box=0
rm -f start.txt; "$ROOT/bin/bsp_native" > out.txt 2>&1 &
P=$!; trap 'kill -TERM $P 2>/dev/null' TERM INT HUP   # the game ends in order (exit code 98), also at Ctrl+C
NOPIC=""
for ((t = 0; t < 90; ++t)); do   # a renderer that does not start would only be a black screen
    kill -0 $P 2>/dev/null || break
    if grep -qaE 'the renderer did not start|no renderer linked' guest64.log 2>/dev/null; then NOPIC=1; kill -TERM $P; break; fi
    sleep 1
done
while :; do wait $P; CODE=$?; kill -0 $P 2>/dev/null || break; done   # a signal ends wait, not the game
if [ -z "$NOPIC" ] && { [ $CODE = 0 ] || [ $CODE = 98 ] || [ $CODE = 99 ]; }; then exit $CODE; fi   # 98: asked to end from outside, 99: limit= was reached; no error
if [ -n "$NOPIC" ]; then MSG="Cannot start the renderer (Vulkan). Update the graphics card driver and try again. Details: $RUN/bsp_r4lib.log"; [ $CODE = 0 ] || [ $CODE = 98 ] && CODE=1
else MSG="The game stopped because of an error (code $CODE). $(grep -a 'STOP: ' guest64.log 2>/dev/null | tail -1 | sed 's/.*STOP: //' | cut -c1-300)
Please send the folder: $RUN"; fi
echo "bsp.sh: $MSG" | tee start.txt >&2
get box 1; exec 9>&-   # the box does not hold the lock
if [ "$G" != 0 ] && [ -n "$DISPLAY$WAYLAND_DISPLAY" ]; then
    if command -v zenity >/dev/null 2>&1; then zenity --error --no-markup --width=600 --title="Battlestations Pacific" --text="$MSG" 2>/dev/null
    elif command -v kdialog >/dev/null 2>&1; then kdialog --title "Battlestations Pacific" --error "$MSG" 2>/dev/null
    elif command -v xmessage >/dev/null 2>&1; then xmessage "$MSG" 2>/dev/null
    elif command -v notify-send >/dev/null 2>&1; then notify-send "Battlestations Pacific" "$MSG"; fi
fi
exit $CODE
