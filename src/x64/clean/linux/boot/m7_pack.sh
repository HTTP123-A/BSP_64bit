#!/bin/bash
# m7_pack.sh - plan M7 on the main PC: stages tools/linux_pkg to big (~/bsp_ci/agents/${LB_NAME:-lxm1}/linux_pkg) and runs m7_build.sh there
# (the real package in the lane's pkg/), then m7_run.sh (the package started only through bsp.sh from a clean folder, hidden). Args: [build|run|all]
# LB_DLSS=<DLSS SDK folder on big> or 1 (= ~/bsp_ci/thirdparty/dlss): passed to big, the renderer gets NGX (m2_build.sh) and the package its runtime
# (m7_build.sh, pack.py --dlss). Give 1 or a path on big in quotes: Git Bash would turn ~ into the Windows home.
H="$(cd "$(dirname "$0")" && pwd)"; MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; T="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" | cut -d= -f2)"
. "$H/play_guard.sh" || exit 75   # 23.12: nothing starts on big while the owner plays on its desktop (play_guard.sh)
TOOLS="$(cd "$H/../../../../../tools/linux_pkg" && pwd)"; N=${LB_NAME:-lxm1}
# lxmsaa 23.12: no package whose launcher overrides the menu's Anti-aliasing (msaa=1 stood in bsp.sh from the first M7 package to L20.11b)
python -B "$H/../../tests/msaa/run.py" || { echo "M7 FAILED: bsp.sh or the renderer does not take the menu's Anti-aliasing (tests/msaa)"; exit 1; }
# lxverify 24.12: no package from a host whose memory was found bad (host_trust.py keeps the finding in that file; pctest)
ssh -o BatchMode=yes $T 'test ! -e ~/bsp_ci/HOST_RAM_BAD.txt' || { echo "M7 FAILED: this build host's memory is bad (~/bsp_ci/HOST_RAM_BAD.txt) or it does not answer: pack on another host"; exit 1; }
ST="$(mktemp -d)"; cp -r "$TOOLS" "$ST/"; cp "$TOOLS/../../src/x64/package/THIRD_PARTY_NOTICES.txt" "$TOOLS/../build/notices_check.py" "$ST/linux_pkg/"   # pack.py finds them next to itself
X64S="$TOOLS/../../src/x64"; cp "$X64S/clean/linux/media/media.mk" "$ST/linux_pkg/"; cp -r "$X64S/imports/films/bink64" "$ST/linux_pkg/" && rm -rf "$ST/linux_pkg/bink64/obj"   # LGPL source of libbink64.so (L20.1)
# L20.2: the renderer options of bsp.sh = ring.cpp's OPT (one list; bsp.sh had lost B20.8's ocean_v5_region / shore / thin / post_sun, so Linux
# never sent the sea scene, OP 0x1B5). M7_PLANT_OPT=1: leave bsp.sh as it is in git with one key less -> the check must stop the pack.
ROPT=$(grep -o 'const OPT = "[^"]*"' "$X64S/d3d9/ring.cpp" | cut -d'"' -f2); [ -n "$ROPT" ] || { echo "M7 FAILED: no OPT in ring.cpp"; exit 1; }
[ -n "$M7_PLANT_OPT" ] && ROPT="${ROPT%,*}"
sed -i "s|^    OPT=\"[^\"]*\"|    OPT=\"$ROPT\"|" "$ST/linux_pkg/bsp.sh"
BOPT=$(grep -o '^    OPT="[^"]*"' "$ST/linux_pkg/bsp.sh" | cut -d'"' -f2); ROPT2=$(grep -o 'const OPT = "[^"]*"' "$X64S/d3d9/ring.cpp" | cut -d'"' -f2)
[ "$BOPT" = "$ROPT2" ] || { echo "M7 FAILED: bsp.sh renderer options differ from ring.cpp OPT (only bsp.sh: $(comm -23 <(tr , '\n' <<<"$BOPT" | sort) <(tr , '\n' <<<"$ROPT2" | sort) | tr '\n' ' '); only ring.cpp: $(comm -13 <(tr , '\n' <<<"$BOPT" | sort) <(tr , '\n' <<<"$ROPT2" | sort) | tr '\n' ' '))"; rm -rf "$ST"; exit 1; }
echo "M7 renderer options = ring.cpp OPT ($(tr , '\n' <<<"$BOPT" | wc -l) keys)"
tar -C "$ST" -czf - linux_pkg | ssh -o BatchMode=yes $T "rm -rf ~/bsp_ci/agents/$N/linux_pkg && tar -C ~/bsp_ci/agents/$N -xzmf -" || exit 1; rm -rf "$ST"
# lxcache 23.12: the renderer's shader texts (as the Windows package has them) and the whole shader cache of this tree -> $N/analysis_win, shader_cache_tree
# (shader_stage.sh; before: L4's old entries + whatever a dump flight had touched, and L20.11 left without even that: no sun glare, flags, thin wires)
case "${1:-all}" in build|repack|all) LB_NAME=$N bash "$H/shader_stage.sh" || { echo "M7 FAILED: shaders (above)"; exit 1; };; esac
case "${1:-all}" in build) C='bash clean/linux/boot/m7_build.sh';; repack) C='M7_REPACK=1 bash clean/linux/boot/m7_build.sh';; jammy) C='bash clean/linux/boot/m7_jammy.sh';; run) C='bash clean/linux/boot/m7_run.sh';; *) C='bash clean/linux/boot/m7_build.sh && bash clean/linux/boot/m7_run.sh';; esac
[ -n "$LB_DLSS" ] && echo "M7 DLSS asked: LB_DLSS=$LB_DLSS (on big)"
LB_NAME=$N M1_EXTRA="d3d9 test renderer/linux/dxvk_bsp" bash "$H/m1_run.sh" "export LB_NAME=$N${M7_DXVK_LIBS:+ M7_DXVK_LIBS=$M7_DXVK_LIBS}${LB_DLSS:+ LB_DLSS=$LB_DLSS}; $C" || exit 1   # L20.11b: M7_DXVK_LIBS (a host without the DXVK build)
case "${1:-all}" in run|jammy) exit 0;; esac
# lxverify 24.12: the package's id (sha256 of its manifest) as the BUILD HOST gives it, every file read again from its disk; kept here: every copy to another
# machine is checked against it (pkg_copy.sh, bsppkg.py files --id). One flipped bit in the program, a data file or the manifest must be caught first.
ID=$(ssh -o BatchMode=yes $T "python3 -B - files ~/bsp_ci/agents/$N/pkg" < "$TOOLS/bsppkg.py"); echo "$ID" | tail -5
ID=$(echo "$ID" | sed -n 's/^FILES PASS .* id \([0-9a-f]\{64\}\)$/\1/p'); [ -n "$ID" ] || { echo "M7 FAILED: the package on the build host is not its manifest (above)"; exit 1; }
PV=$(ssh -o BatchMode=yes $T "python3 -B - plant ~/bsp_ci/agents/$N/pkg" < "$TOOLS/bsppkg.py" | tail -1); echo "$PV"; case "$PV" in "FILES PLANT CAUGHT"*) ;; *) echo "M7 FAILED: the flipped bit was not caught"; exit 1;; esac
IDF="$TOOLS/../../out/linux_pkg_id"; mkdir -p "$IDF" && echo "$ID $N $(git -C "$H" rev-parse --short=9 HEAD) $(date '+%F %T')" >> "$IDF/$N.txt" && echo "M7 package id ${ID:0:12} (out/linux_pkg_id/$N.txt). Copy it with pkg_copy.sh"
