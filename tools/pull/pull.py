# pull.py - brings newer work of the two older source trees into this one:  python -B tools/pull/pull.py [guest64 commit] [BSP_Source commit]
#   1. both commits are written to out/pull/stage; guest64's port.py takes the 32-bit assembler out of the BSP_Source files
#   2. only files that the program uses are taken, moved to their place (layout.py), their includes corrected
#   3. the result is one commit on branch one64_import (made by this script only, never edit it), which is then merged into the branch that is checked out here.
#      So changes made here stay; where both sides changed the same lines git reports a conflict, to be solved as in any merge.
# Files of this tree that did not come from there (build.py, tools/pull, docs ...) are not touched.
import bisect, concurrent.futures as F, json, os, re, shutil, subprocess, sys, tarfile, io
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(HERE)); sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'build')]
import layout, toolchain
from locks import compiler_slot
SET = json.load(open(HERE + '/sources.json')); STAGE = ROOT + '/out/pull/stage'; IMPORT = 'one64_import'
slash = lambda p: p.replace('\\', '/')
def git(repo, *a, **k):
    r = subprocess.run(['git', '-C', repo, *a], capture_output=True, **k)
    if r.returncode: sys.exit('git %s: %s' % (' '.join(a[:3]), r.stderr.decode('utf-8', 'replace')))
    return r.stdout
def export(repo, ref, to, *paths):
    shutil.rmtree(to, ignore_errors=True); os.makedirs(to)
    tarfile.open(fileobj=io.BytesIO(git(repo, 'archive', ref, *paths))).extractall(to, filter='fully_trusted')
    return git(repo, 'rev-parse', '--short', ref).decode().strip()
def read(p): return open(p, encoding='latin1', newline='').read()

# ---- what the program uses
def old_name(path):                                                          # file in the stage -> name for layout.py
    p = os.path.normcase(os.path.abspath(path)); g, c, s = (os.path.normcase(os.path.abspath(STAGE + x)) + os.sep for x in ('/g', '/g/clean/gen_src', '/s/src'))
    real = slash(os.path.abspath(path))
    for a, b in ((c, 's/'), (g, 'g/'), (s, 's/')):
        if p.startswith(a): return b + real[len(a):]
    return None
def preprocess(job):                                                         # (source file, flags) -> files it reads
    with compiler_slot(): r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/E', *job[1], job[0]], env=toolchain.env(), capture_output=True, creationflags=0x40)
    if r.returncode: sys.exit('does not compile in the stage: %s\n%s' % (job[0], r.stderr.decode('mbcs', 'replace')[-1500:]))
    return {m for m in re.findall(r'^#line \d+ "([^"]+)"', r.stdout.decode('latin1').replace('\\\\', '\\'), re.M)}
def jobs(mod, port):
    G, C = STAGE + '/g/clean/gen_src/', STAGE + '/g/clean/'
    for m in mod.values():
        yield (C + 'own/' + m['own'] if 'own' in m else G + m['src']), port.flags(m)[1:]
    every = {'inc': sorted({i for m in mod.values() for i in m['inc']})}
    for x in sorted({x for m in mod.values() for x in m.get('extra', [])}): yield G + x, port.flags(every)[1:]
    for d in ('runtime', 'eh', 'imports', 'd3d9', 'patches', 'boot', 'clean'):
        for f in sorted(os.listdir(STAGE + '/g/' + d)):
            if f.endswith('.cpp'): yield STAGE + '/g/%s/%s' % (d, f), ['/std:c++20', '/EHsc', '/I' + STAGE + '/g/runtime']
    oc, O = STAGE + '/s/src/modules/ocean', STAGE + '/shaders'; os.makedirs(O + '/ocean_v5', exist_ok=True)
    for n in ('v5_ocean_ps.h', 'v5_ocean_cs.h'): open(O + '/ocean_v5/' + n, 'w').close()                    # made from the shader when the renderer is built
    for n in ('scalar', 'sse2', 'avx2', 'foam', 'host'): yield oc + '/src/ocean_%s.cpp' % n, ['/std:c++17', '/I' + oc + '/include']
    yield STAGE + '/g/renderer/r4core.cpp', ['/std:c++17', '/DBSP_R4_LIB', '/I' + STAGE + '/g/renderer/src', '/I' + STAGE + '/s/src', '/I' + oc + '/include', '/I' + O]
    yield STAGE + '/g/renderer/r4dll.cpp', ['/std:c++20', '/I' + STAGE + '/g/renderer/src', '/I' + STAGE + '/s/src']

# ---- one file on its way
class Includes:
    """corrects #include "..." after the move. Found beside the file or through the root folders: written relative to the new place. Through a folder of one module: left alone, build.py
    names those folders."""
    roots = ['g/clean/', 's/', 's/modules/', 'g/runtime/']
    def __init__(self, files): self.old = {f.lower(): f for f in files}; self.missing = []
    def find(self, name, inc):
        inc = slash(inc)
        for base in [os.path.dirname(name) + '/'] + (['g/renderer/src/'] if name.startswith('g/renderer/') else []) + self.roots:
            p = slash(os.path.normpath(base + inc)).replace('g/clean/gen_src/', 's/')
            if p.lower() in self.old: return self.old[p.lower()]
        return None
    def fix(self, name, text):
        new = layout.place(name)
        def one(m):
            t = self.find(name, m[2])
            if t is None: return m[0]
            to = slash(os.path.relpath(layout.place(t), os.path.dirname(new)))
            return m[1] + '"' + to + '"'
        return re.sub(r'(#[ \t]*include[ \t]*)"([^"\r\n]+)"', one, text)
def substitute(name, text):                                                  # paths and other texts that only fit the old place: substitute.json
    for f, a, b in SET['substitute']:
        if f == name:
            if a not in text: sys.exit('sources.json: %s has no text %r any more' % (f, a))
            text = text.replace(a, b)
    return text
def modules(mod, main):                                                      # clean/modules.json -> src/game/modules.json
    out = {}; lines = main.split('\n'); folder = lambda i: slash(os.path.dirname(layout.place('s/' + (i + '/' if i not in ('', '.') else '') + 'x')))
    for n, m in mod.items():
        q = {'source': layout.place('g/clean/own/' + m['own']) if 'own' in m else layout.place(slash(os.path.normpath('g/clean/gen_src/' + m['src'])).replace('g/clean/gen_src/', 's/'))}
        if 'own' not in m:
            q['tables'] = m['tables']
            if 'row' in m: q['row'] = m['row']
            if 'module' in m: q['module'] = m['module']
            for f in m.get('install', []):                                   # an installer keeps the condition and the place it had in the 32-bit main.cpp
                at, l = next((i + 1, l) for i, l in enumerate(lines) if re.search(r'(?<![\w:])' + re.escape(f) + r'\(', l.split('//')[0]) and 'namespace' not in l)
                c = re.search(r'if \((.*?)\)\s*(?:\{|' + re.escape(f) + ')', l); q.setdefault('install', []).append([f, c[1] if c else '', at])
        if m.get('extra'): q['extra'] = [layout.place('s/' + x) for x in m['extra']]
        if m.get('def'): q['def'] = m['def']
        q['include'] = [i for i in dict.fromkeys(folder(i) for i in m['inc'] if i not in ('', '.', 'modules')) if i]; out[n] = q
    return json.dumps(out, indent=1) + '\n'

def main():
    a = sys.argv[1:] + [None, None]; refs = {k: a[i] or SET[k]['ref'] for i, k in enumerate(('guest64', 'source'))}
    if git(ROOT, 'status', '--porcelain', '--untracked-files=no').strip(): sys.exit('commit your changes first')
    g = export(SET['guest64']['repo'], refs['guest64'], STAGE + '/g'); s = export(SET['source']['repo'], refs['source'], STAGE + '/s', 'src', 'config', 'docs')
    for d, _, fs in os.walk(STAGE + '/g/clean/own'):                         # generated adapters name their headers with the full path of the folder they were made in
        for f in fs:
            p = d + '/' + f; b = open(p, 'rb').read(); n = re.sub(rb'"[^"\n]*[/\\]guest64[^"\n]*?[/\\]clean[/\\]gen_src/', b'"gen_src/', b)
            if n != b: open(p, 'wb').write(n)
    os.makedirs(STAGE + '/g/proto', exist_ok=True); open(STAGE + '/g/proto/env64.txt', 'w').write('\n'.join('%s=%s' % x for x in toolchain.env().items()))
    if subprocess.run([sys.executable, '-B', 'port.py', 'overlay'], cwd=STAGE + '/g/clean', env=dict(os.environ, BSP_SRC=os.path.abspath(STAGE + '/s/src'))).returncode: sys.exit('port.py')
    os.environ['BSP_SRC'] = os.path.abspath(STAGE + '/s/src'); sys.path.insert(0, STAGE + '/g/clean'); import port
    own = set(git(SET['guest64']['repo'], 'ls-tree', '-r', '--name-only', refs['guest64']).decode().split('\n')); mod = {n: m for n, m in port.MOD.items()}
    used = set()
    with F.ThreadPoolExecutor(int(os.environ.get('J', '2'))) as p:
        for x in p.map(preprocess, list(jobs(mod, port))): used |= {o for o in map(old_name, x) if o}
    used |= {'g/' + f for f in own if f and layout.place('g/' + f)}
    take = {f: layout.place(f) for f in sorted(used) if layout.place(f)}; lost = sorted(f for f in used if not layout.place(f)); print('taken', len(take), 'files; used but without a place:', lost)
    if lost: sys.exit(1)
    twice = {}
    for f, t in take.items(): twice.setdefault(t.lower(), []).append(f)
    if bad := [v for v in twice.values() if len(v) > 1]: sys.exit('two files for one place: %s' % bad)
    inc = Includes(take); out = {}
    for f, t in take.items():
        path = STAGE + '/g/' + f[2:] if f[0] == 'g' else next(p for p in (STAGE + '/g/clean/gen_src/' + f[2:], STAGE + '/s/src/' + f[2:]) if os.path.exists(p)); data = open(path, 'rb').read()
        if t.endswith(('.cpp', '.h', '.inc', '.c', '.hpp', '.inl', '.asm', '.py')):
            text = substitute(f, data.decode('latin1'))
            if not t.endswith(('.py', '.asm')): text = inc.fix(f, text)
            data = text.encode('latin1')
        out[t] = data
    out['src/game/modules.json'] = modules(mod, read(STAGE + '/s/src/dll/main.cpp')).encode()
    for a, b in SET['copy'].items(): out[b] = open(a if os.path.isabs(a) else STAGE + '/' + a, 'rb').read()
    print('guest64', g, 'BSP_Source', s, '->', len(out), 'files,', sum(map(len, out.values())) >> 10, 'KB'); commit(out, 'Pull guest64 %s, BSP_Source %s' % (g, s))

def commit(files, text):                                                     # without touching the files here: own index, own commit, then a merge
    env = dict(os.environ, GIT_INDEX_FILE=os.path.abspath(ROOT + '/out/pull/index'))
    if os.path.exists(env['GIT_INDEX_FILE']): os.remove(env['GIT_INDEX_FILE'])
    W = os.path.abspath(ROOT + '/out/pull/tree'); shutil.rmtree(W, ignore_errors=True)
    for f, d in files.items(): os.makedirs(os.path.dirname(W + '/' + f), exist_ok=True); open(W + '/' + f, 'wb').write(d)
    G = lambda *a: subprocess.run(['git', '-C', ROOT, '-c', 'user.name=bsp', '-c', 'user.email=bsp@localhost', '-c', 'core.autocrlf=false', '-c', 'core.safecrlf=false', *a], env=env, capture_output=True)
    r = G('--work-tree=' + W, 'add', '-A', '-f', '.')
    if r.returncode: sys.exit(r.stderr.decode())
    tree = G('write-tree').stdout.decode().strip(); del env['GIT_INDEX_FILE']
    old = G('rev-parse', '-q', '--verify', IMPORT).stdout.decode().strip(); parent = old or G('rev-parse', SET['source']['base']).stdout.decode().strip()
    if G('rev-parse', parent + '^{tree}').stdout.decode().strip() == tree: print('nothing new'); return
    c = G('commit-tree', tree, '-p', parent, '-m', text + '\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>').stdout.decode().strip()
    G('branch', '-f', IMPORT, c); r = G('merge', '--no-edit', '-m', text, IMPORT); print((r.stdout + r.stderr).decode()[-1500:]); sys.exit(r.returncode)
if __name__ == '__main__': main()
