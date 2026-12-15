# ub.py "COMMANDS": builds own/{shared,effects,camera_input} and their tests with g++ on the Ubuntu machine (~/bsp_ci/agents/fn_effects), runs the commands there; the program is ./t GROUP [NAME].
# Uses the objects of the oracle (fn_ora: the translated exe). Four compilers at a time.
import glob, os, subprocess, sys, tarfile
H = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(H)); OUT = os.path.join(os.path.dirname(C), 'out', 'linux'); os.makedirs(OUT, exist_ok=True)
os.chdir(C)
sources = [f.replace('\\', '/') for p in ('own/shared/*.cpp', 'own/effects/*.cpp', 'own/camera_input/*.cpp', 'tests/writer/harness.cpp', 'tests/writer/effects_*.cpp', 'tests/writer/camera_*.cpp') for f in sorted(glob.glob(p))]
open(OUT + '/linux_sources.txt', 'w', newline='\n').write('\n'.join(sources) + '\n')
with tarfile.open(OUT + '/linux_sources.tgz', 'w:gz') as t:
    for f in glob.glob('*.h') + glob.glob('own/*.h') + glob.glob('own/scene/*.h') + glob.glob('own/mission/*.h') + ['own/shared', 'own/effects', 'own/camera_input', 'tests/writer']: t.add(f.replace('\\', '/'))
ub = os.path.abspath(C + '/../../../../tools/autotest/ub.sh')
build = ("mkdir -p clean new && ln -sfn ../fn_ora/bodies/runtime runtime && tar -xzf linux_sources.tgz -C new && rsync -rc new/ clean/ && make -k -j4 -f effects.mk t > make.log 2>&1; "
         "grep -E 'error|undefined|multiple' make.log | head -%s | cut -c1-260; export ORA_EXE=$PWD/../fn_ora/bsp_hybrid.exe; " % os.environ.get('E', '40'))
bash = r'C:\Program Files\Git\bin\bash.exe'
p = lambda f: f.replace('\\', '/')
sys.exit(subprocess.run([bash, p(ub), 'big', 'fn_effects', build + sys.argv[1]] + [p(x) for x in (OUT + '/linux_sources.tgz', OUT + '/linux_sources.txt', H + '/effects.mk', H + '/std_first.h', H + '/groups.sh', H + '/why.sh')]).returncode)
