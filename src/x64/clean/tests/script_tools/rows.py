# rows.py p-file root...: plain fields of a class reader as table rows
import re,sys
out=[];seen=0
root=[r.replace('\\','\\\\') for r in sys.argv[2:]]
def path(p):
    for r in sys.argv[2:]:
        if p.startswith(r+'.'): return p[len(r)+1:]
    return re.sub(r'^(&s-\d+|s\d+(_\w+)?|G)\.','',p)
def num(x): 
    x=float(x); return repr(float('%.7g'%x)).rstrip('0').rstrip('.') if x==int(x) else repr(float('%.7g'%x))
for l in open(sys.argv[1]).read().split('\n'):
    m=re.match(r'   (?:L|edi_\w+)->(b)?_([0-9A-F]+) = (.*)$',l)
    if not m: continue
    e=m[3]; f='1'
    k=re.match(r"^\((.*) / 100\)$",e)
    if k: e=k[1]; f='1 / 100'
    k=re.match(r"^\(\((.*) \* 3.14159274\) / 180\)$",e)
    if k: e=k[1]; f='kRadians'
    k=re.match(r'^(num|int|bool|Float|Integer|Boolean)<([^<>|]*?)(?: \| ([^<>|]*))?>$',e)
    if not k: k=re.match(r'^(num|int|bool)\(([^()<>|]*?)\)()$',e)
    if not k: continue
    d=k[3] or '0'
    if d.startswith('0xFF'): d=str(int(d,16)-2**32)
    kind={'num':'','Float':'','int':'kWhole','Integer':'kWhole','bool':'kFlag','Boolean':'kFlag'}[k[1]]
    try: d=num(d)
    except ValueError: print('// ?',l); continue
    t='{"%s", 0x%s'%(path(k[2]),m[2])
    a=[d]
    if kind or f!='1': a.append(kind or 'kNumber')
    if f!='1': a.append(f)
    if a==['0']: a=[]
    print('    '+', '.join([t]+a)+'},')
