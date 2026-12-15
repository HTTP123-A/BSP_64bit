# gen_fns.py VA ... | --with MNEMONIC ... : translate single functions again and put them into their game_core/gen file (after a lifter fix that touches few functions)
import re,os,sys,glob
H=os.path.dirname(os.path.abspath(__file__)); D=H+'/../game_core/gen/'; sys.path.insert(0,H)
import gen_all as G,uidis as U,cfg as C
if __name__=='__main__':
    F={}
    for f in glob.glob(D+'g_*.cpp'):
        for x in re.findall(r'^void f_(\w{8})\(Cpu& c\) \{',open(f).read(),re.M): F[int(x,16)]=f
    G.init(set(F)); a=sys.argv[1:]
    if a[0]=='--with': V=[v for v in F if v not in G.HOST and any(i.mnemonic.split()[0] in a[1:] for i in C.func(v).ins.values())]
    else: V=[int(x,16) for x in a]
    for v in sorted(V):
        r=G.lift1(v); s=open(F[v]).read(); n='%08X'%v
        m=re.search(r'(?:#pragma optimize\("", off\)\n)?(?:static void b_%s\(Cpu& c, u32 resume_\) \{\n.*?^\}\n)?void f_%s\(Cpu& c\) \{.*?\}\n(?:#pragma optimize\("", on\)\n)?'%(n,n),s,re.S|re.M)
        m=re.search(r'(?:#pragma optimize\("", off\)\n)?(?:static void b_%s\(Cpu& c, u32 resume_\) \{\n.*?^\}\n)?void f_%s\(Cpu& c\) (?:\{ x32::run_resume[^\n]*\}\n|\{\n.*?^\}\n)(?:#pragma optimize\("", on\)\n)?'%(n,n),s,re.S|re.M)
        t=s[:m.start()]+r[1]+s[m.end():]; new=set(re.findall(r'\bs_(\w{8})\b',r[1]))-set(re.findall(r'^extern Fn s_(\w{8});',t,re.M))
        if new: t=t.replace('namespace x32 {\n','namespace x32 {\n'+''.join('extern Fn s_%s;\n'%u for u in sorted(new)),1)
        print(n,os.path.basename(F[v]),'changed' if G.put(F[v],t) else 'same')
