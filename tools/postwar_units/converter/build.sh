#!/bin/bash
# build.sh [unit...]: GLB pack -> <PW_OUT>/mmod/<unit> (all units when none is named). Folders: paths.py. One unit at a time, low priority wrapper outside.
cd "$(dirname "$0")" || exit 2; eval "$(python -B paths.py)"; export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1; bad=0
P=" $(python -B paths.py units plane | sed 's/:[^ ]*//g') "; U="$*"; [ -n "$U" ] || U=$(python -B paths.py units | sed 's/:[^ ]*//g')
mkdir -p "${P_OUT}logs"
for u in $U; do case "$P" in *" $u "*) k=plane;; *) k=ship;; esac
  python -B conv_$k.py "$(python -B paths.py cfg $u)" > "${P_OUT}logs/build_$u.log" 2>&1 || { echo "BUILD FAIL $u"; bad=1; }; tail -1 "${P_OUT}logs/build_$u.log"; done
exit $bad
