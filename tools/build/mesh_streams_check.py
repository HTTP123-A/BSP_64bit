# mesh_streams_check.py [--limit N] [--section-limit N] [FOLDER|FILE ...] - every mesh of every .mmod: how many VertexStreams it has, which stream each
# Subset names (VertexStreamIndex), how many a Subset names. Fails (exit 1) when a mesh has more streams than --limit (default: kMaxVertexStreams of
# src/x64/clean/own/shared/limits.h), a Subset names a stream the mesh does not have, or a Subset names more than --section-limit (kMaxSectionStreams).
# The game skips such a mesh part now (render/geometry.cpp logs it); this check finds them before a player does. Default folder: assets/models.
# Chunk format: MOD\migrate\mmod\FORMAT.md (u32 nameLength, name, u32 payloadSize, payload; containers = fixed head + children).
import collections, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HEAD = {'MMOD': 4, 'Resource': 0, 'Mesh': 4, 'MatrixIndexedMesh': 4, 'SkinedMesh': 4}   # containers on the way to a Subset, and their head size
MESHES = ('mesh', 'matrixindexedmesh', 'skinedmesh')

def limit(name, default):
    p = os.path.join(ROOT, 'src/x64/clean/own/shared/limits.h')
    m = re.search(r'\b%s\s*=\s*(?:BSP_\w+\s*\?\s*)?(\d+)' % name, open(p).read()) if os.path.exists(p) else None
    m2 = re.search(r'#\s*define\s+BSP_MAX_VERTEX_STREAMS\s+(\d+)', open(p).read()) if name == 'kMaxVertexStreams' and os.path.exists(p) else None
    return int(m2[1]) if m2 else int(m[1]) if m else default

def chunks(data, at, end):
    while at + 8 <= end:
        n = struct.unpack_from('<I', data, at)[0]
        if n > 256 or at + 4 + n + 4 > end: return
        name = data[at + 4:at + 4 + n].decode('latin1'); size = struct.unpack_from('<I', data, at + 4 + n)[0]; body = at + 8 + n
        if body + size > end: return
        yield name, body, body + size
        at = body + size

def subset_head(data, body, end):                                           # u32 x5 + string shader
    if body + 24 > end: return None
    length = struct.unpack_from('<I', data, body + 20)[0]
    return body + 24 + length if body + 24 + length <= end else None

def shown(path):                                                            # a file on another drive (D:\BSP_work overlay) keeps its full path
    try: return os.path.relpath(path, ROOT)
    except ValueError: return path

def check_file(path, problems, counts):
    data = open(path, 'rb').read()
    top = list(chunks(data, 0, len(data)))
    if not top or top[0][0].upper() != 'MMOD': return False
    _, b, e = top[0]
    mesh_no = 0
    for name, rb, re_ in chunks(data, b + 4, e):
        if name.lower() != 'resource': continue
        for kind, mb, me in chunks(data, rb, re_):
            if kind.lower() not in MESHES: continue
            mesh_no += 1; streams = 0; subsets = []
            for child, cb, ce in chunks(data, mb + 4, me):
                low = child.lower()
                if low == 'vertexstream': streams += 1
                elif low == 'subset':
                    start = subset_head(data, cb, ce)
                    if start is None: subsets.append(None); continue
                    subsets.append([struct.unpack_from('<I', data, xb)[0] for x, xb, xe in chunks(data, start, ce) if x.lower() == 'vertexstreamindex' and xe - xb >= 4])
            counts['streams'][streams] += 1
            where = '%s mesh %d (%s)' % (shown(path), mesh_no, kind)
            if streams > LIMIT: problems.append('%s: %d VertexStreams, limit %d' % (where, streams, LIMIT))
            for i, used in enumerate(subsets):
                if used is None: counts['broken subsets'][where] += 1; continue
                counts['per subset'][len(used)] += 1
                if len(used) > SECTION: problems.append('%s subset %d: names %d streams, limit %d' % (where, i, len(used), SECTION))
                bad = [s for s in used if s >= streams]
                if bad: problems.append('%s subset %d: VertexStreamIndex %s but the mesh has %d streams' % (where, i, bad, streams))
    return True

if __name__ == '__main__':
    a = sys.argv[1:]
    def option(flag, default):
        if flag in a: i = a.index(flag); v = int(a[i + 1]); del a[i:i + 2]; return v
        return default
    LIMIT = option('--limit', limit('kMaxVertexStreams', 6)); SECTION = option('--section-limit', limit('kMaxSectionStreams', 4))
    # no folder given (the check pool, B20.9): the tree's assets/models and the source models, those that exist here (a data overlay: give its folder, e.g. D:/BSP_work/b209/data_B209/overlay);
    # env BSP_MODEL_DIRS (';'-separated) replaces the list
    known = os.environ.get('BSP_MODEL_DIRS', '').split(';') if os.environ.get('BSP_MODEL_DIRS') else [os.path.join(ROOT, 'assets/models'), 'C:/BSP/BSP_Source/assets/models']
    targets = a or [d for d in known if d and os.path.isdir(d)]
    files = []
    for t in targets:
        if os.path.isfile(t): files.append(t)
        else: files += [os.path.join(d, f) for d, _, fs in os.walk(t) for f in fs if f.lower().endswith('.mmod')]
    problems = []; counts = {'streams': collections.Counter(), 'per subset': collections.Counter(), 'broken subsets': collections.Counter()}; mmod = 0
    for f in sorted(files): mmod += check_file(f, problems, counts)
    print('mesh_streams_check: %d files, %d MMOD files, limit %d streams per mesh, %d per subset' % (len(files), mmod, LIMIT, SECTION))
    print('  meshes by stream count:', dict(sorted(counts['streams'].items())))
    print('  subsets by streams named:', dict(sorted(counts['per subset'].items())))
    if counts['broken subsets']: print('  subsets with a broken head (skipped):', dict(counts['broken subsets']))
    for p in problems[:50]: print('  PROBLEM', p)
    print('mesh_streams_check: %s, %d problems' % ('FAIL' if problems else 'PASS', len(problems)))
    sys.exit(1 if problems else 0)
