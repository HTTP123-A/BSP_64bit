cd "/c/BSP/Battlestation Pacifics/MOD/agents/sub/guest64_script"; timeout 170 python -B tests/argcount/clean.py --own clean/own/script --all 2>/dev/null | grep "=====\|clean/own/script" | cut -c1-250
python -B - <<'P'
import pickle,re,collections
out,un=pickle.load(open('obj/argc.pkl','rb')); print('script calls read',sum('own/script' in f[0] for f in out),'of which unresolved',sum('own/script' in f[0] for f in un))
P
