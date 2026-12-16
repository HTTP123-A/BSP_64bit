# nightly.sh [BUILD]: the nightly fuzz of fault sim, when the machines are idle (cron on big, e.g. "30 1 * * * bash ~/bsp_ci/agents/faultsim/nightly.sh").
# A new seed every night (the date): new made-up cases for every row the game runs, and the flights' captured states (ingest/*/cap_*.bin) replayed with it.
# Idle = big load < 4 and no game build running here; pctest and a40 are asked by shard.sh (a40: its own load decides its threads). Results out/night_<date>/.
cd ~/bsp_ci/agents/faultsim || exit 2; B=${1:-$(ls -td builds/g_* 2>/dev/null | head -1 | xargs -r basename)}; [ -n "$B" ] || { echo "nightly: no build judge"; exit 2; }
l=$(cut -d' ' -f1 /proc/loadavg | cut -d. -f1); [ "$l" -lt 4 ] || { echo "nightly: big is busy (load $l), not tonight"; exit 0; }
D=$(date +%Y%m%d); SW=builds/$B/sw.ini; [ -f $SW ] || SW=builds/$B/sw_all.txt
ORA_SWITCHES=$PWD/$SW builds/$B/judge list 2>/dev/null | cut -f1 | grep -E '^[0-9A-F]{8}$' > out/night_$D.lst
CAP=$(ls ingest/*/cap_*.bin 2>/dev/null | tr '\n' ','); [ -n "$CAP" ] && export ORA_CAPTURE=${CAP%,}
SWITCHES=$PWD/$SW N=120 T=600 bash shard.sh night_$D builds/$B/judge out/night_$D.lst big:14,pctest:6,a40:24 -- --seed $D > out/night_$D.txt 2>&1
tail -4 out/night_$D.txt
# z3 over every leaf row (formal/run_all.sh; z3 is installed on big only - pctest/a40 would need the owner's OK for pip install z3-solver)
l=$(cut -d' ' -f1 /proc/loadavg | cut -d. -f1); [ "$l" -lt 8 ] && (cd formal && bash run_all.sh night_$D 8 8 > all_night_$D.log 2>&1)
