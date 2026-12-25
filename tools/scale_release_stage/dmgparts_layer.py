"""dmgparts_layer.py - layer 36 of scale_release_stage (B20.12, branch dmgparts, 23.12): the destroyed-section look of the merchant / transport ships.
STAGED only: no install.
Owner (B20.11, troop transport): the damaged "internal structure" is big flat dark slabs with a smeared texture. Each ship section NN has an intact node
'<x>-ep_fizika_NN' and a wreck node '<x>-roncs_fizika_NN' (shown when the section is destroyed, physics port 937C90); the stock wrecks are a few hundred
flat polygons, and on the beautified ships they no longer match the ship at all. The repository's tools/models/dmgparts/dmgparts.py rebuilds every
wreck from the intact section (torn plating in the ship's paint, soot, crater, decks, frames, beams, bulkhead; LOD 0-2); node names, bones, hit
volumes, Aux points and ConvexObjects stay.
The layer runs that tool on each TARGETS model: the input is the stage's file when an earlier layer wrote it (files.tsv chain ...+dmgparts, the input
kept in dmgparts_input\\), else the clean game's (before\\ copy, files.tsv dmgparts True). Textures for the paint lookup: the overlay's
models\\textures, then the game's. Outputs are cached by (input md5, tool md5) in env BSP_DMG_CACHE (default D:\\BSP_work\\dmgparts_cache; the
models are private: never in git or on the web). The tool: env BSP_DMG_REPO, else BSP_REPO, else C:\\BSP\\w\\dmgparts.
Run after every layer that writes ship models (build_release.py: after 'models'; texmip_all and loc after it), or alone on a built stage:
  BSP_STAGE_OUT=<dir> python -B dmgparts_layer.py [--check] [--plant]      (--revert undoes it on that stage)
Checks: D1 every target is in the overlay and is the tool's output on the file under this layer (cache, else made again), D2 files.tsv (last of the
chain) + before\\ / input copy, D3 tools/checks/damage_parts.py on the staged targets (no fault; the stock baseline does not excuse them: it is
md5-keyed; mip levels only when the stage has layer 34 texmip_all, which mips the game's textures) + tools/mod/validate/game_validate.py, D4 exactly the TARGETS. Plants: stale, not_listed, no_before, missing, extra, stock_wreck_back, and
damage_parts.py --plant on a staged target (4 plants).
"""
import hashlib, os, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT = os.path.join(STAGE, 'overlay')
BEFORE = os.path.join(STAGE, 'before')
INPUT = os.path.join(STAGE, 'dmgparts_input')
CACHE = os.environ.get('BSP_DMG_CACHE') or r'D:\BSP_work\dmgparts_cache'
LAYER, NUMBER = 'dmgparts', 36
TSV = 'dmgparts_changes.tsv'
TARGETS = ['models/ships/japan/jap_troop_transporter.mmod', 'models/ships/us/us_troop_transporter.mmod',
           'models/ships/japan/jap_cargo.mmod', 'models/ships/japan/jap_cargo1.mmod',
           'models/ships/japan/jap_tanker.mmod', 'models/ships/japan/jap_tanker1.mmod',
           'models/ships/civil/hospital_ship.mmod', 'models/ships/japan/big_landing.mmod', 'models/ships/us/lsm.mmod', 'models/ships/us/lst_mark5.mmod',
           'models/ships/japan/jap_cargo_kikotobe.mmod', 'models/ships/japan/jap_tanker_kikotobe.mmod']
JOBS = int(os.environ.get('BSP_DMG_JOBS') or 4)
NOWIN = 0x08000000 if os.name == 'nt' else 0


def md5b(b): return hashlib.md5(b).hexdigest()
def rb(p): return open(p, 'rb').read()


def repo():
    for r in [os.environ.get('BSP_DMG_REPO'), os.environ.get('BSP_REPO'), r'C:\BSP\w\dmgparts']:
        if r and os.path.isfile(os.path.join(r, 'tools', 'models', 'dmgparts', 'dmgparts.py')): return r
    sys.exit('dmgparts_layer: no tools/models/dmgparts/dmgparts.py (branch dmgparts); set BSP_DMG_REPO')


def tool(*rel): return os.path.join(repo(), *rel)


def find(base, rel):
    """the file under base whatever the case of the path (the game ignores it)"""
    cur = base
    for part in rel.split('/'):
        if not os.path.isdir(cur): return None
        hit = [x for x in os.listdir(cur) if x.lower() == part.lower()]
        if not hit: return None
        cur = os.path.join(cur, hit[0])
    return cur if os.path.isfile(cur) else None


def read_tsv():
    ft = os.path.join(STAGE, 'files.tsv'); return ft, open(ft, encoding='utf-8').read().rstrip('\n').split('\n')


def tex_dirs():
    return os.pathsep.join(d for d in (os.path.join(OUT, 'models', 'textures'), os.path.join(GAME, 'models', 'textures')) if os.path.isdir(d))


def key(inp_bytes):
    return md5b(inp_bytes) + '_' + md5b(rb(tool('tools', 'models', 'dmgparts', 'dmgparts.py')))[:12]


def make(inputs):
    """{rel: input bytes} -> {rel: output bytes}, through the cache; the missing ones are made JOBS at a time"""
    os.makedirs(CACHE, exist_ok=True)
    out, todo = {}, []
    for rel, b in inputs.items():
        c = os.path.join(CACHE, key(b) + '.mmod')
        if os.path.isfile(c): out[rel] = rb(c)
        else: todo.append((rel, b, c))
    tmp = tempfile.mkdtemp(prefix='dmgparts_')
    try:
        run = []
        for i, (rel, b, c) in enumerate(todo):
            src, dst = os.path.join(tmp, '%d_in.mmod' % i), os.path.join(tmp, '%d_out.mmod' % i)
            open(src, 'wb').write(b)
            run.append((rel, c, dst, subprocess.Popen([sys.executable, '-B', tool('tools', 'models', 'dmgparts', 'dmgparts.py'), src, dst, '--tex', tex_dirs(),
                                                      '--report', dst + '.json'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, creationflags=NOWIN)))
            while sum(p.poll() is None for _, _, _, p in run) >= JOBS:
                run[[k for k, x in enumerate(run) if x[3].poll() is None][0]][3].wait()
        for rel, c, dst, p in run:
            text = p.communicate()[0]
            if p.returncode or not os.path.isfile(dst): sys.exit('dmgparts_layer: dmgparts.py failed on %s:\n%s' % (rel, text[-2500:]))
            shutil.copyfile(dst, c + '.part'); os.replace(c + '.part', c)
            shutil.copyfile(dst + '.json', c[:-5] + '.json')
            out[rel] = rb(dst)
            print('  made %s (%s)' % (rel, [l for l in text.splitlines() if l.startswith('wrote')][-1][-90:]))
    finally: shutil.rmtree(tmp, ignore_errors=True)
    return out


def under(rows, rel):
    """the file this layer starts from: the input copy (an earlier layer's file) or the before\\ copy (the clean game's)"""
    r = rows.get(rel.lower())
    if r and r[1].split('+')[:-1]:
        p = os.path.join(INPUT, rel)
    else:
        p = os.path.join(BEFORE, rel)
    return rb(p) if os.path.isfile(p) else None


def apply():
    ft, lines = read_tsv(); rows = {l.split('\t')[0].lower(): l for l in lines[1:]}
    if any(LAYER in l.split('\t')[1].split('+') for l in lines[1:]): sys.exit('dmgparts_layer: the overlay already has this layer (--revert first)')
    inputs, from_layer = {}, {}
    for rel in TARGETS:
        ov = find(OUT, rel)
        if ov and rel.lower() in rows:
            inputs[rel] = rb(ov); from_layer[rel] = True
        else:
            if ov: sys.exit('dmgparts_layer: %s is in the overlay but not in files.tsv' % rel)
            g = find(GAME, rel)
            if not g: sys.exit('dmgparts_layer: %s is neither in the overlay nor in the game' % rel)
            inputs[rel] = rb(g); from_layer[rel] = False
    new = make(inputs)
    table = []
    for rel in TARGETS:
        k = rel.lower()
        if from_layer[rel]:
            q = os.path.join(INPUT, rel); os.makedirs(os.path.dirname(q), exist_ok=True); open(q, 'wb').write(inputs[rel])
            f = rows[k].split('\t'); rows[k] = '%s\t%s+%s\t%s' % (f[0], f[1], LAYER, f[2])
        else:
            q = os.path.join(BEFORE, rel); os.makedirs(os.path.dirname(q), exist_ok=True); open(q, 'wb').write(inputs[rel])
            rows[k] = '%s\t%s\tTrue' % (rel, LAYER)
        q = os.path.join(OUT, rel); os.makedirs(os.path.dirname(q), exist_ok=True); open(q, 'wb').write(new[rel])
        table.append((rel, md5b(inputs[rel]), md5b(new[rel]), 'on ' + rows[k].split('\t')[1]))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join([lines[0]] + sorted(rows.values(), key=lambda l: l.split('\t')[0].lower())) + '\n')
    with open(os.path.join(STAGE, TSV), 'w', encoding='utf-8') as f:
        f.write('file\tmd5_before\tmd5_after\tchain\n')
        for r in table: f.write('\t'.join(r) + '\n')
    print('layer %d %s: %d ship models with rebuilt wreck parts (%d on top of an earlier layer), %s' % (NUMBER, LAYER, len(TARGETS), sum(from_layer.values()), TSV))


def revert():
    ft, lines = read_tsv(); keep = [lines[0]]
    for l in lines[1:]:
        f = l.split('\t'); parts = f[1].split('+')
        if LAYER not in parts: keep.append(l); continue
        if parts == [LAYER]:
            for d in (OUT, BEFORE):
                q = os.path.join(d, f[0])
                if os.path.exists(q): os.remove(q)
            continue
        shutil.copyfile(os.path.join(INPUT, f[0]), os.path.join(OUT, f[0])); keep.append('\t'.join([f[0], '+'.join(x for x in parts if x != LAYER)] + f[2:]))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(keep) + '\n')
    shutil.rmtree(INPUT, ignore_errors=True)
    if os.path.exists(os.path.join(STAGE, TSV)): os.remove(os.path.join(STAGE, TSV))
    print('layer %d %s reverted' % (NUMBER, LAYER))


# ---- checks -----------------------------------------------------------------------------------------------------------------------------------------
def state():
    ft, lines = read_tsv(); rows = {l.split('\t')[0].lower(): l.split('\t') for l in lines[1:]}
    listed = [r[0] for r in rows.values() if LAYER in r[1].split('+')]
    base = {rel: under(rows, rel) for rel in TARGETS}
    fresh = make({rel: b for rel, b in base.items() if b is not None})
    files = {rel: (rb(find(OUT, rel)) if find(OUT, rel) else None) for rel in set(TARGETS) | set(listed)}
    return {'files': files, 'fresh': fresh, 'rows': rows, 'listed': listed, 'base': {r: b is not None for r, b in base.items()}, 'inputs': base,
            'before': {rel: os.path.isfile(os.path.join(BEFORE, rel)) for rel in TARGETS}, 'targets': list(TARGETS)}


def hier_bytes(b):
    """the mmod's chunks other than Resource, serialised: dmgparts.py only touches the mesh resource (check_model.py's rule)"""
    if b is None: return None
    sys.path.insert(0, tool('tools', 'mod', 'validate')); import mmodio
    try:
        root = mmodio.parse(b)[0]
    except Exception as e:                                       # a broken file: D1 says so, D5 just differs
        return ('unreadable: %s' % e).encode()
    return mmodio.ser([k for k in root.kids if k.name.lower() != 'resource'])


def faults(o):
    bad = []
    for rel in o['targets']:
        b = o['files'].get(rel)
        if b is None: bad.append('D1 %s missing in the overlay' % rel); continue
        if not o['base'].get(rel): bad.append('D2 %s: no before\\ / input copy of the file under this layer' % rel); continue
        if md5b(b) != md5b(o['fresh'][rel]): bad.append('D1 %s is not what dmgparts.py makes from the file under this layer' % rel)
        hb = hier_bytes(b)
        if hb is not None and hb != hier_bytes(o['inputs'][rel]): bad.append('D5 %s: Hierarchy / top-level chunks differ from the file under this layer (a node sphere grew: wreck geometry outside the mesh sphere or a re-encoded stock vertex moved out)' % rel)
        r = o['rows'].get(rel.lower())
        if not r or r[1].split('+')[-1] != LAYER: bad.append('D2 files.tsv: %s not listed for %s (last of the chain)' % (rel, LAYER))
        elif r[1].split('+') == [LAYER] and (r[2] != 'True' or not o['before'].get(rel)): bad.append('D2 %s replaces a game file but has no before\\ copy / True' % rel)
    extra = sorted(set(o['listed']) - set(o['targets']))
    if extra: bad.append('D4 files.tsv lists %s for %s, not one of its TARGETS' % (extra[:3], LAYER))
    return bad


def tool_checks(paths):
    bad = []
    ft, lines = read_tsv()
    nomips = [] if any('texmip_all' in l.split('\t')[1].split('+') for l in lines[1:]) else ['--no-mips']   # mips of game textures: layer 34's job
    r = subprocess.run([sys.executable, '-B', tool('tools', 'checks', 'damage_parts.py')] + nomips + paths, capture_output=True, text=True, encoding='utf-8', errors='replace', creationflags=NOWIN)
    if r.returncode: bad.append('D3 damage_parts.py: ' + ' | '.join(l for l in r.stdout.splitlines() if l.startswith('FAIL'))[:600])
    r = subprocess.run([sys.executable, '-B', tool('tools', 'mod', 'validate', 'game_validate.py')] + paths, capture_output=True, text=True, encoding='utf-8', errors='replace', creationflags=NOWIN)
    if r.returncode: bad.append('D3 game_validate.py: ' + (r.stdout + r.stderr)[-600:])
    return bad


def run_checks(plant):
    o = state(); bad = faults(o)
    paths = [find(OUT, rel) for rel in TARGETS if find(OUT, rel)]
    bad += tool_checks(paths)
    for b in bad: print('FAIL', LAYER, b)
    if bad: return 1
    print('layer %d %s checks: D1 %d models = dmgparts.py on the file under the layer, D2 files.tsv + before\\/input, D3 damage_parts.py + game_validate.py, D4 exactly the TARGETS, D5 Hierarchy unchanged: PASS' % (NUMBER, LAYER, len(TARGETS)))
    if plant:
        rel = TARGETS[0]
        plants = {'stale': lambda x: x['files'].update({rel: x['files'][rel] + b'\x00'}),
                  'not_listed': lambda x: x['rows'].update({rel.lower(): [rel, 'models', 'True']}),
                  'no_before': lambda x: x['before'].update({rel: False}),
                  'missing': lambda x: x['files'].update({rel: None}),
                  'extra': lambda x: x['listed'].append('models/ships/japan/yamato.mmod'),
                  'stock_wreck_back': lambda x: x['files'].update({rel: rb(find(GAME, rel))})}       # the game's own model left in the overlay
        missed = []
        for n, f in plants.items():
            x = {k: (dict(v) if isinstance(v, dict) else list(v) if isinstance(v, list) else v) for k, v in o.items()}; f(x)
            if not faults(x): missed.append(n)
        # D5 itself: the root bounding sphere grown by 1 mm (what a quantised stock vertex moving out did to us_troop_transporter)
        x = {k: (dict(v) if isinstance(v, dict) else list(v) if isinstance(v, list) else v) for k, v in o.items()}
        sys.path.insert(0, tool('tools', 'mod', 'validate')); import mmodio, struct
        root = mmodio.parse(x['files'][rel])[0]
        bs = root.one('Hierarchy').kids[0].one('BoundingSphere')
        bs.data = bs.data[:12] + struct.pack('<f', struct.unpack_from('<f', bs.data, 12)[0] + 0.001)
        x['files'][rel] = mmodio.ser([root])
        plants['sphere_grown'] = None
        if not any(f.startswith('D5') for f in faults(x)): missed.append('sphere_grown')
        r = subprocess.run([sys.executable, '-B', tool('tools', 'checks', 'damage_parts.py'), '--plant', find(OUT, rel)], capture_output=True, text=True, encoding='utf-8', errors='replace', creationflags=NOWIN)
        last = (r.stdout.strip().splitlines() or ['?'])[-1]
        print('layer %d %s plants: %d of %d caught%s; damage_parts.py --plant: %s' % (NUMBER, LAYER, len(plants) - len(missed), len(plants), (' MISSED ' + ', '.join(missed)) if missed else '', last))
        if missed or r.returncode: return 1
    return 0


if __name__ == '__main__':
    if '--revert' in sys.argv: revert(); sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
