# cmp_log.py [engine.log] [bsp_debug.log]: the game's own log of the 64-bit program against the 32-bit game, first start only. Removed: times, addresses, the game folder, repeats.
import sys,re,difflib
a=sys.argv[1] if len(sys.argv)>1 else 'engine.log'; b=sys.argv[2] if len(sys.argv)>2 else 'C:/BSP/Battlestation Pacifics/MOD/_backup_game32/out_game_20261214/bsp_debug.log'
def load(p,n):
    L=[]
    for l in open(p,encoding='latin1'):
        m=re.match(r'\S+ \S+ INFO (\[\w+\]) ?(.*)',l)
        if not m or m[1]=='[default]': continue
        t=re.sub(r'(0x)?\b[0-9a-f]{7,8}\b','ADDR',m[2]); t=re.sub(r'[A-Z]:\\[^ ]*?(?=\\? |$)','DIR',t); t=re.sub(r'[\d.]+ ?ms|\b\d+\.\d+\b','#',t).rstrip()
        if not t or re.match('Playing movie',t) and L and L[-1]==m[1]+' '+t: continue
        L.append(m[1]+' '+t)
    return L[:n]
x=load(a,10**6); y=load(b,max(len(x)*2,200)); s=difflib.SequenceMatcher(None,x,y,autojunk=False); same=0; last=0
for k,i1,i2,j1,j2 in s.get_opcodes():
    if k=='equal': same+=i2-i1; last=j2
out=[(k,x[i1:i2],y[j1:j2]) for k,i1,i2,j1,j2 in s.get_opcodes() if k!='equal' and j1<last]
print('64-bit lines',len(x),'equal to the 32-bit game',same,'last common line',last,y[last-1] if last else '')
for k,p,q in out[:int(sys.argv[3]) if len(sys.argv)>3 else 25]:
    for l in p[:6]: print('  only 64:',l[:170])
    for l in q[:6]: print('  only 32:',l[:170])
print('after the last common line, 64-bit:',*x[-6:],sep='\n   ')
