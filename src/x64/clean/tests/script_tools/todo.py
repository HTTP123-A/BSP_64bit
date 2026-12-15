import json,re,glob,sys
W="C:/BSP/Battlestation Pacifics/MOD/agents/sub/guest64_script/clean/own/script/"
done=set()
for f in glob.glob(W+'*.cpp'):
    done|={int(x,16) for x in re.findall(r'ROW\(0x([0-9A-F]+)',open(f).read())}
t=open('slim.txt').read()
parts=re.split(r'(?m)^== ',t)[1:]
lo,hi=(int(x,16) for x in sys.argv[1:3])
for p in parts:
    m=re.search(r'\b([0-9A-F]{6})\b',p.split('\n')[0]); va=int(m.group(1),16)
    if lo<=va<hi and va not in done: print('== '+p.rstrip())
