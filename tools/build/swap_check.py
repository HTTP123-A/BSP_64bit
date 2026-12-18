# swap_check.py [--root WT] : run before a lane E tip is posted (after swap.py). Exit 1 when
#  (1) a modules.json "own" path starts with "own/" or the file does not exist under src/x64/clean/own, or
#  (2) a K3 target `void k3_XXXXXXXX(x32::Cpu&..) {` defined in the base commit (default HEAD, --base REV) is no longer defined in a built file
#      while a callVia(k3_XXXXXXXX, ..) still names it (the LNK2019 of B10.82: swap.py dropped the line with the generated unit).
#      (Unused inline wrappers name k3_ symbols nobody defines, so 'referenced but undefined' alone is not an error; 'lost' is.)
import json, os, re, subprocess, sys
a = sys.argv[1:]; base = 'HEAD'
if '--base' in a: i = a.index('--base'); base = a[i + 1]; del a[i:i + 2]
root = a[1] if a[:1] == ['--root'] else os.environ.get('BSP_WT') or subprocess.check_output(['git', 'rev-parse', '--show-toplevel'], text=True).strip()
C = os.path.join(root, 'src/x64/clean')
mods = json.load(open(C + '/modules.json', encoding='utf-8'))
bad = 0; built = []
for n, m in mods.items():
    p = m.get('own')
    if not p: continue
    if p.startswith('own/'): print('swap_check: %s: own "%s" starts with own/' % (n, p)); bad += 1; continue
    if not os.path.exists(C + '/own/' + p): print('swap_check: %s: own/%s does not exist' % (n, p)); bad += 1; continue
    built.append(C + '/own/' + p)
DEF = r'void k3_([0-9A-Fa-f]{8})\(\s*x32::Cpu&[^)]*\)\s*\{'
REF = r'callVia\w*(?:<[^>(]*>)?\(\s*k3_([0-9A-Fa-f]{8})'
defs = set()
for f in built: defs.update(int(x, 16) for x in re.findall(DEF, open(f, encoding='latin1').read()))
out = subprocess.run(['git', 'grep', '-hE', r'void k3_[0-9A-Fa-f]{8}\(', base, '--', 'src/x64/clean/own/*.cpp'], cwd=root, capture_output=True, text=True, encoding='latin1').stdout
was = {int(x, 16) for x in re.findall(DEF, out)}
refs = {}
for dp, _, fs in os.walk(C + '/own'):
    for h in fs:
        if h.endswith(('.h', '.cpp', '.inl')) and h != 'k3_direct.h':
            for x in re.findall(REF, open(dp + '/' + h, encoding='latin1').read()): refs.setdefault(int(x, 16), dp + '/' + h)
lost = sorted(x for x in was - defs if x in refs)
for x in lost: print('swap_check: k3_%08X was defined at %s, no longer is, but %s still calls it' % (x, base, os.path.relpath(refs[x], C)))
bad += len(lost)
print('swap_check: %d modules, %d built files, %d k3 targets (%d at %s), %d problems' % (len(mods), len(built), len(defs), len(was), base, bad)); sys.exit(1 if bad else 0)
