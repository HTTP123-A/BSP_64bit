# build_judge.sh BUILD [JOBS=14]: on big, in ~/bsp_ci/agents/faultsim/builds/BUILD (clean/ = the build's src/x64/clean, unpacked by faultsim.py judge):
# every clean/own/**/*.cpp compiled with g++ for the guarded judge (lane E's flags for these texts, rt_gcc of autocpp_ora), then ONE judge linked:
# the build's own bodies + the guarded comparison o4fs + start states fsset. Files that do not compile are listed in bad.txt (their rows stay "nobody").
cd ~/bsp_ci/agents/faultsim/builds/$1 || exit 2; J=${2:-14}; A=$HOME/bsp_ci/agents/autocpp_ora; JD=$HOME/bsp_ci/agents/autocpp_judge; E=$HOME/bsp_ci/agents/laneE_scene
F="-std=c++20 -I$A/rt_gcc -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -fno-aggressive-loop-optimizations -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fpermissive -fno-pie -O1 -include $E/std_first.h -include $A/rt_gcc/pre_gcc.h -include clean/pre_x64.h -Iclean -I. -Igs/src -Igs/src/modules/lua_cpp -Igs/src/modules/gui -Igs/src/modules/render_core -Igs/src/modules/ocean/include"
mkdir -p o runtime; [ -e clean/gen_src ] || ln -s ../gs/src clean/gen_src; [ -e gen_src ] || ln -s gs/src gen_src; [ -e dll ] || ln -s gs/src/dll dll; echo '#include "'$A'/rt/guest.h"' > runtime/guest.h; for h in gs/src/modules/lua_cpp/lua_types.h sg/script/lua_cpp/lua_types.h; do [ -f $h ] && sed -i 's/template <class Read> auto read(int32_t k, Read use) const {/template <class Read> auto read(int32_t k, Read use) const -> decltype(use((const LuaObject*)nullptr)) {/' $h; done   # g++: a deduced return type must be known before its use in the class (MSVC waits)
rm -f bad.txt; { find clean/own -name '*.cpp'; echo clean/entry.cpp; } | sort > srcs.txt
cat srcs.txt | nice -n 19 xargs -P $J -I{} sh -c 'o=o/$(echo {} | sed "s|^clean/||; s|/|_|g; s|\.cpp$|.o|"); [ -f $o ] && [ $o -nt {} ] && exit 0; g++ '"$F"' -c {} -o $o 2> $o.err && rm -f $o.err || { rm -f $o; echo {} >> bad.txt; }'
find clean/own -name '*.c' | sort > csrcs.txt; for f in $(cat csrcs.txt); do o=o/$(echo $f | sed "s|^clean/||; s|/|_|g; s|\.c$|.o|"); [ -f $o ] || nice -n 19 gcc -O1 -w -fwrapv -fno-pie -ffp-contract=off -fno-math-errno -Iclean -c $f -o $o 2> $o.err && rm -f $o.err || echo $f >> bad.txt; done   # the CRT's math (crt2008_math.c)
sort -u bad.txt -o bad.txt 2>/dev/null; echo "compiled $(ls o/*.o | wc -l) of $(wc -l < srcs.txt), bad $(cat bad.txt 2>/dev/null | wc -l)"
# FIXO (default faultsim/fix_o/*.o): corrected exe translations that go before core.a (rudder_fix.o: the RUDDER_LAG caves, push ADDR; ret = jump). FIXO= turns them off.
# link: hand-written own rows first, then lane C, then generated (the judge keeps the first body registered for an address)
ls o/*.o | grep -v -e 'own_generated_' -e 'own_lanec_' -e '_test\.o$' > objs.txt; ls o/*.o | grep 'own_lanec_' >> objs.txt; ls o/*.o | grep 'own_generated_' >> objs.txt
FIXOBJ=$(for f in ${FIXO-$HOME/bsp_ci/agents/faultsim/fix_o/*.o}; do [ -f "$f" ] && echo $f; done)
O=$JD/o4fs; AO=$A/o; rm -f stubs.cpp stubs.o defsym.txt
lnk() { nice -n 19 g++ -no-pie -static -Wl,-Ttext-segment=0x70000000 -o ${JOUT:-judge} $(cat objs.txt) $FIXOBJ $(ls stubs.o 2>/dev/null) $(cat defsym.txt 2>/dev/null) $JD/fsset/*.o $(if [ -d o_cov ] && ls o_cov/*.o >/dev/null 2>&1; then echo o_cov/*.o; else echo $JD/o/cov/*.o; fi) $O/g_patch.o $O/cmp.o $O/rt.o $O/world.o $AO/uc.o $O/batch.o -Wl,--whole-archive $AO/core.a -Wl,--no-whole-archive -Wl,--allow-multiple-definition -ldl -lpthread -Wl,--no-demangle > link.log 2>&1; }
lnk; { echo '#include <cstdint>'; echo 'namespace x32 { struct Cpu; void call(Cpu&, uint32_t); bool rep_on(const char*, uint32_t) { return true; } }'; echo 'namespace gui { uint64_t gui_game_call(uint32_t, uint32_t, uint32_t, const uint32_t*, uint32_t, uint32_t); } extern "C" uint64_t gui_game_call(uint32_t t, uint32_t c, uint32_t d, const uint32_t* a, uint32_t n, uint32_t r) { return gui::gui_game_call(t, c, d, a, n, r); }'
  grep -o "undefined reference to \`k3_[0-9A-F]*'" link.log | grep -o 'k3_[0-9A-F]*' | sort -u | sed -E 's/k3_([0-9A-F]+)/extern "C" void k3_\1(x32::Cpu\& c) { x32::call(c, 0x\1u); }/'; } > stubs.cpp
cat >> stubs.cpp <<'STUB'
// what the game's host gives these rows (boot.exe / ultra), for the judge: the counter of direct calls off (count_calls.cpp is not in the judge) and the
// ini readers giving their default. 16.12: k3_counting stood on fs_unlinked by --defsym (a DATA symbol on a function address = "on"), so every direct
// C++ -> C++ call went to k3_count -> abort: 2,400 rows "crash" in the first gate. Data symbols are never stubbed by address again (list below).
#include <cstring>
namespace x32 { bool k3_counting = false; void k3_count(uint32_t) {} }
namespace ultra { int IniInt(const char*, const char*, int d) { return d; } float IniFloat(const char*, const char*, float d) { return d; }
  void IniString(const char*, const char*, const char* d, char* out, unsigned n) { if (out && n) { strncpy(out, d ? d : "", n - 1); out[n - 1] = 0; } } void Log(const char*, ...) {} }
STUB
echo '#include <cstdio>' >> stubs.cpp; echo '#include <cstdlib>' >> stubs.cpp; echo 'extern "C" void fs_unlinked() { fputs("faultsim: a function of a file that does not build for the judge was called\\n", stderr); abort(); }' >> stubs.cpp
g++ -c -O1 stubs.cpp -o stubs.o && lnk; grep -o "undefined reference to \`[^']*'" link.log | grep -o "\`[^']*'" | tr -d "\`'" | sort -u | grep -v '^k3_' | sed 's/.*/-Wl,--defsym,&=fs_unlinked/' > defsym.txt; [ -s defsym.txt ] && lnk; echo "link exit $? ($(grep -c '^extern \"C\" void k3' stubs.cpp) k3 stubs, $(wc -l < defsym.txt) functions that end the case)"; grep -o "undefined reference to \`[^']*'" link.log | sort | uniq -c | sort -rn | head -12; ls -la judge 2>/dev/null
