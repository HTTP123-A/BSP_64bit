"""swap.py [--root WT] MODULE=path.cpp:VA,VA ...   (path with or without own/ or src/x64/clean/, relative or absolute; normalised by swap_path.py, refused if the file does not exist)
The generated one-function units of VA leave (git rm of _01.cpp/_calls.h/_types.h and their modules.json entry); the readable
module enters modules.json. The K3 direct target of every removed unit (k3a_/k3_ symbols other units still call through
callVia(k3_..)) is re-emitted in the readable file from its rows[] entry, so the link keeps its symbols. Prints the old file paths.
Run tools/build/swap_check.py in the same worktree before a tip is posted. Root: --root, else $BSP_WT, else the git root of cwd."""
import sys, os, re, glob, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import swap_path
args = sys.argv[1:]
root = os.environ.get('BSP_WT')
if args and args[0] == '--root': root, args = args[1], args[2:]
if not root: root = subprocess.check_output(['git', 'rev-parse', '--show-toplevel'], text=True).strip()
root = os.path.abspath(root)
os.chdir(os.path.join(root, 'src/x64/clean'))
mj = open('modules.json', encoding='utf-8').read()
gone, k3 = [], []
K3 = 'extern "C" const x32::Fn k3a_%08X = GAME_MEMBER(%s); extern "C" void k3_%08X(x32::Cpu& c) { k3a_%08X(c); }   // K3 direct target'
for spec in args:
    mod, rest = spec.split('=')
    path, vas = rest.split(':')
    try: path = swap_path.normalize(path, root)      # own/-relative, must exist
    except ValueError as e: sys.exit(str(e))
    for va in vas.split(','):
        v = va.lower()
        files = glob.glob('own/generated_*/h%s_01.cpp' % v)
        assert len(files) == 1, (va, files)
        d = os.path.dirname(files[0])
        if re.search(r'void k3_%08X\(' % int(v, 16), open(files[0], encoding='latin1').read(), re.I): k3.append((int(v, 16), path))
        unit = [files[0], d + '/h%s_calls.h' % v, d + '/h%s_types.h' % v]
        unit = [u for u in unit if os.path.exists(u)]
        subprocess.check_call(['git', 'rm', '-q'] + unit)
        gone += unit
        n = len(mj)
        mj = re.sub(r'\n "h%s_01": \{[^\n]*\},?(?=\n)' % v, '', mj)
        assert len(mj) < n, va
    if '"%s":' % mod not in mj:
        mj = mj.replace('\n "input_backend":', '\n "%s": {"own": "%s", "inc": []},\n "input_backend":' % (mod, path), 1)
mj = re.sub(r',(\n\})', r'\1', mj)
open('modules.json', 'w', encoding='utf-8', newline='\n').write(mj)
for a, path in k3:   # the K3 target moves into the readable file (member name from its rows[] entry)
    f = 'own/' + path
    if not os.path.exists(f): print('swap.py: WARNING %s missing, k3_%08X not carried over' % (f, a), file=sys.stderr); continue
    t = open(f, encoding='latin1', newline='').read()
    if re.search(r'void k3_%08X\(' % a, t, re.I): continue
    m = re.search(r'\{0x%X,\s*"[^"]*",\s*"[^"]*",\s*GAME_MEMBER\((\w+)\)\}' % a, t, re.I)
    if not m: print('swap.py: WARNING no rows[] entry for %08X in %s, add the K3 line by hand' % (a, f), file=sys.stderr); continue
    if 'own/shared/k3_direct.h' not in t:
        t = t.replace('#include "own/shared/game.h"\n', '#include "own/shared/game.h"\n#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls\n', 1)
    nl = '\r\n' if '\r\n' in t else '\n'
    t = re.sub(r'(const bool installed = install\(rows\);)', lambda x: x.group(1) + nl + K3 % (a, m.group(1), a, a), t, 1)
    open(f, 'w', encoding='latin1', newline='').write(t)
print('\n'.join(gone))
