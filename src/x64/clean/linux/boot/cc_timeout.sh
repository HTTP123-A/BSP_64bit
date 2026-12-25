#!/bin/bash
# cc_timeout.sh - installed by lane_build.sh as ~/bsp_ci/ccwrap/g++ on the build host; m1_run.sh, linux_sim.sh and rows_run.sh put ~/bsp_ci/ccwrap first on PATH.
# Train 2 (24.12): one cc1plus hung 72 minutes on pctest on a 3.7 KB unit and held the whole lane. Every compile (-c) now gets CC_TIMEOUT seconds
# (default 600); a compile that fails, hangs or crashes is run once more, then it fails with a 'cc_timeout:' line naming it. Links (no -c) run unchanged.
REAL=${CC_REAL:-/usr/bin/g++}
case " $* " in *" -c "*) ;; *) exec "$REAL" "$@";; esac
T=${CC_TIMEOUT:-600}; src=; for a in "$@"; do case "$a" in *.cpp|*.cc|*.c|*.S) src=$a;; esac; done
for try in 1 2; do
  timeout -k 10 "$T" "$REAL" "$@"; rc=$?; [ $rc = 0 ] && exit 0
  case $rc in 124|137) why="hung (no result in ${T} s, killed)";; *) why="exit $rc";; esac
  echo "cc_timeout: g++ $why on $src (try $try of 2)" >&2
done
exit $rc
