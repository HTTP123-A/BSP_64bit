"""temp_git_check.py - a self-test that makes a git repository of its own must not write into the repository it was started from.
Git hands GIT_DIR / GIT_WORK_TREE / GIT_INDEX_FILE to every hook, and some build steps set them; they win over "git -C folder" and over the working folder.
24.12: stage_key.sh --plant, started with GIT_DIR set, committed its little files on the train branch and wrote core.worktree into the shared config.
Rule: a tracked .py / .sh that runs "git init" takes GIT_DIR, GIT_WORK_TREE and GIT_INDEX_FILE out of its environment first.
python -B tools/checks/temp_git_check.py [--plant] ; exit 1 = a fault. --plant also runs stage_key.sh's plant with GIT_DIR on a repository made for it."""
import os, re, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(HERE + '/../..')
NAMES = ('GIT_DIR', 'GIT_WORK_TREE', 'GIT_INDEX_FILE')
INIT = {'.py': re.compile(r"""\(\s*(?:\w+\s*,\s*)?(?:\[\s*)?(?:['"]git['"]\s*,\s*(?:['"]-[^'"]*['"]\s*,\s*[^,\]]+,\s*)*)?['"]init['"]\s*,\s*['"]-"""),
        '.sh': re.compile(r'(?:^|[;&|({]|\s)(?:git|g)(?:\s+-[Cc]\s+\S+)*\s+init\b', re.M)}


def clears(text, ext, upto):
    """the three names are taken out of the environment above the first git init"""
    for m in re.finditer(r'^[^#\n]*\bunset\b([^\n;&|]*)' if ext == '.sh' else r"""^[^#\n]*\bfor \w+ in \(([^)\n]*)\):\s*os\.environ\.pop\(""", text[:upto], re.M):
        if all(re.search(r'\b%s\b' % n, m[1]) for n in NAMES): return True
    return False


def look(files):
    """files: (name, text) -> faults"""
    out, seen = [], 0
    for name, text in files:
        ext = os.path.splitext(name)[1]
        m = INIT[ext].search(re.sub(r'(?m)^\s*#.*$', lambda c: ' ' * len(c[0]), text))
        if not m or 'git' not in text: continue
        seen += 1
        if not clears(text, ext, m.start()): out.append('%s:%d: git init, but GIT_DIR / GIT_WORK_TREE / GIT_INDEX_FILE of the caller are still set' % (name, text.count('\n', 0, m.start()) + 1))
    return out, seen


def tree():
    names = subprocess.run(['git', '-C', ROOT, 'ls-files', '-z', '--', '*.py', '*.sh'], capture_output=True, check=True).stdout.decode().split('\0')
    for n in names:
        if n and not n.startswith('out/') and n != 'tools/checks/temp_git_check.py' and os.path.isfile(ROOT + '/' + n): yield n, open(ROOT + '/' + n, encoding='utf-8', errors='replace').read()


def bash():
    """the bash of Git (on Windows a plain "bash" may be the one of WSL)"""
    if os.name != 'nt': return shutil.which('bash')
    for p in (r'C:\Program Files\Git\usr\bin\bash.exe', os.path.join(os.path.dirname(os.path.dirname(shutil.which('git') or '')), 'usr', 'bin', 'bash.exe')):
        if os.path.exists(p): return p
    sys.exit('temp_git_check: no bash of Git found')


def plant():
    bad = []; PY = "for k in ('GIT_DIR', 'GIT_WORK_TREE', 'GIT_INDEX_FILE'): os.environ.pop(k, None)\n"; SH = 'unset GIT_DIR GIT_WORK_TREE GIT_INDEX_FILE\n'
    for what, name, text, want in (('python, not cleared', 'a.py', "git('init', '-q')\n", 1), ('python, a list', 'a.py', "subprocess.run(['git', 'init', '-q', d])\n", 1),
                                   ('python, with a root', 'a.py', "git(root, 'init', '-q')\n", 1), ('python, cleared too late', 'a.py', "git('init', '-q')\n" + PY, 1),
                                   ('python, one name forgotten', 'a.py', PY.replace(", 'GIT_WORK_TREE'", '') + "git('init', '-q')\n", 1), ('python, cleared', 'a.py', PY + "git('init', '-q')\n", 0),
                                   ('shell, not cleared', 'a.sh', 'g() { git -C "$t" "$@"; }\n  g init -q && g add -A\n', 1), ('shell, plain', 'a.sh', 'git -C "$t" init -q\n', 1),
                                   ('shell, only a remark clears it', 'a.sh', '# ' + SH + 'git init -q\n', 1), ('shell, cleared', 'a.sh', SH + 'git init -q\n', 0), ('no repository made', 'a.py', "git('log')\ninit = 'init'\n", 0)):
        n = len(look([(name, text)])[0])
        if n != want: bad.append('%s: %d faults, expected %d' % (what, n, want))
    # the real thing, on a repository made here: the plant of stage_key.sh as it is leaves it alone; without its unset line it writes into it
    env = {k: v for k, v in os.environ.items() if not k.startswith('GIT_')}; src = ROOT + '/src/x64/clean/linux/stage_key.sh'; sh = bash()
    for what, drop, harmed in (('stage_key.sh', False, False), ('stage_key.sh without unset', True, True)):
        d = tempfile.mkdtemp(prefix='tempgit_').replace('\\', '/')
        try:
            text = open(src, encoding='utf-8').read(); cut = re.sub(r'(?m)^\s*unset GIT_DIR.*\n', '', text)
            if cut == text: bad.append('stage_key.sh has no unset line'); break
            open(d + '/s.sh', 'w', newline='\n').write(cut if drop else text); os.makedirs(d + '/victim'); v = d + '/victim'
            run = lambda *a, **kw: subprocess.run(a, capture_output=True, text=True, **kw)
            g = lambda *a: run('git', '-C', v, '-c', 'user.name=t', '-c', 'user.email=t@localhost', '-c', 'commit.gpgsign=false', *a, env=env).stdout
            run('git', 'init', '-q', v, env=env); g('commit', '-q', '--allow-empty', '-m', 'mine'); open(v + '/new.txt', 'w').write('mine\n'); state = lambda: (g('log', '--format=%s'), open(v + '/.git/config').read())
            before = state(); r = run(sh, d + '/s.sh', '.', '--plant', env=dict(env, GIT_DIR=v + '/.git', GIT_WORK_TREE=v, PATH=os.path.dirname(sh) + os.pathsep + env['PATH']))
            if before[0].strip() != 'mine': bad.append('the repository of the test was not made')
            if (state() != before) != harmed: bad.append('%s: started with GIT_DIR of another repository: %s' % (what, 'it wrote into it' if not harmed else 'the planted fault did no harm, the test proves nothing'))
            if not harmed and 'PLANT CAUGHT' not in r.stdout: bad.append('%s with GIT_DIR set: %s' % (what, (r.stdout + r.stderr)[-200:]))
        finally: shutil.rmtree(d, ignore_errors=True)
    print('\n'.join('PLANT MISSED: ' + b for b in bad) or 'temp_git_check: all 13 plants as expected'); return bool(bad)


if __name__ == '__main__':
    if '--plant' in sys.argv and plant(): sys.exit(1)
    bad, seen = look(tree()); print('\n'.join(bad)); print('temp_git_check: %s (%d scripts make a repository of their own)' % ('%d FAULTS' % len(bad) if bad else 'OK', seen)); sys.exit(bool(bad))
