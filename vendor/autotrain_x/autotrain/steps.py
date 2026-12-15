# steps.py - the order of the steps, resume, and the loop "does not compile -> leave that branch out -> merge again"
import json, os, shutil, traceback
from common import Busy, ROOT, Stop, TREE, Train, git, read
import build, checks, compare, gate, merge, package, report, switches

ORDER = ['merge', 'build', 'link', 'check', 'gate', 'package', 'windows', 'storm', 'long', 'compare', 'report']
KEYS = {'merge': ['heads', 'base', 'merge', 'taken', 'left_out', 'merge_notes', 'unknown_branches'], 'build': ['compile', 'modules_out', 'source'], 'check': ['checks', 'switches', 'installed'], 'link': ['exe', 'link_seconds', 'core_tag'],
        'gate': ['off', 'runs'], 'compare': ['compare', 'frame_times'], 'package': ['package'], 'windows': ['window_tests'], 'storm': ['storm'], 'long': [], 'report': ['committed']}


def merge_and_compile(t, skip):
    whole = False
    while True:
        merge.step(t, skip)
        why = build.compile_step(t, whole)
        if not why:
            if trial_link(t):
                return
            if whole:
                raise Stop('the library does not link, see clean/out_link.txt in the tree')
            whole = True
            continue
        t.say('left out, once more:', why)
        skip.update(why)


def trial_link(t):
    """links the library with the register test; a hand-written module that defines a name twice or misses one goes out alone. False = that does not help"""
    modules = json.loads(read(TREE + '/clean/modules.json'))
    out = dict(t.get('modules_out') or {})
    for _ in range(8):
        try:
            checks.register()
            return True
        except checks.Faults as e:
            own = {n: 'does not link: ' + why for n, why in e.modules.items() if 'own' in modules.get(n, {})}
            t.say(str(e)[:600])
            if not own or len(out) + len(own) > 25:
                return False
            for n in own:
                for f in (TREE + '/clean/obj/%s.obj' % n, TREE + '/clean/obj/mine/%s.obj' % n):
                    if os.path.exists(f):
                        os.remove(f)
            out.update(own)
            t.set(modules_out=out)
    return False


def check(t):
    rows, wrong, doubt = checks.step(t)
    base = compare.installed(t)
    t.set(installed=base)
    modules = json.loads(read(TREE + '/clean/modules.json'))
    for n in t.get('modules_out') or {}:                                     # a part that is only right as a whole may not run with a hole in it
        for m, files in checks.files_of_switches(switches.whole()).items():
            if 'clean/own/' + modules[n]['own'] in files:
                wrong[m] = 'only right as a whole, and module %s does not compile' % n
    proven = [switches.parse(read(f)) for f in [switches.base_file()] + ([base + '/replace.ini'] if base else [])]
    parts = {}
    for r in rows:
        parts.setdefault(r[0], set()).add(r[1])
    for va, why in doubt.items():
        if not any(switches.is_on(p, m, va) for p in proven for m in parts.get(va, ())):
            wrong.setdefault(va, 'in doubt: ' + why)
    for va in [v for v in wrong if v in parts]:                              # never a hole in a part that is only right as a whole: the whole part goes
        for m in parts[va] & switches.whole():
            wrong[m] = 'only right as a whole, one function of it: %s %s' % (va, wrong[va])
    made = switches.make([r[:3] for r in rows], wrong, t.path('switches.ini'), installed=base + '/replace.ini' if base else None)
    rows, text = checks.register(t.path('switches.ini'))                     # the program reads the file like this: parts on, nothing refused
    made['word'] = checks.writers_word(made['undeclared'])
    t.set(switches=made)
    if os.path.exists(t.path('freeze', 'boot.exe')):
        shutil.copy2(t.path('switches.ini'), t.path('freeze', 'replace.ini'))
        build.seal(t)
    t.say('switches: newly on', len(made['new_on']), '| not declared, off', len(made['undeclared']), '| faults', len(made['faults']), '|', next((l for l in text.split('\n') if 'functions on' in l), ''))


def only(name, branch):
    """state of a new train: the last proven train + one branch"""
    t = Train(name)
    if t.get('heads'):
        return
    tag = git('tag', '--list', 'auto-T*', '--sort=-creatordate', cwd=ROOT).split('\n')[0]
    if not tag:
        raise SystemExit('no tag auto-T*: no proven train yet')
    sha1 = git('rev-parse', '--verify', 'refs/heads/' + branch, cwd=ROOT, check=False)
    if not sha1:
        raise SystemExit('no branch ' + branch)
    t.set(base=git('rev-parse', tag + '^{commit}', cwd=ROOT), heads=[[branch, sha1]], on_top_of=tag)


def drive(t, a):
    if a.redo:
        for s in ORDER[ORDER.index(a.redo):]:
            for k in [x for x in KEYS[s] if x not in ('heads', 'base') or not getattr(a, 'keep_heads', False)] + ['done_' + s]:
                t.state.pop(k, None)
        t.set()
    skip = dict(x.split('=', 1) if '=' in x else (x, 'left out by hand') for x in a.skip)
    try:
        if t.get('done_merge') and git('rev-parse', 'HEAD', check=False) not in (t.get('merge'), t.get('committed')):      # another train used the tree meanwhile
            git('reset', '--hard')
            git('checkout', '-f', '-B', 'auto/' + t.name, t.get('committed') or t.get('merge'))
            t.set(done_build=False if not t.get('exe') else True)
        for s in ORDER:
            if not t.get('done_' + s):
                t.say('== step', s)
                if s == 'merge':
                    merge_and_compile(t, skip)
                    t.set(done_build=True)
                elif s == 'build':
                    build.compile_step(t)
                elif s == 'report':
                    report.commit(t)
                else:
                    {'check': check, 'link': build.link, 'gate': gate.step, 'compare': compare.step, 'package': package.step, 'windows': package.windows, 'storm': package.storm, 'long': gate.long}[s](t)
                t.set(**{'done_' + s: True})
            if s == a.to:
                break
        report.finish(t, 'READY, not installed' if a.to == 'report' else 'stopped behind step "%s" as ordered' % a.to)
        return 0
    except Busy as e:
        t.say('WAIT, the PC is in use:', e)
        return 2
    except Stop as e:
        report.finish(t, 'STOPPED: ' + str(e))
        return 1
    except Exception:
        t.say(traceback.format_exc())
        report.finish(t, 'STOPPED by a fault of the tool: ' + traceback.format_exc().strip().split('\n')[-1])
        return 2
