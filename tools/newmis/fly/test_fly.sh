#!/bin/bash
# test_fly.sh - the plants of the flight scripts, on pctest (B20.12 NEWMIS3; 24.12 moved off big): the real package passes the gate; a copy with the stock
# MANIFEST.tsv (the changed bsp_ultra.ini then differs from it, the fault of the smoke flight 23.12) must be refused as INFRA before any game starts;
# the judge: a Lua error before / after the end line; the machine: "big" is refused by lx_fly.sh and nm3_fly.sh refuses a machine that is not pctest.
HERE=$(cd "$(dirname "$0")" && (pwd -W 2>/dev/null || pwd)); PC="python -B $HERE/../../linuxfly/pctest.py"; ok=1
out=$(bash "$HERE/lx_fly.sh" XT T big); rc=$?; echo "plant target_big: rc $rc $out"; case "$rc $out" in "2 REFUSED: big "*) ;; *) ok=0;; esac
out=$(bash "$HERE/nm3_fly.sh" XT /tmp 2>&1); rc=$?; echo "plant other_machine: rc $rc $out"; case "$rc $out" in "2 NM3 REFUSED"*) ;; *) ok=0;; esac
K=$($PC kit newmis_fly "$HERE/nm3_fly.sh") || exit 2
$PC run "K=$K"'; B=~/bsp_ci/agents/claude2_newmis3; X=$B/plant_$$; mkdir -p $X; ok=1
  out=$(bash $K/nm3_fly.sh GATE /tmp 1 1); echo "real package: $out"; case "$out" in *"GATE ok"*) ;; *) ok=0;; esac
  cp -al $B/pkg $X/pkg; rm -f $X/pkg/MANIFEST.tsv
  H=$(printf x | sha256sum | cut -c1-64); awk -F"\t" -v OFS="\t" -v h=$H "\$1 == \"game/bsp_ultra.ini\" {\$3 = h} {print}" $B/pkg/MANIFEST.tsv > $X/pkg/MANIFEST.tsv
  out=$(NM3_PKGDIR=$X/pkg bash $K/nm3_fly.sh GATE /tmp 1 1); echo "plant stock_manifest: $out"; case "$out" in *INFRA*self-test*) ;; *) ok=0;; esac
  out=$(NM3_PKG=$X/none bash $K/nm3_fly.sh GATE /tmp 1 1); echo "plant no_package: $out"; case "$out" in *"INFRA no package"*) ;; *) ok=0;; esac
  # judge plants: a Lua error before the end line fails the flight; the same STOP only after a win (debriefing path) does not
  J=$X/judge; mkdir -p $J/before/run $J/after/run
  printf "lua: NEWMIS XT start\nNMA t 600 own 3/3 foe 0/2 p1 OK p2 OK s1 OK s2 OK\nlua64: Lua error outside of a protected call: attempt to index a nil value\nlua: NEWMIS XT won all t=600\n" > $J/before/run/guest64.log
  printf "lua: NEWMIS XT start\nNMA t 600 own 3/3 foe 0/2 p1 OK p2 OK s1 OK s2 OK\nlua: NEWMIS XT won all t=600\nMISSION game state 13 -> 5\nlua64: Lua error outside of a protected call: attempt to index a nil value\nSTOP: lua64: Lua error outside of a protected call: attempt to index a nil value\n" > $J/after/run/guest64.log
  a=$(NM3_JUDGE_ONLY=1 bash $K/nm3_fly.sh XT $J/before 1 1 | tail -1); echo "plant error_before_end: $a"; case "$a" in *FAIL*"Lua errors"*) ;; *) ok=0;; esac
  a=$(NM3_JUDGE_ONLY=1 bash $K/nm3_fly.sh XT $J/after 1 1 | tail -1); echo "real stop_after_win: $a"; case "$a" in *PASS*) ;; *) ok=0;; esac
  rm -rf "${X:?}"; [ $ok = 1 ]' < /dev/null || ok=0
[ $ok = 1 ] && echo 'test_fly: PASS (5 plants caught, 2 real cases pass)' || { echo 'test_fly: FAIL'; exit 1; }
