# build.py - step 2 (compile what changed), the library, and step 4a (link + freeze with checksums)
import glob, json, os, re, shutil, sys, time
from common import GENERATED_FROM, MAIN, ROOT, TREE, HIDDEN, LOW, Stop, git, read, run, run_lock, sha, write
import cache, checks

CORE = ('lifter', 'patches', 'runtime/x32lift.h', 'eh/resume.tsv', 'eh/entries.tsv')      # what the translated exe is made from


def last_tag():
    return git('describe', '--tags', '--match', 'TRAIN*', '--abbrev=0', 'HEAD')


def core():
    """game_core.lib = the translated exe. It is the lead's; it fits as long as nothing it is made from has changed since his last tagged build"""
    tag = last_tag()
    changed = git('diff', '--name-only', tag, 'HEAD', '--', *CORE).split()
    if changed and not os.path.exists(ROOT + '/obj/core_ok.txt'):
        raise Stop('the translation itself changed since %s (%s): the lead has to make game_core.lib again (lifter/gen_all.py, build.py), then write its checksum into obj/core_ok.txt' % (tag, ', '.join(changed[:6])))
    with run_lock.Lock(['build'], 1800):                                     # not while the lead builds
        cache.copy_if_changed(MAIN + '/game_core/game_core.lib', TREE + '/game_core/game_core.lib')
    if changed and sha(TREE + '/game_core/game_core.lib') not in read(ROOT + '/obj/core_ok.txt'):
        raise Stop('game_core.lib is not the one named in obj/core_ok.txt')
    return tag


def renderer(tag, train_log=print):
    """bsp_r4.dll + analysis of the last frozen build; made new when a branch changed the renderer"""
    changed = git('diff', '--name-only', tag, 'HEAD', '--', 'renderer').split()
    freezes = sorted((os.path.getmtime(f), f) for f in glob.glob(MAIN + '/obj/train*_freeze/bsp_r4.dll'))
    if changed or not freezes:
        code, text = run([sys.executable, '-B', 'renderer/build.py'], cwd=TREE, limit=3600)
        if code:
            raise Stop('renderer/build.py: ' + text[-800:])
        train_log('renderer made new: bsp_r4.dll %s' % sha(TREE + '/renderer/bsp_r4.dll')[:12])
    else:
        cache.copy_if_changed(freezes[-1][1], TREE + '/renderer/bsp_r4.dll')
    for base, _, files in os.walk(MAIN + '/renderer/analysis'):
        for f in files:
            cache.copy_if_changed(os.path.join(base, f), os.path.join(TREE + '/renderer/analysis', os.path.relpath(os.path.join(base, f), MAIN + '/renderer/analysis')))


def blame(train, files):
    """{branch: files} - which merged branch brought the text that does not compile (last change of the file that is not in master)"""
    out = {}
    for f in files:
        hits = [b for b, c in train.get('heads') if b not in train.get('left_out') and git('log', '--format=%h', '-1', '%s..%s' % (train.get('base'), c), '--', f, check=False)]
        hits = [b for b in hits if b != 'train3'] or hits
        out.setdefault(hits[-1] if hits else '?', []).append(f)
    return out


def compile_step(train, whole_branch=False):
    """returns None, or {branch: reason} of branches that do not compile. whole_branch: also for single modules, because the rest does not link without them"""
    checks.inputs()
    dirty = git('status', '--short', '--untracked-files=no', cwd=GENERATED_FROM)
    train.set(source='%s%s' % (git('log', '-1', '--format=%h %s', cwd=GENERATED_FROM)[:90], ', WITH %d UNCOMMITTED CHANGES' % len(dirty.split('\n')) if dirty else ''))
    result = train.path('compile.json')
    if os.path.exists(result):
        os.remove(result)
    t = time.time()
    code, text = run([sys.executable, '-B', ROOT + '/autotrain/compile_tree.py', result], cwd=TREE, env=dict(os.environ, PYTHONPATH=ROOT + '/autotrain'))
    write(train.path('compile.txt'), text)
    if not os.path.exists(result):
        raise Stop('compile_tree.py: ' + text[-1500:])
    r = json.loads(read(result))
    train.say('compile: %d s,' % (time.time() - t), r['stats'], 'failed', list(r['bad']) + list(r['bad_runtime']))
    modules = json.loads(read(TREE + '/clean/modules.json'))
    files = [('clean/own/' + modules[n]['own'] if 'own' in modules.get(n, {}) else 'clean/modules.json') for n in r['bad']] + list(r['bad_runtime'])
    train.set(compile=dict(seconds=round(time.time() - t), stats=r['stats'], slowest=r['slowest'][:8], bad={**r['bad'], **r['bad_runtime']}))
    train.set(modules_out={n: r['bad'][n].strip()[:240] for n in r['bad'] if 'own' in modules.get(n, {})})
    files = [f for n, f in zip(list(r['bad']) + list(r['bad_runtime']), files) if n not in train.get('modules_out') or whole_branch]
    if not files:                                                            # a hand-written module that does not compile stays out alone: its functions run translated
        return None
    why = {}
    for branch, fs in blame(train, files).items():
        if branch in ('?', 'train3'):
            raise Stop('does not compile and belongs to no single branch: %s (compile.txt)' % ', '.join(fs))
        why[branch] = 'does not compile: ' + ', '.join(fs)
    return why


def library(train):
    code, text = run([sys.executable, '-B', 'clean/port.py', 'lib', 'clean.lib'], cwd=TREE)
    if code:
        raise Stop('port.py lib: ' + text[-800:])
    left = re.search(r'left out \(not committed or no object\): *(.*)', text)
    train.set(library_left_out=left[1] if left else '')


def link(train):
    """boot.exe from the link line of build.py, then the folder freeze/ with checksums: from here on nothing of it changes except the switch file"""
    tag = core()
    renderer(tag, train.say)
    library(train)
    r, F = json.loads(read(train.path('compile.json'))), train.path('freeze').replace('\\', '/')
    os.makedirs(F, exist_ok=True)
    line = [re.sub(r'^/(OUT|PDB|MAP):.*', lambda m: '/%s:%s/boot.%s' % (m[1], F, {'OUT': 'exe', 'PDB': 'pdb', 'MAP': 'map'}[m[1]]), x) for x in r['link'][2:]] + r['pch']
    write(train.path('link.rsp'), '\n'.join('"%s"' % x for x in line))
    env = dict(l.split('=', 1) for l in read(TREE + '/proto/env64.txt').split('\n') if '=' in l)
    t = time.time()
    with run_lock.cl():
        code, text = run([r['link'][0], '/nologo', '@' + train.path('link.rsp')], cwd=TREE, env=env, flags=HIDDEN | LOW)
    text = '\n'.join(l for l in text.split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)
    if code:
        raise Stop('link: ' + text[-2500:])
    for source, name in ((TREE + '/obj/bsp_guest.exe', 'bsp_guest.exe'), (TREE + '/renderer/bsp_r4.dll', 'bsp_r4.dll'), (train.path('switches.ini'), 'replace.ini')):
        if not os.path.exists(source):                                       # linked before the checks: they write it
            continue
        shutil.copy2(source, F + '/' + name)
    shutil.copytree(TREE + '/renderer/analysis', F + '/analysis', dirs_exist_ok=True)
    seal(train)
    train.set(exe=sha(F + '/boot.exe'), link_seconds=round(time.time() - t), core_tag=tag)
    train.say('linked in %d s:' % (time.time() - t), train.get('exe')[:12])


def seal(train):
    F = train.path('freeze')
    write(F + '/SHA256.txt', ''.join('%s *%s\n' % (sha(F + '/' + n), n) for n in ('boot.exe', 'boot.pdb', 'bsp_guest.exe', 'bsp_r4.dll', 'replace.ini') if os.path.exists(F + '/' + n)))
