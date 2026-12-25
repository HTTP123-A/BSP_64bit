#!/bin/bash
# asan_build.sh - memguard part 2 (main PC, Git Bash): the Linux ASan + UBSan flavour of a lane, built on the A40 through big (jump only).
#   LANE=l2011 bash src/x64/clean/linux/boot/asan_build.sh [steps of asan_a40.sh: pull core rows boot pkg plant]
# Sends asan_a40.sh and this tree's changed files (runtime/mem.cpp: guest heap poisoning; eh/seh.cpp; the makefiles with SAN / TEXT) to
# ${MG_W:-/dev/shm/memguard}/overlay on the A40 and runs it there (nice 19). Big: never built or run on, it only gives the lane's sources (asan_a40.sh pull).
# Runs of the result: asan_sweep.sh. Last line: "ASAN BUILT ..." or "ASAN FAILED ...".
H="$(cd "$(dirname "$0")" && pwd)"; X64="$(cd "$H/../../.." && pwd)"
read JUMP A40 < "${G:-C:/BSP/g2d_wt}/out/a40_ssh.txt" || { echo "ASAN FAILED: no out/a40_ssh.txt (\"user@big a40alias\", not in git)"; exit 2; }; LANE=${LANE:-l2011}
R() { ssh -o BatchMode=yes -o ConnectTimeout=20 $JUMP "ssh -o BatchMode=yes $A40 $*"; }
# this branch's own changes since its merge base with the train (MG_BASE, default train2: the lane may be newer) as patches for the lane's files (whole files would bring
# the train's other changes into an older lane: train2's rows.mk names units l2011 does not have). The makefiles' SAN / TEXT: asan_a40.sh.
Q="$X64/clean/linux/boot/.memguard"; rm -rf "$Q"; mkdir -p "$Q"   # one patch per changed file (asan_a40.sh applies each where the lane has the file)
for f in $(cd "$X64/../.." && git diff --name-only "${MG_BASE:-train2}"...HEAD -- src/x64/runtime src/x64/eh src/x64/clean/own 'src/x64/clean/linux/boot/*.cpp' 'src/x64/clean/linux/boot/*.h'); do
  r=${f#src/x64/}; (cd "$X64/../.." && git diff --relative=src/x64 "${MG_BASE:-train2}"...HEAD -- "$f") > "$Q/$(echo "$r" | tr / %).patch" || { echo "ASAN FAILED: git diff $f"; exit 1; }
done
(cd "$X64/.." && tar -cf - x64/clean/linux/boot/.memguard x64/clean/linux/boot/asan_a40.sh x64/clean/linux/boot/asan_sweep_a40.py x64/clean/linux/boot/asan_supp.txt) \
  | R "'rm -rf ${MG_W:-/dev/shm/memguard}/overlay && mkdir -p ${MG_W:-/dev/shm/memguard}/overlay && tar -xf - -C ${MG_W:-/dev/shm/memguard}/overlay && echo SENT'" | grep -q SENT || { echo "ASAN FAILED send"; exit 1; }
rm -rf "$Q"
# detached on the A40 (the build takes longer than an ssh session should): poll with  R 'tail ${MG_W:-/dev/shm/memguard}/asan_build_<lane>.log'
R "'cd ${MG_W:-/dev/shm/memguard} && W=${MG_W:-/dev/shm/memguard} LANE=$LANE OVERLAY=${MG_W:-/dev/shm/memguard}/overlay setsid nohup bash overlay/x64/clean/linux/boot/asan_a40.sh $* > asan_build_$LANE.log 2>&1 < /dev/null & echo started: A40 ${MG_W:-/dev/shm/memguard}/asan_build_$LANE.log'"
