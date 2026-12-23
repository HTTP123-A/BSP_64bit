#!/bin/bash
# m7_pack.sh - plan M7 on the main PC: stages tools/linux_pkg to big (~/bsp_ci/agents/${LB_NAME:-lxm1}/linux_pkg) and runs m7_build.sh there
# (the real package in the lane's pkg/), then m7_run.sh (the package started only through bsp.sh from a clean folder, hidden). Args: [build|run|all]
H="$(cd "$(dirname "$0")" && pwd)"; MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; T="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" | cut -d= -f2)"
TOOLS="$(cd "$H/../../../../../tools/linux_pkg" && pwd)"; N=${LB_NAME:-lxm1}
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
# L20.2: the renderer's shader folders as the Windows package (pack_player.py: local.json "shaders" + src/x64/renderer/shaders/*/*.hlsl over the
# stock ones) -> $N/analysis_win; M7_SHADER_DUMP=<a win4060 run's analysis/shader_cache> (BSP_SHADER_CACHE=dump) -> $N/shader_cache_tree
SH="${M7_SHADERS:-C:/BSP/BSP_Source/assets/shaders}"
if [ -d "$SH/shaders_sm5" ]; then AW="$(mktemp -d)"; cp -r "$SH"/shaders_bin "$SH"/shaders_sm5 "$AW/"; [ -d "$SH/shader_overlays" ] && cp -r "$SH/shader_overlays" "$AW/"
  for f in "$H"/../../../renderer/shaders/*/*.hlsl; do [ -f "$AW/shaders_sm5/$(basename "$f")" ] && cp "$f" "$AW/shaders_sm5/"; done
  tar -C "$AW" -czf - . | ssh -o BatchMode=yes $T "rm -rf ~/bsp_ci/agents/$N/analysis_win && mkdir -p ~/bsp_ci/agents/$N/analysis_win && tar -C ~/bsp_ci/agents/$N/analysis_win -xzf -" || exit 1; rm -rf "$AW"; fi
[ -n "$M7_SHADER_DUMP" ] && { tar -C "$M7_SHADER_DUMP" -czf - . | ssh -o BatchMode=yes $T "rm -rf ~/bsp_ci/agents/$N/shader_cache_tree && mkdir -p ~/bsp_ci/agents/$N/shader_cache_tree && tar -C ~/bsp_ci/agents/$N/shader_cache_tree -xzf -" || exit 1; }
case "${1:-all}" in build) C='bash clean/linux/boot/m7_build.sh';; repack) C='M7_REPACK=1 bash clean/linux/boot/m7_build.sh';; jammy) C='bash clean/linux/boot/m7_jammy.sh';; run) C='bash clean/linux/boot/m7_run.sh';; *) C='bash clean/linux/boot/m7_build.sh && bash clean/linux/boot/m7_run.sh';; esac
LB_NAME=$N M1_EXTRA="d3d9 test renderer/linux/dxvk_bsp" bash "$H/m1_run.sh" "export LB_NAME=$N; $C"
