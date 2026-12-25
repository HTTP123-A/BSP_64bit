#!/bin/bash
# a40_native_run.sh - one run of the native Linux player (bsp_native_a40, no Wine) on the A40 server; plan step K2 (MOD\agents\sub\linux_native\PLAN.md).
# Same exit codes as tools/a40/a40_run.sh: 0 PASS, 1 FAIL, 2 INCONCLUSIVE / INFRA, 3 busy (that slot is running something).
#   bash tools/a40/a40_native_run.sh NAME [MODE] [FRAMES] [SNAP]
#     MODE   gpu (headless, offscreen on an A40; default) | xvfb (SDL2 window on Xvfb, lavapipe: NVIDIA cannot show on Xvfb) | both
#     FRAMES whole fixed steps served (default 200); SNAP = snapshot on big (default ../linuxhost/snaps/snap_B1040_ijn12_60s_atomic.bin.gz)
#   Env: NP_SLOT 0..2 (default 0): its own lock and Xvfb display, so three runs go at once. NP_PLANT=blank|early: a fault put in on purpose,
#        the verdict must then FAIL; the script turns that into "PLANT CAUGHT" (exit 0) or "PLANT MISSED" (exit 1).
#        NP_PROFILE=1: count the translated targets of the frame; the verdict fails if any is left (default 0).
#        LH_NAME (build folder on big, default linux_p), LH_CORE (core.a on big), NP_KEEP (runs kept on the A40, default 6),
#        NP_OUT (where the logs come back, default /e/BSP_cold/old_roots/bsp_linux_native/a40/NAME).
# Steps: (1) big links bsp_native_a40 in LH_NAME (native_run.sh must have built the host there) and refuses it if objdump shows a GLIBC_2.36+
#        symbol; (2) ships it and the data it reads to a40 ~/bsp_farm/native_runs/cur (rsync of what changed; files equal to ~/bsp_farm/linux_native
#        are hard links to them, not copies: /E is shared and nearly full); (3) runs under flock slot<N>.lock, nice 19, timeout; logs to
#        runs/NAME; (4) verdict: native_check.py (state reaches the picture, read back equal, frames handed = shown = served, nothing of the
#        process on guest addresses) and the game digests of the first and last frame equal to big's native_run.txt when it served as many
#        frames; (5) fetches runs/NAME to NP_OUT and keeps only the NP_KEEP newest runs on the A40.
# The GPU: bsp_native takes the first device whose name holds NATIVE_GPU ("A40"); all three are "NVIDIA A40", so every slot uses the same one
# (choosing by index needs a NATIVE_GPU_INDEX in render_vulkan.cpp, which belongs to the renderer lane). The frames are light (2 ms on the A40).
set -o pipefail
NAME=${1:?name}; MODE=${2:-gpu}; FRAMES=${3:-200}; SNAP=${4:-../linuxhost/snaps/snap_B1040_ijn12_60s_atomic.bin.gz}
case "$NAME" in *[!A-Za-z0-9_.-]*) echo "NAME: letters, digits, _ . - only"; exit 2;; esac
case "$MODE" in gpu|xvfb|both) ;; *) echo "MODE: gpu, xvfb or both"; exit 2;; esac
SLOT=${NP_SLOT:-0}; case "$SLOT" in 0|1|2) ;; *) echo "NP_SLOT: 0, 1 or 2"; exit 2;; esac
PROF=${NP_PROFILE:-0}; case "$PROF" in 0|1) ;; *) echo "NP_PROFILE: 0 or 1"; exit 2;; esac
PLANT=${NP_PLANT:-}; LH=${LH_NAME:-linux_p}; CORE="${LH_CORE:-\$HOME/bsp_ci/agents/faultsim/core_g2e6daa8a7b7_1216/core.a}"
OUT=${NP_OUT:-/e/BSP_cold/old_roots/bsp_linux_native/a40/$NAME}; X="ssh -o BatchMode=yes -o ConnectTimeout=20"
say() { echo "$(date +%T) $*"; }
G=${G:-C:/BSP/g2d_wt}; read BIG A40 < $G/out/a40_ssh.txt || { say "INFRA: no $G/out/a40_ssh.txt (big = the jump host, the A40's alias there)"; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT"
say "a40 native run $NAME: mode $MODE, $FRAMES frames, slot $SLOT${PLANT:+, plant $PLANT}, build ~/bsp_ci/agents/$LH on big"
$X $BIG bash -s > "$OUT/ssh_out.txt" 2>&1 <<EOF
set -o pipefail
# (every ssh / rsync below that is not the last one reads /dev/null: else it eats the rest of this script from stdin)
cd ~/bsp_ci/agents/$LH 2>/dev/null && [ -f clean/linux/native_player/native.mk ] || { echo "VERDICT INCONCLUSIVE: INFRA no build folder ~/bsp_ci/agents/$LH on big (run native_run.sh with LH_NAME=$LH first)"; exit 2; }
renice -n 10 \$\$ > /dev/null
exec 8>.a40_native.lock; flock 8                                     # one link and one copy at a time from this folder
nice -n 10 make -j1 -f clean/linux/native_player/native.mk R=../fn_ora CORE=$CORE bsp_native_a40 libbink64.so > native_make_a40.log 2>&1 || { echo "VERDICT INCONCLUSIVE: INFRA bsp_native_a40 did not link"; grep -E 'error|undefined' native_make_a40.log | head -5; exit 2; }
for binary in bsp_native_a40 libbink64.so; do
  objdump -T "\$binary" > "\$binary.symbols" || { echo "VERDICT INCONCLUSIVE: INFRA cannot inspect \$binary"; exit 2; }
  if grep -E 'GLIBC_(2\.(3[6-9]|[4-9][0-9]|[1-9][0-9]{2,})|[3-9]\.)' "\$binary.symbols"; then
    echo "VERDICT INCONCLUSIVE: INFRA \$binary needs a glibc newer than a40's 2.35"; exit 2
  fi
done
[ -f $SNAP ] || { echo "VERDICT INCONCLUSIVE: INFRA no snapshot $SNAP on big"; exit 2; }
S=/dev/shm/bsp_np_k2_$LH; rm -rf \$S && mkdir -p \$S/{fn_ora,snaps,clean/linux/native_player} || exit 2
ln -s \$PWD/libbink64.so \$S/libbink64.so
ln -s \$PWD/bsp_native_a40 \$S/bsp_native; ln -s \$(readlink -f ../fn_ora/bsp_hybrid.exe) \$S/fn_ora/bsp_hybrid.exe; ln -s \$(readlink -f $SNAP) \$S/snaps/snap.bin.gz
ln -s \$PWD/game \$S/game; ln -s \$PWD/replace.ini \$S/replace.ini; ln -s \$PWD/bsp_ultra.ini \$S/bsp_ultra.ini
ln -s \$PWD/clean/linux/settings_keys.tsv \$S/clean/linux/settings_keys.tsv; ln -s \$PWD/clean/linux/native_player/native_check.py \$S/clean/linux/native_player/native_check.py
# big's own digests of the same run (native_run.sh): the A40 must reach the same game states
if [ -f native_run.txt ] && grep -q "^serve: $FRAMES frames reached" native_run.txt; then
  { grep -o 'game digest [0-9a-f]*' native_run.txt | head -1 | cut -d' ' -f3; grep -o 'last frame [0-9]* digest [0-9a-f]*' native_run.txt | tail -1 | cut -d' ' -f5; } > \$S/expect_digests.txt
fi
$X $A40 'bash ~/bsp_farm/bin/disk_guard.sh native && mkdir -p ~/bsp_farm/native_runs/cur ~/bsp_farm/native_runs/runs' < /dev/null || { echo "VERDICT INCONCLUSIVE: INFRA a40 not reachable or its disk guard refused (tools/a40/disk_guard.sh: >= 40 GB free on the shared /E)"; rm -rf \$S; exit 2; }
rsync -rLtc --delete --link-dest=../../linux_native -e "$X" \$S/ $A40:bsp_farm/native_runs/cur/ < /dev/null || { echo "VERDICT INCONCLUSIVE: INFRA copy to a40 failed"; rm -rf \$S; exit 2; }
rm -rf \$S
$X $A40 'bash -s' <<'A40'
cd ~/bsp_farm/native_runs || exit 2
exec 9>slot$SLOT.lock; flock -n 9 || { echo "BUSY slot $SLOT"; exit 3; }
R=runs/$NAME; rm -rf \$R; mkdir -p \$R; touch \$R
cd cur
export ORA_EXE=\$PWD/fn_ora/bsp_hybrid.exe GAME=\$PWD/game/scripts KEYS=\$PWD/clean/linux/settings_keys.tsv G64_INI=\$PWD/bsp_ultra.ini LC_ALL=C LP_NUM_THREADS=4
export SNAP=snaps/snap.bin.gz SERVE_FRAMES=$FRAMES SERVE_PROFILE=$PROF
[ -n "$PLANT" ] && export NATIVE_PLANT=$PLANT
bad=""; ran=""
one() {   # one pass: name, then the command's environment and words
  local pass=\$1; shift; ran="\$ran \$pass"
  env SERVE_OUT=../\$R/serve_digest_\$pass.txt NATIVE_PPM=../\$R/first_frame_\$pass.ppm "\$@" > ../\$R/run_\$pass.txt 2>&1; echo "exit \$?" >> ../\$R/run_\$pass.txt
  grep -E '^native: (boot|first|end)|^serve: [0-9]+ frames reached|^serve posix|^INFRA' ../\$R/run_\$pass.txt | cut -c1-240 | sed "s/^/  [\$pass] /"
  local v o; o=\$(/usr/bin/python3 clean/linux/native_player/native_check.py ../\$R/run_\$pass.txt $([ "$PROF" = 1 ] && echo --profile)); v=\$(echo "\$o" | tail -1); echo "\$o" | sed "s/^/  [\$pass] /"
  grep -A20 '^serve translated targets' ../\$R/run_\$pass.txt | cut -c1-160 | sed "s/^/  [\$pass] /"
  case "\$v" in "NATIVE PASS") ;; *) bad="\$bad \$pass[\${v#NATIVE FAIL: }]";; esac
  if [ -s expect_digests.txt ] && [ -z "$PLANT" ]; then
    local f l; f=\$(grep -o 'game digest [0-9a-f]*' ../\$R/run_\$pass.txt | head -1 | cut -d' ' -f3); l=\$(grep -o 'last frame [0-9]* digest [0-9a-f]*' ../\$R/run_\$pass.txt | tail -1 | cut -d' ' -f5)
    [ "\$f \$l" = "\$(paste -sd' ' expect_digests.txt)" ] && echo "  [\$pass] digests equal to big's (\$f, \$l)" || bad="\$bad \$pass[digests \$f \$l, big's \$(paste -sd' ' expect_digests.txt)]"
  fi
}
case "$MODE" in gpu|both) one gpu NATIVE_VIDEO=headless NATIVE_GPU=A40 timeout 900 nice -n 19 setarch -R ./bsp_native serve;; esac
case "$MODE" in xvfb|both) one xvfb NATIVE_GPU=llvmpipe timeout 900 nice -n 19 xvfb-run -n $((91 + SLOT)) -s '-screen 0 1280x720x24' setarch -R ./bsp_native serve;; esac
cd ..; ls -dt runs/*/ | tail -n +$((${NP_KEEP:-6} + 1)) | xargs -r rm -rf          # only our runs live here
if [ -n "$PLANT" ]; then [ -n "\$bad" ] && echo "VERDICT PLANT CAUGHT ($PLANT):\$bad" || echo "VERDICT PLANT MISSED ($PLANT): passed\$ran"
else [ -z "\$bad" ] && echo "VERDICT PASS:\$ran" || echo "VERDICT FAIL:\$bad"; fi
A40
EOF
RC=$?
cat "$OUT/ssh_out.txt" | grep -v '^VERDICT'
[ $RC = 3 ] || grep -q '^BUSY' "$OUT/ssh_out.txt" && { say "BUSY: slot $SLOT on the A40 is running something (NP_SLOT=0..2)"; exit 3; }
$X $BIG "$X $A40 'cd ~/bsp_farm/native_runs/runs/$NAME 2>/dev/null && tar -cf - . && rm -f *.ppm'" 2>/dev/null | tar -xf - -C "$OUT" 2>/dev/null   # the pictures (2.7 MB each) leave the A40
V=$(grep '^VERDICT ' "$OUT/ssh_out.txt" | tail -1 | cut -c9-); [ -n "$V" ] || V="INCONCLUSIVE: INFRA no verdict (see $OUT/ssh_out.txt)"
echo "$V" > "$OUT/VERDICT.txt"; say "[a40-native $NAME] $V"
case "$V" in PASS*|"PLANT CAUGHT"*) exit 0;; FAIL*|"PLANT MISSED"*) exit 1;; *) exit 2;; esac
