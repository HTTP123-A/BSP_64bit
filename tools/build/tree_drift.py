# tree_drift.py [--list] [--root DIR] : compare src/game with src/game/vendor_map.tsv (the one-tree list of the player's source layout).
# ok (file and map row agree) / missing (a map row whose repository file is gone) / unmapped (a file of src/game with no map row)
# One path only (owner rule, 18/12): src/game holds the mapped files and the data of the build tools (KEEP below: src/game/exe = exe.tsv, its headers and baselines).
# Any other file is old (hybrid/32-bit) and belongs in src/_retired. Exit 1 when the tree or the map is missing or empty, or when a file is unmapped (and not KEEP) or a map row has no file.
# player.py names() runs this, so a stray file fails the build.
# Second check (owner rule 19/12, B10.91): a source file of the live renderer / d3d9 facade / imports (.cpp/.inl/.c of src/x64/renderer, src/x64/d3d9, src/x64/imports) must not exist a
# second time, under the same name, in src/ outside src/x64 (src/_retired and the shared headers of src/shared excepted; in src/game only host/renderer-family names): that is how src/platform/render/host_dx11/bsp_r4host.cpp drifted from the live one.
import collections, os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
if '--root' in sys.argv: R = os.path.abspath(sys.argv[sys.argv.index('--root') + 1]).replace('\\', '/')
T = R + '/src/game'; M = T + '/vendor_map.tsv'
files = set()
for dp, _, fs in os.walk(T):
    for f in fs: files.add(os.path.relpath(dp + '/' + f, R).replace('\\', '/'))
files.discard('src/game/vendor_map.tsv')
KEEP = ('src/game/exe/',)                                                  # data of tools/build (exe_names.py, name_generated.py, gen.py ...), not source of the player
if not files: sys.exit('tree_drift: no files under %s (nothing to scan)' % T)
if not os.path.isfile(M): sys.exit('tree_drift: %s is missing' % M)
mapped = {}
for line in open(M, encoding='utf-8'):
    if line.startswith('#') or not line.strip(): continue
    p = line.rstrip('\r\n').split('\t')
    if len(p) >= 2: mapped[p[1]] = p[0]
if not mapped: sys.exit('tree_drift: %s has no rows' % M)
res = collections.Counter(); rows = []
for g in sorted(mapped):
    if os.path.isfile(R + '/' + g): res['ok'] += 1
    else: res['missing'] += 1; rows.append(('missing', g))
for g in sorted(files - set(mapped)):
    if g.startswith(KEEP): res['kept'] += 1
    else: res['unmapped'] += 1; rows.append(('unmapped', g))
print(dict(res))
if '--list' in sys.argv:
    for c, g in rows: print(c, g)
for c, g in rows[:20]: print('tree_drift: %s %s' % (c, g))
if rows: sys.exit('tree_drift: %d unmapped/missing (move an old file with git mv to src/_retired/, add a new one to src/game/vendor_map.tsv)' % len(rows))
SRC_EXT = ('.cpp', '.inl', '.c')                                          # implementation files (a shared header copy in src/shared is deliberate and has its own checks)
LIVE_DIRS = ('src/x64/renderer', 'src/x64/d3d9', 'src/x64/imports')
SKIP_LIVE = ('src/x64/imports/films/bink64/',)                            # ffmpeg glue: common names (common.c ...) are not the renderer
NAMED = re.compile(r'^(bsp_r4|r4|imp_|au_|films32|facade|packet|ring|device|objects|short)', re.I)   # inside src/game only names of the host/renderer family count
def second_copies():
    live = {}
    for d in LIVE_DIRS:
        for dp, _, fs in os.walk(R + '/' + d):
            for f in fs:
                rel = os.path.relpath(dp + '/' + f, R).replace('\\', '/')
                if f.lower().endswith(SRC_EXT) and not rel.startswith(SKIP_LIVE): live.setdefault(f.lower(), rel)
    out = []
    for dp, ds, fs in os.walk(R + '/src'):
        rel = os.path.relpath(dp, R).replace('\\', '/')
        if rel in ('src/x64', 'src/_retired', 'src/shared'): ds[:] = []; continue
        for f in fs:
            if f.lower() in live and (not rel.startswith('src/game') or NAMED.match(f)): out.append((rel + '/' + f, live[f.lower()]))
    return out
dups = second_copies()
for a, b in dups[:20]: print('tree_drift: second copy of a live source: %s (live: %s)' % (a, b))
if dups: sys.exit('tree_drift: %d second copies of live renderer/d3d9/imports sources outside src/x64 (git mv them to src/_retired/ or delete the copy: one path only)' % len(dups))
sys.exit(0)
