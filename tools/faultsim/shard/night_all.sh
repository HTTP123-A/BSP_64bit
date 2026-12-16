#!/bin/bash
# night_all.sh: THE nightly run of fault sim (owner 16.12: "Đồng ý, đặt lịch chạy ban đêm đi"). One user crontab line on big runs it (see FAULT_SIM_PLAN.md):
#   30 1 * * * /bin/bash $HOME/bsp_ci/agents/faultsim/night_all.sh >> $HOME/bsp_ci/agents/faultsim/out/night_cron.log 2>&1
# Order (16.12 evening, owner: no full sweep): 1 change-aware selection of the newest build (fastlist.py) + flight captures, sharded a40 + big + pctest; skip when nothing changed
#        2 z3 on changed lane C leaf rows (EQ_TURNS 8), big
#        3 light mutation sample (mutate.py K=5, new seed every night)
#        4 Linux host nightly checks (existing binaries in ~/bsp_ci/agents/linuxhost, read only; long captain run)
#        5 faultsim.json (out/night_<date>/faultsim.json and out/faultsim_latest.json; dash.py on Windows pulls it)
# Rules: nice 19 everywhere; one run at a time (flock); skipped when big has < 5 GB free (no full sweep any more: a selection needs ~1 GB); results in out/night_<date>/. pctest / a40 have no cron entry.
H=$HOME/bsp_ci/agents/faultsim; cd $H || exit 2; D=$(date +%Y%m%d); O=out/night_$D; T0=$(date +%s)
exec 9>$H/night_all.lock; flock -n 9 || { echo "$(date) night_all: another run holds the lock"; exit 0; }
free=$(df -BG --output=avail / | tail -1 | tr -dc 0-9); [ "${free:-0}" -lt ${NIGHT_MIN_GB:-5} ] && { echo "$(date) night_all: only ${free} GB free on big, skipped"; exit 0; }
renice -n 19 $$ > /dev/null; mkdir -p $O; log() { echo "$(date +%H:%M:%S) $*" | tee -a $O/steps.txt; }
J=$(ls -t builds/*/judge 2>/dev/null | head -1); B=$(dirname $J); SW=$B/sw.ini; [ -f $SW ] || SW=$B/sw_all.txt; log "build $B"; [ -n "$NIGHT_DRY" ] && { log "dry run: stop"; exit 0; }
# 16.12 evening (owner): NO full sweep, not even at night ("one thorough test only when the code is finished": shard.sh over every row + mutate.py K=40 stay as tools,
# run only on request). The night runs the same change-aware selection as the per-build pre-flight (gate/fastlist.py: changed rows + callers depth 2 + critical set)
# against the newest build, z3 only on changed lane C leaf rows, a light mutation sample (K=5), and skips everything when nothing changed since the last night.
SIG="$(basename $B) $(md5sum < ${J}.cmd 2>/dev/null | cut -c1-12) $(cat $B/o/*.o 2>/dev/null | md5sum | cut -c1-12)"
if [ "$SIG" = "$(cat out/night_last.txt 2>/dev/null)" ] && [ -z "$NIGHT_FORCE" ]; then log "nothing changed since the last night ($SIG): skipped"; exit 0; fi
# 1 selection
python3 fastlist.py $(basename $B) > $O/selection.txt 2>&1; L=out/gate_$(basename $B | sed 's/^g_//').lst; cp $L $O/rows.lst; cp ${L%.lst}.sel $O/rows.sel 2>/dev/null; log "selection: $(tail -1 $O/selection.txt | cut -d' ' -f2-)"
CAP=$(find ingest -name "cap_*.bin" -size +0 2>/dev/null | sort | tr '\n' ',')   # non-empty captures, cut per chunk by capsplit.py (CAPFILE): the whole 3.8 GB as ORA_CAPTURE went into every bundle (6.6 GB, 16.12)
CAPFILE=${CAP%,} SWITCHES=$PWD/$SW N=80 T=600 CH=60 bash shard.sh sweep_$D $J $O/rows.lst a40:100,big:6,pctest:4 -- --seed $D > $O/sweep.txt 2>&1
cp out/sweep_$D/res.tsv $O/sweep_res.tsv 2>/dev/null; cp out/sweep_$D/res.fs $O/sweep_res.fs 2>/dev/null; log "sweep (selection): $(grep verdicts $O/sweep.txt)"
python3 - $O/sweep_res.tsv $(basename $B) <<'PY'
import sys, time, os
st = 'out/gate_state.tsv'; d = {l.split('\t')[0]: l for l in open(st)} if os.path.exists(st) else {}
for l in open(sys.argv[1], errors='replace') if os.path.exists(sys.argv[1]) else []:
    p = l.split('\t')
    if len(p) > 3: d[p[0]] = '%s\t%s\t%s\t%s\n' % (p[0], p[3], sys.argv[2], time.strftime('%Y-%m-%d_%H:%M'))
open(st, 'w').write(''.join(d[k] for k in sorted(d)))
PY
# 2 z3 on the CHANGED lane C leaf rows only (big + pctest; none changed = skipped)
ZJ=../../autocpp_judge/fsall/judge; mkdir -p $O/z3; grep -P '\tchanged$' $O/rows.sel 2>/dev/null | cut -f1 | sort > $O/z3/changed.txt; python3 -c "import sys; c={int(l,16) for l in open(sys.argv[1]) if l.strip()}; [sys.stdout.write(l) for l in open(sys.argv[2]) if l.split() and int(l.split()[0],16) in c]" $O/z3/changed.txt formal/lc_rows.txt > formal/night_rows.txt
if [ -s formal/night_rows.txt ]; then P=6; log "z3: $(wc -l < formal/night_rows.txt) changed leaf rows"
  for i in $(seq 0 $((P-1))); do (cd formal && EQ_SHARD=$i/$P EQ_TURNS=8 SEED=1 Z3_TIMEOUT=60 PYTHONNOUSERSITE=1 nice -n 19 $HOME/bsp_ci/venv/bin/python eqpilot.py $ZJ ../../autocpp_ora/bsp_hybrid.exe night_rows.txt all > ../$O/z3/s$i.txt 2>&1) & done; wait
  cat $O/z3/s*.txt | grep -P '^[0-9A-F]{8}\t' > $O/z3/all.tsv; log "z3: $(cut -f3 $O/z3/all.tsv | sort | uniq -c | tr '\n' ' ')"
else log "z3: no changed lane C leaf row: skipped"; fi
# 3 light mutation sample (K=5 per class, seed = date) on the selection's results
RES=$O/sweep_res.tsv; [ -s $RES ] || RES=$(ls -t out/*/res.tsv | head -1)
MUT_TAG=_night$D nice -n 19 python3 mutate.py $(basename $B) $RES 5 $D > $O/mutation.txt 2>&1; cp out/mut_$(basename $B)_${D}_night$D/table.json $O/mutation.json 2>/dev/null
log "mutation (K=5): $(sed -n '/^class/,/^$/p' $O/mutation.txt | tr -s ' ' | tr '\n' '|')"
echo "$SIG" > out/night_last.txt
# 4 Linux host (its own binaries, read only; the long captain run of 'linux_sim.sh nightly')
( cd $HOME/bsp_ci/agents/linuxhost && export ORA_EXE=$PWD/../fn_ora/bsp_hybrid.exe GAME=$PWD/game/scripts KEYS=$PWD/clean/linux/settings_keys.tsv LC_ALL=C
  for g in ships gunnery integrate lead; do echo "== $g"; nice -n 19 setarch -R ./sim $g 2>&1 | tail -2; done; echo "== captain"; TICKS=2400 nice -n 19 setarch -R ./sim captain 2>&1 | tail -2
  echo "== msl"; nice -n 19 ./msl_step game/scripts/global/smartweapons.lua msl/step_world.lua 20 600 2>&1 | tail -6 ) > $O/linuxhost.txt 2>&1
log "linux host: $(grep -c -i fail $O/linuxhost.txt) lines with FAIL"
# 5 faultsim.json
python3 - $O > $O/faultsim.json <<'PY'
import sys, json, collections, os, time
O = sys.argv[1]; G = collections.defaultdict(collections.Counter); Z = collections.Counter()
if os.path.exists(O + '/sweep_res.tsv'):
    for l in open(O + '/sweep_res.tsv', errors='replace'):
        p = l.split('\t')
        if len(p) > 3: G[p[1]][p[3]] += 1
if os.path.exists(O + '/z3/all.tsv'):
    for l in open(O + '/z3/all.tsv'): Z[l.split('\t')[2]] += 1
mut = json.load(open(O + '/mutation.json')) if os.path.exists(O + '/mutation.json') else None
tot = collections.Counter(); [tot.update(c) for c in G.values()]
print(json.dumps(dict(updated=time.strftime('%Y-%m-%d %H:%M'), source='night_all.sh ' + O, sweep=dict(tot), modules=[dict(module=m, **c) for m, c in sorted(G.items())], z3=dict(Z), mutation=mut), indent=1))
PY
cp $O/faultsim.json out/faultsim_latest.json; log "done in $(( $(date +%s) - T0 )) s"
