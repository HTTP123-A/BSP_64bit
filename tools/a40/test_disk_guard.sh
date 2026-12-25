#!/bin/bash
# test_disk_guard.sh - tools/a40/disk_guard.sh + cl_guard.py on a throw-away home folder (Linux; nothing outside mktemp -d is read as "the farm").
#   bash tools/a40/test_disk_guard.sh        exit 0 = ok. Plants: free space under the limit, old / fresh / used / linked folders, a held build lock.
H=$(cd "$(dirname "$0")" && pwd); T=$(mktemp -d); trap 'kill $SL $LK 2>/dev/null; rm -rf "$T"' EXIT; BAD=0
ck() { if eval "$2"; then echo "  ok   $1"; else echo "  FAIL $1"; BAD=1; fi; }
g() { HOME=$T/home DISK_GUARD_MIN_GB=${MIN:-0} DISK_GUARD_DAYS=${DAYS:-0} DISK_GUARD_DRY=$DRY DISK_GUARD_CL_HOURS=$CLH bash "$H/disk_guard.sh" "$@" 2>&1; }
F=$T/home/bsp_farm; mkdir -p $F/bspfs/{old,used,sub/deep} $F/bspgame/runs/r1 $F/native_runs/{runs/n1,cur} $F/mw/live/c/BSP/a $T/other/keep $F/bin; echo x | tee $F/bspfs/{old,used,sub/deep}/f $F/bspgame/runs/r1/f $F/native_runs/runs/n1/f $F/native_runs/cur/f $T/other/keep/f $F/mw/live/c/BSP/a/{x.obj,x.pch,x.cpp} > /dev/null
ln -s $T/other/keep $F/bspfs/link; (cd $F/bspfs/used && exec sleep 300) & SL=$!; sleep 1.2
# DAYS=2: everything here is fresh
OUT=$(DAYS=2 g shard); ck "files of today stay (2 days)" '[ -d $F/bspfs/old ]'
DRY=1 g shard > $T/dry; ck "dry run lists, removes nothing" 'grep -q "would remove .*bspfs/old" $T/dry && [ -d $F/bspfs/old ]'
OUT=$(g shard); ck "old outputs of the job's kind go (DAYS=0)" '[ ! -e $F/bspfs/old ] && [ ! -e $F/bspfs/sub ]'
ck "a folder a process of ours stands in stays" '[ -f $F/bspfs/used/f ]'
ck "a link is not followed, its target stays" '[ -L $F/bspfs/link ] && [ -f $T/other/keep/f ]'
ck "the other kinds are not touched" '[ -f $F/bspgame/runs/r1/f ] && [ -f $F/native_runs/runs/n1/f ] && [ -f $F/mw/live/c/BSP/a/x.obj ]'
g native > /dev/null; ck "native: runs/ only, cur/ stays" '[ ! -e $F/native_runs/runs/n1 ] && [ -f $F/native_runs/cur/f ]'
flock $F/mw/remote_cl.lock sleep 300 & LK=$!; sleep 0.5; CLH=0 g cl > /dev/null; ck "objects stay while a build holds the lock" '[ -f $F/mw/live/c/BSP/a/x.obj ]'; pkill -P $LK; kill $LK 2>/dev/null; wait $LK 2>/dev/null
CLH=0 g cl > /dev/null; ck "cl: old objects go, sources stay" '[ ! -e $F/mw/live/c/BSP/a/x.obj ] && [ ! -e $F/mw/live/c/BSP/a/x.pch ] && [ -f $F/mw/live/c/BSP/a/x.cpp ]'
# space: the limit above what the disk has = the disk is under the limit
for k in fly shard native cl check; do OUT=$(MIN=99999999 DAYS=2 g $k); RC=$?; ck "$k refused under the limit (exit 2, INFRA)" '[ $RC = 2 ] && [[ "$OUT" == *INFRA*under* ]]'; done
OUT=$(MIN=0 g check); ck "enough space: go" '[ $? = 0 ]'
FREE=$(df -Pk $F | awk 'NR==2 {print int($4/1048576)}'); OUT=$(HOME=$T/home bash $H/disk_guard.sh check 2>&1); RC=$?; if [ $FREE -ge 41 ]; then W=0; else W=2; fi; ck "default limit 40 GB: $FREE GB free -> exit $W" '[ $RC = $W ]'
OUT=$(HOME=$T/nohome bash $H/disk_guard.sh check 2>&1); ck "no farm folder: refused" '[ $? = 2 ]'
# the compile helper: guard first, then the worker with the same arguments
printf 'import sys\nprint("WORKER", sys.argv[1:], sys.stdin.readline().strip())\n' > $T/worker.py
OUT=$(echo '{"tree":{}}' | HOME=$T/home CL_GUARD_WORKER=$T/worker.py DISK_GUARD_MIN_GB=0 python3 -B $H/cl_guard.py a b); ck "cl_guard: space -> the worker runs, arguments and stdin kept" '[ "$OUT" = "WORKER ['"'a', 'b'"'] {\"tree\":{}}" ]'
OUT=$(echo '{"tree":{}}' | HOME=$T/home CL_GUARD_WORKER=$T/worker.py DISK_GUARD_MIN_GB=99999999 python3 -B $H/cl_guard.py a b); ck "cl_guard: disk nearly full -> {ok: false}, no worker" '[[ "$OUT" == "{\"ok\": false"*INFRA* ]] && [[ "$OUT" != *WORKER* ]]'
[ $BAD = 0 ] && echo "disk guard test: ok" || echo "disk guard test: FAILED"; exit $BAD
