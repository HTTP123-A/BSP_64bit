"""cov_x.py LIST DIR: counted copies of the exe functions in LIST (addresses) -> DIR/cov, DIR/Makefile; for C++ that is not in functions.tsv (generated functions of autocpp). Run in the folder of prep.py after it"""
import sys,os,re,shutil
import coverage_; A='../fn_ora/'; coverage_.GEN=os.path.abspath(A+'gen'); coverage_.CA=os.path.abspath('cov_index.pkl')
V={int(l.split()[0],16) for l in open(sys.argv[1]) if l.strip()}; D=sys.argv[2]; os.makedirs(D+'/cov',exist_ok=True); n=coverage_.sources(V)
for k,t in n.items():
    t=t.replace('static inline bool cov_(int k, bool x) { cov_now[2 * k + x] = 1; return x; }','extern u32 cov_pos[];\nstatic inline bool cov_(int k, bool x) { unsigned char& s = cov_now[2 * k + x]; if (!s) { s = 1; if (g_lt) cov_pos[2 * k + x] = g_ln; } return x; }')
    if k.endswith('table.cpp'): m=re.search(r'unsigned char cov_now\[(\d+)\];',t); t=t.replace(m[0],m[0]+' u32 cov_pos[%s];'%m[1])
    open(D+'/'+k,'w').write(t)
F=next(l for l in open('Makefile') if l.startswith('F=')).replace('-Irt ','-I../rt ').replace('-Irt_gcc','-I../rt_gcc').replace('-Isrc','-I../src')
open(D+'/Makefile','w').write(F+'all: $(patsubst %.cpp,o/%.o,$(wildcard cov/*.cpp))\no/cov/%.o: cov/%.cpp\n\t@mkdir -p o/cov\n\tg++ $(F) -O1 -c $< -o $@\n'); print(len(V),'functions',len(n),'files')
