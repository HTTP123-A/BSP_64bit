# snap_replay.sh TAG LIST CAPFILE [JUDGE] (big, ~/bsp_ci/agents/faultsim; deployed copy a5/rep_pure.sh): every case a PURE snapshot state from snap2cap.py (no boundary edits). Build dir: edit G.
cd ~/bsp_ci/agents/faultsim; G=$PWD/builds/g_d03a756d8; J=${4:-$G/judge_o16}; T=$1
env ORA_TRAP_HOST=1 ORA_CAPTURE=$PWD/$3 ORA_CMP_EDGE=0 ORA_EDGE=0 JUDGE=$G ORA=$J FS_DATA=$PWD/zdata ORA_SWITCHES=$G/sw.ini ORA_GUARD=1 ORA_FS_OUT=$PWD/a5/$T.fs nice -n 19 python3 orabatch.py --list $2 -j 14 --timeout 300 --n 16 --tol 1e-5 --out a5/$T.tsv > a5/$T.log 2>&1; echo done > a5/$T.done
