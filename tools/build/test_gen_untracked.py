# test_gen_untracked.py - player.py step gen commits only tracked files that gen.py's generators write (17/12: untracked README.md files got committed).
#   python -B tools/build/test_gen_untracked.py     makes an untracked file in a generated source folder, runs the gen step; exit 0 = it stayed untracked
import os, subprocess, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
f = R + '/src/x64/clean/own/generated_planes/README_gen_test.md'
open(f, 'w').write('untracked note, must not be committed by gen\n')
head = subprocess.run(['git', '-C', R, 'rev-parse', 'HEAD'], capture_output=True, text=True).stdout.strip()
r = subprocess.run([sys.executable, '-B', R + '/tools/build/player.py', 'gen'], cwd=R, capture_output=True, text=True)
st = subprocess.run(['git', '-C', R, 'status', '--porcelain', '--', f], capture_output=True, text=True).stdout
committed = subprocess.run(['git', '-C', R, 'log', '--oneline', head + '..HEAD', '--', f], capture_output=True, text=True).stdout
os.replace(f, R + '/out/README_gen_test.md')                                 # moved out of the tree, not deleted
ok = r.returncode == 0 and st.startswith('??') and not committed
print('gen exit %d, file %s, committed by gen: %s' % (r.returncode, 'untracked' if st.startswith('??') else repr(st), bool(committed)))
sys.exit(0 if ok else 1)
