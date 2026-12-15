#!/bin/bash
# linux.sh ["TEST COMMANDS"] : builds the function test of own/planes on the Ubuntu machine (folder fn_planes, 4 compilers, below 2 GB each) and runs the commands there.
# The clocks of the two machines differ: what was edited in the last ten minutes gets the time of the Ubuntu machine, else make takes it for old.
# Default: the whole group, shows only what is not equal. Nothing is deleted there: the files are written over the old ones.
cd "$(dirname "$0")/../.." || exit 1
UB="../../../../tools/autotest/ub.sh"
T=obj/linux
mkdir -p $T
python -B tests/planes/branches.py $T/cov || exit 1
ls own/shared/*.cpp own/planes/*.cpp tests/writer/harness.cpp tests/writer/planes*_test.cpp > $T/linux_sources.txt
tar -czf $T/linux_sources.tgz *.h own/*.h own/shared own/planes own/ai/*.h tests/writer/harness.* tests/writer/notes.h tests/writer/planes*
cp tests/planes/linux.mk $T/
RUN=${1:-"timeout -k 5 400 ./t planes > all.txt 2>&1; grep -a -A2 '^DIFF\|^NOCASE' all.txt | cut -c1-700; grep -a WEAK all.txt | cut -c1-200; tail -n 1 all.txt"}
BUILD="mkdir -p clean; ln -sfn ../fn_ora/bodies/runtime runtime; tar -xzf linux_sources.tgz -C clean; find clean -mmin -10 -exec touch {} +; sed -i '/ORA_CHILD/d; s,C:/BSP/BSP_Source/out/ref/,../fn_ora/,' clean/tests/writer/harness.cpp; make -k -j3 -f linux.mk t > make.log 2>&1; grep -E 'error|undefined|multiple' make.log | head -40 | cut -c1-260; grep -q 'not remade' make.log && exit 1"
bash "$UB" big fn_planes "$BUILD; export ORA_EXE=\$PWD/../fn_ora/bsp_hybrid.exe; $RUN" $T/linux_sources.tgz $T/linux_sources.txt $T/linux.mk $T/cov
