# streams.py : the game has two random streams (ecx = 0 for the picture, 1 for the simulation). Which one does every call in the exe use, and which functions of ours stand for those places
import threading,os as _o; _t=threading.Timer(900,lambda:(print('TIME LIMIT: 15 minutes, stopped',flush=True),_o._exit(3))); _t.daemon=True; _t.start()
import os,struct,collections,re,glob,bisect,sys; import capstone
src=open(os.path.dirname(os.path.abspath(__file__))+'/no_object.py').read().split("md=capstone")[0]; g={'__file__':os.path.abspath(__file__)}; exec(src,g); at=g['at'];S=g['S'];b=g['b'];d=g['d'];C=g['C']
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); vs,va,rs,rp=S[0]; code=d[rp:rp+rs]; T={0xBD2F10:'between',0xBD2FC0:'bits',0xBD2FD0:'raw',0xBD2F40:'share',0xBD2F70:'?70',0xBD2FA0:'?A0'}
sys.path.insert(0,C); import exe_rows; _A=exe_rows.names(C)   # row keys EXE_ROW(fn::name) -> numbers
rows={}
for f in glob.glob(C+'/own/**/*.*',recursive=True):
    if f.endswith(('.cpp','.inc','.h')):
        for x,y in re.findall(r'\{0x0*([0-9A-Fa-f]{6,7}), "[a-z_0-9]+", "([^"]+)"',exe_rows.numbers(open(f,encoding='latin1').read(),_A)): rows[int(x,16)]=(y,os.path.relpath(f,C+'/own'))
K=sorted(rows); R=collections.defaultdict(lambda:collections.defaultdict(list))
def stream(a):
    for back in range(48,2,-1):
        L=list(md.disasm(at(a-back,back),a-back))
        if L and L[-1].address+L[-1].size==a:
            w=[x for x in L if x.op_str.split(',')[0]=='ecx' and x.mnemonic in('mov','xor','lea','pop','or')]
            if w: return {'xor ecx, ecx':'0','mov ecx, 1':'1'}.get(w[-1].mnemonic+' '+w[-1].op_str,w[-1].mnemonic+' '+w[-1].op_str)
    return '?'
for i in range(len(code)-5):
    if code[i]==0xE8:
        a=b+va+i; t=(a+5+struct.unpack_from('<i',code,i+1)[0])&0xffffffff
        if t in T:
            k=bisect.bisect(K,a)-1
            if k>=0 and a-K[k]<0x3000 and not re.search(rb'\xc3\xcc|\xc2..\xcc',code[K[k]-b-va:i]): R[K[k]][T[t]+' '+stream(a)].append('%X'%a)
for a,v in sorted(R.items(),key=lambda x:rows[x[0]][1]): print('%06X %-28s %-34s %s'%(a,rows[a][0],rows[a][1].replace('\\','/'),'; '.join('%s x%d'%(k,len(w)) for k,w in v.items())))
