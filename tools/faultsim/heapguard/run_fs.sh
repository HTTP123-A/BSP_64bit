# run_fs.sh LIST TAG [N] [J] : fault sim A on big (~/bsp_ci/agents/faultsim): every lane C address of LIST under the guarded heap, each in the relinked
# judge (fs1 fs2 fs5 fs6 fs7a fs7b = lane C judges lc* + o4fs) that holds the body the game uses (select_rows.py + choice_mod.tsv).
# Results: out/TAG_<judge>.res (verdicts), out/TAG_<judge>.fs (heap findings), out/TAG_missing.txt. Idle priority (nice 19), J workers (default 12).
# FSENV="ORA_GUARD_BT=1" FSOPT="--calls" etc. pass more settings.
cd ~/bsp_ci/agents/faultsim || exit 1; L=$1; T=$2; N=${3:-100}; J=${4:-12}; mkdir -p out
renice -n 19 $$ >/dev/null
tr -d '\r' < "$L" > out/${T}_rows.txt; python3 select_rows.py out/${T}_rows.txt choice_mod.tsv out/${T} ${FSJUDGES:-fsall}
for j in $(echo ${FSJUDGES:-fsall} | tr , " "); do
  [ -s out/${T}_$j.lst ] || continue; n=$(wc -l < out/${T}_$j.lst); rm -f out/${T}_$j.fs
  env ORA=$HOME/bsp_ci/agents/autocpp_judge/$j/judge ORA_GUARD=1 ORA_FS_OUT=$PWD/out/${T}_$j.fs ORA_CASES=$PWD/cases.txt ${FSENV} \
    nice -n 19 python3 orabatch.py --list out/${T}_$j.lst -j $J --timeout 120 --out out/${T}_$j.res --n $N --tol 1e-5 ${FSOPT} > out/${T}_$j.sum 2>&1
  echo "$j: $n addresses; $(tail -1 out/${T}_$j.sum); findings $(cat out/${T}_$j.fs 2>/dev/null | wc -l)"
done
