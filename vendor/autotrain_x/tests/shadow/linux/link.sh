# S=-static: for the small machine (older glibc)
# link.sh [OUT]: (Ubuntu) real = recorded calls + oracle + all C++ modules of the tree. T = folder with o/m_*.o, default t4_check; X = folder whose o/m_*.o take the place of those of T (faulty versions)
T=${T:-../t4_check}; OUT=${1:-real}; L=$(for f in $(find $T/o -name 'm_*.o' -size +0 | sort); do b=$(basename $f); [ -n "$X" ] && [ -s "$X/o/$b" ] && f=$X/o/$b; echo $f; done)
g++ $S -no-pie -Wl,-z,muldefs -Wl,-Ttext-segment=0x70000000 -o $OUT.new $L $T/o/stub.o o/real.o o/rt.o o/world.o o/uc.o o/cov/*.o -Wl,--whole-archive o/core.a -Wl,--no-whole-archive -ldl -lpthread > link.log 2>&1; grep -oE "undefined reference to .*|relocation truncated.*" link.log | sort | uniq -c | sort -rn | head -20; [ -x $OUT.new ] && mv $OUT.new $OUT; ls -la $OUT
