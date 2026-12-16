# run_pilot.sh: the z3 pilot, 4 runs (20 random leaf rows; 20 rows of >= 12 instructions; both again as mutation self tests). Results pilot_*.txt, wall time in pilot_time.txt
cd ~/bsp_ci/agents/faultsim/formal || exit 2; export PYTHONNOUSERSITE=1
P="nice -n 19 $HOME/bsp_ci/venv/bin/python eqpilot.py ${JUDGE:-../../autocpp_judge/fsall/judge} ../../autocpp_ora/bsp_hybrid.exe lc_rows.txt ${N:-20}"
t0=$(date +%s)
SEED=1 Z3_TIMEOUT=60 $P > pilot_any.txt 2>&1; EQ_MUTATE=1 SEED=1 $P > pilot_mut1.txt 2>&1
EQ_MIN=12 SEED=2 Z3_TIMEOUT=60 $P > pilot_min12.txt 2>&1; EQ_MIN=12 EQ_MUTATE=1 SEED=2 $P > pilot_mut12.txt 2>&1
echo "$(( $(date +%s) - t0 )) s" > pilot_time.txt
