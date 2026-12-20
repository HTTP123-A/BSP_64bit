"""make_fsjudge.py [--local] [ODIR=o4fs] : the lane C judge (laneC/judge_lc.py, read only) + the GUARDED GUEST HEAP of fault sim A.

Builds the same comparison sources as judge_lc.py (aaa7 judge_src -> linux.mine -> mkora_low.patch -> lane_c -> cases_store patch), then
heapguard.py adds the guard layer (red zones, canaries, poison, owners, checks on every free and after every run, first writer by page watch),
writes them to obj/fsjudge/ora_fs of this tree and (without --local) compiles them on big into ~/bsp_ci/agents/autocpp_judge/ODIR.
Relink a lane C judge with it:  relink_fs.sh FROM TO [ODIR]  (= laneC/relink_lc.sh with ODIR=o4fs).
Nothing of lane C or aaa7 is written: their files are only read."""
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import os,sys,shutil,subprocess,tarfile
H=os.path.dirname(os.path.abspath(__file__)); SUB=_OPS + '/agents/sub'
LC=SUB+'/autocpp_laneC/laneC'; A=SUB+'/autocpp/autocpp'; W=A+'/../judge_src'; CS=r'C:/BSP/Battlestation Pacifics/MOD/tools/farm/cases'
O=os.path.abspath(H+'/../../../obj/fsjudge/ora_fs')
sys.path.insert(0,A); sys.path.insert(0,LC); sys.path.insert(0,H)
cwd=os.getcwd(); os.chdir(A)
import linux,ubuntu,mkora_low,judge_lc,heapguard
os.chdir(cwd)
def main():
    local='--local' in sys.argv; args=[a for a in sys.argv[1:] if not a.startswith('--')]; OD=args[0] if args else 'o4fs'
    shutil.rmtree(O,ignore_errors=True); os.makedirs(O)
    for f in os.listdir(W): os.path.isfile(W+'/'+f) and shutil.copy(W+'/'+f,O+'/'+f)
    d={f:open(W+'/'+f,encoding='latin1').read() for f in('cmp.cpp','rt.cpp','world.cpp','int.h')}; linux.mine(d); mkora_low.patch(d); judge_lc.lane_c(d)
    s=d['cmp.cpp'].replace('static bool same(u32 a,','static const u32 SEH_END = 0x080FDFE4u;          // end of the chain of exception frames in the judge\'s world\nstatic bool same(u32 a,',1).replace('static std::string compare_(u32 va,','static std::string claimed(u32 va, const std::string& r);\nstatic std::string compare_(u32 va,',1)
    # 16.12 agent 4: 'our own memory' (host(), one_text) starts at 0x60000000: a trap judge is linked there (JTEXT, image +104 MB); 0x70000000 judges are inside too
    assert 'PROG = 0x70000000' in d['int.h']; d['int.h'] = d['int.h'].replace('PROG = 0x70000000', 'PROG = 0x60000000')
    [open(O+'/'+f,'w',encoding='latin1',newline='\n').write(d[f]) for f in('world.cpp','int.h')]; open(O+'/cmp1.cpp','w',encoding='latin1',newline='\n').write(s)
    os.path.exists(O+'/cases_store.h') or shutil.copy(CS+'/cases_store.h',O)
    subprocess.run([sys.executable,'-B',CS+'/patch.py',O+'/cmp1.cpp',O+'/cmp.cpp'],check=True) if 'cases_store.h' not in s else shutil.copy(O+'/cmp1.cpp',O+'/cmp.cpp'); os.remove(O+'/cmp1.cpp')
    g={'cmp.cpp':open(O+'/cmp.cpp',encoding='latin1').read(),'rt.cpp':d['rt.cpp']}; heapguard.patch(g)
    for f in g: open(O+'/'+f,'w',encoding='latin1',newline='\n').write(g[f])
    shutil.copy(W+'/gen/g_patch.cpp',O); print('sources:',O)
    if local: return
    subprocess.run(['tar','cf',O+'/../ora_fs.tar','-C',O+'/..','ora_fs'],check=True)
    r=ubuntu.ub('autocpp_judge','rm -rf ora_fs; tar xf ora_fs.tar; cd ora_fs; A=$HOME/bsp_ci/agents/autocpp_ora; mkdir -p ../%s; F="-std=c++20 -I. -I$A/rt -I$A/rt_gcc -I$A -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -fno-aggressive-loop-optimizations -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fno-pie -O1"; for f in cmp rt world batch g_patch; do nice -n 19 g++ $F -c $f.cpp -o ../%s/$f.o 2> $f.err && echo $f ok || { echo BAD $f; grep error $f.err | head -8; }; done'%(OD,OD),O+'/../ora_fs.tar'); print(r.stdout)
if __name__=='__main__': main()
