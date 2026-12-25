# hot_run.sh JUDGEDIR REV LISTFILE [SEEDS] [JOBS]   (runs on big in ~/bsp_ci/agents/faultsim, nice 19)
# 19.12 faultsim5 (criterion 5, rule (a)): the hot rows are judged from THEIR OWN run, not from the U3 sample: always every hot row, always on the same host (big), always the same
# fixed seeds. The judge's made-up cases depend on host + seed (big seed 1 = 23 cases 8/14 on 00B6EE10, a40 = 18 cases 8/14, seed 2 = 5/14, seed 3 = 10/14), so the U3 sample (host chosen
# by the shard queue, one seed) made the percent move between gates. Result: out/hotcov_REV.tsv (res lines of all seeds, hot_cov.py unions their branch bits).
cd ~/bsp_ci/agents/faultsim || exit 2
b=$(readlink -f "$1"); REV=$2; LIST=$(readlink -f "$3"); SEEDS=${4:-1 2 3}; JOBS=${5:-10}
[ -x "$b/judge" ] && [ -f "$LIST" ] || { echo "hot_run: no judge $b or list $LIST"; exit 2; }
TRAPENV=$(grep -q "trap=1" "$b/judge.cmd" 2>/dev/null && echo ORA_TRAP_HOST=1)
rm -f out/hotcov_${REV}_s*.tsv
i=0; for s in $SEEDS; do i=$((i+1))
  env $TRAPENV ORA_GIANT=0x8000000 ORA=$b/judge JUDGE=$b FS_DATA=$PWD/zdata ORA_SWITCHES=$b/sw.ini $([ -f $b/moved_all.tsv ] && echo ORA_MOVED=$b/moved_all.tsv) ORA_GUARD=1 ORA_FS_OUT=/dev/null \
    nice -n ${NICE:-19} python3 orabatch.py --list $LIST -j $JOBS --timeout 120 --n 40 --seed $s --tol 1e-5 --out out/hotcov_${REV}_s${i}_$s.tsv > /dev/null 2>&1 &
  [ "${PAR:-0}" = 1 ] || wait   # PAR=1 (the confirm run of a few rows): all seeds at once
done; wait
cat out/hotcov_${REV}_s*.tsv > out/hotcov_$REV.tsv; echo "hot_run $REV: $(wc -l < out/hotcov_$REV.tsv) lines, seeds $SEEDS"
