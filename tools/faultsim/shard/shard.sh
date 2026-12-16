# shard.sh TAG JUDGE LIST [HOSTS] [-- orabatch options]: fault sim on several Ubuntu machines at once (runs on big, in ~/bsp_ci/agents/faultsim).
#   TAG    name of the run: results in out/TAG/ (res.tsv = one line per row from every host, res.fs = heap findings, hosts.tsv = host, rows, threads, seconds)
#   JUDGE  a judge binary linked -static (build_judge.sh makes one per build): the same file runs on big (glibc 2.39) and pctest / a40 (2.35)
#   LIST   rows, one address a line
#   HOSTS  big:14,pctest:6,a40:24 (default). The rows are cut in parts as large as each host's threads. Rules of the hosts, kept here:
#          big     nice 19, at most 14 threads (2 left for others)
#          pctest  nice 19, at most 4 of its 8 threads (PCTEST_MAX; the Linux host gate needs the rest), folder ~/bsp_ci/agents/faultsim_shard
#          a40     shared server: nice 19, at most 100 threads (A40_MAX; owner 16.12), no more than (112 - load - 8) and 1 per 2 GB of free memory; only ~/bsp_farm (here ~/bsp_farm/bspfs)
#   env    CAPFILE=flight captures (cut per chunk by capsplit.py), SWITCHES=replace.ini of the build (the judge keeps the body the game runs), GUARD=0 (no guarded heap), N=cases a row (80), T=timeout a row (300 s)
# Every host gets one bundle (judge, orabatch.py, the exe, dict, cases, recipes, zdata, the switches) by rsync from big; nothing else is touched there.
cd ~/bsp_ci/agents/faultsim || exit 2
TAG=$1; JUDGE=$(readlink -f $2); LIST=$(readlink -f $3); HOSTS=${4:-big:14,pctest:6,a40:24}; shift 3; [ $# -gt 0 ] && [ "$1" != "--" ] && shift; [ "$1" = "--" ] && shift; MORE="$*"
[ -x "$JUDGE" ] && [ -f "$LIST" ] || { echo "shard: no judge $JUDGE or list $LIST"; exit 2; }
file "$JUDGE" | grep -q "statically linked" || { echo "shard: $JUDGE is not linked -static (pctest / a40 have glibc 2.35)"; exit 2; }
O=out/$TAG; rm -rf $O; mkdir -p $O/b; t0=$(date +%s)
B=$O/b; cp -lL "$JUDGE" $B/judge 2>/dev/null || cp -L "$JUDGE" $B/judge; cp -lL orabatch.py dict.txt bsp_hybrid.exe cases.txt recipes.txt $B/ 2>/dev/null || cp -L orabatch.py dict.txt bsp_hybrid.exe cases.txt recipes.txt $B/; cp -rL zdata $B/; [ -n "$SWITCHES" ] && cp -L "$SWITCHES" $B/sw.ini   # 16.12 agent 4: hard links on big (a bundle + run dir per run filled the disk); laneAC: these two copies stood behind the comment (every row "died")
[ -f "$(dirname "$JUDGE")/results.txt" ] && cp -L "$(dirname "$JUDGE")/results.txt" $B/results.txt   # return registers claimed by the C++ (judge/claims.py, 16.12 agent 4): the judge reads $JUDGE/results.txt
CAPS=; if [ -n "$ORA_CAPTURE" ]; then mkdir -p $B/caps; k=0; for c in ${ORA_CAPTURE//,/ }; do cp -L $c $B/caps/c$k.bin; CAPS="$CAPS,\$PWD/caps/c$k.bin"; k=$((k+1)); done; CAPS=${CAPS#,}; fi   # flight captures go along
dir_of() { case $1 in big) echo $HOME/bsp_ci/agents/faultsim/$O/run_big;; pctest) echo bsp_ci/agents/faultsim_shard/$TAG;; a40) echo bsp_farm/bspfs/$TAG;; esac; }
ssh_of() { case $1 in pctest) echo pctest;; a40) echo eac_a40;; esac; }
# threads now: a40 by its load
declare -A CAP; TOT=0
for hc in ${HOSTS//,/ }; do h=${hc%%:*}; c=${hc##*:}
  if [ $h = a40 ]; then l=$(ssh -o ConnectTimeout=10 eac_a40 "cut -d' ' -f1 /proc/loadavg" 2>/dev/null | cut -d. -f1); [ -z "$l" ] && { echo "a40 not reachable: left out"; continue; }; m=$(ssh -o ConnectTimeout=10 eac_a40 "awk '/MemAvailable/ {print int(\$2/1048576)}' /proc/meminfo" 2>/dev/null); f=$((112 - l - 8)); [ $f -lt $c ] && c=$f; [ $c -gt ${A40_MAX:-100} ] && c=${A40_MAX:-100}; [ -n "$m" ] && [ $((m / 2)) -lt $c ] && c=$((m / 2)); [ $c -lt 1 ] && { echo "a40 busy (load $l, $m GB free): left out"; continue; }; fi   # owner 16.12: up to 100 cores, 2 GB per judge worker, back off under the other users' load
  if [ $h = pctest ]; then ssh -o ConnectTimeout=10 pctest true 2>/dev/null || { echo "pctest not reachable: left out"; continue; }; [ $c -gt ${PCTEST_MAX:-4} ] && c=${PCTEST_MAX:-4}; fi   # 4 of 8: the Linux host gate runs there too (its CPU alarms)
  [ $h = big ] && [ $c -gt 14 ] && c=14
  [ $c -lt 1 ] && { echo "$h: no free threads now: left out"; continue; }
  CAP[$h]=$c; TOT=$((TOT + c)); done
[ $TOT -gt 0 ] || { echo "shard: no host"; exit 2; }
# work queue: the list in chunks of CH rows (default 400: every chunk starts its workers once); every host takes the next free chunk when it is done (mkdir = atomic claim), so a slow or
# busy host (a40 under other users' load) takes fewer and nobody waits for the last one.
grep -v '^#' "$LIST" | awk 'NF' > $O/all.lst; N_ROWS=$(wc -l < $O/all.lst); mkdir -p $O/q; split -l ${CH:-400} -d -a 4 $O/all.lst $O/q/c_
[ -n "$CAPFILE" ] && python3 capsplit.py $O/q ${CAPFILE//,/ }          # CAPFILE=a.bin,b.bin: flight captures, cut per chunk (each case starts from a real state)
TRAPENV=$(grep -q "trap=1" "$JUDGE.cmd" 2>/dev/null && echo ORA_TRAP_HOST=1)   # a trap judge (build_judge.sh default since 16.12 late) is armed
ENVS="$TRAPENV ORA=\$PWD/judge JUDGE=\$PWD FS_DATA=\$PWD/zdata ${SWITCHES:+ORA_SWITCHES=\$PWD/sw.ini} ${CAPS:+ORA_CAPTURE=$CAPS} $([ "${GUARD:-1}" = 1 ] && echo 'ORA_GUARD=1 ORA_FS_OUT=$PWD/res.fs')"
run_one() { h=$1; c=${CAP[$h]}; d=$(dir_of $h); s=$(ssh_of $h); a=$(date +%s); n=0; rows=0
  if [ $h = big ]; then mkdir -p $d && cp -al $B/. $d/ 2>/dev/null || rsync -a $B/ $d/; else ssh $s "mkdir -p $d" && rsync -a $B/ $s:$d/ || return; fi
  for q in $(ls -d $O/q/c_* | grep -v -e '\.cap$' -e '\.taken$'); do mkdir $q.taken 2>/dev/null || continue; k=$(basename $q)
    cmd="cd $d && rm -f res.tsv res.fs && cp part_$k.lst part.lst && env $ENVS nice -n 19 python3 orabatch.py --list part.lst -j $c --timeout ${T:-300} --n ${N:-80} --tol 1e-5 --out res.tsv $MORE > run.log 2>&1"
    CE=; [ -f $q.cap ] && CE="ORA_CAPTURE=\$PWD/part_$k.cap"; cmd=${cmd/env /env $CE }
    if [ $h = big ]; then cp $q $d/part_$k.lst && { [ -f $q.cap ] && cp $q.cap $d/part_$k.cap; true; } && bash -c "$cmd"; cp $d/res.tsv $O/r_$k.tsv 2>/dev/null; cp $d/res.fs $O/r_$k.fs 2>/dev/null
    else rsync -a $q $s:$d/part_$k.lst && { [ -f $q.cap ] && rsync -a $q.cap $s:$d/part_$k.cap; true; } && ssh $s "$cmd"; rsync -a $s:$d/res.tsv $O/r_$k.tsv 2>/dev/null; rsync -a $s:$d/res.fs $O/r_$k.fs 2>/dev/null; fi
    n=$((n + 1)); rows=$((rows + $(wc -l < $q))); done
  echo -e "$h\t$rows rows\t$n chunks\t$c threads\t$(( $(date +%s) - a )) s" >> $O/hosts.tsv; }
for h in "${!CAP[@]}"; do run_one $h & done; wait
cat $O/r_*.tsv 2>/dev/null | sort > $O/res.tsv; cat $O/r_*.fs 2>/dev/null > $O/res.fs
echo "== shard $TAG: $N_ROWS rows on ${!CAP[*]} ($TOT threads), wall $(( $(date +%s) - t0 )) s"; sort $O/hosts.tsv
echo "verdicts: $(cut -f4 $O/res.tsv | sort | uniq -c | sort -rn | awk '{printf "%s %s, ", $2, $1}')missing $((N_ROWS - $(wc -l < $O/res.tsv)))"
echo "heap findings only in our C++: $(grep -c '	CPP	' $O/res.fs 2>/dev/null || echo 0)"
