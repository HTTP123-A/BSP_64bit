# snap_pipeline.sh SNAP_GZ TAG BUILD [ROWS] : real-state replay of one atomic snapshot on one build judge (big, ~/bsp_ci/agents/faultsim/a5).
#   SNAP_GZ  e.g. ~/bsp_ci/agents/linuxhost/snaps/snap_B1033_ijn12_60s_atomic.bin.gz
#   TAG      short name of the run, e.g. b1033
#   BUILD    build dir under ../builds with a linked judge (judge_o16 if there, else judge), e.g. g_d03a756d8
#   ROWS     row list (default tgt.lst: critical rows without flight capture + lane E crash rows)
# Steps: unpack -> TAG.snp, minidump TAG.dmp (judge --dump: the whole snapshot at its real addresses), snap2cap --noobj -> TAG.cap (states: real
# `this`, register inputs, call-site arguments), orabatch pure states (no boundary edits) -> TAG.tsv, then TAG_vs_snp3.tsv = rows whose verdict
# differs from the reference run snp3.tsv (B10.32 snapshot on B10.28). Prints one summary line. Nothing is deleted (TAG.snp / TAG.dmp stay:
# move them to ~/QNAP/Legacy_Stuffs/bsp_snaps_old/ when done, with a line in MOVED.log there).
set -e; cd ~/bsp_ci/agents/faultsim/a5; S=$1; T=$2; G=$PWD/../builds/$3; L=${4:-tgt.lst}
J=$G/judge_o16; [ -x $J ] || J=$G/judge
[ -f $T.snp ] || zcat $S > $T.snp
[ -f $T.dmp ] || nice -n 19 python3 snap2mdmp.py $T.snp $T.dmp
nice -n 19 ~/bsp_ci/venv/bin/python snap2cap.py $T.snp ../bsp_hybrid.exe ../recipes.txt $L $T.cap --report $T.rep --noobj
awk -F'\t' '$3>0{print $1}' $T.rep > ${T}_have.lst
cd ..; env ORA_TRAP_HOST=1 ORA_CAPTURE=$PWD/a5/$T.cap ORA_CMP_EDGE=0 ORA_EDGE=0 JUDGE=$G ORA=$J FS_DATA=$PWD/zdata ORA_SWITCHES=$G/sw.ini ORA_GUARD=1 ORA_FS_OUT=$PWD/a5/$T.fs \
  nice -n 19 python3 orabatch.py --list a5/${T}_have.lst -j 14 --timeout 300 --n 16 --tol 1e-5 --dump $PWD/a5/$T.dmp --out a5/$T.tsv > a5/$T.log 2>&1 || true   # exit 1 when a row differs
cd a5; join -t "$(printf '\t')" -a 2 <(cut -f1,4,6 snp3.tsv | sort) <(cut -f1,4,6 $T.tsv | sort) | awk -F'\t' 'NF<5 || $2!=$4' > ${T}_vs_snp3.tsv
echo "$T on $3 ($(basename $J)): $(wc -l < ${T}_have.lst) rows with states; $(cut -f4 $T.tsv | sort | uniq -c | tr '\n' ' '); changed vs snp3: $(wc -l < ${T}_vs_snp3.tsv) (a5/${T}_vs_snp3.tsv)"
