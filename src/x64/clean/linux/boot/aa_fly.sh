#!/bin/bash
# aa_fly.sh PKG OUT [REPEATS] - lxmsaa 23.12 (pctest; hidden as l2011_checks.sh: the package through its bsp.sh, private Xvfb, the NVIDIA card off screen,
# SDL audio dummy, nice 10, game data read only): Options > Graphics > Anti-aliasing on Linux, every choice in the same scene: does the renderer really use
# the sample count of the menu, and what does it cost (frame ms, GPU ms by D3D11 timestamps, GPU clock).
#   AA_MODE=menu (default)  the choice stands in run/boot/bsp_user.ini as the menu writes it; options.txt holds "Antialias 0", which bsp.sh wrote for every
#                           player before lxmsaa. PASS = "AA in use: xN" of the renderer equals the choice for every case, the player's Off cases stay at x1
#   AA_MODE=direct          a package from before lxmsaa: d3d9.ini and options.txt are given directly, past the launcher (cost only; no "AA in use" line there:
#                           the count is read from "reset: ... (host xN)")
# Env: AA_CASES ("off fxaa 2 4 8"; menu mode adds nothing by itself: also "default", "game_off", "ini_off"), AA_RES 1920x1080, AA_MISSION IJN11, AA_PLAY 60,
#      AA_CAP 0 (frame cap; 0 = none: with the 60 fps cap the card idles and clocks down, 1086 MHz of ~1900, and its ms mean nothing), AA_EXTRA (more
#      renderer options for every case, e.g. rt=1), AA_LINES (more d3d9.ini lines, e.g. record=t.bsptrace\nrecord_clock=25\nrecord_frames=200 for aa_replay.py), AA_WAIT 1800 (s to wait for another bsp_native to end before a run: its GPU time would be in ours), BSP_GAME_DIR.
# Order: the cases are interleaved (1 2 3 4 5, then backwards, ...), so drift of the machine does not land on one case.
# Lines: "AA run <case> <n> ...", then per case "AA cost <case>: GPU mean +- spread ...", last line "AA FLY PASS|FAIL ...".
# GPU ms = first to last time stamp of a frame: with a slow CPU it holds the waits for the CPU too; "GPU busy" (nvidia-smi) says which side limits.
# A shader cache miss fails a case only when "off" of the same round does not have it (then it belongs to MSAA).
P=${1:?package}; O=${2:?out}; N=${3:-3}; G=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b2011}; MODE=${AA_MODE:-menu}
CASES=${AA_CASES:-off fxaa 2 4 8}; RES=${AA_RES:-1920x1080}; M=${AA_MISSION:-IJN11}; PLAY=${AA_PLAY:-60}; W=${RES%x*}; H=${RES#*x}
mkdir -p "$O" && O=$(cd "$O" && pwd) && P=$(cd "$P" && pwd) || exit 2
export BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI G64_USER_INI DISPLAY WAYLAND_DISPLAY BSP_RENDER_OPTIONS
OPT=$(sed -n 's/^ *OPT="\(.*\)"$/\1/p' "$P/bsp.sh" | head -1); R=$O/runs.tsv
[ -f "$R" ] || printf 'case\trun\twant\tasked\tused\tgpu_ms\tgpu_p95\tframe_ms\tframe_p95\tclock_mhz\tbusy\tshared\tmisses\tok\n' > "$R"
others() { pgrep -x bsp_native | wc -l; }
user_ini() { case $1 in   # what video_model.h toIni writes for the row (only keys that differ from the default MSAA 4x)
    off) printf '[render]\r\nmsaa=1\r\n';; fxaa) printf '[render]\r\naa=1\r\nmsaa=1\r\n';; 2) printf '[render]\r\nmsaa=2\r\n';; 8) printf '[render]\r\nmsaa=8\r\n';; esac; }
want_of() { case ",$AA_EXTRA," in *,upscaler=taa,*|*,upscaler=fsr2,*|*,upscaler=dlss,*) echo 1; return;; esac   # a temporal upscaler does the smoothing itself, as on Windows
  case $1 in off|fxaa|game_off|ini_off) echo 1;; default) echo 4;; *) echo "$1";; esac; }
run() {   # CASE NUMBER
  local c=$1 n=$2 d=$O/${1}_$2 p5 want aa=0 t0=$(date +%s); want=$(want_of $c); rm -rf "$d"; p5=$d/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p "$d/run/boot" "$p5"
  while [ "$(others)" -gt 0 ] && [ $(( $(date +%s) - t0 )) -lt "${AA_WAIT:-1800}" ]; do sleep 5; done
  local ask=0; [ "$MODE" = direct ] && ask=8
  printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias %s\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H $ask > "$p5/options.txt"
  local prof="gpu_file=gpu.csv\ngpu_clock=15\ngpu_until=$((PLAY - 5))"; [ "$n" = 1 ] && { mkdir -p "$d/shots"; prof="$prof\nshot_clock=20\nshot_dir=$d/shots"; }; prof="$prof\n[video]\nfps_cap=${AA_CAP:-0}\nvsync=0"; [ -n "$AA_LINES" ] && prof="$AA_LINES\n$prof"
  local e=(XDG_DATA_HOME="$d/state" BSP_RUN_DIR="$d/run" BSP_SAVE_DIR="$d/save" G64_LIMIT=$((PLAY + 400)) G64_ARGS="skipLogos skipTitle" G64_TEST="mission=$M;play=$PLAY;end=1")
  if [ "$MODE" = direct ]; then
    [ $c = fxaa ] && aa=1
    printf '[d3d9]\nrenderer=2\noffscreen=1\nsync=0\nmsaa=8\nanalysis=%s\noptions=%s,msaa=%s,aa=%s%s\n%b\n' "$P/game/analysis" "$OPT" "$want" "$aa" "${AA_EXTRA:+,$AA_EXTRA}" "$prof" > "$d/d3d9.ini"; e+=(G64_D3D9_INI="$d/d3d9.ini")
  else
    user_ini $c > "$d/run/boot/bsp_user.ini"; [ -s "$d/run/boot/bsp_user.ini" ] || rm -f "$d/run/boot/bsp_user.ini"
    [ $c = game_off ] && : > "$d/save/antialias_by_player"                       # Antialias 0 chosen in the game's own Video page after the move
    [ $c = ini_off ] && printf '[boot]\r\nmsaa=1\r\n' > "$d/run/boot.ini"        # the player's own launcher line
    e+=(BSP_D3D9_EXTRA="$prof" BSP_RENDER_OPTIONS="$AA_EXTRA")
  fi
  : > "$d/clocks.txt"; : > "$d/others.txt"
  env "${e[@]}" nice -n 10 timeout $((PLAY + 600)) xvfb-run -a -s "-screen 0 ${W}x${H}x24" "$P/bsp.sh" > "$d/out.txt" 2>&1 & local job=$!
  while kill -0 $job 2>/dev/null; do nvidia-smi --query-gpu=clocks.gr,utilization.gpu --format=csv,noheader,nounits >> "$d/clocks.txt"; others >> "$d/others.txt"; sleep 2; done; wait $job; local rc=$?
  local L="$d/run/bsp_r4lib.log"; [ -s "$L" ] || L="$d/out.txt"
  local s; s=$(grep -ah 'gpuprof summary' "$L" | tail -1)
  local f fp g gp; read -r f fp g gp <<< "$(sed -n 's/.*CPU frame \([0-9.]*\) ms (p95 \([0-9.]*\)), GPU total \([0-9.]*\) ms (p95 \([0-9.]*\)).*/\1 \2 \3 \4/p' <<< "$s")"
  local used asked; used=$(grep -ahoE 'AA in use: x[0-9]+' "$L" | tail -1 | grep -oE '[0-9]+$')
  [ -n "$used" ] || used=$(grep -ahoE 'msaa [0-9]+ \(host x[0-9]+\)' "$L" | tail -1 | grep -oE 'x[0-9]+' | tr -d x)
  asked=$(grep -ahoE 'msaa [0-9]+ \(host x' "$L" | tail -1 | grep -oE '[0-9]+' | head -1)
  local mhz busy sh miss res ok=PASS; busy=$(awk -F, 'NR > 1 && $2+0 > 20 {a+=$2; k++} END {if (k) printf "%.0f", a/k; else print 0}' "$d/clocks.txt"); mhz=$(awk -F, '$2+0 > 20 {a+=$1; k++} END {if (k) printf "%.0f", a/k; else print 0}' "$d/clocks.txt"); sh=$(awk '$1 > 1 {k++} END {print k+0}' "$d/others.txt"); SHARED=$sh
  grep -aoE 'SHADER CACHE MISS [^ ]+' "$L" | sort -u > "$d/misses.txt"; miss=$(wc -l < "$d/misses.txt"); [ -f "$O/off_$n/misses.txt" ] && miss=$(comm -23 "$d/misses.txt" "$O/off_$n/misses.txt" | wc -l); res=$(grep -aho 'MISSION RESULT.*' "$d/out.txt" "$d/run/guest64.log" 2>/dev/null | head -1 | cut -c1-60)
  [ "${used:-0}" = "$want" ] && [ -n "$res" ] && { [ "$miss" = 0 ] || [ $c = off ]; } && [ -n "$g" ] || ok=FAIL
  local dr sk; read -r dr sk <<< "$(sed -n 's/.*exit: frames [0-9]*, draws \([0-9]*\), skipped \([0-9]*\).*/\1 \2/p' "$L" | tail -1)"   # a battle that is not drawn costs nothing: no verdict from it
  [ "${dr:-0}" -gt 100000 ] && [ $((${sk:-0} * 100)) -lt "$dr" ] || ok=FAIL
  grep -aqE 'guest fault|STOP:' "$d/out.txt" && ok=FAIL
  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' $c $n $want "${asked:-?}" "${used:-?}" "${g:-0}" "${gp:-0}" "${f:-0}" "${fp:-0}" $mhz $busy $sh $miss $ok >> "$R"
  echo "AA run $c $n: menu x$want, game asks ${asked:-?}, in use x${used:-?}; GPU ${g:-?} ms (p95 ${gp:-?}), frame ${f:-?} ms (p95 ${fp:-?}), GPU busy $busy %, clock $mhz MHz, other game beside it $sh samples, own cache misses $miss, draws ${dr:-?} (skipped ${sk:-?}), exit $rc: $ok${res:+ ($res)}"
}
for ((n = 1; n <= N; n++)); do
  set -- $CASES; [ $((n % 2)) = 0 ] && set -- $(printf '%s\n' "$@" | tac)
  for c in "$@"; do for t in 1 2 3; do SHARED=0; run $c $n; [ "$SHARED" = 0 ] && break; done; done   # another game came beside it: its cost is not counted, once more
done
awk -F'\t' 'NR > 1 && $6 > 0 && $12 == 0 {k = $1; if (!(k in c)) o[++m] = k; c[k]++; g[k] += $6; gg[k] += $6*$6; f[k] += $8; ff[k] += $8*$8; if (!(k in lo) || $6 < lo[k]) lo[k] = $6; if ($6 > hi[k]) hi[k] = $6; h[k] += $10; b[k] += $11}
  function sd(s, q, n) {return n > 1 && q/n > (s/n)^2 ? sqrt((q - s*s/n) / (n - 1)) : 0}
  END {for (i = 1; i <= m; i++) {k = o[i]; printf "AA cost %s: GPU %.2f +- %.2f ms (%.2f .. %.2f), frame %.2f +- %.2f ms, %d runs alone on the card, busy %.0f %%, clock %.0f MHz\n", k, g[k]/c[k], sd(g[k], gg[k], c[k]), lo[k], hi[k], f[k]/c[k], sd(f[k], ff[k], c[k]), c[k], b[k]/c[k], h[k]/c[k]}}' "$R"
BAD=$(awk -F'\t' 'NR > 1 && $14 != "PASS" {printf " %s_%s(want x%s used x%s)", $1, $2, $3, $5}' "$R"); T=$(($(wc -l < "$R") - 1))
[ -z "$BAD" ] && { echo "AA FLY PASS: $T runs, the renderer's sample count is the menu's in every one"; exit 0; }; echo "AA FLY FAIL:$BAD of $T runs"; exit 1
