#!/bin/bash
# linux_relane.sh LANE TREE PKG : on the build host: a built Linux lane (rows/, x64/, core/, l4/ as lane_build.sh leaves them) brought to the sources of TREE, linked and packed.
#   LANE   e.g. ~/bsp_ci/agents/gme         TREE   git archive of the branch (src tools config docs, TREE.txt)         PKG   a new folder for the finished package
# For changes of our C++ (clean/own, clean/*.h *.cpp, runtime, config/game). What needs the main PC (translation, wraps of src/game, renderer) is refused by name: run lane_build.sh.
# HOST=the host folder of TREE's own stage (linux_sim.sh LH_EXTRA=player LH_NAME=x ... "echo HOST STAGED"): it has the generated gen_src and wraps, so src/game and src/shared may differ.
# PACK=script that packs a lane (default linux_pack.sh beside this file). Last line: RELANE DONE.
BASE=; [ "$1" = --base ] && { BASE=1; shift; }
set -o pipefail; L=$(readlink -f "$1"); T=$(readlink -f "$2"); PKG=$(readlink -m "$3"); PACK=${PACK:-$(dirname "$(readlink -f "$0")")/linux_pack.sh}; S=$T/src/x64
[ -d "$L/rows/clean/own" ] && [ -s "$L/core/core.a" ] && [ -d "$S/clean/own" ] || { echo "usage: linux_relane.sh LANE TREE PKG"; exit 2; }
[ -z "$BASE" ] && [ -e "$PKG" ] && { echo "$PKG exists"; exit 1; }
sum() { (cd "$1" && shift && find "$@" -type f 2>/dev/null | LC_ALL=C sort | xargs -d '\n' sha1sum | sha1sum | cut -c1-16); }   # what only lane_build.sh can bring in
now=$(printf 'src/game %s\nsrc/shared %s\nrenderer %s\nd3d9 %s\nk2 %s\nlifter %s\n' "$(sum "$T" src/game)" "$(sum "$T" src/shared)" "$(sum "$S" renderer)" "$(sum "$S" d3d9)" "$(sum "$S" k2)" "$(sum "$T" tools/lifter)")
[ -n "$BASE" ] && { echo "$now" > "$L/relane_base.txt"; echo "written: $L/relane_base.txt"; exit 0; }
[ -f "$L/relane_base.txt" ] || { echo "no $L/relane_base.txt: linux_relane.sh --base LANE TREE writes it, TREE = the sources the lane was built from"; exit 1; }
if [ -n "$HOST" ]; then                                                    # as rows_run.sh takes them over
    HOST=$(readlink -f "$HOST"); for d in clean/own shared; do D=$([ $d = shared ] && echo "$T/src" || echo "$S"); X=$(diff -rq "$HOST/$d" "$D/$d" 2>/dev/null | grep -v "^Only in $D/shared: "); [ -z "$X" ] || { echo "RELANE REFUSED: $HOST is not the stage of $T:"; echo "$X" | head -5; exit 1; }; done
    now=$(grep -v '^src/' <<< "$now"); was=$(grep -v '^src/' "$L/relane_base.txt")
else was=$(cat "$L/relane_base.txt"); fi
if [ "$now" != "$was" ]; then echo "RELANE REFUSED: changed since the lane was built, needs lane_build.sh:"; diff <(echo "$was") <(echo "$now") | grep '^>' | cut -d' ' -f2; exit 1; fi
if [ -n "$HOST" ]; then
    for d in clean shared mmod game msl imports boot patches; do [ -e "$HOST/$d" ] && { rm -rf "$L/rows/$d"; cp -a "$HOST/$d" "$L/rows/$d"; }; done; cp "$HOST/linux_sources.txt" "$HOST/player_units.mk" "$L/rows/"
fi
n=0
for d in rows x64; do                                                      # both mirror src/x64: a file that is there and differs, and in rows every new unit of clean/ and clean/own
    while IFS= read -r f; do
        [ -f "$S/$f" ] && ! cmp -s "$L/$d/$f" "$S/$f" && { cp "$S/$f" "$L/$d/$f"; n=$((n + 1)); [ $n -le 20 ] && echo "  $d/$f"; }
    done < <(cd "$L/$d" && find . -type f -not -path './o/*' | sed 's#^\./##')
done
while IFS= read -r f; do [ -f "$L/rows/$f" ] || { mkdir -p "$(dirname "$L/rows/$f")"; cp "$S/$f" "$L/rows/$f"; n=$((n + 1)); echo "  new rows/$f"; }; done < <(cd "$S" && find clean/own -type f; find clean -maxdepth 1 -name '*.cpp')
cp "$S/clean/linux/boot/rows.mk" "$S/clean/linux/boot/rows_check.py" "$L/rows/"; cp "$T/config/game/replace.ini" "$T/config/game/bsp_ultra.ini" "$L/"   # as rows_run.sh and lane_build.sh do
[ -n "$PLANT_INI" ] && sed -i '0,/=1/s//=0/' "$L/replace.ini"; [ -n "$PLANT_UNIT" ] && sed -i "/^BOOT_EXTRA+=$PLANT_UNIT/d" "$L/rows/rows.mk"   # plants: the two checks below must stop
echo "$n files brought over"
W=$(mktemp -d); python3 -B "$S/clean/linux/player_sources.py" "$W" || exit 1
missing=$(while read -r u; do [ -f "$L/rows/clean/$u" ] || echo "$u"; done < "$W/player_sources.txt"); [ -n "$missing" ] && { echo "RELANE REFUSED: units that are not in the lane:"; echo "$missing" | head; exit 1; }
printf 'linux/bsp_linux_sim.cpp\nlinux/snapshot.cpp\ntests/writer/harness.cpp\nultra_x64.cpp\n' | cat "$W/player_sources.txt" - > "$W/all.txt"   # the four that linux_sim.sh adds itself
cmp -s "$W/all.txt" "$L/rows/linux_sources.txt" || cp "$W/all.txt" "$L/rows/linux_sources.txt"; cmp -s "$W/player_units.mk" "$L/rows/player_units.mk" || cp "$W/player_units.mk" "$L/rows/player_units.mk"; rm -r "$W"
export LB_NAME=$(basename "$L") HOME=$(readlink -f "$L/../../.."); export PATH=$HOME/bsp_ci/ccwrap:/dev/shm/ng2gm/bin:$PATH DXVK=$HOME/bsp_native/dxvk-pkg CPATH=$HOME/bsp_native/inc_extra GV=$HOME/bsp_native/tools/gv_prebuilt.sh
rm -f "$L/rows/rows.a"; (cd "$L/rows" && nice -n 10 make -k -j"${J:-60}" -f rows.mk rows.a > rows_make.log 2>&1); if grep -q '^FAIL' "$L/rows/rows_make.log" || [ ! -s "$L/rows/rows.a" ]; then grep -A3 '^FAIL' "$L/rows/rows_make.log" | head -20; echo "RELANE FAILED: rows"; exit 1; fi
gone=$(cd "$S/clean/linux" && python3 -B -c "import left_out_check as c; print(*sorted(c.boot_extra()))" | tr ' ' '\n' | while read -r u; do o=${u%.cpp}; nm "$L/rows/o/${o//\//_}.o" > /dev/null 2>&1 && ar t "$L/rows/rows.a" | grep -qx "${o//\//_}.o" || echo "$u"; done)
[ -n "$gone" ] && { echo "RELANE FAILED: units of rows.mk that are not in rows.a:" $gone; exit 1; }
rm -f "$L/x64/bsp_boot_rows"; (cd "$L/x64" && bash clean/linux/boot/m2_build.sh > relane_link.log 2>&1); [ -s "$L/x64/bsp_boot_rows" ] || { tail -5 "$L/x64/relane_link.log"; echo "RELANE FAILED: link"; exit 1; }
bash "$PACK" "$T" "$LB_NAME" > "$L/relane_pack.log" 2>&1; grep -q "PKG PASS" "$L/relane_pack.log" || { tail -5 "$L/relane_pack.log"; echo "RELANE FAILED: package"; exit 1; }
cmp -s "$L/pkg/game/clean/replace.ini" "$T/config/game/replace.ini" || { echo "RELANE FAILED: the switches in the package (game/clean/replace.ini) are not those of $T"; exit 1; }
cp -a "$L/pkg" "$PKG" && echo "RELANE DONE $PKG, program $(sha256sum "$PKG/bin/bsp_native" | cut -c1-16)"
