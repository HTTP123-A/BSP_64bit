# find_missed.py [add]: function pointers in tables (.rdata, .data) and in push / mov immediates of the code that no translated function covers. add = append them to extra_vas.txt
import re,struct,sys,os
H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H+'/../..')
d=open('out/bsp_guest.exe','rb').read()
hs={int(x,16) for x in re.findall(r'^Fn s_(\w{8}) =',open('out/gen/g_table.cpp').read(),re.M)}|{int(x,16) for x in re.findall(r' Fn s_(\w{8}) =',open('out/gen/g_900.cpp').read())}|{int(l.split()[0],16) for l in open('tools/lifter/extra_vas.txt') if l.strip() and l[0]!='#'}
R=lambda v:struct.unpack_from('<I',d,v-0x400000)[0]
out={}
ok=lambda v:v not in(0x480000,0x580000,0xCCCC00) and 0x401000<=v<0xce1000 and v not in hs and d[v-0x400001] in(0xcc,0x90,0xc3) and d[v-0x400000] not in(0xcc,0,0x90)
for a in range(0xce2008,0xe17ff8,4):
    v=R(a)
    if ok(v) and sum(R(a+k) in hs for k in(-8,-4,4,8))>=(1 if v%16==0 else 2): out[v]='table %X'%a
n=len(out)
for a in range(0x401000,0xce1000):
    v=R(a)
    if v%16==0 and ok(v) and (d[a-0x400001]==0x68 or d[a-0x400001] in(0xb8,0xb9,0xba,0xbb,0xbd,0xbe,0xbf) or d[a-0x400002]==0xc7 or d[a-0x400003]==0xc7 or d[a-0x400004]==0xc7 or d[a-0x400006]==0xc7): out.setdefault(v,'imm %X'%a)
print(n,'in tables',len(out)-n,'in code'); print(' '.join('%X@%s'%(v,w[6:] if w[0]=='t' else w[4:]) for v,w in sorted(out.items()) if w[0]=='i'))
if 'add' in sys.argv: open('tools/lifter/extra_vas.txt','a').write(''.join('%08X %s\n'%x for x in sorted(out.items())))
