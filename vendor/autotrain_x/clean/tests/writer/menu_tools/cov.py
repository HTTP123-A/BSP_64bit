"""cov.py: my hand-written rows through the oracle that counts branch sides. Own folder menu_ui/cov on Ubuntu; result cov.tsv (va, module, name, verdict, cases, detail, reached/all)"""
import sys,re,io,tarfile,subprocess,os
S='C:/BSP/Battlestation Pacifics/MOD/agents/sub/'; W=S+'menu64/clean/'; P='C:/Users/ngqua/AppData/Local/Temp/claude/s/815193330760/scratchpad/'
sys.dont_write_bytecode=True; sys.path.insert(0,S+'autocpp_menu/autocpp'); import coverage_
import json; V=json.load(open(P+'done.json')); ORA=S+'fn_tools/ora/'; text=lambda p:open(p,encoding='latin1',newline='').read().replace('\r\n','\n')
d=dict(coverage_.sources(V)); subprocess.run([r'C:\Program Files\Git\bin\bash.exe','C:/BSP/Battlestation Pacifics/MOD/tools/autotest/ub.sh','big','menu_ui','get','../fn_ora/cmp.cpp',P+'cmp_ub.cpp'],creationflags=0x08000000,check=True)   # the version that belongs to the ready objects there
c=text(P+'cmp_ub.cpp'); a='k & 1 ? o.tol : 0'; assert a in c; c=c.replace(a,'o.tol'); b='if (tol > 0) { float u, v; memcpy(&u, &x, 4); memcpy(&v, &y, 4); if ('; assert c.count(b)==1
# tolerance only for two ordinary floats: pointers and whole numbers are tiny numbers or none when read as a float, they must be the same to the bit
d['cmp.cpp']=coverage_.patch(c.replace(b,b+'std::fabs(u) > 1e-9f && std::fabs(u) < 1e9f && std::fabs(v) > 1e-9f && std::fabs(v) < 1e9f && '))
d['cov.mk']='''A=../../fn_ora
F=-std=c++20 -I$(A)/rt -I$(A)/rt_gcc -I$(A) -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fno-pie -O1
C=$(patsubst cov/%.cpp,co/%.o,$(wildcard cov/*.cpp))
M=$(filter-out ../o/tests_writer_%,$(addprefix ../o/,$(patsubst %.cpp,%.o,$(subst /,_,$(shell cat ../linux_sources.txt)))))
oracov: $(C) co/cmp.o $(M)
	g++ -no-pie -Wl,-Ttext-segment=0x70000000 -o $@ $(C) co/cmp.o $(M) $(A)/o/rt.o $(A)/o/world.o $(A)/o/uc.o $(A)/o/batch.o $(A)/o/b_entry.o -Wl,--whole-archive $(A)/o/core.a -Wl,--no-whole-archive -ldl -lpthread
co/cmp.o: cmp.cpp
	@mkdir -p co
	g++ $(F) -c $< -o $@
co/%.o: cov/%.cpp
	@mkdir -p co
	g++ $(F) -c $< -o $@
'''
with tarfile.open(P+'cov.tar','w') as t:
    for n,s in d.items(): i=tarfile.TarInfo('covn/'+n); b=s.encode('latin1'); i.size=len(b); t.addfile(i,io.BytesIO(b))
cmd=r'''mkdir -p cov; tar xf cov.tar && rsync -rc covn/ cov/ && cd cov && rm -f x-*.tsv cov.tsv covc.tsv oracov && make -j5 -f cov.mk oracov > make.log 2>&1 || { tail -5 make.log; echo NOT BUILT; exit 1; }
ln -sfn ../../fn_ora/recipes.txt recipes.txt; export BSP_REF_EXE=$(realpath ../../fn_ora/bsp_hybrid.exe) ORA=$PWD/oracov
for m in $($ORA list | cut -f2 | sort -u | grep ^menu_); do for k in "" --calls; do timeout 900 python3 ../orabatch.py -j 3 --module $m $k --tol 1e-4 --out $PWD/x$k-$m.tsv --n 300 > /dev/null; done; done
cat x-*.tsv > cov.tsv; cat x--calls-*.tsv > covc.tsv; wc -l cov.tsv'''
B=r'C:\Program Files\Git\bin\bash.exe'; U='C:/BSP/Battlestation Pacifics/MOD/tools/autotest/ub.sh'
r=subprocess.run([B,U,'big','menu_ui',cmd,P+'cov.tar',P+'orabatch.py'],capture_output=True,text=True,encoding='utf-8',errors='replace',creationflags=0x08000000); print(r.stdout[-1500:],r.stderr[-500:])
if r.returncode or 'NOT BUILT' in r.stdout: sys.exit('no result')
for f in('cov.tsv','covc.tsv'): subprocess.run([B,U,'big','menu_ui','get','cov/'+f,P+f],creationflags=0x08000000)
