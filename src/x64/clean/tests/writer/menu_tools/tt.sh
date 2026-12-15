# tt.sh "GROUPS" [seconds]: build, run, show the first difference; also written to tt.out
cd /c/Users/ngqua/AppData/Local/Temp/claude/s/815193330760/scratchpad
T=$(ls "/c/BSP/Battlestation Pacifics/MOD/agents/sub/menu64/clean/tests/writer/" | grep "^menu.*_test.cpp" | sed 's/\.cpp//' | tr '\n' ' ')
timeout ${2:-170} bash ut.sh "harness $T" "for g in $1; do setarch -R timeout 100 ./t \$g 2>&1; echo code \$?; done" 2>&1 | python dif.py | cut -c1-900 | head -90 | tee tt.out
