"""test_bigplay.py - everything that asks "may work start on big?", against a FAKE big (no ssh, no real machine is asked or touched).
  python -B tools/build/test_bigplay.py [--plant]      exit 0 = ok
The fake big answers like playing_linux.py: plays (exit 0), free (1), failed (2), silent / no connection (255).
Asked: bigplay.state / refusal, the machine list and the lock (tools/win4060), release.py's Linux lane (owner_free), player.py's helper choice
(play_guard). Only "free" may let work start; a mere status question must not start the watcher on big (--ensure-watcher only before work).
--plant: a guard that takes "no clean answer" for free, and one that never refuses, must be noticed."""
import ast, contextlib, io, os, subprocess, sys, types
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [HERE, REPO + '/tools/win4060', REPO + '/tools/release']
import bigplay as B

ANSWER = {'plays': (0, "PLAYING (DISPLAY=:1, a real display) 101 bsp_native\nPLAYING: the owner plays on big's desktop (1 process(es): 101 bsp_native)"),
          'free': (1, "FREE: nobody plays on big's desktop (0 hidden game process(es))"), 'failed': (2, 'playing_linux.py: INTERNAL ERROR'), 'no connection': (255, 'ssh: connect: timed out')}
ASKED = []


def fake(kind): return ['fake-ssh', kind]


def fake_run(cmd, *a, **k):
    """subprocess.run of the fake machine: text or bytes as the caller asked"""
    ASKED.append(cmd); rc, t = ANSWER[cmd[1]]; text = k.get('text')
    return subprocess.CompletedProcess(cmd, rc, t if text else t.encode(), '' if text else b'')


def helper_guard():
    """bigplay.play_guard, and whether it is asked before every Helper(...) that is made (player.py, or farm.py where that file exists)"""
    made = ok = 0
    for f in ('player.py', 'farm.py'):
        if not os.path.exists(HERE + '/' + f): continue
        for n in ast.walk(ast.parse(open(HERE + '/' + f, encoding='utf-8').read())):
            if not isinstance(n, ast.FunctionDef): continue
            own = [x for b in n.body if not isinstance(b, ast.FunctionDef) for x in ast.walk(b) if isinstance(x, ast.Call)]
            name = lambda c: ast.unparse(c.func)
            for c in own:
                if name(c) == 'Helper': made += 1; ok += any(name(g) == 'bigplay.play_guard' and g.lineno < c.lineno for g in own)
    return B.play_guard, made > 0 and made == ok


def lane_guard():
    """owner_free() of tools/release/linux.py alone, and which commands call it first"""
    src = open(REPO + '/tools/release/linux.py', encoding='utf-8').read(); T = ast.parse(src).body
    class Refused(Exception): pass
    def refuse(t): raise Refused(t)
    f = next(n for n in T if isinstance(n, ast.FunctionDef) and n.name == 'owner_free'); ns = {'os': os, '__file__': REPO + '/tools/release/linux.py', 'refuse': refuse}
    exec(compile(ast.Module([f], []), 'linux.py', 'exec'), ns)
    first = {n.name: ast.unparse(next(x for x in n.body if not (isinstance(x, ast.Expr) and isinstance(x.value, ast.Constant)))) for n in T if isinstance(n, ast.FunctionDef)}
    return ns['owner_free'], Refused, [c for c in ('build', 'fly', 'install', 'rollback') if not first[c].startswith('if not owner_free(')]


def quiet(f, *a):
    o = io.StringIO()
    with contextlib.redirect_stdout(o), contextlib.redirect_stderr(o): r = f(*a)
    return r, o.getvalue()


def run():
    import machines_status as M, win4060_lock as L
    bad = []; ck = lambda what, ok: ok or bad.append(what)
    B.subprocess = types.SimpleNamespace(run=fake_run, DEVNULL=subprocess.DEVNULL, TimeoutExpired=subprocess.TimeoutExpired)
    guard, wired = helper_guard(); owner_free, Refused, open_cmds = lane_guard()
    ck('a build makes a Helper without asking bigplay.play_guard first', wired); ck('release lane: %s start without owner_free' % open_cmds, not open_cmds)
    for kind in ANSWER:
        free = kind == 'free'; B.ssh_cmd = lambda: fake(kind)
        ck('%s: state' % kind, (B.state()[0] == 'free') == free); ck('%s: refusal' % kind, (B.refusal('x') is None) == free)
        r, t = quiet(M.one, 'big'); ck('%s: machine list says %r' % (kind, r[1]), r[1].startswith('free') == free)
        r, t = quiet(L.big_gate, ['acquire', 'test']); ck('%s: lock acquire exit %s %r' % (kind, r, t), (r == 0 and 'big-nolock' in t) if free else (r == 3 and 'REFUSED' in t))
        for dry in (True, False):
            try: r = quiet(owner_free, types.SimpleNamespace(dry=dry), 'release.py build X --linux')[0]
            except Refused: r = False
            ck('%s: release lane dry=%s' % (kind, dry), r is free)
        why = guard({'name': 'big', 'ssh': fake(kind), 'play_guard': 'x'}, fake_run); ck('%s: helper choice %r' % (kind, why), (why is None) == free)
    ck('a helper without play_guard (a40, pctest) is used', guard({'name': 'a40', 'ssh': fake('plays')}, fake_run) is None)
    def late(*a, **k): raise subprocess.TimeoutExpired('ssh', 60)
    ck('helper: no answer in 60 s', guard({'name': 'big', 'ssh': ['x'], 'play_guard': 'x'}, late) is not None)
    B.ssh_cmd = lambda: fake('free')
    for what, f in (('machine list', lambda: M.one('big')), ('lock status', lambda: L.big_gate(['status'])), ('bigplay status', lambda: B.main(['status']))):
        del ASKED[:]; quiet(f); ck('%s would start the watcher on big' % what, ASKED and not any('--ensure-watcher' in ' '.join(c) for c in ASKED))
    del ASKED[:]; quiet(L.big_gate, ['acquire', 'test']); ck('acquire makes sure the watcher runs', any('--ensure-watcher' in ' '.join(c) for c in ASKED))
    return bad


def main(a):
    bad = run(); print('\n'.join(bad) or 'bigplay test: lock, machine list, release lane, helper choice: only "free" starts work (4 answers)')
    if '--plant' in a:
        keep = B.state, B.refusal
        B.state = lambda *x, **k: (lambda s, t: ('free' if s == 'unknown' else s, t))(*keep[0](*x, **k)); p1 = run(); B.state = keep[0]
        B.refusal = lambda *x, **k: None; p2 = run(); B.refusal = keep[1]
        for n, p in (('"no clean answer" counts as free', p1), ('never refuses', p2)): print('plant: %s -> %s' % (n, 'caught: ' + p[0] if p else 'NOT CAUGHT')); p or bad.append(n)
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
