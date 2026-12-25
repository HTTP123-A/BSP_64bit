#!/bin/bash
# lane_preflight.sh - train 2 (24.12): every include / lib / data folder the lane needs on its build host, checked in seconds BEFORE any compile.
# t2lx on the A40 (RAM home /dev/shm/t2home) ran 20 minutes, made the core, then died in the host step on "lauxlib.h: No such file" (~/lua51src was not
# copied into the RAM home). lane_build.sh sends this file to the build host (ssh $T "ORA=... bash -s [--plant]" < lane_preflight.sh), right at the start.
#   ORA        the lane's oracle folder (LH_ORA, default fn_ora)        M7_DXVK_LIBS  shim-linked libdxvk of an earlier package (hosts without the DXVK build)
#   DXVK/CPATH as the host's shell sets them (lane shims export them)   --plant       one folder that cannot exist is added: it must be listed (PREFLIGHT PLANT CAUGHT)
# Last line: "PREFLIGHT OK <n> items" or "PREFLIGHT MISSING <n>: <item> | <item> ..." (exit 1); with --plant: "PREFLIGHT PLANT CAUGHT" / "PREFLIGHT PLANT MISSED".
DX=${DXVK:-/mnt/bspfast/bsp_native/dxvk-native}; A=$HOME/bsp_ci/agents; ORA=${ORA:-fn_ora}; miss=(); n=0
need() { n=$((n+1)); [ -e "$2" ] || miss+=("$1 ($2)"); }                              # WHAT PATH
hdr() {  # a system header: /usr/include, /usr/local/include or a CPATH folder
  local d; n=$((n+1)); for d in ${CPATH//:/ } /usr/local/include /usr/include /usr/include/x86_64-linux-gnu; do [ -e "$d/$1" ] && return; done; miss+=("header $1 (CPATH=${CPATH:-none}, /usr/include)"); }
lib() {  # a system library the link names (-lX)
  local f; n=$((n+1)); for f in /usr/lib/x86_64-linux-gnu/lib$1.so /usr/lib/x86_64-linux-gnu/lib$1.a /usr/local/lib/lib$1.so /usr/lib/lib$1.so; do [ -e $f ] && return; done
  miss+=("library -l$1"); }
tool() { n=$((n+1)); command -v "$1" > /dev/null 2>&1 || miss+=("program $1"); }
# compilers and tools (core.mk, linux_sim.mk, rows.mk, boot.mk, build_l4.sh, m7 pack.py, rel_fly.sh)
for t in g++ gcc make ar python3 tar rsync flock setarch objdump timeout; do tool $t; done
# 3 host (linux_sim.sh): Lua 5.1.5 sources -> lua51/liblua.a, the oracle objects
for f in lua.h lauxlib.h lualib.h luaconf.h lapi.c Makefile; do need "Lua 5.1.5 source" "$HOME/lua51src/lua-5.1.5/src/$f"; done
need "oracle exe ($ORA)" "$A/$ORA/bsp_hybrid.exe"; need "oracle runtime bodies ($ORA)" "$A/$ORA/bodies/runtime"
# 4 facade + 5 rows / link (m2_build.sh, build_l4.sh): L4's lane, DXVK-native headers and libraries, SDL2 / Vulkan headers
need "L4 lane gen_src" "$A/linux_p_l4/x64/clean/gen_src"; need "L4 lane gen" "$A/linux_p_l4/gen"; need "L4 r4core.o" "$A/linux_p_l4/o/r4/r4core.o"
need "DXVK headers" "$DX/include/dxvk/d3d11.h"; need "DXVK headers" "$DX/include/dxvk/dxgi.h"
for t in d3d11 dxgi; do need "DXVK library" "$DX/lib/x86_64-linux-gnu/libdxvk_$t.so"; done
for h in SDL2/SDL.h SDL2/SDL_vulkan.h vulkan/vulkan.h png.h jpeglib.h; do hdr $h; done
for l in SDL2 dl pthread m; do lib $l; done
# m7 (m7_build.sh): libbink64.so of linux_p, and DXVK: the shim-linked libraries of an earlier package (M7_DXVK_LIBS) or the DXVK build + ninja
need "libbink64.so (linux_p)" "$A/linux_p/libbink64.so"
if [ -n "$M7_DXVK_LIBS" ]; then for t in d3d11 dxgi; do need "M7_DXVK_LIBS" "$M7_DXVK_LIBS/libdxvk_$t.so.0"; done
else need "DXVK build (m7)" /mnt/bspfast/bsp_native/build/dxvk; need "ninja (m7)" /mnt/bspfast/bsp_native/venv/bin/ninja; fi
[ "$1" = --plant ] && need "PLANT (a folder that cannot exist)" "$HOME/.lane_preflight_plant_$$/include"
if [ ${#miss[@]} = 0 ]; then echo "PREFLIGHT OK $n items"; [ "$1" = --plant ] && { echo "PREFLIGHT PLANT MISSED"; exit 1; }; exit 0; fi
printf '  missing: %s\n' "${miss[@]}"
if [ "$1" = --plant ]; then [ ${#miss[@]} = 1 ] && case "${miss[0]}" in PLANT*) echo "PREFLIGHT PLANT CAUGHT"; exit 0;; esac; echo "PREFLIGHT PLANT MISSED (or other items missing)"; exit 1; fi
echo "PREFLIGHT MISSING ${#miss[@]}: $(IFS='|'; echo "${miss[*]}")"; exit 1
