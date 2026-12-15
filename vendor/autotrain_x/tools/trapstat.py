import sys,collections; sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64\lifter')
import cfg as C,bisect,uidis as U
h=collections.Counter(); ex={}
for l in open('../out/traps.txt'):
    a=int(l,16); i=C.one(a); k=i.mnemonic+(' x87:%s'%i.bytes[:2].hex() if 0xd8<=i.bytes[0]<=0xdf else ''); h[k]+=1; ex.setdefault(k,hex(a))
for k,v in h.most_common(90): print(v,k,ex[k],end=' | ')
