#!/bin/bash
# mk_hoses.sh PACKAGE_DIR  - the flight script of branch hoses into a COPY of a train package (its BSP64\user already holds the B2011 overlay):
# hoses_tail.lua appended to IJN06 (scripts/missions/ijn/ijn_6_indian.lua, think function lua_Think). Then: SP_PKG=PACKAGE_DIR sp_fly.sh NAME IJN06 420 "crew.deck=2"
set -e
T="${1:?package dir}"; rel=scripts/missions/ijn/ijn_6_indian.lua; HERE="$(cd "$(dirname "$0")" && pwd)"
src="$T/BSP64/user/$rel"; [ -f "$src" ] || src="/d/BSP_work/b2011/data_B2011/overlay/$rel"
grep -q "HOSES flight tail" "$src" && { echo "tail already there"; exit 0; }
mkdir -p "$T/BSP64/user/$(dirname $rel)"; { cat "$src"; echo; sed "s/THINKFN/lua_Think/g" "$HERE/hoses_tail.lua"; } > "$T/x.lua"; mv "$T/x.lua" "$T/BSP64/user/$rel"
echo "hoses_tail ijn06 $(md5sum "$HERE/hoses_tail.lua" | cut -c1-8)" >> "$T/SHA256.txt"; echo "HOSES tail on $T"
