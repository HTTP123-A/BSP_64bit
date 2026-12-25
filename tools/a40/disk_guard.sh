#!/bin/bash
# disk_guard.sh KIND - disk guard of the farm jobs on the A40 (23.12): /E holds ~/bsp_farm and is SHARED with other users (it stood at 99 %, 31 GB free).
# Deployed to ~/bsp_farm/bin/disk_guard.sh on the A40; every job start calls it first:
#   fly     a40_fly.sh (flight) and a40_tour.py (package copy)   cleans ~/bsp_farm/bspgame/runs/*
#   shard   tools/faultsim/shard/shard.sh (a40 part)             cleans ~/bsp_farm/bspfs/*          (gate_*, gatecap_*, lsp_g_*, sweep_*: one folder per TAG)
#   native  a40_native_run.sh                                    cleans ~/bsp_farm/native_runs/runs/*
#   cl      cl_guard.py (compile helper, before remote_cl.py)    cleans *.obj / *.pch below ~/bsp_farm/mw/live/c/BSP untouched for DISK_GUARD_CL_HOURS (default 48) h:
#                                                               left by builds that ran from disk instead of /dev/shm (13 GB on 23.12); nothing reads them once
#                                                               the build is over (the objects went back to main, every helper session makes its own .pch).
#                                                               At most every 6 h and never while a build holds mw/remote_cl.lock.
#   check   no cleaning, only the free-space test (also with no KIND: tools/a40/a40_sweep.py calls it so)
# 1. The job's OWN outputs untouched for DISK_GUARD_DAYS (default 2) days are removed: no file in the folder modified or changed (mtime and ctime) since,
#    no process of ours has its cwd or an open file in it, not a symlink, realpath below ~/bsp_farm (anything else is refused, never removed).
# 2. Then the job is refused when the filesystem of ~/bsp_farm has less than DISK_GUARD_MIN_GB (default 40) GB free.
# DISK_GUARD_DRY=1: only lists what would be removed (with sizes) and tests the space. Removals are logged to ~/bsp_farm/disk_guard.log.
# Messages on stderr. Exit 0 = go, 2 = refused (the callers' INFRA code), 1 = usage.
set -u
KIND=${1:-check}; MIN=${DISK_GUARD_MIN_GB:-40}; DAYS=${DISK_GUARD_DAYS:-2}; DRY=${DISK_GUARD_DRY:-0}
case "$KIND" in fly|shard|native|cl|check) ;; *) echo "usage: disk_guard.sh [fly|shard|native|cl|check]  (env DISK_GUARD_MIN_GB=40 DISK_GUARD_DAYS=2 DISK_GUARD_DRY=1)" >&2; exit 1;; esac
case "$MIN$DAYS" in *[!0-9]*) echo "disk guard: DISK_GUARD_MIN_GB and DISK_GUARD_DAYS are whole numbers" >&2; exit 1;; esac
F=$(realpath -e "$HOME/bsp_farm" 2>/dev/null) || { echo "INFRA: disk guard ($KIND): no ~/bsp_farm" >&2; exit 2; }
LOG=$F/disk_guard.log; M=$((DAYS * 1440))
say() { echo "disk guard ($KIND): $*" >&2; }
BUSY=$(for p in /proc/[0-9]*; do [ -O "$p" ] || continue; readlink "$p/cwd"; for fd in "$p"/fd/*; do readlink "$fd"; done; done 2>/dev/null | grep "^$F/" | sort -u)
inuse() { printf '%s\n' "$BUSY" | awk -v r="$1" '$0 == r || index($0, r "/") == 1 {f = 1} END {exit !f}'; }
fresh() { [ -n "$(find "$1" \( -mmin -$M -o -cmin -$M \) -print -quit 2>/dev/null)" ]; }
gone=0
clean_dirs() {   # every folder directly below $1
  local base=$1 d r k
  [ -d "$base" ] || return 0
  for d in "$base"/*/; do d=${d%/}; [ -e "$d" ] || continue
    [ -L "$d" ] && continue
    r=$(realpath -e "$d") || continue; case "$r" in "$F"/?*/?*) ;; *) say "REFUSED (not below ~/bsp_farm): $d -> $r"; continue;; esac
    fresh "$r" && continue; inuse "$r" && { say "kept (in use): $r"; continue; }
    k=$(du -sk "$r" 2>/dev/null | cut -f1); k=${k:-0}
    if [ "$DRY" = 1 ]; then say "would remove $((k / 1024)) MB $r"; gone=$((gone + k))
    else rm -rf -- "$r" && { gone=$((gone + k)); echo "$(date '+%F %T') $KIND removed $((k / 1024)) MB $r (untouched > $DAYS days)" >> "$LOG"; }; fi
  done; }
clean_objs() {
  local base=$F/mw/live/c/BSP st=$F/mw/.disk_guard_cl.stamp lk=$F/mw/remote_cl.lock n H=${DISK_GUARD_CL_HOURS:-48}
  case "$H" in *[!0-9]*) H=48;; esac; local CM=$((H * 60))
  [ -d "$base" ] || return 0
  [ "$DRY" != 1 ] && [ -n "$(find "$st" -mmin -360 2>/dev/null)" ] && return 0          # cleaned in the last 6 h
  exec 7>>"$lk"; flock -n 7 || { say "objects kept: a build holds remote_cl.lock"; exec 7>&-; return 0; }
  set -- $(find "$base" -type f \( -name '*.obj' -o -name '*.pch' \) -mmin +$CM -cmin +$CM -printf '%s\n' 2>/dev/null | awk '{s += $1; n++} END {printf "%d %d", n, s / 1024}')
  n=$1; gone=$((gone + $2))
  if [ "$DRY" = 1 ]; then say "would remove $(($2 / 1024)) MB in $n *.obj/*.pch files below $base"
  elif [ "$n" -gt 0 ]; then find "$base" -type f \( -name '*.obj' -o -name '*.pch' \) -mmin +$CM -cmin +$CM -delete 2>/dev/null
    echo "$(date '+%F %T') $KIND removed $(($2 / 1024)) MB in $n *.obj/*.pch files below $base (untouched > $H h)" >> "$LOG"; fi
  [ "$DRY" = 1 ] || touch "$st"; exec 7>&-; }
case "$KIND" in
  fly) clean_dirs "$F/bspgame/runs";;
  shard) clean_dirs "$F/bspfs";;
  native) clean_dirs "$F/native_runs/runs";;
  cl) clean_objs;;
esac
[ $gone -gt 0 ] && say "$([ "$DRY" = 1 ] && echo would free || echo freed) $((gone / 1024)) MB of own old outputs"
FREE=$(df -Pk "$F" 2>/dev/null | awk 'NR == 2 {printf "%.1f", $4 / 1048576}')
[ -n "$FREE" ] || { echo "INFRA: disk guard ($KIND): the free space of $F could not be read: not started" >&2; exit 2; }
if awk -v f="$FREE" -v m="$MIN" 'BEGIN {exit !(f < m)}'; then
  echo "INFRA: disk guard ($KIND): only $FREE GB free on the disk of ~/bsp_farm (shared /E), under $MIN GB: job not started. Free our own old outputs first (bspfs, bspgame/runs, mw/live/c/BSP objects); never other users' files" >&2
  exit 2; fi
say "$FREE GB free on the disk of ~/bsp_farm (>= $MIN GB): go"
exit 0
