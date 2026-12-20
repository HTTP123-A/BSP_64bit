# build_slot.sh WORKTREE [extra build.ps1 args]: one full build at a time on this PC, low priority, not while the owner plays. Exit = build exit.
# Compile of one or two single files needs no slot. Owner of the slot: pipeline/build_slot.d/who
L="/c/BSP/Battlestation Pacifics/MOD/pipeline/build_slot.d"; W="$1"; shift
H="/c/BSP/Battlestation Pacifics/MOD/tools/autotest/helpers/playing.sh"
for i in $(seq 1 110); do
  if bash "$H"; then sleep 20; continue; fi
  # the coordinator's build (main tree) goes first: while pipeline/build_slot.next names another tree, wait
  N="$(cat "$L.next" 2>/dev/null)"; if [ -n "$N" ] && [ "$N" != "$W" ] && [ -z "$(find "$L.next" -mmin +20 2>/dev/null)" ]; then sleep 5; continue; fi
  if mkdir "$L" 2>/dev/null; then ok=1; break; fi
  # a slot older than 30 min belongs to a killed build
  [ -n "$(find "$L" -maxdepth 0 -mmin +30 2>/dev/null)" ] && { rm -f "$L/who"; rmdir "$L" 2>/dev/null; }
  sleep 5
done
[ "$ok" = 1 ] || { echo "no slot after ~9 min (held by: $(cat "$L/who" 2>/dev/null)): call again"; exit 75; }
trap 'rm -f "$L/who"; rmdir "$L"' EXIT; echo "$W $(date +%H:%M:%S)" > "$L/who"; cd "$W" || exit 1; mkdir -p out
powershell -NoProfile -ExecutionPolicy Bypass -Command "(Get-Process -Id \$PID).PriorityClass='Idle'; & .\\build.ps1 -Config Release -NoGame $*; exit \$LASTEXITCODE" > out/slot_build.out 2>&1; rc=$?
echo "exit $rc"; [ $rc = 0 ] || { grep -hE "error C|error LNK|fatal error" out/logs/build_*.log | sort -u | head -12 | cut -c1-260; tail -4 out/slot_build.out; }; exit $rc
