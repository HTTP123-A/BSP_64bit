"""mode_box_layer.py - layer "modebox" of scale_release_stage (24.12, siege11 Lua error): the box of every skirmish mode follows the units the
world layer moved. STAGED only: no install.
The world layer (test_2212b, B20.4) moved ships and widened the border of the multi scenes, but left "MultiPlayMapSizes" as it was. The game makes a
unit only inside the box of the running mode (tools/checks/mode_boxes.py tells the rule), so carriers, escorts and their spawnpoints were gone in 30
of 35 scenes, and the mission scripts that ask for them stopped with a Lua error (siege11: DeactivateSpawnpoint of a spawnpoint on a carrier).
Edit, per scene and mode, only where the units made differ from the game's scene:
  1. the box keeps its old place and grows on each side until every unit the game's scene makes in that mode stands inside with the game's own
     distance to the edge (at most to the scene's border);
  2. a unit the larger box takes in that the game's scene does not make in that mode gets "Multi<mode> = B false" in its MultiType block.
So every mode makes exactly the game's units, at the places of the world layer. The box is the edge of the playing field, too: the moved ships
are inside the field again.
Run in build_release.py AFTER the last layer that edits a multi scene (forgot, landing, landing2, balance_ijn, carrierfix): as the first step it made
the landing check L3 fail in 16 scenes (that layer compares them with the game's), and a unit moved after it could leave its box again. Or alone:
  python -B mode_box_layer.py stage GAME OVERLAY OUT     only the changed scenes go into OUT (a separate data layer over OVERLAY)
  BSP_STAGE_OUT=<dir> python -B mode_box_layer.py [--check] [--plant]
Checks: B1 mode_boxes.py finds nothing; B2 only box lines and added flag lines differ from the input
(of every scene no later layer edited, files.tsv tells); B3 files.tsv lists the layer; B4 every new box
contains the old one. Plants: old_box, no_flags, moved_unit, not_listed, small_box, other_line."""
import os, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT = os.path.join(STAGE, 'overlay')
BEFORE = os.path.join(STAGE, 'before')
INPUT = os.path.join(STAGE, 'modebox_input')
LAYER = 'modebox'
TSV = 'modebox_changes.tsv'


def repo():
    for r in (os.environ.get('BSP_MODEBOX_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO'), r'C:\BSP\w\siegelua'):
        if r and os.path.isfile(os.path.join(r, 'tools', 'checks', 'mode_boxes.py')): return r
    sys.exit('mode_box_layer: no tools/checks/mode_boxes.py')
sys.path.insert(0, os.path.join(repo(), 'tools', 'checks'))
import mode_boxes as M


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


def grown(old_units, new_units, box, border, mode):
    """the box of a mode for the moved units: old box, each side pushed out to the outermost unit + the game's distance there"""
    want = {M.key(u) for u in M.made(old_units, box, mode)}
    def places(units): return [M.world(u) for u in units if M.key(u) in want and u.multi is not None and u.cls not in M.ALWAYS and M.world(u) is not None]
    a, b = places(old_units), places(new_units)
    if not a or not b: return list(box)
    xs, zs, xn, zn = [p[0] for p in a], [p[1] for p in a], [p[0] for p in b], [p[1] for p in b]
    w = min(box[0], min(xn) - (min(xs) - box[0])); e = max(box[2], max(xn) + (box[2] - max(xs)))
    n = max(box[1], max(zn) + (box[1] - max(zs))); s = min(box[3], min(zn) - (min(zs) - box[3]))
    hx, hz = max(border[0] / 2, abs(box[0]), abs(box[2])), max(border[1] / 2, abs(box[1]), abs(box[3]))
    return [round(max(w, -hx), 4), round(min(n, hz), 4), round(min(e, hx), 4), round(max(s, -hz), 4)]


def number(v): return '%.4f' % v


def fix(old, new):
    """(new text, [(mode, old box, new box, flags added)]) - the scene of the world layer with boxes that hold every mode's units"""
    a, ab, _, _ = M.parse(old); done = []
    for mode in M.MODES:
        b, bb, where, border = M.parse(new)
        if mode not in ab or mode not in bb: continue
        x, y = M.count(M.made(a, ab[mode], mode)), M.count(M.made(b, bb[mode], mode))
        if {k: len(v) for k, v in x.items()} == {k: len(v) for k, v in y.items()}: continue
        lines = new.split('\n'); box = grown(a, b, bb[mode], border, mode); flags = 0
        for corner, px, pz in (('nw', 0, 1), ('se', 2, 3)):
            i = where[mode, corner]; head, _, rest = lines[i].partition(' = V3 '); y0 = rest.split()[1]
            if [box[px], box[pz]] != [bb[mode][px], bb[mode][pz]]: lines[i] = '%s = V3 %s %s %s ;%s' % (head, number(box[px]), y0, number(box[pz]), '\r' if rest.endswith('\r') else '')
        stock = {M.key(u) for u in M.made(a, ab[mode], mode)}; known = {M.key(u) for u in a}
        got = {u for u in M.made(b, box, mode) if M.key(u) not in stock and M.key(u) in known}
        for u in sorted((u for u in got if u.parent not in got and u.multi is not None), key=lambda u: -u.multi):      # a child goes with its parent
            head = lines[u.multi]; ind = head[:len(head) - len(head.lstrip())] + '  '
            lines.insert(u.multi + 1, '%sMulti%s = B false ;%s' % (ind, mode, '\r' if head.endswith('\r') else '')); flags += 1
        new = '\n'.join(lines); done.append((mode, bb[mode], box, flags))
    return new, done


def only_ours(src, out):
    """B2: out = src + box values + inserted flag lines"""
    a, b, i = src.split('\n'), out.split('\n'), 0
    for l in b:
        if i < len(a) and l == a[i]: i += 1; continue
        if i < len(a) and M.BOX.match(l) and M.BOX.match(a[i]) and l.split(' = ')[0] == a[i].split(' = ')[0]: i += 1; continue
        if M.FLAG.match(l) and ' = B false' in l: continue
        return False
    return i == len(a)


def scenes(over):
    odd = M.is_stock(GAME, M.stock_folder(over)[0])
    if odd: sys.exit('mode_box_layer: %s of %s is not the sold game\'s scene (an installed game?); set BSP_GAME to the clean game' % (odd, GAME))
    d = os.path.join(over, M.MULTI)
    return [f for f in sorted(os.listdir(d)) if f.lower().endswith('.scn') and os.path.exists(os.path.join(GAME, M.MULTI, f))] if os.path.isdir(d) else []


def table(rows): return 'scene\tmode\told_nw_x\told_nw_z\told_se_x\told_se_z\tnew_nw_x\tnew_nw_z\tnew_se_x\tnew_se_z\tflags_added\n' + ''.join(
    '%s\t%s\t%s\t%s\t%d\n' % (f, m, '\t'.join(map(number, a)), '\t'.join(map(number, b)), n) for f, m, a, b, n in rows)


def stage(game, over, out):
    global GAME
    GAME = game; rows = []; n = 0
    for f in scenes(over):
        src = rd(os.path.join(over, M.MULTI, f)); text, done = fix(M.as_named(rd(os.path.join(game, M.MULTI, f)), src, f), src)
        if text != src: wr(os.path.join(out, M.MULTI, f), text); n += 1
        rows += [(f, *d) for d in done]
        bad = M.compare(rd(os.path.join(game, M.MULTI, f)), text, f) + ([] if only_ours(src, text) else ['%s B2: more than boxes and flags changed' % f])
        if bad: print('FAIL ' + '\nFAIL '.join(bad)); return 1
    wr(os.path.join(os.path.dirname(os.path.abspath(out)), TSV), table(rows))
    print('modebox: %d scenes, %d changed, %d boxes, %d flags -> %s; every mode makes the game\'s units: PASS' % (len(scenes(over)), n, len(rows), sum(r[4] for r in rows), out)); return 0


def tsv_rows():
    ft = os.path.join(STAGE, 'files.tsv'); return ft, open(ft, encoding='utf-8').read().rstrip('\n').split('\n')


def apply():
    ft, lines = tsv_rows(); rows = {l.split('\t')[0].lower(): l for l in lines[1:]}; changes = []
    if any(LAYER in l.split('\t')[1].split('+') for l in lines[1:]): sys.exit('mode_box_layer: the overlay already has this layer')
    for f in scenes(OUT):
        rel = M.MULTI + '/' + f; src = rd(os.path.join(OUT, rel)); text, done = fix(M.as_named(rd(os.path.join(GAME, rel)), src, f), src)
        if text == src: continue
        wr(os.path.join(INPUT, rel), src); wr(os.path.join(OUT, rel), text); changes += [(f, *d) for d in done]
        c = rows[rel.lower()].split('\t'); rows[rel.lower()] = '%s\t%s+%s\t%s' % (c[0], c[1], LAYER, c[2])
    open(ft, 'w', encoding='utf-8').write('\n'.join([lines[0]] + sorted(rows.values(), key=str.lower)) + '\n')
    wr(os.path.join(STAGE, TSV), table(changes)); print('layer modebox: %d boxes in %d scenes' % (len(changes), len({c[0] for c in changes})))


def load():
    o = {'files': tsv_rows()[1], 'in': {}, 'out': {}, 'game': {}}
    for f in scenes(OUT):
        rel = M.MULTI + '/' + f; o['out'][f] = rd(os.path.join(OUT, rel)); o['game'][f] = rd(os.path.join(GAME, rel)); p = os.path.join(INPUT, rel)
        if os.path.exists(p): o['in'][f] = rd(p)
    return o


def checks(o):
    bad = []; listed = {l.split('\t')[0].lower(): l.split('\t')[1].split('+') for l in o['files'][1:]}
    for f, t in o['out'].items(): bad += ['B1 ' + b for b in M.compare(o['game'][f], t, f)]
    for f, t in o['in'].items():
        by = listed.get((M.MULTI + '/' + f).lower(), [])
        if by[-1:] == [LAYER] and not only_ours(t, o['out'][f]): bad.append('B2 %s: more than boxes and flags changed' % f)
        if LAYER not in by: bad.append('B3 files.tsv: %s not listed' % f)
        a, b = M.parse(t)[1], M.parse(o['out'][f])[1]
        bad += ['B4 %s %s: the new box is smaller' % (f, m) for m in a if b[m][0] > a[m][0] or b[m][2] < a[m][2] or b[m][1] < a[m][1] or b[m][3] > a[m][3]]
    return bad


def run_checks(plant):
    o = load(); bad = checks(o)
    for b in bad: print('FAIL', b)
    if bad: return 1
    print('checks: modebox B1 units of every mode (%d scenes), B2 only boxes / flags, B3 files.tsv, B4 no smaller box: PASS' % len(o['out']))
    if plant:
        s = next(f for f in o['in'] if 'scene11' in f)
        def edit(k, f): o2 = dict(o, **{k: dict(o[k])}); o2[k][s] = f(o[k][s]); return o2
        def no_flags(t): return '\n'.join(l for l in t.split('\n') if not (M.FLAG.match(l) and l not in o['in'][s]))
        g = next((f for f in o['in'] if o['out'][f].count(' = B false') > o['in'][f].count(' = B false')), None)
        plants = {'old_box': edit('out', lambda t: o['in'][s]), 'moved_unit': edit('out', lambda t: t.replace('4502.8648', '30000.0000', 1)),
                  'not_listed': dict(o, files=[l.replace('+' + LAYER, '') for l in o['files']]), 'small_box': edit('out', lambda t: t.replace(' = V3 -15000.0000 0.0000', ' = V3 -9000.0000 0.0000', 1)),
                  'other_line': edit('out', lambda t: t + '\n; changed by mistake')}
        if g: s2 = g; o3 = dict(o, out=dict(o['out'])); a = o['in'][s2].split('\n'); o3['out'][s2] = _strip_new_flags(o['in'][s2], o['out'][s2]); plants['no_flags'] = o3
        missed = [n for n, p in plants.items() if not checks(p)]
        for n in plants: print('  plant %-12s %s' % (n, 'NOT CAUGHT' if n in missed else 'caught'))
        if missed: return 1
    return 0


def _strip_new_flags(src, out):
    a, r, i = src.split('\n'), [], 0
    for l in out.split('\n'):
        if i < len(a) and (l == a[i] or M.BOX.match(l)): i += 1; r.append(l)
    return '\n'.join(r)


if __name__ == '__main__':
    if len(sys.argv) == 5 and sys.argv[1] == 'stage': sys.exit(stage(*sys.argv[2:]))
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
