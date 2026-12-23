#!/bin/bash
# bsp.sh - starts the Linux player of this folder.
#   ./bsp.sh [arguments of bsp_native]   first start: the self-test runs once and must pass; then bsp_native starts
#   ./bsp.sh --selftest                  lists what is missing here (package files, glibc, SDL2, Vulkan, Pulse), exit 1 if a FAIL line
# Needs python3 for the self-test (plain Ubuntu has it). Saves and logs of the player go to ~/.local/share/bsp (plan M6).
ROOT="$(cd "$(dirname "$(readlink -f "${BASH_SOURCE[0]}")")" && pwd)"
PY=""; for c in python3 python; do "$c" -c "" >/dev/null 2>&1 && { PY="$c"; break; }; done   # first one that really runs
export LD_LIBRARY_PATH="$ROOT/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export BSP_SHADER_CACHE_DIR="$ROOT/shader_cache"
export DXVK_WSI_DRIVER="${DXVK_WSI_DRIVER:-SDL2}"
selftest() {
    [ -n "$PY" ] || { echo "FAIL python3 not found (apt: python3); the self-test needs it"; return 1; }
    "$PY" -B -I "$ROOT/check/bsppkg.py" selftest "$ROOT"
}
if [ "$1" = "--selftest" ]; then selftest; exit $?; fi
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
# BSP_RENDER_OPTIONS (more renderer options, e.g. rt=shadows,upscaler=dlss).
GAME="${BSP_GAME_DIR:-$(sed -n 's/^game_dir=//p' "$STATE/bsp.conf" 2>/dev/null | tail -1)}"
if [ -z "$GAME" ] || [ ! -d "$GAME/scripts" ]; then
    echo "bsp.sh: no game folder${GAME:+ ($GAME has no scripts/)}: start with BSP_GAME_DIR=<folder of Battlestations Pacific's data> or put game_dir=<folder> in $STATE/bsp.conf"; exit 1
fi
RUN="${BSP_RUN_DIR:-$STATE/run}"; SAVE="${BSP_SAVE_DIR:-$STATE/save}"
mkdir -p "$RUN/clean" "$SAVE/user_folders/csidl_5/Battlestations-Pacific" || exit 1
cp "$ROOT/game/PATCHES.tsv" "$RUN/" && cp "$ROOT/game/clean/replace.ini" "$RUN/clean/" || exit 1
OPTS="$SAVE/user_folders/csidl_5/Battlestations-Pacific/options.txt"   # first start: the game asks a 0 x 0 device without one
[ -f "$OPTS" ] || printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > "$OPTS"
[ -f "$SAVE/xlive_stub.ini" ] || printf '[signin]\r\nmode=auto\r\n' > "$SAVE/xlive_stub.ini"   # no Xbox Live: the local profile signs in by itself (else the press-start screen waits)
if [ -z "$G64_D3D9_INI" ]; then
    OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,ocean_v5_region=1,ocean_v5_shore=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1,thin=2,post_sun=1"
    printf '[d3d9]\nrenderer=2\noffscreen=%s\nsync=0\nmsaa=1\nanalysis=%s\noptions=%s\n%b' "${BSP_OFFSCREEN:-0}" "$ROOT/game/analysis" "$OPT${BSP_RENDER_OPTIONS:+,$BSP_RENDER_OPTIONS}" "${BSP_D3D9_EXTRA:+$BSP_D3D9_EXTRA\n}" > "$RUN/d3d9.ini"
    export G64_D3D9_INI="$RUN/d3d9.ini"
fi
# DXVK of the package (stock 3.2.1 + two BSP patches, inert without their variables): DXVK_BSP_RT=1 only when the renderer options ask ray tracing
# (rt= not off), DXVK_NATIVE_NVX=1 + dxvk.conf dxgi.hideNvidiaGpu = False (NVIDIA only) only when they ask DLSS (upscaler=dlss). Otherwise none of
# them is set and DXVK makes the device stock DXVK makes (m7 frame hash check).
RO=",$(sed -n 's/^options=//p' "$G64_D3D9_INI" 2>/dev/null | tr '\n' ','),$(grep -E '^(rt|upscaler)=' "$G64_D3D9_INI" 2>/dev/null | tr '\n' ','),"
case "$RO" in *,rt=off,*|*,rt=0,*) ;; *,rt=*) export DXVK_BSP_RT="${DXVK_BSP_RT:-1}";; esac
case "$RO" in *,upscaler=dlss,*) export DXVK_NATIVE_NVX="${DXVK_NATIVE_NVX:-1}"
    if [ -e /proc/driver/nvidia/version ] && [ -z "$DXVK_CONFIG_FILE" ]; then printf 'dxgi.hideNvidiaGpu = False\n' > "$RUN/dxvk.conf"; export DXVK_CONFIG_FILE="$RUN/dxvk.conf"; fi;; esac
[ -f "$ROOT/game/clean/replace.ini" ] && [ -f "$ROOT/game/bsp_guest.exe" ] || { echo "bsp.sh: the package's game/ files are missing (bsp.sh --selftest)"; exit 1; }
# G64_HOME = the run folder, never the package: the program writes beside "its exe" (bsp_r4lib.log, shots, traces) and a written package
# fails its own selftest at the next start (22.12, found by the release flights). The package files it needs are named one by one below.
export G64_HOME="$RUN/" G64_GUEST="$ROOT/game/bsp_guest.exe" G64_INI="$ROOT/game/bsp_ultra.ini" G64_BASE="$GAME" G64_OVERLAY="$SAVE"
[ $# -gt 0 ] && export G64_ARGS="$*"
cd "$RUN" && exec "$ROOT/bin/bsp_native"
