# replay_selftest.sh [N rows]: the replay path without a game. Run 1 writes the made-up start of every case as CAP1 records (ORA_CAPTURE_DUMP, seed 1);
# run 2 replays them under another seed (7) with the guarded heap; run 3 is seed 7 without replay. Replay works when run 2 takes the branches of run 1.
cd ~/bsp_ci/agents/faultsim || exit 1; N=${1:-40}; J=$HOME/bsp_ci/agents/autocpp_judge/fsall/judge; head -$N out/allsel_fsall.lst > rp.lst; rm -f rp_dump.bin rp2.fs
O="--list rp.lst -j 12 --timeout 120 --n 20 --tol 1e-5"
env ORA=$J ORA_CAPTURE_DUMP=$PWD/rp_dump.bin ORA_CASES=$PWD/cases.txt nice -n 19 python3 orabatch.py $O --seed 1 --out rp1.res | tail -1; ls -la rp_dump.bin
env ORA=$J ORA_CAPTURE=$PWD/rp_dump.bin ORA_GUARD=1 ORA_FS_OUT=$PWD/rp2.fs ORA_CASES=$PWD/cases.txt nice -n 19 python3 orabatch.py $O --seed 7 --out rp2.res | tail -1
env ORA=$J ORA_CASES=$PWD/cases.txt nice -n 19 python3 orabatch.py $O --seed 7 --out rp3.res | tail -1
python3 - <<'PY'
import re
L=lambda f:{l.split("\t")[0]:l.rstrip("\n").split("\t") for l in open(f)}
a,b,c=L("rp1.res"),L("rp2.res"),L("rp3.res"); s=lambda x:(re.findall(r"\|sides ([01]+)",x[5]) or [""])[0]
print("branch pattern equal to the dumped run: replayed %d, plain seed 7 %d, of %d"%(sum(s(a[v])==s(b.get(v,a[v][:5]+[""])) for v in a),sum(s(a[v])==s(c.get(v,a[v][:5]+[""])) for v in a),len(a)))
import collections; print("verdicts replayed:",collections.Counter(x[3] for x in b.values()))
PY
grep -c "	CPP	" rp2.fs 2>/dev/null
