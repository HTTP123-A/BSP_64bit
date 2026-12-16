r"""answer_check.py TREE [--on ROWS.tsv]: functions of TREE\clean\own that are "void" although a caller in the exe reads eax after the call (a constructor that does not hand back its object stops the game).
No compiler, no game, a few seconds. ROWS.tsv (address, switch, name, on): only functions that are on. Prints address, name, file, the exe's call that reads the answer; exit code 1 when there is one.
Not seen: virtual calls, functions of gen_src, a function that answers the wrong thing. answers_read.tsv comes from the exe (remake: answer_check.py --remake, 2 minutes)."""
import sys,os,re
H=os.path.dirname(os.path.abspath(__file__)); T=H+'/answers_read.tsv'; a=sys.argv[1:]; sys.stdout.reconfigure(errors='replace')
if not a: sys.exit(__doc__)
if a[0]=='--remake':
    s=open(H+'/linux/readers.py').read().split('import struct')[0].replace("sorted({int(l.split()[1],16) for l in open(sys.argv[2]) if l.startswith('F ')})",'[]').replace('os.path.dirname(os.path.abspath(__file__))',repr(H+'/linux')); exec(s)
    import struct; D={}; M=exe.M
    for x in range(0x401000,exe.T1-5):
        if M[x-0x400000]!=0xE8: continue
        t=(x+5+struct.unpack_from('<i',M,x-0x400000+1)[0])&0xffffffff
        if exe.text(t) and t not in D:
            u=first_use(x+5)
            if u and u[0]=='read': D[t]=x
    open(T,'w',newline='\n').write(''.join('%08X\t%08X\n'%x for x in sorted(D.items()))); sys.exit(print(len(D),'functions'))
D=dict(l.split() for l in open(T)); on=None
if '--on' in a: on={p[0].upper() for p in (l.rstrip('\n').split('\t') for l in open(a[a.index('--on')+1],encoding='utf8')) if len(p)>3 and p[3].strip()!='0'}
L=set(); n=0
sys.path.insert(0,a[0]+'/clean'); import exe_rows; _A=exe_rows.names(a[0]+'/clean')   # row keys EXE_ROW(fn::name) -> numbers
for d,_,F in os.walk(a[0]+'/clean/own'):
    for f in F:
        if not f.endswith(('.cpp','.inc')): continue
        s=exe_rows.numbers(open(d+'/'+f,encoding='utf8',errors='replace').read(),_A); vo=set(re.findall(r'^\s*(?:static |template <[^>]*> )?void (\w+)\(',s,re.M)); nv=set(re.findall(r'^\s*(?!void|static\s+void|template\s*<[^>]*>\s*void|return|else)[\w:<>*& ]+[ *&](\w+)\([^;]*\{',s,re.M))
        for v,m in re.findall(r'\{\s*0x([0-9A-Fa-f]+), "\w+", "[^"]+", \w+\(([\w:]+)[<)]',s)+re.findall(r'(?:THISCALL|STDCALL|CDECL|FASTCALL|MEMBER)\w*\(0x([0-9A-Fa-f]+), "[^"]+", ([\w:]+)',s):
            n+=1; k=m.split('::')[-1]; v='%08X'%int(v,16)
            if k in vo and k not in nv and v in D and (on is None or v in on): L.add((v,k,f,D[v]))
for x in sorted(L): print('\t'.join(x))
print(n,'functions looked at,',len(L),'give no answer although a caller reads it'); sys.exit(1 if L else 0)
