# link_fsall.sh [ODIR=o4fs] [EXTRA=dir] [OVER="dir .."] [OUT=fsall]: OVER = folders (under autocpp_judge) whose objects win over the lane C judges' (a fixed build); ONE judge (autocpp_judge/fsall) with the bodies of all lane C judges (lc1 lc7a lc7b lc5 lc6 lc2; an object file name
# seen in an earlier judge is not taken again), the guarded comparison ODIR and optional start states EXTRA. With ORA_ONLY (heapguard) the bodies the game uses.
cd ~/bsp_ci/agents/autocpp_judge || exit 1; O=${1:-o4fs}; A=../../autocpp_ora/o; D=${OUT:-fsall}; mkdir -p $D; cd $D; rm -f objs.txt; touch objs.txt
for j in $OVER lc1 lc7a lc7b lc5 lc6 lc2; do for f in $(find -L ../$j/o -name '*.o'); do b=$(basename $f); grep -qx "$b" names.tmp 2>/dev/null && continue; echo $b >> names.tmp; echo $f >> objs.txt; done; done; rm -f names.tmp
echo "objects: $(wc -l < objs.txt)"
nice -n 19 g++ -no-pie -static-libstdc++ -static-libgcc -Wl,-Ttext-segment=0x70000000 -o judge ../o/own/*.o $(cat objs.txt) ${EXTRA:+../$EXTRA/*.o} ../o/cov/*.o ../$O/g_patch.o ../$O/cmp.o ../$O/rt.o ../$O/world.o $A/uc.o ../$O/batch.o -Wl,--whole-archive $A/core.a -Wl,--no-whole-archive -Wl,--allow-multiple-definition -ldl -lpthread > link.log 2>&1
strip -g judge; ls -la judge; grep -v warning link.log | head -5 | cut -c1-300; cp ../lc1/doubles.txt ../lc1/results.txt ../lc1/hollow.txt . 2>/dev/null; true
