cd "/c/BSP/Battlestation Pacifics/MOD/agents/sub/guest64_script"
for m in "$@"; do python -B C:/BSP/scratch/script/b.py script_$m 2>&1 | grep -v "^$\|: note" | sed 's#C:.BSP.Battlestation Pacifics.MOD.agents.sub.guest64_script.clean.own.script.##' | cut -c1-230| head -22; done
