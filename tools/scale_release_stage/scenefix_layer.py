r"""scenefix_layer.py - layer "scenefix" of scale_release_stage (24.12): the real faults tools/checks/scene_validate.py found. STAGED only: no install.
The check failed 118 scenes; most were rules that were too strict (its docstring says which). Left were two kinds of fault in 8 missions:
  1. SHIPS that stand on a quay: moved beside it, into water; only x and z of the frame change. Pearl Harbor: BSM01 Raleigh; IJN29 PHShip12; IJN30 PHShip3
     and 4 (the scene moved the harbour by z +8430 and these ships by +8500; now they lie at the berths the other Pearl scenes use). Port Moresby
     (JM05): two PT boats.
  2. NAMES two units share: FindEntity gives the first one only, so the script loses the other.
     JM16  the second Fletcher-class 01 / 02 are the Porter-class 01 / 02 the script asks for and the scene lacks. Without them the blockade list is two short:
           the film of the blockade gets no ship (Blocade[27] = nil), the battleship Iowa shows the name USS Clark, two destroyers are no target.
           The script also asks for "Niiziki": the scene's Niizuki stays behind the western fleet and does not count as one of its ships.
     IJN14 the second Heavy AA, CB 15 is the CB 16 of the script; the second US 02 becomes US 04 (the script asks for US 02 twice); the second Heavy AA 04
           becomes 06, the number the script leaves out.
     IJN27, JM15  the second Heavy AA, US 02 becomes US 04 and joins the guns of the objective: it went on firing when "all" guns were destroyed.
Run after the last layer that writes one of these files (missionkit; before or after classes, sweepdata, scn_enum: other lines) and before loctext / loc, or alone:
  python -B scenefix_layer.py stage OUT OVERLAY .. GAME     only the changed files go into OUT (a data layer over the overlays; the first folder wins)
  BSP_STAGE_OUT=<dir> python -B scenefix_layer.py [--check] [--plant]
Checks: X1 every file is its input with exactly the edits; X2 scene_validate.py finds no FAIL in the scenes, and no name an edited line asks for is missing; X3 no other ship within 50 m of a moved one;
X4 files.tsv lists the files."""
import csv, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'scenefix_input'))
LAYER, TSV = 'scenefix', 'scenefix_changes.tsv'


def repo():
    for r in (os.environ.get('BSP_SCENEFIX_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO')):
        if r and os.path.isfile(os.path.join(r, 'tools', 'checks', 'scene_validate.py')): return r
    sys.exit('scenefix_layer: no tools/checks/scene_validate.py')
sys.path.insert(0, os.path.join(repo(), 'tools', 'checks'))
import scene_validate as V

S, M = 'universe/scenes/missions/', 'scripts/missions/'
# scene: [(name, x and z of the unit as the file has them, new name or None, new x and z or None)]
SCENES = {
    S + 'bsm/bsm_01_stationed_at_pearl.scn': [('Raleigh', '1500.0000', '-3350.0000', None, ('1524.0000', '-3354.0000'))],
    S + 'ijn/ijn_29_hawaii.scn': [('PHShip12', '1425.3794', '2770.0000', None, ('1457.3794', '2786.0000'))],
    S + 'ijn/ijn_30_finale.scn': [('PHShip4', '452.3751', '4862.0000', None, ('442.4000', '4792.0000')), ('PHShip3', '677.9095', '4869.0000', None, ('667.9000', '4799.0000'))],
    S + 'cotp-ijn/prcpijn/ijn_05_invasion_of_port_moresby.scn': [("PT Boat 80' Elco 01", '1149.4377', '7122.9048', None, ('1121.4377', '7154.9048')),
                                                                 ("PT Boat 80' Elco 02", '1132.0304', '7088.6465', None, ('1104.0304', '7088.6465'))],
    S + 'cotp-ijn/prcpijn/ijn_14_invasion_of_havaii.scn': [('Fletcher-class 01', '1250.0000', '4900.00', 'Porter-class 01', None), ('Fletcher-class 02', '-1250.0000', '4900.000', 'Porter-class 02', None)],
    S + 'cotp-ijn/prcpijn/prcpijn_13.scn': [('Heavy AA, US 02', None, None, 'Heavy AA, US 04', None)],
    S + 'cotp-ijn/prelude.scn': [('Heavy AA, US 02', None, None, 'Heavy AA, US 04', None)],
    S + 'ijn/real_prelude.scn': [('Heavy AA, CB 15', None, None, 'Heavy AA, CB 16', None), ('Heavy AA, US 02', None, None, 'Heavy AA, US 04', None), ('Heavy AA 04', None, None, 'Heavy AA 06', None)],
}
GUN = 'table.insert(Mission.%s, FindEntity("%s"))'
JOIN = 'JoinFormation(Mission.WesternFleet[%d], Mission.WesternFleet[1])'
# script: [(line as it is, new lines)]; the line must be there once - or, with a number, that many times: then the last one is changed
SCRIPTS = {
    M + 'cotp-ijn/prcpijn/prcpjm13.lua': [(GUN % ('AlphaGuns', 'Heavy AA, US 03'), 1, [GUN % ('AlphaGuns', 'Heavy AA, US 03'), GUN % ('AlphaGuns', 'Heavy AA, US 04')])],
    M + 'cotp-ijn/prcpijn/jm14.lua': [(GUN % ('WesternFleet', 'Niiziki'), 1, [GUN % ('WesternFleet', 'Niizuki')]), (JOIN % 10, 1, [JOIN % 10, JOIN % 11])],
    M + 'cotp-ijn/prelude.lua': [(GUN % ('AlphaGuns', 'Heavy AA, US 03'), 1, [GUN % ('AlphaGuns', 'Heavy AA, US 03'), GUN % ('AlphaGuns', 'Heavy AA, US 04')])],
    M + 'ijn/real_prelude.lua': [(GUN % ('LandInstall', 'Heavy AA 05'), 1, [GUN % ('LandInstall', 'Heavy AA 05'), GUN % ('LandInstall', 'Heavy AA 06')]),
                                 (GUN % ('FinalGuns', 'Heavy AA, US 02'), 2, [GUN % ('FinalGuns', 'Heavy AA, US 04')])],
}
FILES = [*SCENES, *SCRIPTS]
OURS = {n for edits in SCRIPTS.values() for _, _, lines in edits for l in lines for n in re.findall(r'FindEntity\("([^"]+)"\)', l)} | {e[3] for edits in SCENES.values() for e in edits if e[3]}
FRAME = r'(entity "%s" \(\w+\) \{\r?\n\s*localframe (?:\S+ ){12})(\S+) (\S+) (\S+)( \S+ ;)'


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


def edited(rel, t):
    """(new text, [(line, old, new)]); a file that is not as expected stops the layer"""
    done = []
    def put(a, b, new):
        nonlocal t
        done.append((t.count('\n', 0, a) + 1, t[a:b], new)); t = t[:a] + new + t[b:]
    for name, x, z, to, place in SCENES.get(rel, ()):
        hits = list(re.finditer(FRAME % re.escape(name), t))
        if x is None: hits = hits[1:] if len(hits) == 2 else []                                   # the second of two units of one name
        else: hits = [m for m in hits if (m[2], m[4]) == (x, z)]
        if len(hits) != 1: raise ValueError('scenefix_layer: %s: %r is not as expected (an earlier layer changed it: look at the file, then correct SCENES)' % (rel, name))
        m = hits[0]; new = m[0].replace('entity "%s"' % name, 'entity "%s"' % (to or name), 1)
        if to and re.search('entity "%s"' % re.escape(to), t): raise ValueError('scenefix_layer: %s has a unit %r already' % (rel, to))
        if place: new = new[:new.rindex(' '.join(m.group(2, 3, 4)))] + ' '.join((place[0], m[3], place[1])) + m[5]
        put(m.start(), m.end(), new)
    for old, count, lines in SCRIPTS.get(rel, ()):
        hits = list(re.finditer(r'(?m)^([ \t]*)%s[ \t]*(\r?\n)' % re.escape(old), t))
        if any(l != old and l in t for l in lines): raise ValueError('scenefix_layer: %s has %r already' % (rel, lines[-1]))
        if len(hits) != count: raise ValueError('scenefix_layer: %s has %d of %r, wanted %d (an earlier layer changed it: look at the file, then correct SCRIPTS)' % (rel, len(hits), old, count))
        m = hits[-1]; put(m.start(), m.end(), ''.join(m[1] + l + m[2] for l in lines))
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
def layers_after(rel): return any(r['file'].lower() == rel and LAYER in r['layer'].split('+') and r['layer'].split('+')[-1] != LAYER for r in rows())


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
    if listed(): sys.exit('scenefix_layer: the overlay already has this layer')
    todo = plan((OUT, GAME)); one = lambda s: re.sub(r'\s+', ' ', s).strip()
    for base, at, src, new, _ in todo:
        wr(os.path.join(INPUT, at), src); wr(os.path.join(OUT, at), new)
        if base == GAME: wr(os.path.join(BEFORE, at), src)
        note(at)
    wr(os.path.join(STAGE, TSV), '\n'.join(['file\tline\told\tnew'] + ['%s\t%d\t%s\t%s' % (t[1], l, one(o), one(n)) for t in todo for l, o, n in t[4]]) + '\n')
    print('layer scenefix: %d edits in %d files' % (sum(len(t[4]) for t in todo), len(todo)))


def faults(dirs, over=None):
    """X2, X3 on the data of these folders; over = {file: text} put over them (the plants: only these scenes are read again)"""
    if faults.dirs != dirs: V.load(dirs[-1], dirs[:-1]); faults.dirs = dirs
    data, out = V.DATA[0], []; keep = dict(data.over); data.over.update(over or {})
    try:
        for rel, edits in SCENES.items():
            if over is not None and not (rel in over or any(k in SCRIPTS for k in over)): continue
            t = data.text(rel); out += ['X2 %s:%d %s %s' % h[1:] for h in V.audit(rel, t, *V.DATA[:-1]) if h[0] == 'FAIL' or h[3] == 'lookup' and any('"%s"' % n in h[4] for n in OURS)]
            ships = [e for e in V.mk.parse_scene(rel, t)['ents'] if e.kind in V.mk.SHIPKINDS and e.world is not None and not V.unit_flag(e, 'Hidden')]
            for name in [e[0] for e in edits if e[4]]:
                a = next((e for e in ships if e.name == name), None)
                if a is None: out.append('X3 %s: no ship %s' % (rel, name)); continue
                for b in ships:
                    far = ((a.world[3][0] - b.world[3][0]) ** 2 + (a.world[3][2] - b.world[3][2]) ** 2) ** .5
                    if b is not a and far < 50: out.append('X3 %s: %s is %.0f m from %s' % (rel, name, far, b.name))
    finally: data.over.clear(); data.over.update(keep)
    return out
faults.dirs = None


def problems(inputs, texts, names, dirs, over=None):
    out = ['X1 %s is not its input with the edits' % rel for rel, src in inputs.items() if texts[rel] != edited(rel, src)[0]]
    return out + faults(dirs, over) + ['X4 %s is not in files.tsv as %s' % (rel, LAYER) for rel in FILES if rel not in names]


def run_checks(plant):
    names, dirs = listed(), [OUT, GAME]; inputs = {rel: rd(os.path.join(INPUT, find(rel, (INPUT,))[1])) for rel in FILES}; texts = {rel: rd(os.path.join(OUT, find(rel, (OUT,))[1])) for rel in FILES}
    later = [rel for rel in FILES if texts[rel] != edited(rel, inputs[rel])[0] and layers_after(rel)]                    # a later step (loc) edited the script: X1 was checked when this layer ran
    checked = {k: v for k, v in inputs.items() if k not in later}; bad = problems(checked, texts, names, dirs)
    for b in bad: print('FAIL ' + b)
    print('scenefix layer: %s (%d files%s)' % ('FAIL' if bad else 'PASS', len(FILES), ', %d edited again by a later layer' % len(later) if later else ''))
    if bad or not plant: return 1 if bad else 0
    missed, jm16 = 0, S + 'cotp-ijn/prcpijn/ijn_14_invasion_of_havaii.scn'
    cases = {'back: ' + rel.split('/')[-1]: ({**texts, rel: inputs[rel]}, names) for rel in SCENES if rel in checked}      # each scene as it was: X1 and X2 must both speak
    cases.update({'other_edit': ({**texts, jm16: texts[jm16] + '\n'}, names), 'not_listed': (texts, names - {jm16})})
    pt = S + 'cotp-ijn/prcpijn/ijn_05_invasion_of_port_moresby.scn'
    cases['two ships in one place'] = ({**texts, pt: texts[pt].replace('1121.4377 -0.5553 7154.9048', '1104.0304 -0.5553 7088.6465')}, names)
    cases['back: jm14.lua'] = ({**texts, M + 'cotp-ijn/prcpijn/jm14.lua': texts[M + 'cotp-ijn/prcpijn/jm14.lua'].replace('"Niizuki"', '"Heavy AA, US 04"', 1)}, names)      # a name of ours that is not in this scene
    for name, (over, lst) in cases.items():
        changed = {k: v for k, v in over.items() if v != texts[k]}; got = problems(checked, over, lst, dirs, changed); want = 'X2' if name.startswith('back') else 'X3' if name.startswith('two') else ''
        ok = any(g.startswith(want) for g in got); print('  plant %-45s %s' % (name, 'caught' if ok else 'NOT CAUGHT')); missed += not ok
    for rel in FILES:
        try: edited(rel, texts[rel]); print('  plant applied twice: %s NOT CAUGHT' % rel); missed += 1
        except ValueError: pass
    return 1 if missed else 0


def stage(out, dirs):
    todo = plan(dirs)
    for _, at, _, new, _ in todo: wr(os.path.join(out, at), new)
    print('scenefix: %d edits in %d files -> %s' % (sum(len(t[4]) for t in todo), len(todo), out)); bad = faults([out, *dirs])
    for b in bad: print('FAIL ' + b)
    print('scenefix: X2 X3 ' + ('FAIL' if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__':
    if sys.argv[1:2] == ['stage']: sys.exit(stage(sys.argv[2], sys.argv[3:]))
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
