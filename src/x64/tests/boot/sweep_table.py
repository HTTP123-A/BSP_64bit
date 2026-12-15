# sweep_table.py FOLDER [NAME ...] : table of the runs fetched by sweep.py get (obj/sweep/Lap). PASS = exit 0, every mission has a RESULT line, no STOP, no script error, pictures not black
import sys,os,re
from PIL import Image
R=sys.argv[1]; N=sys.argv[2:] or sorted(os.listdir(R)); print('run | verdict | mean | worst 10 s | longest frame | guest memory most | private most | script errors | notes')
for n in N:
    d=R+'/'+n
    if not os.path.exists(d+'/exit.txt'): print(n,'| not run'); continue
    x=open(d+'/exit.txt').read().split(); t=open(d+'/live.txt',errors='replace').read(); e=open(d+'/engine.log',errors='replace').read() if os.path.exists(d+'/engine.log') else ''
    S=sorted({l.strip()[-160:] for l in e.splitlines() if re.search(r'attempt to|bad argument|stack traceback',l)}); st=re.search(r'STOP:.*',t); res=re.findall(r'MISSION RESULT (\S+): .*?mean ([\d.]+) ms, worst 10 s ([\d.]+) ms, longest frame (\d+) ms.*?alive in (\d+) %.*?ended in (\d+) %',t); want=len(set(re.findall(r'MISSION start (\S+)',t))); g=re.findall(r'in use, most (\d+) MB',t)
    dark=[Image.open(d+'/'+f).convert('L').getextrema()[1] for f in os.listdir(d) if f.startswith('frame_') and f.endswith('.png')]
    note=[]
    if 'limit' in x: note.append('over the time limit')
    if dark and max(dark)<40: note.append('BLACK')
    if 'NO ROOM' in t: note.append('NO ROOM')
    if st: note.append(st[0][:120])
    if any(int(r[4])<20 for r in res): note.append('player had a unit in %s %% of the time'%'/'.join(r[4] for r in res))
    if any(int(r[5]) for r in res): note.append('mission ended by itself')
    ok=x[1]=='0' and res and want==len(res) and not st and not S and not(dark and max(dark)<40)
    print(n,'PASS' if ok else 'FAIL','/'.join(r[1] for r in res),'/'.join(r[2] for r in res),'/'.join(r[3] for r in res),g[-1] if g else '?',x[5],len(S),'; '.join(note+S[:2]),sep=' | ')
