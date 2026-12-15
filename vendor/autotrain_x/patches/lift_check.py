# lift_check.py: translates the new functions and every patched function of obj/bsp_guest.exe with the lifter and lists instructions it can't translate. Writes nothing.
import sys,os,json,types
H=os.path.dirname(os.path.abspath(__file__)); L=H+'/../lifter/'; sys.path.insert(0,L)
t=open(L+'uidis.py',encoding='utf-8').read(); i=t.index("EXE='"); e=t.index("'",i+5); t=t[:i]+"EXE='"+(H+'/../obj/bsp_guest.exe').replace('\\','/')+t[e:]
m=types.ModuleType('uidis'); m.__file__=L+'uidis.py'; sys.modules['uidis']=m; exec(compile(t,'uidis.py','exec'),m.__dict__)
import bisect,re
src=open(L+'gen_all.py',encoding='utf-8').read(); g={'__file__':L+'gen_all.py','__name__':'lift_check'}; exec(compile(src[:src.index('if __name__')] if 'if __name__' in src else src,'gen_all.py','exec'),g)
j=json.load(open(H+'/../obj/bsp_guest.json')); F={int(v,16):k for k,v in j['functions'].items()}
for p in j['places']:
    v=int(p['va'],16)
    if m.code(v) and v<0x1200000: q=m.STARTS[bisect.bisect_right(m.STARTS,v)-1]; F.setdefault(q,m.NAMES[q])
bad=0
for v,n in sorted(F.items()):
    r=g['lift1'](v); body=str(r[1]); tr=sorted(set(re.findall(r'trap\(c, (0x[0-9A-Fa-f]+)',body)))
    if r[1] is None or tr: bad+=1; print('%08X %s: %s'%(v,n,tr or 'not translated'))
print('lift check: %d functions, %d with a problem'%(len(F),bad)); sys.exit(bool(bad))
