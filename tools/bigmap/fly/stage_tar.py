"""stage_tar.py STAGE OUT.tar [--base DATA_STAGE] [--over DIR] [--lua REL --tail FILE] [--scene REL --party P] [--difficulty 0|1|2 --id ID] [--list]  - what a test machine's game data lack of a data stage, as a tar.

STAGE: a data stage (STAGE/overlay = files at their game paths). The A40 has the data of the release stage --base (default D:/BSP_work/b2011/data_B2011,
DATA_ID B2011-5b2454e8b2b0): every overlay file that is new or different there goes into the tar (same size and time = same file; else compared by content),
so a mission stage of any layer mix flies on the released data. A base file that the stage no longer has is named on stderr (it stays on the machine).
--lua REL --tail FILE: the mission script REL gets FILE appended (the flight's auto-play), in the tar only: the stage is never written.
--over DIR: DIR/overlay (e.g. the output of mk.py compile --out DIR) is laid over the stage: a new script or scene flies without a new stage.
--difficulty 0|1|2 --id ID (0 easy, 1 normal, 2 hard): the mission tree's own field forcedDifficultyLevel of mission ID gets that number, in the tar only. The test driver starts
the mission through MainMenu_StartSelectedMission (0x58BDF0), which takes this field and only without it the profile's level (Linux: a fresh profile = 1; Windows: the package's = 0).
--scene REL --party Allied|Japanese: the scene's Player1 (the human player) must be of that side, else a line "SCENE PARTY .." (WW2RPLT, 24.12.: Player1 was
Japanese in a mission played by the British: the ship the player takes changes over to the enemy's lists).
It also names every enum symbol (E Type : Symbol) of that scene that no stock scene uses ("SCENE ENUM .."): a symbol the game does not know is a null pointer in its scene reader
(EnumSymbol_ReadWord) and ends the load with a guest fault: WW2OKIN_O1, 24.12., PlaneCount 36 / 24 / 9 (one digit is written " 9" with the space). A warning, no refusal: a new ship class is new, too.
--enums SCENE: only that check. --selftest: its planted faults.
Prints the number of files, the size and one hash over names and contents (the flight's notes say what flew)."""
import argparse, hashlib, io, json, os, re, sys, tarfile

BASE = 'D:/BSP_work/b2011/data_B2011'


def tree(root):
    o = {}
    for d, _, fs in os.walk(root):
        for f in fs:
            p = os.path.join(d, f); r = os.path.relpath(p, root).replace('\\', '/'); s = os.stat(p); o[r.lower()] = (r, p, s.st_size, int(s.st_mtime))
    return o


def rd(p):
    with open(p, 'rb') as f: return f.read()


def base_tree(base):
    """tree() of the released data; that stage never changes, the listing (a minute on the busy disk) is kept beside the flights"""
    ident = rd(os.path.join(base, 'DATA_ID.txt')).decode().split()[0]; c = os.path.join(os.environ.get('BIGMAP_WORK') or 'D:/BSP_work/formation', 'flight', 'tmp', 'tree_%s.json' % ident)
    if os.path.exists(c): return {k: tuple(v) for k, v in json.load(open(c, encoding='utf-8')).items()}
    t = tree(os.path.join(base, 'overlay')); os.makedirs(os.path.dirname(c), exist_ok=True); json.dump(t, open(c, 'w', encoding='utf-8')); return t


def diff(stage, base, over=None):
    a, b = tree(os.path.join(stage, 'overlay')), base_tree(base); out = []
    if over: a.update(tree(os.path.join(over, 'overlay')))
    if not a: raise SystemExit('stage_tar: no files in %s/overlay' % stage)
    if not b: raise SystemExit('stage_tar: no files in %s/overlay' % base)
    for k, (r, p, n, t) in sorted(a.items()):
        o = b.get(k)
        if o and o[2] == n and (o[3] == t or rd(o[1]) == rd(p)): continue
        out.append((o[0] if o else r, p))                               # the base's own spelling: Linux keeps upper / lower case apart
    return out, sorted(set(b) - set(a))


def player1(t): m = re.search(r'"Player1"\s*\{\s*Party\s*=\s*E\s+Party\s*:\s*(\w+)', t); return m[1] if m else None


ENUM = re.compile(rb'\bE\s+(\w+)\s*:\s*("[^"]*"|[^\s;{}]+)')


TREE = 'scripts/datatables/missiontree.lua'


def forced(b, mid, level):
    """the mission tree b with forcedDifficultyLevel = level in the entry of mission mid, nowhere else"""
    i = [m.start() for m in re.finditer(rb'\["id"\]\s*=\s*"%s"' % re.escape(mid.encode()), b)]
    if len(i) != 1: raise SystemExit('stage_tar: %d entries with id %s in the mission tree' % (len(i), mid))
    nxt = re.search(rb'\["id"\]\s*=\s*"', b[i[0] + 5:]); end = i[0] + 5 + nxt.start() if nxt else len(b); part, n = re.subn(rb'(\["forcedDifficultyLevel"\]\s*=\s*)(nil|\d+)', rb'\g<1>%d' % level, b[i[0]:end])
    if n != 1: raise SystemExit('stage_tar: %d fields forcedDifficultyLevel in the entry of %s' % (n, mid))
    return b[:i[0]] + part + b[end:]


def symbols(b): return {(t.decode(), v.strip(b'"').decode('latin-1')) for t, v in ENUM.findall(b)}


def unknown(b, game='C:/BSP/BSP_Source/out/game/universe/scenes'):
    """enum symbols of the scene text b that no installed stock scene uses; the stock list is kept beside the flights"""
    c = os.path.join(os.environ.get('BIGMAP_WORK') or 'D:/BSP_work/formation', 'flight', 'tmp', 'stock_enums.json'); os.makedirs(os.path.dirname(c), exist_ok=True)
    if os.path.exists(c): k = {tuple(x) for x in json.load(open(c, encoding='utf-8'))}
    else:
        k = set().union(*(symbols(rd(os.path.join(d, f))) for d, _, fs in os.walk(game) for f in fs if f.lower().endswith('.scn')))
        if len(k) < 300: raise SystemExit('stage_tar: only %d enum symbols in the stock scenes of %s' % (len(k), game))
        json.dump(sorted(k), open(c, 'w', encoding='utf-8'))
    return ['%s "%s"' % x for x in sorted(symbols(b) - k)]


def selftest():
    good = b'Count = E PlaneCount :" 9" ; Count = E PlaneCount : 40  ; Party = E Party : Allied  ;'; bad = 0
    for name, b, want in (('stock symbols', good, 0), ('plant: 36 planes', good.replace(b'40', b'36'), 1), ('plant: 9 without the space', good.replace(b'" 9"', b' 9 '), 1), ('plant: party misspelt', good.replace(b'Allied', b'Alied'), 1)):
        u = unknown(b); ok = len(u) == want; bad += not ok; print(name, u, 'ok' if ok else 'WRONG')
    e = b'{ ["id"] = "%s", ["forcedDifficultyLevel"] = %s, },\r\n'; tree_ = e % (b'AA', b'2') + e % (b'BB', b'nil') + e % (b'CC', b'nil')
    def got(t, mid):
        try: return forced(t, mid, 2)
        except SystemExit as x: return str(x)
    for name, t, mid, want in (('level of one mission', tree_, 'BB', e % (b'AA', b'2') + e % (b'BB', b'2') + e % (b'CC', b'nil')), ('plant: mission not in the tree', tree_, 'DD', None),
                               ('plant: the entry lost its field (the next one has it)', tree_.replace(e % (b'BB', b'nil'), b'{ ["id"] = "BB", },'), 'BB', None), ('plant: two entries of one id', tree_ * 2, 'BB', None)):
        g = got(t, mid); ok = g == want if want else isinstance(g, str); bad += not ok; print(name, g if isinstance(g, str) else 'changed', 'ok' if ok else 'WRONG')
    print('STAGE_TAR SELFTEST', 'FAIL' if bad else 'PASS'); return bad


def main():
    if sys.argv[1:] == ['--selftest']: sys.exit(1 if selftest() else 0)
    if sys.argv[1:2] == ['--enums']: u = unknown(rd(sys.argv[2])); print('SCENE ENUM', ', '.join(u) or 'all symbols are known from stock scenes'); sys.exit(1 if u else 0)
    ap = argparse.ArgumentParser(); ap.add_argument('stage'); ap.add_argument('out'); ap.add_argument('--base', default=BASE); ap.add_argument('--over'); ap.add_argument('--scene'); ap.add_argument('--party'); ap.add_argument('--lua'); ap.add_argument('--tail'); ap.add_argument('--difficulty', type=int, choices=(0, 1, 2)); ap.add_argument('--id'); ap.add_argument('--list', action='store_true')
    a = ap.parse_args(); files, gone = diff(a.stage, a.base, a.over); h = hashlib.sha256(); n = 0; tail_done = False
    if a.lua and not any(r.lower() == a.lua.lower() for r, _ in files):   # the script is the released one: it still gets the tail
        t = (tree(os.path.join(a.over, 'overlay')).get(a.lua.lower()) if a.over else None) or tree(os.path.join(a.stage, 'overlay')).get(a.lua.lower())
        if not t: raise SystemExit('stage_tar: %s is not in the stage' % a.lua)
        files.append((t[0], t[1]))
    if a.difficulty is not None and not any(r.lower() == TREE for r, _ in files): raise SystemExit('stage_tar: the mission tree of the stage is the released one: %s is not in it' % a.id)
    with tarfile.open(a.out, 'w') as tf:
        for r, p in files:
            d = rd(p)
            if a.lua and r.lower() == a.lua.lower() and a.tail: d += b'\n' + rd(a.tail); tail_done = True
            if a.difficulty is not None and r.lower() == TREE: d = forced(d, a.id, a.difficulty); print('DIFFICULTY of %s forced to %d in the mission tree' % (a.id, a.difficulty))
            ti = tarfile.TarInfo(r); ti.size = len(d); ti.mode = 0o644; tf.addfile(ti, io.BytesIO(d)); n += len(d); h.update(r.encode() + b'\0' + d)
            if a.list: print('  ', r, len(d))
    if a.scene:
        q = next((p for r, p in files if r.lower() == a.scene.lower()), None); w = player1(rd(q).decode('latin-1')) if q else a.party
        if w != a.party: print('SCENE PARTY Player1 of %s is %s, the mission is played by the %s side' % (a.scene, w, a.party))
        u = unknown(rd(q)) if q else []
        if u: print('SCENE ENUM not in any stock scene (a symbol the game does not know stops the load): %s' % ', '.join(u))
    if a.tail and not tail_done: raise SystemExit('stage_tar: no script to append the tail to')
    if gone: print('stage_tar: %d files of the base are not in the stage (they stay on the machine): %s' % (len(gone), ' '.join(gone[:6])), file=sys.stderr)
    print('stage_tar: %d files, %.1f MB, hash %s' % (len(files), n / 1e6, h.hexdigest()[:12]))


if __name__ == '__main__': main()
