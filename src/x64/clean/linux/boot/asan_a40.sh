#!/bin/bash
# asan_a40.sh - memguard part 2, runs ON the A40 (asan_build.sh sends it): the Linux player of a lane with the address + undefined-behaviour
# sanitizers on our own and generated code (core.a = the translated exe, rows.a = our C++ rows, the boot runtime with mem.cpp's guest heap poisoning).
# The renderer and the d3d9 facade (l4/o, r4: the lane's objects) and DXVK stay as they are. Big only gives its lane's sources (read, nice 19 idle IO):
# nothing is built or run there. Work folder /dev/shm/memguard/<lane> (RAM); game data /dev/shm/memguard/data_<id> (copied once).
#   W=/dev/shm/memguard LANE=l2011 OVERLAY=<folder with this tree's changed files, x64/ layout> bash asan_a40.sh [pull] [core] [rows] [facade] [boot] [pkg] [plant]
# rows: -fpermissive too (gcc 11 calls portmem.h's PortMem::u32 an error, 'changes meaning'; gcc 13 of the lane does not; codegen unchanged)
# Last line: "ASAN BUILT <lane> <pkg folder>" or "ASAN FAILED <step>: ...".
W=${W:-/dev/shm/memguard}; LANE=${LANE:-l2011}; D=$W/$LANE; J=${J:-48}; DATA=${DATA:-game_data_b2011}
# alignment: x86 reads unaligned guest words by design; vptr: no RTTI types of the exe; pointer-overflow: guest address arithmetic wraps in u32 by design;
# null: a null host pointer faults anyway (SIGSEGV -> the game's handler names it), and its check data alone made rows.a 245 MB.
# asan-instrumentation-with-call-threshold=0: checks as calls (__asan_load4...), not inline: the program 2.6x instead of 6-10x (measured on g_115.cpp,
# xaia335d0c_01.cpp, 24.12): the inline build was 1.34 GB in memory and left the guest under its 1.5 GB (mem.cpp gstop) below the shadow at 7FFF8000.
# -fsanitize-recover=address: a sweep (asan_sweep_a40.py, halt_on_error=0) reports every place a flight reaches, once each, not only the first;
# with the default halt_on_error=1 (plants, single runs) the first report still ends the program.
SAN="-fsanitize=address,undefined -fno-sanitize=alignment,vptr,pointer-overflow,null --param asan-instrumentation-with-call-threshold=0 -fsanitize-recover=address -fno-omit-frame-pointer -g1 -DBSP_ASAN"
TEXT=0x01400000            # below the guest reservation (10000000): the sanitizer's shadow starts at 7FFF8000, the usual 70000000 leaves the guest too little room
STEPS="${*:-pull core rows facade boot pkg plant}"
fail() { echo "ASAN FAILED $1"; exit 1; }
has() { case " $STEPS " in *" $1 "*) return 0;; esac; return 1; }
mkdir -p $D && cd $D || fail "work folder $D"
if has pull; then
  echo "pull: lane $LANE sources from big (read only, nice 19, idle IO)"
  find x64 rows l4 -name '*.mgorig' -delete 2>/dev/null                       # the pulled files are the new originals
  rm -rf core rows x64 l4 r4 pkg; mkdir -p l4
  ssh -o BatchMode=yes lab "cd ~/bsp_ci/agents/$LANE && nice -n 19 ionice -c3 tar -cf - --exclude=core/o --exclude=core/core.a --exclude=rows/o --exclude=rows/rows.a \
      --exclude=x64/o --exclude=x64/runr --exclude=x64/bsp_boot_rows --exclude='*.log' core rows x64 r4 pkg bsp_guest.exe bsp_ultra.ini replace.ini" | tar -xf - || fail "pull: sources"
  # the facade and renderer SOURCES (staged closure of the lane; big's objects are gcc 13 / glibc 2.39: the A40 has gcc 11 / glibc 2.35, so they are built here)
  ssh -o BatchMode=yes lab "cd ~/bsp_ci/agents/$LANE/l4 && nice -n 19 ionice -c3 tar -cf - x64 shared gen o/r4/r4id.h o/r4/r4id.txt" | tar -xf - -C l4 || fail "pull: facade sources"
  if [ ! -d $W/data_$DATA/scripts ]; then
    echo "pull: game data $DATA (once)"; mkdir -p $W/data_$DATA.part
    ssh -o BatchMode=yes lab "cd ~/bsp_ci/$DATA && nice -n 19 ionice -c3 tar -chf - ." | tar -xf - -C $W/data_$DATA.part && mv $W/data_$DATA.part $W/data_$DATA || fail "pull: game data"
  fi
fi
if [ -n "$OVERLAY" ]; then   # this branch's changes (asan_build.sh: one patch per file over the train) where the lane has the file: x64/, rows/, l4/x64
  Q=$OVERLAY/x64/clean/linux/boot/.memguard; [ -d $Q ] || fail "overlay: no patches"
  # each patch goes over the lane's own file (kept as .mgorig at the first patch; pull drops them); a file is written only when its text changes,
  # so make rebuilds only what changed. A file patched before and not now gets its own text back; a file added before and not now is removed.
  put() { if cmp -s "$1" "$2"; then rm -f "$1"; else mv "$1" "$2"; fi; }
  touched=" "
  for p in $Q/*.patch; do f=$(basename $p .patch | tr % /); n=0
    new=0; grep -q '^--- /dev/null' $p && new=1                              # a file this branch adds: into every lane copy that has its folder
    for t in x64 rows l4/x64; do if [ $new = 1 ]; then [ -d $t/$(dirname $f) ] || continue; else [ -f $t/$f ] || continue; fi; n=$((n+1))
      if [ $new = 1 ]; then : > $t/$f.mgnew; [ -f $t/$f.mgorig ] || : > $t/$f.mgorig; else [ -f $t/$f.mgorig ] || cp -p $t/$f $t/$f.mgorig; cp $t/$f.mgorig $t/$f.mgnew; fi
      patch -s -f --no-backup-if-mismatch $t/$f.mgnew < $p || fail "overlay: $f does not apply in $t"
      put $t/$f.mgnew $t/$f; touched="$touched$t/$f "; done
    [ $n -gt 0 ] || fail "overlay: lane has no $f"; done
  for o in $(find x64 rows l4/x64 -name '*.mgorig' 2>/dev/null); do f=${o%.mgorig}; case "$touched" in *" $f "*) continue;; esac
    if [ -s $o ]; then cp $o $f.mgnew; put $f.mgnew $f; else rm -f $f; fi; rm -f $o; done
  # the makefiles' hooks (SAN appended to F, TEXT link address), into the lane's own makefiles
  for m in core/core.mk rows/rows.mk x64/clean/linux/boot/boot.mk; do
    grep -q 'F+=$(SAN)' $m || { awk '{print} !d && /^F=/ {print "F+=$(SAN)"; d=1}' $m > $m.t && mv $m.t $m; } || fail "overlay: SAN in $m"; done
  grep -q 'TEXT?=' x64/clean/linux/boot/boot.mk || sed -i 's/^BOOT_LINK=\(.*\)-Wl,-Ttext-segment=0x70000000/TEXT?=0x70000000\nBOOT_LINK=\1-Wl,-Ttext-segment=$(TEXT)/' x64/clean/linux/boot/boot.mk
  grep -q 'Ttext-segment=$(TEXT)' x64/clean/linux/boot/boot.mk || fail "overlay: TEXT in boot.mk"
  echo "overlay: $(ls $Q | wc -l) patches, makefile hooks in"
fi
if has core; then
  echo "core: the translation with the sanitizers ($(ls core/gen/*.cpp | wc -l) files)"
  (cd core && rm -rf o core.a && nice -n 19 make -j$J -f core.mk core.a SAN="$SAN" > make.log 2>&1) || { grep -A3 '^FAIL' core/make.log | head; fail "core: core.a"; }
fi
if has rows; then
  echo "rows: our C++ with the sanitizers"
  (cd rows && rm -rf o rows.a && nice -n 19 make -k -j$J -f rows.mk rows.a SAN="$SAN -fpermissive" > rows_make.log 2>&1); F=$(grep -c '^FAIL' rows/rows_make.log)
  [ -s rows/rows.a ] || fail "rows: rows.a not made"
  echo "rows: $F units did not compile (rows_weak.cpp stands in, as in the lane):"; grep -A2 '^FAIL' rows/rows_make.log | head -12
fi
if has facade; then   # as build_l4.sh (d3d9 facade, win_shim_impl) and m2_build.sh (r4core as BSP_R4_LIB, ocean_host/foam, rt_vk, r4api_linux plain names); no sanitizer here
  echo "facade: d3d9 facade + renderer objects with gcc $(g++ -dumpversion)"
  DXI=$HOME/bsp_farm/linux_native/dxvk/include/dxvk; [ -d $DXI ] || DXI=$HOME/bsp_farm/linux_native/dxvk/include
  VK=${VK:-$HOME/bsp_farm/linux_p_l4/vk}; [ -f /usr/include/vulkan/vulkan.h ] && VK=   # Vulkan headers: the system has none on the A40 (build_l4.sh VK=)
  cd $D/l4 && rm -rf o/d3d9 o/test o/r4/*.o && mkdir -p o/d3d9 o/test o/r4
  I="-include x64/d3d9/linux/d3d9_posix.h -include x64/clean/own/exe/addresses.h -Ix64/renderer/linux -I$DXI -Ix64/clean -Ix64/clean/gen_src/modules/render_core -Ishared -Ix64"
  F="-std=c++20 -O2 -g1 -fno-strict-aliasing -fpermissive -w -DNOMINMAX"
  RI="-Ix64/renderer/src/host_dx11 -Ix64/renderer/linux -include win_shim.h -I$DXI -Ix64/renderer/src -I. -Ix64/clean/gen_src/modules/ocean/include -Igen ${VK:+-I$VK}"; RF="-std=c++17 -O2 -g1 -fno-strict-aliasing -w"
  { for f in x64/d3d9/*.cpp; do echo "$F $I -c $f -o o/d3d9/$(basename ${f%.cpp}).o"; done
    echo "$F $I -c x64/renderer/linux/win_shim_impl.cpp -o o/test/win_shim_impl.o"
    echo "$RF $RI -DBSP_R4_LIB -include $D/l4/o/r4/r4id.h -c x64/renderer/r4core.cpp -o o/r4/r4core.o"
    for n in host foam; do echo "$RF $RI -c x64/clean/gen_src/modules/ocean/src/ocean_$n.cpp -o o/r4/ocean_$n.o"; done
    echo "$RF $RI -c x64/renderer/linux/r4api_linux.cpp -o o/r4/r4api_linux.o"
    echo "$RF -Ix64/renderer/rt_vk -I$DXI ${VK:+-I$VK} -c x64/renderer/rt_vk/rt_vk.cpp -o o/r4/rt_vk.o"
  } > facade_jobs.txt
  nice -n 19 xargs -P $J -I{} sh -c 'g++ {} 2>> facade_errors.txt || echo "FAILED {}"' < facade_jobs.txt > facade_failed.txt
  [ -s facade_failed.txt ] && { head -5 facade_failed.txt; grep -m10 "error" facade_errors.txt; fail "facade: objects"; }
  cd $D; echo "facade: $(ls l4/o/d3d9/*.o | wc -l) facade + $(ls l4/o/r4/*.o | wc -l) renderer objects"
fi
if has boot; then
  echo "boot: runtime + imports + link at $TEXT"
  DX=$HOME/bsp_farm/linux_native/dxvk/lib/x86_64-linux-gnu; [ -d $DX ] || DX=$HOME/bsp_farm/linux_native/dxvk/lib
  D9="$(ls $D/l4/o/d3d9/*.o | tr '\n' ' ') $D/l4/o/test/win_shim_impl.o"
  (cd x64 && rm -rf o bsp_boot_rows && nice -n 19 make -j$J -f clean/linux/boot/boot.mk CORE=../core/core.a ROWS=../rows "D9_O=$D9" "R4_O=$(ls $D/l4/o/r4/*.o | tr '\n' ' ')" \
     "R4_LIBS=-L$DX -ldxvk_d3d11 -ldxvk_dxgi -static-libasan -static-libubsan -static-libstdc++ -static-libgcc" "TEST_O=o/boot_test_linux.o o/test_autostart.o o/boot_input_script_linux.o" TEXT=$TEXT SAN="$SAN" bsp_boot_rows > m2_make.log 2>&1) \
    || { grep -E "error:|multiple definition" x64/m2_make.log x64/rows_link.log 2>/dev/null | head -20; head -20 x64/rows_undefined.txt 2>/dev/null; fail "boot: link"; }
  m=0; while read -r _ _ va _ _ msz _; do e=$((va + msz)); [ $e -gt $m ] && m=$e; done < <(readelf -lW x64/bsp_boot_rows | grep ' LOAD ')
  printf 'boot: program %X..%X = %d MB; guest room below the shadow (7FFF8000, less the 40000000 hole) = %d MB, mem.cpp needs 1536\n' $((TEXT)) $m $(((m - TEXT) >> 20)) $(((0x7FFF8000 - (m > 0x10000000 ? m : 0x10000000) - 0x4000000) >> 20))
fi
# boot: the sanitizer runtimes, libstdc++ and libgcc linked in (static), as the package's self-test asks of bin/bsp_native (m7_build.sh does the same)
if has pkg; then   # the lane's package with this bsp_native (manifest row follows, as ng2's mkpkg.sh)
  rm -rf pkg_asan && cp -al pkg pkg_asan && rm pkg_asan/bin/bsp_native pkg_asan/MANIFEST.tsv && cp x64/bsp_boot_rows pkg_asan/bin/bsp_native || fail "pkg"
  awk -F'\t' -v OFS='\t' -v s=$(stat -c %s x64/bsp_boot_rows) -v h=$(sha256sum x64/bsp_boot_rows | cut -d' ' -f1) '$1=="bin/bsp_native"{$2=s;$3=h}{print}' pkg/MANIFEST.tsv > pkg_asan/MANIFEST.tsv
  echo "pkg: $D/pkg_asan"
fi
if has plant; then   # G64_ASAN_PLANT: mem.cpp's planted guest heap faults must be named by the sanitizer (use after free, past the end) and the UB plant by UBSan
  for p in free over ub; do
    rm -rf plant_$p && mkdir -p plant_$p
    ASAN_OPTIONS=handle_segv=0:handle_sigbus=0:handle_sigfpe=0:allow_user_segv_handler=1:detect_leaks=0:log_path=$D/plant_$p/asan UBSAN_OPTIONS=print_stacktrace=1:log_path=$D/plant_$p/ubsan \
      LD_LIBRARY_PATH=$D/pkg/lib G64_ASAN_PLANT=$p timeout 60 ./x64/bsp_boot_rows > plant_$p/out.txt 2>&1
    echo "plant $p: $(cat plant_$p/asan.* plant_$p/ubsan.* plant_$p/out.txt 2>/dev/null | grep -m1 -E 'ERROR: AddressSanitizer|runtime error') | $(cat plant_$p/asan.* plant_$p/ubsan.* plant_$p/out.txt 2>/dev/null | grep -m1 -E '#[0-9]+ .* in (x32::)?asan_plant')"
  done
fi
echo "ASAN BUILT $LANE $D/pkg_asan"
