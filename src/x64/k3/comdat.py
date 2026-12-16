# comdat.py A.obj B.obj : code size per function (COMDAT .text section) of two objects, differences. Read only.
import os,re,subprocess,sys,collections
W=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
env=dict(l.rstrip('\n').split('=',1) for l in open(W+'/proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
d=next(p+'\\dumpbin.exe' for p in P if os.path.exists(p+'\\dumpbin.exe'))
def sizes(o):
    h=subprocess.run([d,'/nologo','/headers',o],env=env,capture_output=True).stdout.decode('mbcs')
    sec={}
    for m in re.finditer(r'SECTION HEADER #([0-9A-F]+)\s*\n\s*(\.text\S*) name.*?\n\s*([0-9A-F]+) size of raw data',h,re.S): sec[int(m[1],16)]=int(m[3],16)
    s=subprocess.run([d,'/nologo','/symbols',o],env=env,capture_output=True).stdout.decode('mbcs')
    out=collections.Counter()
    for l in s.split('\n'):
        m=re.search(r'SECT([0-9A-F]+)\s+notype \(\)\s+(External|Static)\s+\|\s+(\S+)',l)
        if m and int(m[1],16) in sec: out[re.sub(r'\?A0x[0-9a-f]{8}','?A',re.sub(r'k3_[0-9A-F]{8}','k3_X',m[3]))]+=sec[int(m[1],16)]
    return out
a,b=sizes(sys.argv[1]),sizes(sys.argv[2])
print('sum',sum(a.values()),sum(b.values()))
for k in sorted(set(a)|set(b),key=lambda k:-abs(b[k]-a[k]))[:12]: print('%+6d %6d %6d %s'%(b[k]-a[k],a[k],b[k],k[:110]))
