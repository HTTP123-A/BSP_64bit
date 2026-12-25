#!/bin/bash
# pwpolish_lx_run.sh MODE RUN SCENE [PKG GAME SPEED PLAY SHOT] - the part of PWPOLISH_LX.sh that runs ON pctest (streamed there, never on big).
#   MODE  need  : stdin = "md5<TAB>path" of the stage's overlay -> prints the paths whose file in GAME is missing or different ("NEED <path>")
#         prep  : stdin = tar of those files + the flight script -> <run>/save (the user overlay), options, Lua syntax check, package self-test. No game.
#         fly   : the hidden flight (private Xvfb from -n 200, card off screen, no sound); ends at PLAY mission seconds or 30 s after "NEWMIS PW02 won|lost"
#         clean : removes save, state and the pictures' cache of this run (logs + shots stay), or the whole run folder when nothing was flown
# RUN = PWPLX_<name>: everything lies in ~/bsp_kit/logs/runs/<RUN> (STORAGE_POLICY.md); a run folder is only touched when its OWNED file holds RUN.
set -u; MODE=${1:?mode}; N=${2:?run}; SC=${3:?scene}; PK=${4:-}; G=${5:-}; SPEED=${6:-2}; PLAY=${7:-330}; SHOT=${8:-4}
die() { echo "PWPLX INFRA $*"; exit 2; }
[ "$(hostname)" = "${PWPLX_HOST:-pctest}" ] || die "this is $(hostname), not pctest"
case "$N" in PWPLX_?*) ;; *) die "run name '$N'";; esac; case "$N" in *[!A-Za-z0-9_]*) die "run name '$N'";; esac
R=$HOME/bsp_kit/logs/runs; O=$R/$N
case "$PK" in ''|/*) ;; *) PK=$HOME/$PK;; esac; case "$G" in ''|/*) ;; *) G=$HOME/$G;; esac
case $SC in jm05) MI=JM05; S=scripts/missions/cotp-ijn/prcpijn/jm05.lua;; pw02) MI=PW02; S=scripts/missions/newmis/pw_p02_chumonchin_chan.lua;; *) die "scene '$SC'";; esac
owned() { [ -d "$O" ] && [ ! -L "$O" ] && [ "$(cat "$O/OWNED" 2>/dev/null)" = "$N" ] && [ "$(cd "$O" && pwd -P)" = "$(cd "$R" && pwd -P)/$N" ]; }
case $MODE in
need) [ -d "$G/scripts" ] || die "no game data $G"
  python3 -B -c '
import hashlib, os, sys
g = sys.argv[1]; have = {}
for a, _, fs in os.walk(g):
    for f in fs: p = os.path.join(a, f); have[os.path.relpath(p, g).replace(os.sep, "/").lower()] = p
n = 0
for line in sys.stdin:
    if "\t" not in line: continue
    h, rel = line.rstrip("\r\n").split("\t")[:2]; p = have.get(rel.lower())
    if p is None or hashlib.md5(open(p, "rb").read()).hexdigest() != h: print("NEED", rel); n += 1
print("NEEDED", n, "files; game data", g, len(have), "files")' "$G";;
prep) [ -x "$PK/bsp.sh" ] || die "no package $PK"; [ -d "$G/scripts" ] || die "no game data $G"
  [ "$(df --output=avail -BG "$HOME" | tail -1 | tr -dc 0-9)" -ge 20 ] || die "less than 20 GB free on pctest"
  [ -e "$O" ] && die "$O exists"
  mkdir -p "$O/shots" "$O/save/user_folders/csidl_5/Battlestations-Pacific" && echo "$N" > "$O/OWNED" || die "mkdir"
  tar -xmf - -C "$O/save" || die "tar"
  printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > "$O/save/user_folders/csidl_5/Battlestations-Pacific/options.txt"
  F=$(find "$O/save" -ipath "*/$S" | head -1); [ -f "$F" ] || die "no $S in the upload"
  # game data + overlay hold a file name in any case: two spellings of the flight script would hide the test tail
  [ "$(find "$O/save" -ipath "*/$S" | wc -l)" = 1 ] || die "two spellings of $S"
  LC=$HOME/bsp_kit/kit/current/lua51/luac; if [ -x "$LC" ]; then "$LC" -p "$F" 2> "$O/luac.txt" || die "Lua syntax: $(head -1 "$O/luac.txt")"; echo "lua syntax ok"; else echo "lua syntax NOT CHECKED (no luac in the kit)"; fi
  SELF=$(cd "$O" && XDG_DATA_HOME=$O/state "$PK/bsp.sh" --selftest 2>&1 | tail -1); case "$SELF" in *"SELFTEST PASS"*) ;; *) die "package self-test: $SELF";; esac
  echo "PWPLX READY $N $SC: $(find "$O/save" -type f | wc -l) overlay files, package $PK ($(head -1 "$PK/BUILD.txt" 2>/dev/null | cut -c1-80)): $SELF";;
fly) owned || die "no prepared run $O"; [ -x "$PK/bsp.sh" ] || die "no package $PK"
  L=$((PLAY / SPEED + 420)); cd "$O" || exit 2; unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
  env BSP_GAME_DIR="$G" BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json \
    G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME="$O/state" BSP_RUN_DIR="$O/run" BSP_SAVE_DIR="$O/save" \
    BSP_D3D9_EXTRA="shot_clock=$SHOT\nshot_dir=$O/shots" G64_LIMIT=$L G64_ARGS="skipLogos skipTitle" G64_TEST="mission=$MI;play=$PLAY;end=1;speed=$SPEED" \
    setsid nice -n 10 timeout -k 30 $((L + 300)) xvfb-run -a -n 200 -s "-screen 0 1280x720x24" "$PK/bsp.sh" > "$O/boot.txt" 2>&1 &
  GP=$!; T0=$(date +%s); END=""
  while kill -0 $GP 2>/dev/null; do sleep 5
    [ -z "$END" ] && [ $SC = pw02 ] && grep -aqE "NEWMIS PW02 (won|lost)" "$O/run/engine.log" 2>/dev/null && END=$(date +%s)
    if [ -n "$END" ] && [ $(($(date +%s) - END)) -ge 30 ]; then kill -TERM -- -$GP 2>/dev/null; sleep 15; kill -KILL -- -$GP 2>/dev/null; break; fi   # this flight's own process group
  done
  wait $GP 2>/dev/null; echo "PWPLX FLOWN $N $SC exit $? after $(($(date +%s) - T0)) s, $(ls "$O/shots" | wc -l) pictures"
  grep -aE 'MISSION (start|loaded|RESULT)|STOP|guest fault|QUIT: code' "$O/boot.txt" | cut -c1-200 | tail -8; true;;
clean) owned || die "clean refused: $O is not this run's folder"
  if [ -f "$O/boot.txt" ]; then rm -rf -- "$O/save" "$O/state"; echo "PWPLX CLEAN $N: overlay + state removed, logs and pictures stay in $O"
  else rm -rf -- "$O"; echo "PWPLX CLEAN $N: nothing was flown, run folder removed"; fi;;
*) die "mode '$MODE'";;
esac
