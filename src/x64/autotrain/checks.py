# checks.py - step 3a: what can be seen without starting the game. Uses the tests of the merged tree: clean/tests/reg.sh (regtest), clean/tests/pops.py, tests/argcount/*.py
#   registered twice, rows refused, stack bytes against the exe's "ret N", number of arguments of every call into the game, open asm blocks
import collections, concurrent.futures, glob, json, os, re, subprocess, sys
from common import HIDDEN, LOW, MAIN, OLD_SOURCE, ROOT, TREE, Stop, git, read, run, run_lock, write
import cache

CLEAN = TREE + '/clean'


class Faults(Stop):
    """the library does not link. modules = {module: first message}: those that define something a second time or need something that is not there"""
    def __init__(self, faults):
        self.modules = {}
        for obj, number, text in faults:
            self.modules.setdefault(obj, number + ' ' + text[:200])
        super().__init__('the library does not link: ' + '; '.join('%s: %s' % x for x in list(self.modules.items())[:6]))


def own_fault(line):
    """places that were looked at by hand (autotrain/argcount_known.txt: text without line numbers) are no news"""
    return re.sub(r':\d+ ', ' ', line)


def inputs():
    """files git does not carry: compiler settings, the exe with the patches, the renderer, the film library"""
    for name in ('proto/env64.txt', 'obj/bsp_guest.exe', 'obj/bsp_guest.json', 'imports/films/bink64/bink64.dll'):
        if os.path.exists(MAIN + '/' + name):
            cache.copy_if_changed(MAIN + '/' + name, TREE + '/' + name)
    cache.copy_if_changed(MAIN + '/obj/bsp_guest.exe', TREE + '/obj/train1b_freeze/bsp_guest.exe')      # the place pops.py reads
    if not os.path.exists(TREE + '/obj/locks'):
        run(['cmd', '/c', 'mklink', '/J', (TREE + '/obj/locks').replace('/', '\\'), (MAIN + '/obj/locks').replace('/', '\\')])


def environment():
    return dict(l.split('=', 1) for l in read(TREE + '/proto/env64.txt').split('\n') if '=' in l)


def tool(env, name):
    return next(p + '\\' + name for p in env[next(x for x in env if x.upper() == 'PATH')].split(';') if os.path.exists(p + '\\' + name))


def link_register_test():
    """clean/obj/t/regtest.exe as tests/reg.sh + tests/build.py make it, but compiled through the cache and linked only when an object differs"""
    env = environment()
    os.makedirs(CLEAN + '/obj/t/reg/clean', exist_ok=True)

    def one(f):
        out = CLEAN + '/obj/t/reg_' + os.path.basename(f).rsplit('.', 1)[0] + '.obj'
        command = [tool(env, 'ml64.exe'), '/nologo', '/c', '/Fo' + out, TREE + '/' + f] if f.endswith('.asm') else [tool(env, 'cl.exe'), '/nologo', '/c', '/O2', '/GS-', '/EHsc', '/std:c++20', '/I' + CLEAN, '/I' + TREE + '/runtime', '/w', '/Fo' + out, f if ':' in f else TREE + '/' + f]
        r = cache.compile(command, CLEAN, env)
        if r.returncode:
            raise Stop('register test: ' + (r.stdout + r.stderr).decode('mbcs', 'replace')[-800:])
        return out
    with concurrent.futures.ThreadPoolExecutor(6) as pool:
        objects = list(pool.map(one, ('clean/tests/regtest.cpp', 'clean/entry.cpp', 'clean/replace.cpp', 'clean/ultra_x64.cpp', 'runtime/x87.asm', 'runtime/space.asm') + ((ROOT + '/autotrain/regtest_stub.cpp',) if os.path.exists(TREE + '/clean/time_calls.cpp') else ())))
    objects += sorted(f for f in glob.glob(CLEAN + '/obj/*.obj') if os.path.basename(f) != 'ultra_x64.obj')
    stamp = ''.join('%s %s\n' % (cache.digest(f), os.path.basename(f)) for f in objects)
    exe = CLEAN + '/obj/t/regtest.exe'
    if os.path.exists(exe) and read(exe + '.made_of') == stamp:
        return False
    write(exe + '.made_of', '')
    write(exe + '.rsp', '\n'.join('"%s"' % x for x in ['/OUT:' + exe, '/BASE:0x3F0000', '/FIXED', '/INCREMENTAL:NO', '/DYNAMICBASE:NO', '/OPT:NOREF,NOICF', '/DEBUG'] + objects + ['user32.lib', 'dbghelp.lib']))
    with run_lock.cl():
        code, text = run([tool(env, 'link.exe'), '/nologo', '@' + exe + '.rsp'], cwd=CLEAN, env=env, flags=HIDDEN | LOW)
    write(CLEAN + '/out_link.txt', 'linked\n' if not code else text)
    if code:
        faults = re.findall(r'(\S+)\.obj : error (LNK\d+): ([^\n]*)', text)
        raise Faults(faults) if faults else Stop('register test: ' + text[-1000:])
    write(exe + '.made_of', stamp)
    return True


def register(ini=None):
    """links every module with a runtime that can do nothing and lets them register. Returns rows [(address, switch, name, on)], text"""
    link_register_test()
    at = CLEAN + '/obj/t/reg'
    write(at + '/clean/replace.ini', read(ini) if ini else 'all=1\n')
    if os.path.exists(at + '/out_rows.txt'):
        os.remove(at + '/out_rows.txt')
    env = dict(os.environ, G64_INI=OLD_SOURCE + r'\config\game\bsp_ultra.ini')
    code, out = run([CLEAN + '/obj/t/regtest.exe', TREE + '/patches/HOOKS.tsv', TREE + '/obj/bsp_guest.exe'], cwd=at, env=env, limit=600, flags=HIDDEN | LOW)
    write(CLEAN + '/out_reg.txt', out)
    rows = [tuple(l.split('\t')) for l in read(at + '/out_rows.txt').split('\n') if l.count('\t') == 3]
    if not rows or 'registered' not in out:
        raise Stop('register test, exit %s: %s' % (code, out[-1200:]))
    return rows, out


def files_of_switches(switches):
    """{switch: source files below clean/own that name it}"""
    out = {m: set() for m in switches}
    for base, _, files in os.walk(CLEAN + '/own'):
        for f in files:
            if f.endswith(('.cpp', '.inc', '.h')):
                text = read(os.path.join(base, f))
                for m in set(re.findall(r'"(\w+)"', text)) | set(re.findall(r'\bREPLACE\(\w+,\s*(\w+)', text)):
                    if m in out:
                        out[m].add(os.path.relpath(os.path.join(base, f), TREE).replace('\\', '/'))
    return out


def writers_word(switches):
    """{switch: (proposed, text)} for switches nobody declared: what the last commits of their files say. Only for the report, nothing is switched on by it"""
    out = {}
    for m, files in files_of_switches(switches).items():
        said = git('log', '-4', '--no-merges', '--format=%h %s', '--', *sorted(files)).split('\n') if files else []
        said = [x for x in said if re.search(r'test|equal|differ', x, re.I)]
        last = said[0] if said else 'no word about a test'
        doubt = re.search(r'not tested|untested|not finished|differs? |not checked|not yet', last, re.I)
        out[m] = (bool(said) and not doubt and bool(re.search(r'tested|equal', last, re.I)), last[:150])
    return out


def twice(rows):
    """addresses with a row in two hand-written parts of different subjects: only one of them can run"""
    by = collections.defaultdict(list)
    for va, module, name, _ in rows:
        if module not in by[va]:
            by[va].append(module)
    subjects = {m: {f.split('/')[2] for f in fs if f.count('/') > 2} for m, fs in files_of_switches({r[1] for r in rows}).items()}
    out = []
    for va, ms in by.items():
        own = [m for m in ms if subjects.get(m)]
        if len(own) > 1 and len(set.union(*[subjects[m] for m in own])) > 1:
            out.append((va, own))
    return out


def facts(what, limit=3600):
    code, text = run([sys.executable, '-B', ROOT + '/autotrain/exe_facts.py', what], cwd=TREE, env=dict(os.environ, PYTHONPATH=ROOT + '/autotrain', PYTHONIOENCODING='utf-8'), limit=limit, flags=HIDDEN | LOW)
    if code:
        raise Stop('exe_facts.py %s: %s' % (what, text[-1000:]))
    return text


def stack_bytes():
    """{address: text} of functions that take another number of bytes from the stack than the exe's"""
    text = facts('stack')
    wrong = {m[0]: 'stack bytes %s, exe %s' % (m[2], m[3]) for m in re.findall(r'^([0-9A-F]{8}) (.*?) (\[[^\]]*\]) (\[[^\]]*\])\s*$', text, re.M)}
    counts = re.search(r'^(\{.*\})', text, re.M)
    if not counts or json.loads(counts[1])['different'] != len(wrong):
        raise Stop('stack bytes: the list does not fit the count: ' + text[-400:])
    return wrong, counts[1]


def arguments():
    """calls of our C++ into the game with a wrong number of words: lines not known from the last proven build"""
    if os.path.exists(MAIN + '/obj/argc_slots.pkl'):                        # table of the exe's virtual calls: takes minutes, never changes
        cache.copy_if_changed(MAIN + '/obj/argc_slots.pkl', TREE + '/obj/argc_slots.pkl')
    lines, part = [], ''
    for l in facts('argcount').split('\n'):
        if l.startswith('====='):
            part = l.split()[1]
        elif part in ('FIXED', 'SLOT', 'WRONG') and l.strip():
            lines.append(part + ' ' + l.strip())
    known = set(read(ROOT + '/autotrain/argcount_known.txt').split('\n'))
    return [l for l in lines if own_fault(l) not in known], lines


NO_READ = re.compile(r'(lahf|mov a[lhx], |mov ax, |or eax, 0xffffffff|set\w+ a[lh]|xor a[lh], a[lh]|fnstsw)')


def reads_really(text):
    """void_eax2.py also names instructions that only write a part of eax (mov al,1; or eax,-1; lahf; setne al): they read nothing of the result"""
    m = re.search(r'\| reads: (.*)$', text)
    return bool(m) and any(not NO_READ.match(re.sub(r'^[0-9A-F]+ ', '', x.strip())) for x in m[1].split(';') if x.strip() and '(virtual)' not in x)


def results_in_eax(rows):
    """lifter_fast/void_eax.py + clean/tests/void_eax2.py: functions that answer nothing in our C++ while the exe's caller reads eax. [(address, text, certain)]. No line is no proof"""
    fast = MAIN + '/obj/fast/'
    if not os.path.exists(fast + 'summ.pkl') or not os.path.exists(TREE + '/clean/tests/void_eax2.py'):
        return None
    cache.copy_if_changed(fast + 'summ.pkl', TREE + '/obj/fast/summ.pkl')
    for n in ('g_table.cpp', 'g_900.cpp'):
        cache.copy_if_changed(MAIN + '/game_core/gen/' + n, TREE + '/game_core/gen/' + n)
    try:
        text = facts('eax', int(os.environ.get('TRAIN_EAX', 3600)))
    except subprocess.TimeoutExpired:                                        # the list of the last trial: the same functions are kept off, newer ones are not looked at
        print('results in eax: not ready in time, list of T4 taken', flush=True)
        text = read(ROOT + '/obj/void_eax_T4.txt')
    known = {r[0] for r in rows}
    out = []
    for m in re.finditer(r'^([0-9A-F]{8}) (.*)$', text.replace('\r', ''), re.M):
        if m[1] in known:                                                    # certain = a direct caller was named that reads the result
            out.append((m[1], m[2], reads_really(m[2])))
    return out


def addresses_of(line):
    """the replaced functions a line of match.py names ("file:line A,B name slot ...")"""
    m = re.match(r'WRONG \S+:\d+ ([0-9A-F]{6}(?:,[0-9A-F]{6})*) ', line)
    return [a.zfill(8) for a in m[1].split(',')] if m else []


def step(train):
    rows, text = register()
    both = twice(rows)
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        a, b, c = pool.submit(stack_bytes), pool.submit(arguments), pool.submit(results_in_eax, rows)
        (wrong, counts), (new, every), eax = a.result(), b.result(), c.result()
    files = files_of_switches({r[1] for r in rows})
    doubt = {}                                                              # reads of source text, no proof: they keep off only what has never run in a proven build
    for l in new:                                                            # a callee with a fixed number of words, called with another one by a writer's file: every function of that file's switches off. Found too late in T4 (endless loop)
        m = re.match(r"FIXED (clean/own/\S+\.(?:cpp|inc)):\d+ \w+ words (\d+) exe \[([^\]]*)\]", l)
        if m and all(int(b) // 4 - int(m[2]) not in (0, -1) for b in re.findall(r'\d+', m[3])):
            for va in sorted({r[0] for r in rows if m[1] in files.get(r[1], ())}):
                wrong.setdefault(va, 'fixed callee with the wrong number of words: ' + l[:140])
    for l in new:
        for va in addresses_of(l):
            doubt.setdefault(va, 'number of arguments: ' + l[:120])
    looked_at = set(read(ROOT + '/autotrain/void_eax_known.txt').split())
    strict = [l for l in read(ROOT + '/autotrain/eax_strict.txt').split('\n') if l and l[0] != '#']
    for va, what, certain in eax or ():
        if any('| %s |' % os.path.basename(f) in what for f in strict):
            wrong.setdefault(va, 'named by void_eax2, not looked at by its writer yet: ' + what[:140])
        if certain and va not in looked_at:
            doubt.setdefault(va, 'a caller reads eax, our function returns nothing: ' + what[:140])
    write(train.path('rows.tsv'), '\n'.join('\t'.join(r) for r in rows) + '\n')
    code, text2 = run([sys.executable, '-B', ROOT + '/autotrain/returns_this.py', train.path('rows.tsv')], cwd=TREE, limit=1800, flags=HIDDEN | LOW)      # void in C++, an address in eax in the exe: two stops of T4 came from that
    if code:
        raise Stop('returns_this.py: ' + text2[-800:])
    for m in re.finditer(r'^([0-9A-F]{8}) (\S+) (\S+) (\S+) \| (.*)$', text2, re.M):
        doubt.setdefault(m[1], 'returns nothing, the exe leaves an address in eax: %s, %s' % (m[3], m[5]))
    sources = [f.replace('\\', '/') for f in glob.glob('clean/own/**/*.cpp', root_dir=TREE, recursive=True) if 'test' not in f.lower()]
    code, text2 = run([sys.executable, '-B', ROOT + '/autotrain/voidret.py'] + sources, cwd=TREE, limit=1800, flags=HIDDEN | LOW)       # a void function whose direct caller in the exe reads eax after the call: off
    if code:
        raise Stop('voidret.py: ' + text2[-800:])
    write(train.path('voidret.txt'), text2)
    for m in re.finditer(r'^READ  ([0-9A-F]+) (\S+) (\S+) \| .*\| (.*)$', text2, re.M):
        if ('0' * 8 + m[1])[-8:] not in looked_at:
            wrong.setdefault(('0' * 8 + m[1])[-8:], 'returns nothing, a caller reads eax: %s, %s' % (m[3], m[4][:100]))
    path = MAIN + '/tests/shadow/answer_check.py'                           # the same question from the table of all direct calls (a1d8b415c6fb6fa45): seconds, no compiler
    if os.path.exists(path):
        code, text2 = run([sys.executable, '-B', path, TREE, '--on', train.path('rows.tsv')], cwd=MAIN, limit=600, flags=HIDDEN | LOW)
        write(train.path('answer_check.txt'), text2)
        if code not in (0, 1):
            train.say('answer_check.py itself failed:', text2[-200:])
        for va in re.findall(r'^(?:00)?([0-9A-F]{6})\b', text2, re.M) if code == 1 else ():
            wrong.setdefault('00' + va, 'gives no answer although a caller in the exe reads it (answer_check.py)')
    write(train.path('void_eax.txt'), '\n'.join('%s %s' % (a, b) for a, b, _ in eax or ()) + '\n')
    write(train.path('argcount.txt'), '\n'.join(every) + '\n')
    write(train.path('rows.tsv'), '\n'.join('\t'.join(r) for r in rows) + '\n')
    refused = [l[:200] for l in text.split('\n') if 'not registered' in l and not re.search(r'\b0 rows', l)]
    blocks = json.loads(read(CLEAN + '/out_asm_open.json') or '{}')
    train.set(checks=dict(rows=len(rows), twice=sorted(collections.Counter(' / '.join(o) for _, o in both).items(), key=lambda x: -x[1]), doubt=doubt, wrong=wrong, stack=counts, arguments_new=new[:60], not_registered=refused[:20], open_asm=sum(map(len, blocks.values())), eax=None if eax is None else [len(eax), sum(c for _, _, c in eax)]))
    train.say('results left in eax:', train.get('checks')['eax'])
    train.say('checks: rows', len(rows), '| in two subjects', len(both), '| stack bytes', counts, '| wrong', len(wrong), '| in doubt', len(doubt), '| new argument lines', len(new))
    return rows, wrong, doubt
