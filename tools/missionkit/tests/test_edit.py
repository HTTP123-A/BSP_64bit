"""test_edit.py - the way there and back: the page is made, a real browser (tests/browser.py) changes things with mouse and keys and saves, `mk.py edit apply` puts the file into
the mission's layer, the page is made again: it shows every change and nothing else changed. Then the same back again: the mission is as before, byte for byte.
  python -B tests/test_edit.py [--from STAGE] [--keep DIR] [--only stock,path,kit,refuse,layer]
  stock   USN01: a unit drawn elsewhere, turned, hidden; a number of the script; texts in Vietnamese and Thai; the map's width; Undo
  path    WW2SAVO: a point of a path, a place; a second round of edits over the first
  kit     WW2RPLT, in a copy of the tool: a unit, a path point, a number of the JSON, one of its script, a text in English; `compile` takes it
  refuse  faulty files and a mission that changed since: each is refused and leaves nothing behind
  layer   tools/scale_release_stage/kitedit_layer.py on a stage of its own: apply, checks, plants, revert
Without a browser the page's part is done by hand-made files, and the test says so."""
import argparse, copy, json, os, shutil, subprocess, sys, tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent; KIT = HERE.parent; TOOLS = KIT.parent
sys.path[:0] = [str(KIT), str(HERE)]
if '--from' in sys.argv: i = sys.argv.index('--from'); os.environ['MK_STAGE'] = os.path.abspath(sys.argv[i + 1]); del sys.argv[i:i + 2]
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')
import browser
FAULTS = []


def check(ok, what):
    print('  %s %s' % ('ok  ' if ok else 'FAIL', what), flush=True)
    if not ok: FAULTS.append(what)
    return ok


def differ(a, b, at=''):
    """the places where two tables differ"""
    if isinstance(a, dict) and isinstance(b, dict): return [x for k in {**a, **b} for x in differ(a.get(k), b.get(k), at + '/' + str(k))]
    if isinstance(a, list) and isinstance(b, list) and len(a) == len(b): return [x for i, (p, q) in enumerate(zip(a, b)) for x in differ(p, q, '%s/%d' % (at, i))]
    return [] if a == b else [at]


def table(name):
    import mk_scene
    s = mk_scene.load(name); d = mk_scene.model(s, pictures=False, findings=[]); return json.loads(json.dumps(d))


def page(name, folder, edit=True):
    import mk_map, mk_scene
    s = mk_scene.load(name); d = mk_scene.model(s, findings=[]); d['edit'] = edit; p = Path(folder) / 'page.html'; p.write_text(mk_map.page(d), encoding='utf-8', newline='\n'); return p


class Hand:
    """what a person does on the page"""
    def __init__(h, b): h.b = b
    def at(h, x, z): return h.b.js('(r => [r.x + X(%s), r.y + Y(%s)])(cv.getBoundingClientRect())' % (x, z))
    def go(h, x, z, k=.05): h.b.js('V.x = %s; V.z = %s; V.k = %s; draw(); 1' % (x, z, k))
    def tab(h, t): h.b.click('#tabs button[data-t="%s"]' % t)
    def unit(h, name): return h.b.js('(u => u && {x: u.x, z: u.z, h: u.h, hid: u.hid, i: u.i})(D.units.find(u => u.n === %s))' % json.dumps(name))
    def drag(h, x, z, dx, dz):
        h.go(x + dx / 2, z + dz / 2); a, c = h.at(x, z), h.at(x + dx, z + dz); h.b.drag(a, c)
    def pick(h, name): u = h.unit(name); h.tab('units'); h.b.type('#q', name) if False else None; h.b.click('tr[data-u="%d"]' % u['i'])
    def save(h): return h.b.download(lambda: h.b.click('#save'))


def set_number(h, i, v): h.tab('nums'); h.b.type('input[data-num="%d"]' % i, v)
def set_text(h, i, lang, v): h.tab('texts'); h.b.type('textarea[data-x="%d"][data-l="%s"]' % (i, lang), v)


def expect(before, after, allowed, what):
    odd = [x for x in differ(before, after) if not any(x.startswith(a) for a in allowed) and not (x.startswith('/numbers/') and x.endswith('/what'))]
    check(not odd, '%s: nothing else changed%s' % (what, ': ' + ', '.join(odd[:6]) if odd else ''))


FREE = ['/src/', '/edits', '/counts', '/unread', '/steps', '/objectives', '/ends', '/asks']                 # texts made from the numbers follow them


def stock(b, d):
    import mk_edit, mk_scene
    name = 'USN01'; before = table(name); raw = mk_scene.load(name); u = next(x for x in before['units'] if x['n'] == 'Katori')
    num = next(i for i, n in enumerate(before['numbers']) if n['unit'] == 's' and n['text'].isdigit()); n = before['numbers'][num]
    txt = next(i for i, t in enumerate(before['texts']) if t['vi'] and t['th'] and len(t['vi']) > 12)
    h = Hand(b); b.open(page(name, d)); check(not b.faults(), 'stock: the page opens without an error and asks no other place: %s' % b.faults())
    h.drag(u['x'], u['z'], 1500, -900); now = h.unit('Katori')
    check(abs(now['x'] - u['x'] - 1500) <= 25 and abs(now['z'] - u['z'] + 900) <= 25, 'stock: Katori drawn 1500 m east, 900 m south (%d, %d)' % (now['x'] - u['x'], now['z'] - u['z']))
    h.pick('Katori'); b.type('input[data-f="hdg"]', '123'); b.click('input[data-f="hidden"]'); set_number(h, num, str(int(n['text']) + 7))
    set_text(h, txt, 'vi', 'Chữ thử: giữ lấy đoàn tàu, "Đô đốc"!'); set_text(h, txt, 'th', 'ทดสอบเรือรบ'); h.tab('nums'); b.type('input[data-map="border_x"]', '61000')
    count = b.js('edits.size'); h.tab('units'); h.drag(now['x'], now['z'], 700, 700); b.click('#undo'); again = h.unit('Katori')
    check((again['x'], again['z']) == (now['x'], now['z']) and b.js('edits.size') == count, 'stock: Undo takes the last draw back'); check(count == 5, 'stock: 5 things changed, the page says %s' % count)
    f = h.save(); js = json.load(open(f, encoding='utf-8')); check(len(js['edits']) == 5 and js['id'] == raw.id, 'stock: the saved file holds them')
    check(mk_edit.apply(f, dry=True, out=lambda *_: 0) == 0 and not mk_edit.stored(raw.id), 'stock: --dry writes nothing'); mk_edit.apply(f, out=lambda *_: 0)
    after = table(name); v = next(x for x in after['units'] if x['n'] == 'Katori'); i = before['units'].index(u)
    check((v['x'], v['z'], v['h'], v['hid']) == (now['x'], now['z'], 123, True), 'stock: read again: place, heading, hidden'); check(after['numbers'][num]['text'] == str(int(n['text']) + 7), 'stock: read again: the number')
    check(after['texts'][txt]['vi'].startswith('Chữ thử') and after['texts'][txt]['th'] == 'ทดสอบเรือรบ', 'stock: read again: the texts'); check(after['map']['bx'] == 30500, 'stock: read again: the width of the map')
    expect(before, after, FREE + ['/units/%d/' % i, '/numbers/%d/' % num, '/texts/%d/' % txt, '/map/bx'], 'stock')
    b.open(page(name, d)); seen = h.unit('Katori'); check((seen['x'], seen['z'], seen['h'], seen['hid']) == (now['x'], now['z'], 123, True), 'stock: the new page shows it')
    git = mk_edit.store(raw.id).read_text(encoding='utf-8'); check(before['texts'][txt]['vi'] not in git and before['texts'][txt]['en'] not in git, 'stock: no text of the game in the stored file')
    s = mk_scene.load(name); a, c = raw.scn_text.split('\n'), s.scn_text.split('\n'); lines = sum(x != y for x, y in zip(a, c)) + abs(len(a) - len(c)); check(lines <= 3 and len(c) - len(a) <= 1, 'stock: %d lines of the scene differ' % lines)
    # back again, by hand on the page that shows the changes
    h.pick('Katori'); b.type('input[data-f="x"]', str(u['x'])); b.type('input[data-f="z"]', str(u['z'])); b.type('input[data-f="hdg"]', str(u['h'])); b.click('input[data-f="hidden"]'); set_number(h, num, n['text'])
    set_text(h, txt, 'vi', before['texts'][txt]['vi']); set_text(h, txt, 'th', before['texts'][txt]['th']); h.tab('nums'); b.type('input[data-map="border_x"]', str(int(before['map']['bx'] * 2)))
    mk_edit.apply(h.save(), out=lambda *_: 0); last = mk_scene.load(name)
    check(not mk_edit.store(raw.id).exists(), 'stock: all set back: no file is left (%s)' % mk_edit.stored(raw.id)); check(last.scn_text == raw.scn_text and last.lua == raw.lua and differ(before, table(name)) == [], 'stock: the mission is as before, byte for byte')


def path(b, d):
    import mk_edit, mk_scene
    name = 'WW2SAVO'; before = table(name); raw = mk_scene.load(name); h = Hand(b); p = next(x for x in before['paths'] if x['use'] and len(x['p']) > 2); j = before['paths'].index(p); k = len(p['p']) - 1
    q = next((x for x in before['points'] if x['use']), None); b.open(page(name, d)); x, z = p['p'][k]; h.go(x, z, .05)
    b.js('sel = new Set([D.paths[%d]]); show(); 1' % j); h.drag(x, z, 1200, 600); got = b.js('D.paths[%d].p[%d]' % (j, k))
    check(abs(got[0] - x - 1200) <= 25 and abs(got[1] - z - 600) <= 25, 'path: a point of %s drawn elsewhere' % p['n'])
    if q: i = before['points'].index(q); b.js('sel = new Set([D.points[%d]]); tab = "units"; show(); 1' % i); b.type('input[data-f="x"]', str(q['x'] + 333))
    mk_edit.apply(h.save(), out=lambda *_: 0); after = table(name); allowed = FREE + ['/paths/%d/p/%d' % (j, k)] + (['/points/%d/x' % i] if q else [])
    check(after['paths'][j]['p'][k] == got and (not q or after['points'][i]['x'] == q['x'] + 333), 'path: read again'); expect(before, after, allowed, 'path')
    b.open(page(name, d)); b.js('sel = new Set([D.paths[%d]]); show(); 1' % j); h.drag(got[0], got[1], -500, 0); mk_edit.apply(h.save(), out=lambda *_: 0); es = mk_edit.stored(raw.id); e = next(e for e in es if e['what'] == 'path')
    check(e['was']['points'] == p['p'] and abs(e['set']['points'][k][0] - got[0] + 500) <= 25, 'path: a second round lies over the first, told from what the game has'); mk_edit.main(['revert', name])
    check(mk_scene.load(name).scn_text == raw.scn_text, 'path: revert: as before, byte for byte')


KITTEST = '''
import json, os, sys
sys.path[:0] = [%(kit)r, %(tests)r]
import test_edit as T, browser
if %(browser)r:
    with browser.Browser() as b: T.kit_inside(b, %(d)r)
print(json.dumps(T.FAULTS))
'''


def kit(b, d):
    """in a copy: `apply` writes into missions/ and lua/ of the tool itself"""
    root = Path(d) / 'copy'; shutil.copytree(KIT, root / 'tools' / 'missionkit', ignore=shutil.ignore_patterns('out', '__pycache__'))
    for n in os.listdir(TOOLS):
        if n == 'missionkit': continue
        try: os.symlink(TOOLS / n, root / 'tools' / n)
        except OSError: (shutil.copytree if (TOOLS / n).is_dir() else shutil.copyfile)(TOOLS / n, root / 'tools' / n)
    for n in ('src', 'data'): os.symlink(TOOLS.parent / n, root / n)
    k = root / 'tools' / 'missionkit'
    r = subprocess.run([sys.executable, '-B', '-c', KITTEST % dict(kit=str(k), tests=str(k / 'tests'), d=str(d), browser=bool(b))], capture_output=True, text=True, encoding='utf-8')
    out = r.stdout.rstrip('\n').split('\n'); print('\n'.join(out[:-1]))
    if r.returncode: check(False, 'kit: ' + r.stderr[-1500:]); return
    FAULTS.extend(json.loads(out[-1]))


def kit_inside(b, d):
    import mk_edit, mk_scene, mk_script, mklib as M
    name = 'WW2RPLT'; h = Hand(b); before = table(name); raw = mk_scene.load(name); jp = Path(raw.json_path); keep = jp.read_bytes(); own = (M.HERE / raw.kit['script']); lua = own.read_bytes()
    check(str(M.HERE).startswith(str(d)), 'kit: this is the copy'); u = next(x for x in before['units'] if x['cat'] == 'ship' and not x['par'] and x['s'] == 'Allied'); i = before['units'].index(u)
    p = next((x for x in before['paths'] if len(x['p']) > 1 and not x['par']), None); st = next((k for k, s in enumerate(before['stages']) if s['unit'] == 's'), 0) if before['stages'] else None
    num = next((k for k, n in enumerate(before['numbers']) if n['text'].isdigit() and n['unit'] in ('s', 'm')), None); txt = next(k for k, t in enumerate(before['texts']) if t.get('json'))
    b.open(page(name, d)); h.drag(u['x'], u['z'], 800, 400); got = h.unit(u['n']); allowed = FREE + ['/units/%d/' % i, '/texts/%d/en' % txt]; checkers = []
    if p: j = before['paths'].index(p); b.js('sel = new Set([D.paths[%d]]); show(); 1' % j); x, z = p['p'][-1]; h.drag(x, z, 300, 300); pt = b.js('D.paths[%d].p' % j)[-1]; allowed += ['/paths/%d/p' % j]; checkers.append((lambda a: a['paths'][j]['p'][-1] == pt, 'a path point'))
    if st is not None: h.tab('nums'); v = before['stages'][st]['value'] + 5; b.type('input[data-json="%d"]' % st, str(v)); allowed += ['/stages/%d/value' % st]; checkers.append((lambda a: a['stages'][st]['value'] == v, 'a number of the JSON'))
    if num is not None: w = str(int(before['numbers'][num]['text']) + 11); set_number(h, num, w); allowed += ['/numbers/%d/' % num]; checkers.append((lambda a: a['numbers'][num]['text'] == w, 'a number of its script'))
    en = 'The test text: "Exeter", hold the line!'; set_text(h, txt, 'en', en); mk_edit.apply(h.save(), out=lambda *_: 0); after = table(name); v2 = after['units'][i]
    check((v2['x'], v2['z']) == (got['x'], got['z']), 'kit: read again: the unit'); check(after['texts'][txt]['en'] == en, 'kit: read again: the text')
    for f, what in checkers: check(f(after), 'kit: read again: ' + what)
    expect(before, after, allowed, 'kit')
    a, c = keep.decode('utf-8').split('\n'), jp.read_bytes().decode('utf-8').split('\n'); lines = sum(x != y for x, y in zip(a, c)); check(len(a) == len(c) and lines <= 8, 'kit: %d lines of the JSON differ' % lines)
    out = Path(d) / 'compiled'; src = None                                                 # what the layer missionkit found: the scene before the kit's changes, over the rest of the stage
    if M.STAGE and (M.STAGE / 'missionkit_input').is_dir():
        src = Path(d) / 'src'; src.mkdir(); (src / 'overlay').mkdir()
        for p0, over in ((M.STAGE / 'overlay' / 'lockit', 'lockit'), (M.STAGE / 'overlay' / 'fonts', 'fonts'), (M.STAGE / 'missionkit_input' / 'universe', 'universe'), (M.STAGE / 'missionkit_input' / 'scripts', 'scripts'), (M.STAGE / 'overlay' / 'universe', 'universe')):
            if p0.is_dir(): shutil.copytree(p0, src / 'overlay' / over, dirs_exist_ok=True, copy_function=lambda a, b: None if os.path.exists(b) else shutil.copyfile(a, b), ignore=lambda a, n: [x for x in n if x == 'multi'])
    r = subprocess.run([sys.executable, '-B', str(M.HERE / 'mk.py'), 'compile', str(jp), '--out', str(out), *(['--src', str(src)] if src else [])], capture_output=True, text=True, encoding='utf-8')
    scn = next(iter(out.rglob('*.scn')), None)
    if check(scn is not None, 'kit: `compile` takes the mission%s' % ('' if scn else ': ' + (r.stdout + r.stderr)[-600:])):
        e = next(e for e in M.parse_scene(scn)['ents'] if e.name == u['n']); check(abs(e.pos[0] - got['x']) <= 1 and abs(e.pos[1] - got['z']) <= 1, 'kit: the compiled scene has the unit at the new place')
        t = next(out.rglob('englishauthentic.lan')).read_bytes(); check('The test text: "Exeter"'.encode('utf-16-le') in t, 'kit: the compiled language file has the new English text')
    b.open(page(name, d)); x = h.unit(u['n']); check((x['x'], x['z']) == (got['x'], got['z']), 'kit: the new page shows it')
    h.tab('units'); h.pick(u['n']); b.type('input[data-f="x"]', str(u['x'])); b.type('input[data-f="z"]', str(u['z'])); set_text(h, txt, 'en', before['texts'][txt]['en'])
    if p: b.js('change([[D.paths[%d], {points: %s}]]); 1' % (j, json.dumps(p['p'])))
    if st is not None: h.tab('nums'); b.type('input[data-json="%d"]' % st, str(before['stages'][st]['value']))
    if num is not None: set_number(h, num, before['numbers'][num]['text'])
    mk_edit.apply(h.save(), out=lambda *_: 0); check(jp.read_bytes() == keep and own.read_bytes() == lua, 'kit: all set back: JSON and script as before, byte for byte')


def refuse(b, d):
    import mk_edit, mk_scene
    s = mk_scene.load('USN01'); u = next(x for x in s.js['units'] if x['name'] == 'Katori'); ask = table('USN01')['numbers'][0]; good = dict(what='unit', name='Katori', kind=u['kind'], k=0, was=dict(x=u['x'], z=u['z']), set=dict(x=u['x'] + 50))
    number = dict(what='number', file=s.lua_rel, line=ask['line'], col=ask['col'], hash=ask['hash'], was=ask['text'], set='77')
    bad = {'a unit that is not there': dict(good, name='Nobody'), 'a unit that stands elsewhere today': dict(good, was=dict(x=u['x'] + 400, z=u['z'])), 'a place that is no number': dict(good, set=dict(x='far')), 'a field nobody may change': dict(good, set=dict(party='Allied')),
           'a line of the script that changed': dict(number, hash='0' * 12), 'code instead of a number': dict(number, set='os.exit()'), 'a number without its line': {k: v for k, v in number.items() if k != 'hash'}, 'another number stands there': dict(number, was='123456'), 'an empty text': dict(what='text', id=table('USN01')['texts'][0]['id'], lang='vi', set='  '),
           'a text nobody shows': dict(what='text', id='usn01.nobody', lang='vi', set='x'), 'a language there is not': dict(what='text', id='x.y', lang='de', set='x'), 'an unknown kind': dict(what='lua', set='x'), 'the same thing twice': [good, good]}
    for what, e in bad.items():
        f = Path(d) / 'bad.json'; f.write_text(json.dumps(dict(format=mk_edit.FORMAT, id='usn/usn_1_marshall', edits=e if isinstance(e, list) else [good, e] if e.get('name') != 'Katori' else [e])), encoding='utf-8')
        try: mk_edit.apply(f, out=lambda *_: 0); said = None
        except SystemExit as x: said = str(x)
        check(bool(said) and not mk_edit.store('usn/usn_1_marshall').exists(), 'refuse: %s: %s' % (what, (said or 'TAKEN').split('\n')[0][:120]))
    real = mk_edit.proof; mk_edit.proof = lambda *a: ['planted']                                 # the reading back itself fails: everything must be as before
    try: f = Path(d) / 'good.json'; f.write_text(json.dumps(dict(format=mk_edit.FORMAT, id='usn/usn_1_marshall', edits=[good])), encoding='utf-8'); mk_edit.apply(f, out=lambda *_: 0); said = None
    except SystemExit as x: said = str(x)
    finally: mk_edit.proof = real
    check(bool(said) and not mk_edit.store('usn/usn_1_marshall').exists(), 'refuse: a change that is not there when read again leaves nothing behind')


def layer(b, d):
    """the release layer on a stage of its own, over the whole data as the game"""
    import mk_edit, mk_scene, mklib as M
    s = mk_scene.load('USN01'); t = table('USN01'); u = next(x for x in s.js['units'] if x['name'] == 'Katori'); n = next(x for x in t['numbers'] if x['text'].isdigit()); x = next(x for x in t['texts'] if x['vi'] and x['th'] and x['id'].startswith('L.'))
    es = [dict(what='unit', name='Katori', kind=u['kind'], k=0, was=dict(x=u['x'], z=u['z']), set=dict(x=u['x'] + 500)), dict(what='number', file=s.lua_rel, line=n['line'], col=n['col'], hash=n['hash'], was=n['text'], set='77'),
          *[dict(what='text', id=x['id'], lang=c, was=x[c], set=v) for c, v in (('vi', 'Chữ của lớp'), ('th', 'ทดสอบเรือรบ'), ('en', 'Text of the layer'))]]
    f = Path(d) / 'layer.json'; f.write_text(json.dumps(dict(format=mk_edit.FORMAT, id=s.id, edits=es)), encoding='utf-8'); mk_edit.apply(f, out=lambda *_: 0)
    st = Path(d) / 'stage'; (st / 'overlay').mkdir(parents=True); game = M.STAGE / 'overlay' if M.STAGE and (M.STAGE / 'overlay' / M.VC).exists() else M.GAME
    if M.STAGE and (M.STAGE / 'loc_report').is_dir(): shutil.copytree(M.STAGE / 'loc_report', st / 'loc_report')
    env = dict(os.environ, BSP_STAGE_OUT=str(st), BSP_GAME=str(game), MK_STAGE=str(st)); go = lambda *a: subprocess.run([sys.executable, '-B', str(TOOLS / 'scale_release_stage' / 'kitedit_layer.py'), *a], capture_output=True, text=True, encoding='utf-8', env=env)
    r = go('--plant'); say = r.stdout.strip().replace('\n', ' | ')[-400:]; check(r.returncode == 0 and 'PASS' in r.stdout and r.stdout.count(': caught') == 3, 'layer: apply, checks, 3 plants: %s %s' % (say, r.stderr[-300:]))
    names = sorted(p.relative_to(st / 'overlay').as_posix().lower() for p in (st / 'overlay').rglob('*') if p.is_file()); check(len(names) >= 5, 'layer: %d files: %s' % (len(names), ', '.join(names)))
    r = go(); check(r.returncode == 0, 'layer: a second time gives the same: ' + r.stdout.strip().split('\n')[-1]); r = go('--revert'); left = [p for p in st.rglob('*') if p.is_file() and 'loc_report' not in p.parts]; check(not left, 'layer: revert leaves nothing (%s)' % left)
    mk_edit.main(['revert', 'USN01'])


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); ap.add_argument('--keep'); ap.add_argument('--only', default='stock,path,kit,refuse,layer'); o = ap.parse_args()
    if hasattr(sys.stdout, 'reconfigure'): sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    parts = dict(stock=stock, path=path, kit=kit, refuse=refuse, layer=layer); d = Path(o.keep or tempfile.mkdtemp(prefix='mk_edit_')); d.mkdir(parents=True, exist_ok=True); os.environ['MK_EDITS'] = str(d / 'edits')
    b = None; no = 'no browser' if not browser.find() else 'the pipe to the browser needs POSIX' if os.name == 'nt' else ''
    try:
        if not no: b = browser.Browser()
        for k in o.only.split(','):
            if no and k in ('stock', 'path', 'kit'): print('SKIP %s: %s' % (k, no)); continue
            print(k); sub = d / k; sub.mkdir(exist_ok=True); parts[k](b, sub)
    finally:
        if b: b.__exit__()
        if not o.keep: shutil.rmtree(d, ignore_errors=True)
    print('test_edit: %s' % ('FAIL, %d: %s' % (len(FAULTS), '; '.join(FAULTS)[:500]) if FAULTS else 'PASS')); return 1 if FAULTS else 0


if __name__ == '__main__': sys.exit(main())
