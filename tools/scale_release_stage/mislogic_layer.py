r"""mislogic_layer.py - layer "mislogic" of scale_release_stage (24.12): missions that could not be finished, or ended against what their texts say.
Every fault and its fix stands in mislogic_edits.txt beside this file, in blocks:
  @@ ID path                 the mission and the file, below universe/scenes/missions (.scn) or scripts/missions (.lua), or a whole scripts/.. path
  # why
  <<<< old text ==== new text >>>>        the old text has to be there exactly once (<<<< x2: twice; <<<< in luaMissionComplete: once in that function)
  KEEP a b c                              script globals that another function reads later: a save keeps the table Mission only, so they move into it (a -> Mission.a)
  RENAME "old" -> "new"                   a name of the scene: every place that says it
STAGED only: no install. Run after the last layer that writes one of these files (nightbal, sweepdata, scenefix, mistext, loctext, lua_fix, modebox) and before loc:
  python -B mislogic_layer.py stage OUT OVERLAY .. GAME     only the changed files go into OUT (a data layer over the overlays; the first folder wins)
  python -B mislogic_layer.py check OVERLAY .. GAME [--plant] [--only ID,..]     the overlays without this layer: L1 every edit applies, and only once; L2 every case of
      tools/checks/mission_run/cases plays PASS with the layer and (--plant) FAIL without it; L3 every edited script has a case; L4 save_globals.py and script_slips.py
      find nothing with the layer (and something without it); L5 every mission of one player can be won and can be lost (mission_run.py --ends), and without the layer BSM01
      is never lost and ESMP03 never won"""
import concurrent.futures, os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.environ.get('BSP_REPO_MISLOGIC') or os.path.dirname(os.path.dirname(HERE))
RUN = os.path.join(REPO, 'tools', 'checks', 'mission_run'); CASES = os.environ.get('BSP_MISLOGIC_CASES') or os.path.join(RUN, 'cases'); sys.path.insert(0, RUN); import mission_judge
EDITS = os.environ.get('BSP_MISLOGIC_EDITS') or os.path.join(HERE, 'mislogic_edits.txt')
LAYER = 'mislogic'                                                         # scriptnil_layer.py uses this module with its own name, edits, cases and static checks


def rd(p): return open(p, 'rb').read().decode('latin-1')


def blocks(text):
    """[(id, rel, [(function or '', times, old, new)], [globals], [(old name, new name)])]"""
    out = []
    for part in re.split(r'(?m)^@@ ', text.replace('\r', ''))[1:]:
        head, body = part.split('\n', 1); ident, rel = head.split(); rel = ('' if rel.startswith('scripts/') else 'universe/scenes/missions/' if rel.endswith('.scn') else 'scripts/missions/') + rel.lower()
        pairs = [(fn, int(n or 1), old, new) for fn, n, old, new in re.findall(r'(?ms)^<<<<(?: in (\w+))?(?: x(\d+))?\n(.*?)\n====\n(.*?)\n?^>>>>$', body)]; rest = re.sub(r'(?ms)^<<<<.*?^>>>>$', '', body)
        keep = [w for line in re.findall(r'(?m)^KEEP (.+)$', rest) for w in line.split()]; names = re.findall(r'(?m)^RENAME "([^"]+)" -> "([^"]+)"$', rest)
        if not (pairs or keep or names): raise ValueError('%s: %s has no edit' % (os.path.basename(EDITS), head))
        out.append((ident, rel, pairs, keep, names))
    return out


def edited(text, items, rel):
    """the text with the edits of its blocks; ValueError when one does not fit"""
    nl = '\r\n' if '\r\n' in text else '\n'; t = text.replace('\r\n', '\n')
    for ident, _, pairs, keep, names in items:
        for fn, times, old, new in pairs:
            a = t.find('\nfunction %s(' % fn) if fn else 0; z = t.find('\nend', a) if fn else len(t); n = t.count(old, a, z) if a >= 0 else -1
            if old in new and a >= 0 and t.count(new, a, z): raise ValueError('%s %s: the new text is there already: %r' % (ident, rel, new[:70]))
            if n != times: raise ValueError('%s %s: the old text is there %d times: %r' % (ident, rel, n, old[:70]))
            t = t[:a] + t[a:z].replace(old, new) + t[z:]
        for w in keep:
            t, n = re.subn(r'(?<![\w."])%s\b(?!")' % re.escape(w), 'Mission.' + w, t)
            if n < 2: raise ValueError('%s %s: the global %s is there %d times' % (ident, rel, w, n))
        for old, new in names:
            if '"%s"' % new in t or '"%s"' % old not in t: raise ValueError('%s %s: cannot rename "%s" to "%s"' % (ident, rel, old, new))
            t = t.replace('"%s"' % old, '"%s"' % new).replace('"%s\\' % old, '"%s\\' % new)
    return t.replace('\n', nl)


def find(rel, dirs):
    """the file as it is written there, names without case; the first folder wins"""
    for d in dirs:
        at = d
        for part in rel.split('/'):
            at = next((os.path.join(at, n) for n in (os.listdir(at) if os.path.isdir(at) else ()) if n.lower() == part), None)
            if at is None: break
        if at: return d, at
    raise ValueError('no file ' + rel)


def build(dirs):
    """{rel: (path below its folder, old, new)}"""
    by = {}; out = {}
    for b in blocks(rd(EDITS)): by.setdefault(b[1], []).append(b)
    for rel, items in by.items():
        d, at = find(rel, dirs); old = rd(at); out[rel] = (os.path.relpath(at, d), old, edited(old, items, rel))
    return out


def stage(out, dirs):
    made = build(dirs)
    for at, _, new in made.values():
        p = os.path.join(out, at); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(new.encode('latin-1'))
    return made


def apply():
    """a step of build_release.py: in place on the stage BSP_STAGE_OUT"""
    st = os.environ['BSP_STAGE_OUT']; game = os.environ['BSP_GAME']; out = os.path.join(st, 'overlay'); ft = os.path.join(st, 'files.tsv'); made = build([out, game]); lines = open(ft, encoding='utf-8').read().rstrip('\n').split('\n')
    if any(LAYER in l.split('\t')[1].split('+') for l in lines[1:]): sys.exit(LAYER + '_layer: the overlay already has this layer')
    for rel, (at, old, new) in made.items():
        for d, t in ((LAYER + '_input', old), ('overlay', new), *((('before', old),) if find(rel, [out, game])[0] == game else ())):
            p = os.path.join(st, d, at); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))
        i = next((i for i, l in enumerate(lines) if i and l.split('\t')[0].lower() == rel), None)
        if i is None: lines.append('\t'.join((at.replace(os.sep, '/'), LAYER, 'True')))
        else: c = lines[i].split('\t'); c[1] += '+' + LAYER; lines[i] = '\t'.join(c)
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n'); print('layer %s: %d files' % (LAYER, len(made)))


def run_checks(plant, only=None):
    """the finished stage: M1 every file = its input with the edits (loc may follow), M2 files.tsv; then check() on the stage as it was under this layer"""
    st = os.environ['BSP_STAGE_OUT']; out, inp = os.path.join(st, 'overlay'), os.path.join(st, LAYER + '_input'); rows = {l.split('\t')[0].lower(): l.split('\t')[1].split('+') for l in open(os.path.join(st, 'files.tsv'), encoding='utf-8').read().split('\n')[1:] if l}
    made = build([inp]); bad = ['M1 %s is not its input with the edits' % r for r, (_, _, new) in made.items() if rd(find(r, [out])[1]) != new and rows.get(r, [''])[-1] == LAYER] + ['M2 files.tsv: %s is not listed' % r for r in made if LAYER not in rows.get(r, [])]
    for b in bad: print('FAIL ' + b)
    return check([inp, out, os.environ['BSP_GAME']], plant, only) or int(bool(bad))


UNPLAYED = ()                                                              # missions whose edits only the static checks see
def heads(case): return re.findall(r'\b[A-Z][A-Z0-9]+(?:_\w+)?\b', open(case, encoding='utf-8').readline().split(':')[0])


def play(case, ident, dirs, log):
    """what a case says for one of the missions its first line names: '-- JM14: ...', '-- TRN2 TRN4: ...'"""
    r = subprocess.run([sys.executable, '-B', os.path.join(RUN, 'mission_run.py'), *dirs, '--only', ident, '--play', case, '--log', log, '--jobs', '1', *(['--multi'] if ident.startswith('MP') else [])], capture_output=True, text=True, encoding='utf-8', errors='replace')
    lines = [line for n in sorted(os.listdir(log)) if n.endswith('.log') for line in open(os.path.join(log, n), encoding='latin-1')] if os.path.isdir(log) else []
    v = mission_judge.verdict(lines, case); return v if v != 'NOTHING' else 'NOTHING ' + (r.stdout + r.stderr)[-300:]


def static(layer, dirs, plant):
    """L4 and L5"""
    bad = []
    for name in ('save_globals.py', 'script_slips.py'):
        for w, over in (('with', [layer]), *((('without', []),) if plant else ())):
            r = subprocess.run([sys.executable, '-B', os.path.join(RUN, name), *over, *dirs], capture_output=True, text=True, encoding='utf-8', errors='replace')
            if bool(r.returncode) != (w == 'without'): bad.append('L4 %s %s the layer: %s' % (name, w, r.stdout[-600:] + r.stderr[-300:]))
    for w, over, few in (('with', [layer], []), *((('without', [], ['--only', 'BSM01']), ('without', [], ['--only', 'ESMP03'])) if plant else ())):
        r = subprocess.run([sys.executable, '-B', os.path.join(RUN, 'mission_run.py'), *over, *dirs, '--ends', '--jobs', os.environ.get('BSP_JOBS') or '3', *few], capture_output=True, text=True, encoding='utf-8', errors='replace')
        if bool(r.returncode) != (w == 'without') or 'both ends:' not in r.stdout: bad.append('L5 %s %s the layer: %s' % (' '.join(few[1:]) or 'every mission', w, r.stdout[-900:] + r.stderr[-300:]))
    return bad


def check(dirs, plant, only):
    bad = []
    try: made = build(dirs)
    except ValueError as e: print('FAIL L1 %s' % e); return 1
    for rel, (_, old, new) in made.items():
        items = [b for b in blocks(rd(EDITS)) if b[1] == rel]
        try: edited(new, items, rel); bad.append('L1 %s: the edits fit a second time' % rel)
        except ValueError: pass
    cases = sorted(os.path.join(CASES, n) for n in os.listdir(CASES) if n.endswith('.lua')); told = {i for c in cases for i in heads(c)}
    for ident in sorted({b[0] for b in blocks(rd(EDITS))} - told - set(UNPLAYED)): bad.append('L3 %s: no case plays it' % ident)
    with tempfile.TemporaryDirectory() as tmp:
        layer = os.path.join(tmp, 'layer'); stage(layer, dirs)
        bad += () if only else static(layer, dirs, plant)
        jobs = [(c, i, w) for c in cases for i in heads(c) if not only or i in only for w in (('with', 'without') if plant else ('with',))]
        with concurrent.futures.ThreadPoolExecutor(int(os.environ.get('BSP_JOBS') or 3)) as pool:
            got = list(pool.map(lambda j: play(j[0], j[1], ([layer] if j[2] == 'with' else []) + dirs, os.path.join(tmp, '.'.join((os.path.basename(j[0]), j[1], j[2])))), jobs))
    for (c, i, w), g in zip(jobs, got):
        if g != ('PASS' if w == 'with' else 'FAIL'): bad.append('L2 %s %s %s the layer: %s' % (os.path.basename(c), i, w, g))
    for b in bad: print('FAIL ' + b)
    print(LAYER + ' layer: %s (%d files, %d cases, %d runs)' % ('FAIL' if bad else 'PASS', len(made), len(cases), len(jobs))); return 1 if bad else 0


def selftest():
    """each kind of edit on a made-up script: the right one goes in once, with the line ends of the file; every wrong one is refused"""
    text = 'function A()\r\n\tfoe = 1\r\n\tRun("Hood")\r\nend\r\nfunction B()\r\n\tprint(foe)\r\n\tRun(2)\r\n\tRun(2)\r\nend\r\n'; head = '@@ X01 x/y.lua\n# why\n'; bad = []
    def put(body, on=text):
        (b,) = blocks(head + body); return edited(on, [b], b[1])
    good = {'<<<<\n\tfoe = 1\n====\n\tfoe = 1\n\tgo()\n>>>>\n': ('foe = 1', 'foe = 1\r\n\tgo()'), '<<<< in B x2\n\tRun(2)\n====\n\tRun(3)\n>>>>\n': ('Run(2)', 'Run(3)'),
            'KEEP foe\n': ('foe', 'Mission.foe'), 'RENAME "Hood" -> "Renown"\n': ('"Hood"', '"Renown"')}
    for body, (a, z) in good.items():
        got = put(body)
        if got != text.replace(a, z): bad.append('%r gives %r' % (body, got))
        try: put(body, got); bad.append('%r goes in a second time' % body)
        except ValueError: pass
    for body in ('<<<<\n\tRun(2)\n====\n\tRun(3)\n>>>>\n', '<<<< in A\n\tRun(2)\n====\n\tRun(3)\n>>>>\n', '<<<< in C\n\tRun(2)\n====\n\tRun(3)\n>>>>\n', 'KEEP foo\n', 'RENAME "Hod" -> "Renown"\n', '# only words\n'):
        try: put(body); bad.append('%r was not refused' % body)
        except ValueError: pass
    try: blocks(rd(EDITS))
    except ValueError as e: bad.append(str(e))
    for b in bad: print('FAIL ' + b)
    print('%s_layer selftest: %s (%d edits, 10 refusals)' % (LAYER, 'FAIL' if bad else 'PASS', len(good))); return 1 if bad else 0


def main():
    if sys.argv[1:] == ['--selftest']: sys.exit(selftest())
    a = [x for x in sys.argv[2:] if not x.startswith('--')]; only = None
    if '--only' in sys.argv: only = sys.argv[sys.argv.index('--only') + 1].split(','); a.remove(','.join(only))
    if sys.argv[1:2] == ['stage'] and len(a) > 1: print('%s: %d files -> %s' % (LAYER, len(stage(a[0], a[1:])), a[0])); sys.exit(0)
    if sys.argv[1:2] == ['check'] and a: sys.exit(check(a, '--plant' in sys.argv, only))
    if os.environ.get('BSP_STAGE_OUT') and not a:
        if '--check' not in sys.argv: apply()
        sys.exit(run_checks('--plant' in sys.argv, only))
    sys.exit(__doc__)


if __name__ == '__main__': main()
