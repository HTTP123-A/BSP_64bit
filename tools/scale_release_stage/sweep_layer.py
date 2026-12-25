r"""sweep_layer.py - layer "sweepdata" of scale_release_stage (24.12): faults of the mission scripts that end nothing or stop a mission. STAGED only: no install.
The A40 script sweep found 19 script faults; the same patterns were then searched in every mission script (tools/checks/mission_faults.py) and the clear ones
are cured here: missions that could not be lost or won, one-shot steps and thinks that stopped at a Lua error, wrong names. The edits: sweep_edits.py.
Run after the last layer that writes one of these scripts and before loctext (it checks jm16.lua to the letter) and loc; before or after classes (the same bytes), or alone:
  python -B sweep_layer.py stage OUT OVERLAY .. GAME     only the changed files go into OUT (a data layer over the overlays; the first folder wins)
  BSP_STAGE_OUT=<dir> python -B sweep_layer.py [--check] [--plant]
Checks: W1 every file is its input with exactly the edits; W2 the changed files are Lua; W3 files.tsv; W4 tools/checks/mission_faults.py finds nothing;
W5 tools/checks/mission_ends.py (the scripts in a Lua VM: a lost mission ends, a step that stopped goes on)."""
import csv, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'sweepdata_input'))
LAYER, TSV = 'sweepdata', 'sweepdata_changes.tsv'


def repo():
    for r in (os.environ.get('BSP_SWEEP_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO')):
        if r and os.path.isfile(os.path.join(r, 'tools', 'checks', 'mission_faults.py')): return r
    sys.exit('sweep_layer: no tools/checks/mission_faults.py')
sys.path[:0] = [HERE, os.path.join(repo(), 'tools', 'checks')]; sys.path.append(os.path.join(repo(), 'tools', 'scale_release_stage'))
import lua_tree, mission_ends, mission_faults
from sweep_edits import EDITS


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


def body(rel, t, fn):
    """(start, end) of the function's text: from its line to the "end" with the same indent"""
    hit = list(re.finditer(r'(?m)^(\t*)function %s\b' % re.escape(fn), t))
    if len(hit) != 1: raise ValueError('sweep_layer: %s has %d functions %s, wanted 1' % (rel, len(hit), fn))
    end = re.compile(r'(?m)^%send\b' % hit[0][1]).search(t, hit[0].end())
    if not end: raise ValueError('sweep_layer: %s %s has no end' % (rel, fn))
    return hit[0].start(), end.end()


def edited(rel, t):
    """(new text, [(line, function, old, new)]); a file may mix its line ends: a new line gets the end that most lines have"""
    eol, done = '\r\n' if t.count('\r\n') * 2 > t.count('\n') else '\n', []
    for fn, old, new, want in EDITS[rel]:
        a, b = body(rel, t, fn) if fn else (0, len(t)); part = t[a:b]
        hits = list(re.finditer(re.escape(old).replace('\\\n', '\n').replace('\n', '\r?\n'), part))
        if len(hits) != want:
            raise ValueError('sweep_layer: %s %s has %d of %r, wanted %d (an earlier layer changed it: look at the file, then correct sweep_edits.py)' % (rel, fn or '', len(hits), old[:80], want))
        for m in reversed(hits):
            done.append((t.count('\n', 0, a + m.start()) + 1, fn or '-', old, new)); part = part[:m.start()] + new.replace('\n', eol) + part[m.end():]
        t = t[:a] + part + t[b:]
    return t, done


def find(rel, dirs):
    """(folder, the file's own spelling) of the first folder that has it; the letters' case does not matter"""
    for base in dirs:
        cur = []
        for part in rel.split('/'):
            d = os.path.join(base, *cur); hit = [x for x in os.listdir(d) if x.lower() == part.lower()] if os.path.isdir(d) else []
            if not hit: break
            cur.append(hit[0])
        else: return base, '/'.join(cur)
    raise FileNotFoundError(rel)


def rows():
    with open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8') as f: return list(csv.DictReader(f, delimiter='\t'))
def listed(): return {r['file'].lower() for r in rows() if LAYER in r['layer'].split('+')}
def layers_after(rel): return any(r['file'].lower() == rel.lower() and LAYER in r['layer'].split('+') and r['layer'].split('+')[-1] != LAYER for r in rows())


def note(at):
    """files.tsv: the layer's name behind the file's other layers, or a new line"""
    p = os.path.join(STAGE, 'files.tsv'); lines = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
    for i, l in enumerate(lines):
        c = l.split('\t')
        if i and c[0].lower() == at.lower(): c[1] += '+' + LAYER; lines[i] = '\t'.join(c); break
    else: lines.append('\t'.join((at, LAYER, 'True')))
    open(p, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')


def table(todo):
    one = lambda s: s.replace('\t', ' ').replace('\n', ' / ').strip()[:300]
    return '\n'.join(['file\tline\tfunction\told\tnew'] + ['%s\t%d\t%s\t%s\t%s' % (at, l, fn, one(o), one(n)) for _, at, _, _, done in todo for l, fn, o, n in done]) + '\n'


def plan(dirs):
    """every edit is tried before anything is written"""
    todo = []
    for rel in EDITS:
        base, at = find(rel, dirs); src = rd(os.path.join(base, at)); todo.append((base, at, src, *edited(rel, src)))
    return todo


def apply():
    if listed(): sys.exit('sweep_layer: the overlay already has this layer')
    todo = plan((OUT, GAME))
    for base, at, src, new, _ in todo:
        wr(os.path.join(INPUT, at), src); wr(os.path.join(OUT, at), new)
        if base == GAME: wr(os.path.join(BEFORE, at), src)
        note(at)
    wr(os.path.join(STAGE, TSV), table(todo)); print('layer sweepdata: %d edits in %d files' % (sum(len(t[4]) for t in todo), len(todo)))


def lua_faults(texts):
    out = []
    for rel, t in texts.items():
        try: lua_tree.parse(t)
        except lua_tree.Bad as e: out.append('W2 %s: %s' % (rel, e))
    return out


def problems(inputs, texts, names):
    out = ['W1 %s is not its input with the edits' % rel for rel, src in inputs.items() if texts[rel] != edited(rel, src)[0]]
    return out + lua_faults(texts) + ['W3 %s is not in files.tsv as %s' % (rel, LAYER) for rel in EDITS if rel.lower() not in names]


def run_checks(plant):
    names = listed(); inputs = {rel: rd(os.path.join(INPUT, find(rel, (INPUT,))[1])) for rel in EDITS}; texts = {rel: rd(os.path.join(OUT, find(rel, (OUT,))[1])) for rel in EDITS}
    later = [rel for rel in EDITS if texts[rel] != edited(rel, inputs[rel])[0] and layers_after(rel)]      # a later step (loc) edited the script: W1 was checked when this layer ran
    checked = {k: v for k, v in inputs.items() if k not in later}; bad = problems(checked, texts, names)
    for b in bad: print('FAIL ' + b)
    print('sweepdata layer: %s (%d files%s)' % ('FAIL' if bad else 'PASS', len(EDITS), ', %d edited again by a later layer' % len(later) if later else ''))
    rc = 1 if bad else 0
    # in the stage of a release this check sees the scripts as they were before the later layers (mislogic, waitfor, scriptnil), whose faults are not cured yet:
    # there the finished scripts are judged, by the check mission_faults of build_release.py (25.12: 37 cured places were reported)
    if 'mislogic' not in {l for r in csv.DictReader(open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8'), delimiter='\t') for l in r['layer'].split('+')}: rc = mission_faults.check([OUT], GAME, plant) or rc
    rc = mission_ends.check([OUT], GAME, plant) or rc
    if rc or not plant: return rc
    a, missed = next(iter(checked)), 0
    cases = {'edit_missing': ({**texts, a: inputs[a]}, names), 'other_edit': ({**texts, a: texts[a] + '\n-- x'}, names), 'no_lua': ({**texts, a: texts[a] + '\nend'}, names), 'not_listed': (texts, names - {a.lower()})}
    for name, (over, lst) in cases.items():
        got = problems(checked, over, lst); print('  plant %-16s %s' % (name, 'caught' if got else 'NOT CAUGHT')); missed += not got
    try: edited(a, texts[a]); print('  plant %-16s NOT CAUGHT' % 'applied_twice'); missed += 1
    except ValueError: print('  plant %-16s caught' % 'applied_twice')
    return 1 if missed else 0


def stage(out, dirs):
    todo = plan(dirs)
    for _, at, _, new, _ in todo: wr(os.path.join(out, at), new)
    print('sweepdata: %d edits in %d files -> %s' % (sum(len(t[4]) for t in todo), len(todo), out))
    bad = lua_faults({t[1]: t[3] for t in todo})
    for b in bad: print('FAIL ' + b)
    return mission_faults.check([out, *dirs[:-1]], dirs[-1], False) or mission_ends.check([out, *dirs[:-1]], dirs[-1], False) or (1 if bad else 0)


if __name__ == '__main__':
    if sys.argv[1:2] == ['stage']: sys.exit(stage(sys.argv[2], sys.argv[3:]))
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
