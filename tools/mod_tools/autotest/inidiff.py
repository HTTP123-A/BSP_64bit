import sys,re
def rd(p):
    d={};s=''
    for l in open(p,encoding='utf-8',errors='replace'):
        l=l.strip(); m=re.match(r'\[(.+?)\]',l)
        if m: s=m[1]; continue
        if not l or l[0] in ';#' or '=' not in l: continue
        k,v=l.split('=',1); d[s,k.strip()]=v.split(';')[0].strip()
    return d
a,b=rd(sys.argv[1]),rd(sys.argv[2])
for k in sorted(set(a)|set(b)):
    if a.get(k)!=b.get(k): print('[%s] %s: %s -> %s'%(*k,a.get(k),b.get(k)))
