cd "/c/BSP/Battlestation Pacifics/MOD/agents/sub/ships64"; O=/c/Users/ngqua/AppData/Local/Temp/claude/s/815193330760/scratchpad/ships/u.txt
bash clean/tests/ships/ub.sh "bash clean/tests/ships/each.sh $1; grep -v ^equal t.txt | cut -c1-1300" > $O 2>&1
grep "error\|undefined\|BUILD\|^ *[0-9]* [A-Ze]*" $O | head -${2:-20}; grep "^[DN][IO]" $O | cut -c1-90
