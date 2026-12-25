"""altitude_layer.py - data stage: heights in the scripts on the scale of the altitude gauge (shown = 1000 / [scale_fire] shown_metres_per_km x machine metres).
Section "planes": LOMP08 (Operation Vengeance) shows the player his height with a limit beside it. The number is the machine's; the gauge and the limit's text
(data/loc, L.d9a100fe834ac86c: 100 m) show twice as much. Only the shown number changes: the test "pos.y > 50" is the machine's 50 m and stays.
Ceilings, cruise and attack heights are no data of the scripts: src/x64/clean/own/planes/ceilings.tsv. planeglobals.lua stays as it is.
Run before loctext / loc (they read the texts of the line, which stay the same), at any place behind the last layer that writes the script (sweepdata), or alone:
  python -B altitude_layer.py stage OUT [OVERLAY ..] GAME     only the changed files go into OUT (the first folder that has a file wins)
  BSP_STAGE_OUT=<dir> python -B altitude_layer.py [--check] [--plant]
Checks: A1 every file is its input with exactly the edits; A2 files.tsv lists it; the plants: file as it was, other factor, other edit, not listed, applied twice."""
import csv, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.environ.get('BSP_REPO') or os.path.dirname(os.path.dirname(HERE))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'altitude_input'))
LAYER = 'altitude'
# script: [(text as it is, text with %s for the factor)]; each stands there exactly once
PLANES = {'scripts/missions/usn/lomp/08_lightning_strike.lua': [('string.format("%.1f",pos.y).."m")', 'string.format("%%.1f",pos.y*%s).."m")')]}
SECTIONS = {'planes': PLANES}
FILES = [rel for s in SECTIONS.values() for rel in s]


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


def factor():
    """the same setting as the distances: [scale_fire] shown_metres_per_km of the ini that is shipped"""
    section = ''
    for l in open(os.path.join(REPO, 'config', 'game', 'bsp_ultra.ini'), encoding='utf-8', errors='replace'):
        m = re.match(r'\s*\[(\w+)\]', l); section = m[1] if m else section
        m = re.match(r'\s*shown_metres_per_km\s*=\s*([\d.]+)', l)
        if m and section == 'scale_fire': return 1000.0 / float(m[1])
    raise ValueError('altitude_layer: no [scale_fire] shown_metres_per_km')


def edits(rel): return [(a, b % ('%g' % factor())) for s in SECTIONS.values() for a, b in s.get(rel, ())]
def done(rel, t): return all(t.count(new) == 1 and old not in t for old, new in edits(rel))
def edited(rel, t):
    """(new text, [(line, old, new)]); a file that is not as expected stops the layer"""
    out = []
    for old, new in edits(rel):
        if t.count(old) != 1: raise ValueError('altitude_layer: %s has %d of %r, wanted 1 (an earlier layer changed it: look at the file, then correct the list)' % (rel, t.count(old), old))
        out.append((t.count('\n', 0, t.index(old)) + 1, old, new)); t = t.replace(old, new)
    return t, out


def find(rel, dirs):
    """(folder, the file's own spelling); the letters' case does not matter"""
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
def later(rel): return any(r['file'].lower() == rel and LAYER in r['layer'].split('+')[:-1] for r in rows())
def note(at):
    """files.tsv: the layer's name behind the file's other layers, or a new line"""
    p = os.path.join(STAGE, 'files.tsv'); lines = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
    for i, l in enumerate(lines):
        c = l.split('\t')
        if i and c[0].lower() == at.lower(): c[1] += '+' + LAYER; lines[i] = '\t'.join(c); break
    else: lines.append('\t'.join((at, LAYER, 'True')))
    open(p, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')


def plan(dirs):
    """every edit is tried before anything is written"""
    todo = []
    for rel in FILES:
        base, at = find(rel, dirs); src = rd(os.path.join(base, at)); todo.append((base, at, src, *edited(rel, src)))
    return todo


def apply():
    if listed(): sys.exit('altitude_layer: the overlay already has this layer')
    todo = plan((OUT, GAME))
    for base, at, src, new, _ in todo:
        wr(os.path.join(INPUT, at), src); wr(os.path.join(OUT, at), new)
        if base == GAME: wr(os.path.join(BEFORE, at), src)
        note(at)
    print('layer altitude: %d edits in %d files' % (sum(len(t[4]) for t in todo), len(todo)))


def problems(inputs, texts, names):
    return ['A1 %s is not its input with the edits' % rel for rel, src in inputs.items() if texts[rel] != edited(rel, src)[0]] + ['A2 %s is not in files.tsv as %s' % (rel, LAYER) for rel in FILES if rel not in names]


def run_checks(plant):
    names = listed(); get = lambda d: {rel: rd(os.path.join(d, find(rel, (d,))[1])) for rel in FILES}; inputs, texts = get(INPUT), get(OUT)
    again = [rel for rel in FILES if later(rel) and done(rel, texts[rel])]                     # a later step (loctext) edited the script too: our line still has to be there
    bad = problems({k: v for k, v in inputs.items() if k not in again}, texts, names)
    for b in bad: print('FAIL ' + b)
    print('altitude layer: %s (%d files%s)' % ('FAIL' if bad else 'PASS', len(FILES), ', %d edited again by a later layer' % len(again) if again else ''))
    if bad or not plant: return 1 if bad else 0
    missed = 0
    for rel in FILES:
        fresh = edited(rel, inputs[rel])[0]; new = edits(rel)[0][1]
        for name, t, lst in (('as it was', inputs[rel], names), ('other factor', fresh.replace(new, new.replace('*%g' % factor(), '*3')), names), ('other edit', fresh + '\n', names), ('not listed', fresh, names - {rel})):
            ok = bool(problems(inputs, {**texts, rel: t}, lst)); print('  plant %-13s %s' % (name, 'caught' if ok else 'NOT CAUGHT')); missed += not ok
        try: edited(rel, fresh); print('  plant applied twice NOT CAUGHT'); missed += 1
        except ValueError: print('  plant applied twice caught')
    return 1 if missed else 0


def stage(out, dirs):
    todo = plan(dirs)
    for _, at, _, new, _ in todo: wr(os.path.join(out, at), new)
    print('altitude: %d edits in %d files -> %s' % (sum(len(t[4]) for t in todo), len(todo), out)); return 0


if __name__ == '__main__':
    if sys.argv[1:2] == ['stage']: sys.exit(stage(sys.argv[2], sys.argv[3:]))
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
