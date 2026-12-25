"""scn_enum_layer.py - layer "scn_enum" of scale_release_stage (24.12, sweep group G1): every enum word a scene uses is in its table. STAGED only: no install.
CHG06 and JM08 stop while they load: the balance_ijn layer gives their airfields 45 and 27 Bettys, and enum PlaneCount of universe/library/ship.props
ends 1..20, 30, 40. The game looks the word "45" up, finds nothing and reads address 8 (tools/checks/scn_enum_check.py tells the rule).
Edits:
  1. ship.props, enum PlaneCount: every whole number 21..60 that is missing gets its word, so a stock may be any number (the numbers of the scenes stay);
  2. convoy_chase.scn (USNCH): the FireStance of the four Kano ships names an enum "Kano" that does not exist. The game survives it only because the
     ship template declares the property already; now it says FireStances like every other ship.
Run after the last layer that writes a scene (build_release.py STEPS: after missionkit), or alone:
  python -B scn_enum_layer.py stage OUT OVERLAY .. GAME   only the changed files go into OUT (a separate data layer over the overlays; the first wins)
  BSP_STAGE_OUT=<dir> python -B scn_enum_layer.py [--check] [--plant]
Checks: N1 scn_enum_check.py finds nothing on the stage; N2 the files differ from the input only by the added words / the four lines; N3 files.tsv lists
them. Plants: no_words (the input's ship.props back), wrong_number ("45" = 54), kano_back, other_line (a line of the scene lost), not_listed."""
import csv, os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT, BEFORE, INPUT = (os.path.join(STAGE, d) for d in ('overlay', 'before', 'scn_enum_input'))
LAYER = 'scn_enum'
TSV = 'scn_enum_changes.tsv'
PROPS = 'universe/library/ship.props'
CONVOY = 'universe/scenes/missions/cotp-usn/convoy_chase.scn'
MOST = 60


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


def more_counts(t):
    """ship.props with the words 21..MOST of PlaneCount that it lacks, before the closing brace of the enum"""
    m = re.search(r'\benum\s+PlaneCount\s*\{(.*?)\}', t, re.S)
    if not m: raise ValueError('ship.props: no enum PlaneCount')
    nl = '\r\n' if '\r\n' in m[0] else '\n'
    have = set(re.findall(r'^\s*"(\d+)"\s*=', m[1], re.M))
    add = ''.join('\t"%d" = %d%s' % (n, n, nl) for n in range(21, MOST + 1) if str(n) not in have)
    return t[:m.end() - 1] + add + t[m.end() - 1:]


def edits(text_of):
    """{relative name: new text} for the files that change; text_of(name in lower case) = the text the game would read now"""
    a, b = text_of(PROPS), text_of(CONVOY)
    out = {PROPS: more_counts(a), CONVOY: re.sub(r'(\bFireStance = E )Kano( :)', r'\1FireStances\2', b)}
    return {k: v for k, v in out.items() if v != {PROPS: a, CONVOY: b}[k]}


def find(rel, dirs):
    """the first folder's file of that name; the letters' case does not matter"""
    for base in dirs:
        cur = base
        for part in rel.split('/'):
            hit = [x for x in os.listdir(cur) if x.lower() == part.lower()] if os.path.isdir(cur) else []
            if not hit: break
            cur = os.path.join(cur, hit[0])
        else: return cur
    raise FileNotFoundError(rel)


def checker():
    for r in (os.environ.get('BSP_SCNENUM_REPO'), os.path.dirname(os.path.dirname(HERE)), os.environ.get('BSP_REPO'), r'C:\BSP\w\scnenum'):
        if r and os.path.isfile(os.path.join(r, 'tools', 'checks', 'scn_enum_check.py')):
            sys.path.insert(0, os.path.join(r, 'tools', 'checks')); import scn_enum_check; return scn_enum_check
    sys.exit('scn_enum_layer: no tools/checks/scn_enum_check.py')


def only_ours(rel, a, b):
    """N2: b is a with nothing but our edit"""
    if rel == CONVOY: return re.sub(r'(\bFireStance = E )FireStances( :)', r'\1Kano\2', b) == re.sub(r'(\bFireStance = E )FireStances( :)', r'\1Kano\2', a)
    new = [l for l in b.split('\n') if re.fullmatch(r'\t"(\d+)" = \1\r?', l) and 20 < int(re.search(r'\d+', l)[0]) <= MOST]
    left = b.split('\n')
    for l in new:
        if l not in a.split('\n'): left.remove(l)
    return left == a.split('\n')


# ---- as a step of build_release.py
def rows_of(): return list(csv.DictReader(open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8'), delimiter='\t'))


def apply():
    for rel, new in edits(lambda r: rd(find(r, (OUT, GAME)))).items():
        try: at = os.path.relpath(find(rel, (OUT,)), OUT).replace('\\', '/')
        except FileNotFoundError: at = None
        src = find(rel, (OUT, GAME)); wr(os.path.join(INPUT, rel), rd(src))
        if at is None:
            at = os.path.relpath(src, GAME).replace('\\', '/'); wr(os.path.join(BEFORE, at), rd(src))
        wr(os.path.join(OUT, at), new)
        p = os.path.join(STAGE, 'files.tsv'); lines = open(p, encoding='utf-8', newline='').read().split('\n')
        for i, l in enumerate(lines):
            c = l.rstrip('\r').split('\t')
            if c[0].lower() == rel:
                if LAYER not in c[1].split('+'): c[1] += '+' + LAYER; lines[i] = '\t'.join(c) + ('\r' if l.endswith('\r') else '')
                break
        else: lines.insert(len(lines) - 1 if lines[-1] == '' else len(lines), '\t'.join((at, LAYER, 'True')))
        open(p, 'w', encoding='utf-8', newline='').write('\n'.join(lines))
        wr(os.path.join(STAGE, TSV), (rd(os.path.join(STAGE, TSV)) if os.path.isfile(os.path.join(STAGE, TSV)) else 'file\tchange\n')
           + '%s\t%s\n' % (at, 'PlaneCount words up to %d' % MOST if rel == PROPS else 'FireStance = E Kano -> FireStances'))
        print('layer scn_enum: %s' % at)


def problems(text_of, listed, inputs):
    C, out = checker(), []
    data = C.Data([OUT, GAME]); data.over.update({r: text_of(r) for r in (PROPS, CONVOY)})
    out += ['N1 ' + t for s, t in C.check(data)[0] if s == 'FAIL']
    for rel in (PROPS, CONVOY):
        if rel in inputs and not only_ours(rel, inputs[rel], text_of(rel)): out.append('N2 %s: more than our edit' % rel)
        if rel in inputs and rel not in listed: out.append('N3 %s is not in files.tsv as %s' % (rel, LAYER))
    if re.findall(r'^\s*"(\d+)" = (?!\1\b)\d+', text_of(PROPS), re.M): out.append('N2 ship.props: a word with another number')
    return out


def run_checks(plant):
    inputs = {r: rd(os.path.join(INPUT, r)) for r in (PROPS, CONVOY) if os.path.isfile(os.path.join(INPUT, r))}
    listed = {r['file'].lower() for r in rows_of() if LAYER in (list(r.values())[1] or '').split('+')}
    now = {r: rd(find(r, (OUT, GAME))) for r in (PROPS, CONVOY)}
    bad = problems(now.get, listed, inputs)
    for l in bad: print('FAIL ' + l)
    rc = 1 if bad else 0
    print('scn_enum layer: %s (%d files)' % ('FAIL' if bad else 'PASS', len(inputs)))
    if plant and not rc:
        cases = {'no_words': ({PROPS: inputs.get(PROPS, '')}, listed), 'wrong_number': ({PROPS: now[PROPS].replace('"45" = 45', '"45" = 54')}, listed),
                 'kano_back': ({CONVOY: now[CONVOY].replace('E FireStances', 'E Kano', 1)}, listed),
                 'other_line': ({CONVOY: now[CONVOY].replace('entity "Kano1"', 'entity "Kano2"', 1)}, listed), 'not_listed': ({}, set())}
        for name, (over, lst) in cases.items():
            got = problems({**now, **over}.get, lst, inputs); print('plant scn_enum %s: %s' % (name, 'caught' if got else 'MISSED')); rc |= not got
    return rc


if __name__ == '__main__':
    if sys.argv[1:2] == ['stage']:
        dst, dirs = sys.argv[2], sys.argv[3:]
        for rel, new in edits(lambda r: rd(find(r, dirs))).items():
            src = find(rel, dirs); at = next(os.path.relpath(src, d) for d in dirs if os.path.abspath(src).lower().startswith(os.path.abspath(d).lower() + os.sep))
            wr(os.path.join(dst, at), new); print('written %s' % at.replace('\\', '/'))
        sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
