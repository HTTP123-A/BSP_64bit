"""kitedit_layer.py - layer of scale_release_stage: the changes mission makers made with `mk.py edit` in missions of the game (tools/missionkit/edits/*.json; VIEW.md).
STAGED only: no install. Without a file in edits/ it changes nothing. A mission of the kit itself is not here: its changes stand in its own JSON (layer missionkit).
Place in build_release.py STEPS: after the last layer that writes scenes or mission scripts (an edit names the line and the place it was made for and stops the build
when they are gone), before loc (it takes <stage>/kitedit_loc_rows).
Checks: E1 the overlay holds what the edits make of the files before this layer, byte for byte; E2 every value of every edit is read back from the overlay;
E3 no other file changed.
  BSP_STAGE_OUT=<dir> python -B kitedit_layer.py [--check] [--plant] [--revert]
"""
import hashlib, os, shutil, sys, tempfile
from pathlib import Path

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = Path(os.environ.get('BSP_STAGE_OUT') or HERE)
_here_repo = os.path.dirname(os.path.dirname(HERE))
REPO = next(p for p in (os.environ.get('BSP_REPO'), _here_repo) if p and os.path.isfile(os.path.join(p, 'tools', 'missionkit', 'mk_edit.py')))
sys.path.insert(0, os.path.join(REPO, 'tools', 'missionkit'))
import mklib as M
import mk_edit, mk_scene

INPUT, CHANGES, ROWS = STAGE / 'kitedit_input', STAGE / 'kitedit_changes.tsv', STAGE / 'kitedit_loc_rows'
sha = lambda b: hashlib.sha256(b).hexdigest() if b is not None else '-'
get = lambda p: p.read_bytes() if p.is_file() else None


def look_at(stage):
    M.STAGE = Path(stage)
    M._CASE.clear()
    for f in (mk_scene.lockit, mk_scene.thai, mk_scene.low_ids, M.mission_tree): f.cache_clear()


def rows(): return [l.split('\t') for l in CHANGES.read_text(encoding='utf-8').splitlines()[1:]] if CHANGES.is_file() else []


def revert():
    for rel, before, _ in rows():
        p = STAGE / 'overlay' / rel
        if before == '-': p.unlink(missing_ok=True)
        else: shutil.copyfile(INPUT / rel, p)
    for p in (INPUT, ROWS): shutil.rmtree(p, ignore_errors=True)
    CHANGES.unlink(missing_ok=True); print('kitedit: taken out')


def made(folder):
    """what the edits make of the stage as it is: the files below `folder`"""
    look_at(STAGE); return mk_edit.stage(folder / 'overlay', rows=folder)


def apply():
    if rows(): revert()
    with tempfile.TemporaryDirectory(prefix='kitedit_') as d:
        d = Path(d); names = made(d); out = []
        for rel in dict.fromkeys(names):
            p = STAGE / 'overlay' / rel; old = get(p); new = get(d / 'overlay' / rel)
            if old is not None: (INPUT / rel).parent.mkdir(parents=True, exist_ok=True); (INPUT / rel).write_bytes(old)
            p.parent.mkdir(parents=True, exist_ok=True); p.write_bytes(new); out.append((rel, sha(old), sha(new)))
        if (d / 'kitedit_loc_rows').is_dir(): shutil.copytree(d / 'kitedit_loc_rows', ROWS, dirs_exist_ok=True)
        CHANGES.write_text('path\tbefore\tafter\n' + ''.join('\t'.join(r) + '\n' for r in out), encoding='utf-8', newline='\n')
    print('kitedit: %d files' % len(out))


def judge():
    """[faults]"""
    bad = []; done = {r[0]: r for r in rows()}; keep = {}
    if not done and mk_edit.all_edited(): return ['E1 there are edits, but the layer has not run']
    try:
        for rel, before, _ in done.values():                       # the stage as it was before this layer, for a moment
            p = STAGE / 'overlay' / rel; keep[p] = get(p)
            if before == '-': p.unlink(missing_ok=True)
            else: p.write_bytes(get(INPUT / rel) or b'')
        with tempfile.TemporaryDirectory(prefix='kitedit_') as d:
            names = made(Path(d)); want = {rel: get(Path(d) / 'overlay' / rel) for rel in names}
    finally:
        for p, b in keep.items():
            if b is None: p.unlink(missing_ok=True)
            else: p.write_bytes(b)
    for rel, b in want.items():
        if get(STAGE / 'overlay' / rel) != b: bad.append('E1 %s: the overlay holds something else' % rel)
    for rel in set(done) - set(want): bad.append('E3 %s: changed, but no edit names it' % rel)
    look_at(STAGE)
    for js in mk_edit.all_edited(): bad += ['E2 %s: %s' % (js['id'], b) for b in mk_edit.proof(mk_scene.load(js['id'], edits=False), js['edits'])]
    return bad


def run_checks(plant=False):
    bad = judge()
    if hasattr(sys.stdout, 'reconfigure'): sys.stdout.reconfigure(encoding='utf-8', errors='replace')          # a Windows console
    for b in bad: print('  FAIL', b)
    if plant and rows():
        for rel, _, _ in rows()[:3]:
            p = STAGE / 'overlay' / rel; b = p.read_bytes()
            try: p.write_bytes(b[:-1] + bytes([b[-1] ^ 1])); hit = any(rel in x for x in judge())
            finally: p.write_bytes(b)
            print('  plant: one byte of %s: %s' % (rel, 'caught' if hit else 'NOT CAUGHT')); bad += [] if hit else ['plant']
    print('kitedit: %s (%d missions with edits, %d files)' % ('FAIL' if bad else 'PASS', len(mk_edit.all_edited()), len(rows()))); return 1 if bad else 0


if __name__ == '__main__':
    if '--revert' in sys.argv: revert(); sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
