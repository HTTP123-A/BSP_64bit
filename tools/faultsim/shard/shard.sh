# shard.sh TAG JUDGE LIST [HOSTS] [-- orabatch options]: fault sim on the judge machine (gate/judge_host.py; in ~/bsp_ci/agents/faultsim), and on others it can reach.
#   TAG    name of the run: results in out/TAG/ (res.tsv = one line per row from every host, res.fs = heap findings, hosts.tsv = host, rows, threads, seconds)
#   JUDGE  a judge binary linked -static (build_judge.sh makes one per build): the same file runs on every machine whatever its glibc
#   LIST   rows, one address a line
#   HOSTS  local:16 (default). The rows are cut in parts as large as each host's threads. Rules of the hosts, kept here:
#          local   the machine this runs on: nice 19, at most LOCAL_MAX threads (16). 25.12: the label 'big' is refused: the owner plays there, nothing of ours runs on it
#          pctest  nice 19, at most 4 of its 8 threads (PCTEST_MAX; the Linux host gate needs the rest), folder ~/bsp_ci/agents/faultsim_shard
#          a40     shared server: nice 19, at most 100 threads (A40_MAX; owner 16.12), no more than (112 - load - 8) and 1 per 2 GB of free memory; only ~/bsp_farm (here ~/bsp_farm/bspfs)
#   env    CAPFILE=flight captures (cut per chunk by capsplit.py), SWITCHES=replace.ini of the build (the judge keeps the body the game runs), GUARD=0 (no guarded heap), GIANT=N (default 0x8000000: a case where the exe asks the heap for a block of N bytes or more is dropped, counted '|giant', 18.12 heapfree: such a made-up size cannot exist in the game and the exe's malloc fails there while the judge's hook hands the C++ a block), N=cases a row (80), T=timeout a row (300 s)
# Every host gets one bundle (judge, orabatch.py, the exe, dict, cases, recipes, zdata, the switches) by rsync from big; nothing else is touched there.
cd ~/bsp_ci/agents/faultsim || exit 2
TAG=$1; JUDGE=$(readlink -f "$2"); LIST=$(readlink -f "$3"); HOSTS=local:16; shift 3
if [ $# -gt 0 ] && [ "$1" != "--" ]; then HOSTS=$1; shift; fi
[ "$1" = "--" ] && shift
MORE=; if [ $# -gt 0 ]; then printf -v MORE ' %q' "$@"; fi
die() { echo "shard: $*" >&2; exit 2; }
EXTRA=; inputs=()
for key in "${!ORA_@}"; do
  case $key in
    ORA_PRESET|ORA_TWIN|ORA_CASE_SHOW|ORA_CALLMATCH|ORA_FAST|ORA_GIANT|ORA_GUARD|ORA_TRAP_HOST|ORA_EDGE|ORA_CMP_EDGE|ORA_ABS_EPS|ORA_BUDGET|ORA_ALARM_MS)
      printf -v value '%q' "${!key}"; EXTRA+=" $key=$value";;
    ORA_MOVED|ORA_ONLY|ORA_SWITCHES|ORA_EXE|ORA_CASES)
      [ -f "${!key}" ] || die "$key: missing file ${!key}"
      inputs+=("$key"); EXTRA+=" $key=\$PWD/$key";;
    ORA_CAPTURE) [ -n "$ORA_CAPTURE" ] && [ -z "$CAPFILE" ] || die "ORA_CAPTURE needs files and no CAPFILE";;
    *) die "unsupported $key";;
  esac
done
[ -x "$JUDGE" ] && [ -f "$LIST" ] || { echo "shard: no judge $JUDGE or list $LIST"; exit 2; }
file "$JUDGE" | grep -q "statically linked" || { echo "shard: $JUDGE is not linked -static (pctest / a40 have glibc 2.35)"; exit 2; }
O=out/$TAG; rm -rf $O; mkdir -p $O/b; t0=$(date +%s)
B=$O/b; cp -lL "$JUDGE" $B/judge 2>/dev/null || cp -L "$JUDGE" $B/judge; cp -lL orabatch.py dict.txt bsp_hybrid.exe cases.txt recipes.txt $B/ 2>/dev/null || cp -L orabatch.py dict.txt bsp_hybrid.exe cases.txt recipes.txt $B/; cp -rL zdata $B/; [ -n "$SWITCHES" ] && cp -L "$SWITCHES" $B/sw.ini   # 16.12 agent 4: hard links on big; laneAC 19:55: these two copies stood behind the comment
[ -f "$(dirname "$JUDGE")/moved_all.tsv" ] && cp -L "$(dirname "$JUDGE")/moved_all.tsv" $B/zdata/moved_fields.tsv   # misc1219b: moved_fields.tsv + init_fields.tsv of the tree (build_judge.sh), the judge reads FS_DATA/moved_fields.tsv
[ -f "$(dirname "$JUDGE")/results.txt" ] && cp -L "$(dirname "$JUDGE")/results.txt" $B/results.txt   # return registers claimed by the C++ (judge/claims.py, 16.12 agent 4): the judge reads $JUDGE/results.txt
for key in "${inputs[@]}"; do cp -L -- "${!key}" "$B/$key" || die "cannot copy $key"; done
CAPS=
if [ -n "$ORA_CAPTURE" ]; then
  mkdir -p "$B/caps"; k=0
  [[ $ORA_CAPTURE != *$'\n'* && $ORA_CAPTURE != *, ]] || die "invalid ORA_CAPTURE"
  IFS=, read -ra captures <<< "$ORA_CAPTURE"
  for c in "${captures[@]}"; do
    cp -L -- "$c" "$B/caps/c$k.bin" || die "cannot copy ORA_CAPTURE: $c"
    CAPS="$CAPS,\$PWD/caps/c$k.bin"; k=$((k+1))
  done
  CAPS=${CAPS#,}
fi
case ",$HOSTS" in *,big:*) die "'big' is the owner's play machine: no judge runs there (use local:N)";; esac
dir_of() { case $1 in local) echo $HOME/bsp_ci/agents/faultsim/$O/run_local;; pctest) echo bsp_ci/agents/faultsim_shard/$TAG;; a40) echo bsp_farm/bspfs/$TAG;; esac; }
A40_SSH="${A40_SSH:-$(cat ~/.bsp_a40_alias 2>/dev/null || echo a40)}"   # ssh alias of the a40 host: kept off the tree (~/.bsp_a40_alias on big)
ssh_of() { case $1 in pctest) echo pctest;; a40) echo "$A40_SSH";; esac; }
# threads now: a40 by its load
declare -A CAP; TOT=0
for hc in ${HOSTS//,/ }; do h=${hc%%:*}; c=${hc##*:}
  if [ $h = a40 ]; then g=$(ssh -o ConnectTimeout=10 "$A40_SSH" 'bash ~/bsp_farm/bin/disk_guard.sh shard' 2>&1 < /dev/null) || { echo "a40 left out: $(echo "$g" | tail -1)"; continue; }; fi   # 23.12 disk guard (tools/a40/disk_guard.sh): bspfs/ folders untouched 2 days go, then >= 40 GB free on the A40's shared /E
  if [ $h = a40 ]; then l=$(ssh -o ConnectTimeout=10 "$A40_SSH" "cut -d' ' -f1 /proc/loadavg" 2>/dev/null | cut -d. -f1); [ -z "$l" ] && { echo "a40 not reachable: left out"; continue; }; m=$(ssh -o ConnectTimeout=10 "$A40_SSH" "awk '/MemAvailable/ {print int(\$2/1048576)}' /proc/meminfo" 2>/dev/null); f=$((112 - l - 8)); [ $f -lt $c ] && c=$f; [ $c -gt ${A40_MAX:-100} ] && c=${A40_MAX:-100}; [ -n "$m" ] && [ $((m / 2)) -lt $c ] && c=$((m / 2)); [ $c -lt 1 ] && { echo "a40 busy (load $l, $m GB free): left out"; continue; }; fi   # owner 16.12: up to 100 cores, 2 GB per judge worker, back off under the other users' load
  if [ $h = pctest ]; then ssh -o ConnectTimeout=10 pctest true 2>/dev/null || { echo "pctest not reachable: left out"; continue; }; [ $c -gt ${PCTEST_MAX:-4} ] && c=${PCTEST_MAX:-4}; fi   # 4 of 8: the Linux host gate runs there too (its CPU alarms)
  if [ $h = local ] && [ -d ~/bsp_ci/playguard ]; then echo "local left out: this machine has a play guard, somebody plays here"; continue; fi
  [ $h = local ] && [ $c -gt ${LOCAL_MAX:-16} ] && c=${LOCAL_MAX:-16}
  [ $c -lt 1 ] && { echo "$h: no free threads now: left out"; continue; }
  CAP[$h]=$c; TOT=$((TOT + c)); done
[ $TOT -gt 0 ] || { echo "shard: no host"; exit 2; }
# work queue: the list in chunks of CH rows (default 400: every chunk starts its workers once); every host takes the next free chunk when it is done (mkdir = atomic claim), so a slow or
# busy host (a40 under other users' load) takes fewer and nobody waits for the last one.
grep -v '^#' "$LIST" | awk 'NF' > $O/all.lst; N_ROWS=$(wc -l < $O/all.lst); mkdir -p $O/q
RT=out/rowtimes_${TAG%%_*}.tsv; HL=; for h in "${!CAP[@]}"; do HL="$HL,$h:${CAP[$h]}"; done   # 16.12 agent 7: plan.py = heavy rows dealt per host (one orabatch each), light rest in small chunks (see plan.py); PLAN=0 = the old equal chunks
if [ "${PLAN:-1}" = 1 ] && [ -f plan.py ]; then python3 plan.py $O $RT ${HL#,}; else split -l ${CH:-400} -d -a 4 $O/all.lst $O/q/c_; fi
[ -n "$CAPFILE" ] && python3 capsplit.py $O/q ${CAPFILE//,/ }          # CAPFILE=a.bin,b.bin: flight captures, cut per chunk (each case starts from a real state)
TRAPENV=$(grep -q "trap=1" "$JUDGE.cmd" 2>/dev/null && echo ORA_TRAP_HOST=1)   # a trap judge (build_judge.sh default since 16.12 late) is armed
ENVS="$TRAPENV ORA_GIANT=${GIANT:-0x8000000} ORA_TIMES=\$PWD/times.tsv ORA=\$PWD/judge JUDGE=\$PWD FS_DATA=\$PWD/zdata ${SWITCHES:+ORA_SWITCHES=\$PWD/sw.ini} ${CAPS:+ORA_CAPTURE=$CAPS} $([ "${GUARD:-1}" = 1 ] && echo 'ORA_GUARD=1 ORA_FS_OUT=$PWD/res.fs')"
run_one() { h=$1; c=${CAP[$h]}; d=$(dir_of $h); s=$(ssh_of $h); a=$(date +%s); n=0; rows=0
  if [ $h = local ]; then mkdir -p $d && cp -al $B/. $d/ 2>/dev/null || rsync -a $B/ $d/; else ssh $s "mkdir -p $d" && rsync -a $B/ $s:$d/ || return; fi
  own=; [ -f $O/own_$h ] && own=$O/q/$(cat $O/own_$h)
  # 16.12 agent 7: a host takes SEVERAL chunks at once (guided: PER=10 rows a thread, at most 1/(2*hosts) of what is left) and runs them as ONE orabatch: a 120-row chunk on a40's 100 threads waited for its slowest row (100 s) every time
  NH=${#CAP[@]}; first=1
  while :; do QS=(); rb=0
    if [ $first = 1 ] && [ -n "$own" ]; then QS=($own); rb=$(wc -l < $own); fi; first=0
    if [ ${#QS[@]} = 0 ]; then
      left=0; for q in $(ls -d $O/q/c_* | grep -v -e '\.cap$' -e '\.taken$'); do [ -d $q.taken ] || left=$((left + $(wc -l < $q))); done
      need=$(( ${PER:-10} * c )); g=$(( left / (2 * NH) )); [ $g -lt $need ] && need=$g; [ $need -lt $((2 * c)) ] && need=$((2 * c))
      for q in $(ls -d $O/q/c_* | grep -v -e '\.cap$' -e '\.taken$'); do mkdir $q.taken 2>/dev/null || continue; QS+=($q); rb=$((rb + $(wc -l < $q))); [ $rb -ge $need ] && break; done
    fi
    [ ${#QS[@]} = 0 ] && break
    k=$(basename ${QS[0]})m${#QS[@]}; M=$O/m_$k.lst; cat ${QS[@]} > $M; MC=; for q in ${QS[@]}; do [ -f $q.cap ] && MC="$MC $q.cap"; done; [ -n "$MC" ] && cat $MC > $O/m_$k.cap
    cmd="cd $d && rm -f res.tsv res.fs times.tsv && cp part_$k.lst part.lst && env $ENVS $EXTRA nice -n ${NICE:-19} python3 orabatch.py --list part.lst -j $c --timeout ${T:-300} --n ${N:-80} --tol 1e-5 --out res.tsv $MORE > run.log 2>&1"
    CE=; [ -n "$MC" ] && CE="ORA_CAPTURE=\$PWD/part_$k.cap"; cmd=${cmd/env /env $CE }
    if [ $h = local ]; then cp $M $d/part_$k.lst && { [ -n "$MC" ] && cp $O/m_$k.cap $d/part_$k.cap; true; } && bash -c "$cmd"; cp $d/res.tsv $O/r_$k.tsv 2>/dev/null; cp $d/res.fs $O/r_$k.fs 2>/dev/null; cp $d/times.tsv $O/r_$k.times 2>/dev/null
    else rsync -a $M $s:$d/part_$k.lst && { [ -n "$MC" ] && rsync -a $O/m_$k.cap $s:$d/part_$k.cap; true; } && ssh $s "$cmd"; rsync -a $s:$d/res.tsv $O/r_$k.tsv 2>/dev/null; rsync -a $s:$d/res.fs $O/r_$k.fs 2>/dev/null; rsync -a $s:$d/times.tsv $O/r_$k.times 2>/dev/null; fi
    n=$((n + 1)); rows=$((rows + $(wc -l < $M))); done
  echo -e "$h\t$rows rows\t$n chunks\t$c threads\t$(( $(date +%s) - a )) s" >> $O/hosts.tsv; }
for h in "${!CAP[@]}"; do run_one $h & done; wait
[ -n "$KEEP_RUN" ] || rm -rf $O/b $O/run_local   # 25.12: the bundle and the run folder (a judge of 230 MB, captures) go, the results stay
cat $O/r_*.tsv 2>/dev/null | sort > $O/res.tsv; cat $O/r_*.fs 2>/dev/null > $O/res.fs
cat $O/r_*.times 2>/dev/null | python3 -c "import sys,os; f='$RT'; d=dict(l.split()[:2] for l in open(f)) if os.path.exists(f) else {}; d.update(l.split()[:2] for l in sys.stdin if len(l.split())>=2); open(f,'w').write(''.join('%s\\t%s\\n'%x for x in sorted(d.items())))"   # row times for the next plan
echo "== shard $TAG: $N_ROWS rows on ${!CAP[*]} ($TOT threads), wall $(( $(date +%s) - t0 )) s"; sort $O/hosts.tsv
echo "verdicts: $(cut -f4 $O/res.tsv | sort | uniq -c | sort -rn | awk '{printf "%s %s, ", $2, $1}')missing $((N_ROWS - $(wc -l < $O/res.tsv)))"
echo "heap findings only in our C++: $(grep -c '	CPP	' $O/res.fs 2>/dev/null || true)"
