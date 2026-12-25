#!/bin/bash
# test_play_guard.sh - the runners' play_guard.sh and the compile worker (remote_cl.py) against a fake big: a throw-away home folder whose
# ~/bsp_ci/playguard/playing_linux.py answers what the test says. Linux; refuses to run on big itself.   bash tools/build/test_play_guard.sh
[ -d ~/bsp_ci/playguard ] && { echo "refused: this is big (the owner's machine)"; exit 2; }
R=$(cd "$(dirname "$0")/../.." && pwd); T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; BAD=0; H=$T/home; mkdir -p $H/bsp_ci/playguard $T/boot
ck() { if eval "$2"; then echo "  ok   $1"; else echo "  FAIL $1"; BAD=1; fi; }
echo 'import os, sys; print("fake answer", sys.argv[1:]); sys.exit(int(open(os.path.join(os.path.dirname(__file__), "rc")).read()))' > $H/bsp_ci/playguard/playing_linux.py
cp "$R/src/x64/clean/linux/boot/play_guard.sh" $T/boot/; printf '. "$(dirname "$0")/play_guard.sh" || exit 75\necho STARTED\n' > $T/boot/runner.sh
ask() { echo $1 > $H/bsp_ci/playguard/rc; OUT=$(HOME=$H bash $T/boot/runner.sh 2>&1); RC=$?; }
ask 1; ck "runner: nobody plays (1) -> starts" '[ $RC = 0 ] && [[ "$OUT" == STARTED ]]'
for a in 0 2 7; do ask $a; ck "runner: answer $a -> refused, nothing started" '[ $RC = 75 ] && [[ "$OUT" == *REFUSED* ]] && [[ "$OUT" != *STARTED* ]]'; done
mv $H/bsp_ci/playguard $H/bsp_ci/pg_off; OUT=$(HOME=$H bash $T/boot/runner.sh 2>&1); ck "runner on a machine without the guard (pctest, a40) -> starts" '[[ "$OUT" == STARTED ]]'; mv $H/bsp_ci/pg_off $H/bsp_ci/playguard
cp "$R/tools/build/remote_cl.py" $H/bsp_ci/
work() { echo $1 > $H/bsp_ci/playguard/rc; OUT=$(echo '{"proto": 2, "env": {}, "md5": {}, "host": "", "tree": {}}' | HOME=$H timeout 60 python3 -B $H/bsp_ci/remote_cl.py $T/root $T/wine $T/prefix 1 0 - 1 2>&1); }
for a in 0 2; do work $a; ck "compile worker: answer $a -> {ok: false}, the owner plays" '[[ "$OUT" == *"\"ok\": false"*"owner playing"* ]]'; done
work 1; ck "compile worker: free -> goes on (stops at the missing computer name of this test)" '[[ "$OUT" == *"no computer name"* ]] && [[ "$OUT" != *"owner playing"* ]]'
[ $BAD = 0 ] && echo "play_guard test: ok" || echo "play_guard test: FAILED"; exit $BAD
