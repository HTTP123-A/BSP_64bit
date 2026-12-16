# run_all.sh TAG [P=8] [TURNS=4]: z3 over ALL leaf rows of the judge (env JUDGE, ROWS), P processes on big (nice 19), results formal/all_<TAG>/s<i>.txt + sum.txt.
# Rows with loops: EQ_TURNS bounds the unrolling (PROVEN-BOUNDED). Nightly: run_all.sh night_$(date +%m%d) 8 8
cd ~/bsp_ci/agents/faultsim/formal || exit 2; export PYTHONNOUSERSITE=1; T=$1; P=${2:-8}; D=all_$T; mkdir -p $D; t0=$(date +%s)
for i in $(seq 0 $((P-1))); do EQ_SHARD=$i/$P EQ_TURNS=${3:-4} SEED=1 Z3_TIMEOUT=${Z3_TIMEOUT:-60} nice -n 19 $HOME/bsp_ci/venv/bin/python eqpilot.py ${JUDGE:-../../autocpp_judge/fsall/judge} ../../autocpp_ora/bsp_hybrid.exe ${ROWS:-lc_rows.txt} all > $D/s$i.txt 2>&1 & done; wait
cat $D/s*.txt | grep -P '^[0-9A-F]{8}\t' > $D/all.tsv; { echo "wall $(( $(date +%s) - t0 )) s, turns ${3:-4}"; cut -f3 $D/all.tsv | sort | uniq -c; } > $D/sum.txt; cat $D/sum.txt
