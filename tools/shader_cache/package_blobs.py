"""package_blobs.py - the finished shader blobs (.cso) of a Windows package belong to the shader texts beside them. By content, never by a file date.

Why (24.12): 14 patched .hlsl (foliage sway, ship gloss) of a copied package were older by file date than the .cso of the texts before them; the renderer took
the newer file: the palms stood still. Now a blob is named by the text it was made from, <file>.<key>.cso, key = sc::key of shader_cache.inl (text as the
renderer hands it to the compiler, target, entry point, flags): compileByText in bsp_r4host.cpp. A shader without its blob is compiled at its first use and
kept in the user's cache, so a package that lacks them is slow at first, not wrong; this tool gives a package all of them.

  package_blobs.py check FOLDER             names every .cso that is not of its .hlsl, every shader without a blob, every leftover. Blobs with the old names
                                            (x.hlsl.cso) are judged by their bytes: the text is compiled again (20 s). FOLDER: a package, or its analysis folder
  package_blobs.py stage FOLDER [--jobs N]  makes the blobs that are missing (about 20 s for all) and takes out every other .cso of the cso folders
  package_blobs.py keys FOLDER NEED.tsv     the keys made here = the keys the renderer itself asked for (need.tsv of dump.py, made by the C++)
  package_blobs.py selftest [FOLDER]        a small package (texts of FOLDER, else local.json "shaders"): stage, check, plants
pack_player.py stages and checks every package. The patches of compileCached are read out of bsp_r4host.cpp; a new one this tool does not know is an error.
Last line: PACKAGE BLOBS PASS | FAIL (N). Exit 0 / 1."""
import json, os, re, shutil, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
from hlsl import O3, STRICT, Refused, compile_hlsl, fnv, keys, whole
HOST = os.path.join(REPO, 'src/x64/renderer/src/host_dx11')
FOLDERS = ('cso', 'cso_v4', 'cso_int', 'cso_thin')
BY_TEXT = re.compile(r'(.+)\.([0-9a-f]{16})\.cso$')
OLD_VARIANT = '__%016x' % fnv(b'v1|NORMAL0int4')   # the variants' names of before: by the vertex format only


class Host:
    """what compileCached and vsVariant do to a text, read from the C++ (latin-1 in and out: the bytes stay)"""
    PLANE = 0x8141922018ed1739   # the code of shadowPlaneFile and shadowPlane without its texts
    KNOWN = (r'std::string source = ps \? readText\(g_analysis / "shaders_sm5" / file\) : vsText\(file\);', r'if \(ps\) source = patchAlphaTest\(std::move\(source\)\);', r'if \(skirt && !fogSkirtPatch\(source\)\) Log\(.*',
             # shadow_plane (shimmer8, 25.12): def shadow_plane below
             r'if \(ps && shadowPlaneFile\(file\) && source\.find\("\.SampleCmpLevelZero\("\) != std::string::npos && !shadowPlane\(source\)\)',
             r'if \(ps\) depthPackApply\(source, file\);', r'const auto at = source\.find\("OUT\.oC0 = oC0;"\);', r'if \(at == std::string::npos\) .*return \{\}; \}',
             r'source\.insert\(at, "oC0\.w = saturate\(oC0\.w\); "\);', r'(?:return|ComPtr<ID3DBlob> b =) compileByText\(ps \? "cso_v4" : "cso", file, source, target, file\);',
             # lookrender (25.12): look_smoke / look_terrain are Off by default (0 = the text below); Low / High are compiled at their first use and kept by their text
             r'if \(smoke\) \{ std::string why; if \(looksmoke::apply\(file, source, smoke, &why\)\) .*',
             # sky_clouds (25.12): the 4 sky box texts of level Low / High are compiled at the first start and kept by their text, as the looks above; the blobs brought here are the stock texts
             r'if \(clouds\) \{ std::string why; if \(sky::apply\(file, source, clouds, &why\)\) .*',
             r'if \(!\(ps \? lookt::patch\(source, file, look, err\) : lookt::patchVs\(source, err\)\)\) .*')

    def __init__(self, cpp=None):
        cpp = cpp or open(os.path.join(HOST, 'bsp_r4host.cpp'), encoding='utf-8').read(); g = lambda p, n=1: self.need(re.search(p, cpp, re.S), p)[n]
        body = g(r'static ComPtr<ID3DBlob> compileCached\([^\n]*\{\n(.*?)\n\}'); q = lambda s: s.encode().decode('unicode_escape')
        odd = [x.strip() for x in body.split('\n') if re.search(r'\bsource\b', x.split('//')[0]) and not any(re.fullmatch(k + r'(\s*//.*)?', x.strip()) for k in self.KNOWN)]
        if odd:
            raise SystemExit('package_blobs: compileCached changes the text in a way this tool does not know (class Host): %s\nPACKAGE BLOBS FAIL (1)' % odd[0])
        g(r'kSrcFlags = D3DCOMPILE_OPTIMIZATION_LEVEL3 \| D3DCOMPILE_ENABLE_STRICTNESS;', 0)
        alpha = r'patchAlphaTest\(std::string s\) \{\s*static const std::string from = "((?:\\.|[^"\\])*)", to = "((?:\\.|[^"\\])*)";'
        self.alpha = q(g(alpha)), q(g(alpha, 2))
        self.skirt = q(g(r'kSkirtAnchor = "([^"]*)"')), q(g(r's\.replace\(at, strlen\(kSkirtAnchor\), "([^"]*)"\)')); self.skirted = re.findall(r'file == "([^"]+)"', g(r'static bool fogSkirtFile\((.*?)\n'))
        self.cover = q(g(r'source\.insert\(at, "([^"]*)"\)')); self.covered = re.findall(r'file == "(airfield[^"]+)"', body)
        self.vs = self.from_w(cpp); self.depth = None; self.plane = self.shadow_plane(cpp) if 'shadowPlane(source)' in body else None
        if 'depthPackApply' in body:   # horizonline: its check has the same rule
            sys.path.insert(0, os.path.join(REPO, 'tools/checks')); import depth_pack; rule = depth_pack.rule(cpp)
            self.depth = lambda s: (depth_pack.patch(s, rule) or s) if depth_pack.packs(s, rule) else s

    def from_w(self, cpp):
        """depthFromW (shimmer7, 25.12): pattern and added line are read out of the C++; the added line is a sum of texts and of the names in, r, z, w"""
        self.need(re.search(r'static std::string vsText\(const std::string& file\) \{ std::string s = readText\([^;]*\); depthFromW\(s\); return s; \}', cpp), 'vsText')
        m = self.need(re.search(r'static bool depthFromW\(std::string& s\) \{\n +static const std::regex re\(R"\((.*?)\)"\);\n(.*?)\n +s\.insert\(m\.position\(0\) \+ m\.length\(0\), (.*?")\);\n +return true;', cpp, re.S), 'depthFromW')
        self.need(re.search(r'in = m\[1\], r = m\[2\], z = "C\[" \+ m\[4\]\.str\(\) \+ "\]", w = "C\[" \+ m\[5\]\.str\(\) \+ "\]";', m[2]), 'the names of depthFromW')
        parts = re.findall(r'"((?:\\.|[^"\\])*)"|\b(in|r|z|w)\b', m[3]); pat = re.compile(m[1])
        self.need(re.fullmatch(r'\s*(?:"(?:\\.|[^"\\])*"|in|r|z|w)(?:\s*\+\s*(?:"(?:\\.|[^"\\])*"|in|r|z|w))*\s*', m[3]) or None, 'the line of depthFromW')

        def patch(s):
            x = pat.search(s)
            if not x:
                return s
            v = {'in': x[1], 'r': x[2], 'z': 'C[%s]' % x[4], 'w': 'C[%s]' % x[5]}
            return s[:x.end()] + ''.join(v[n] if n else t.encode().decode('unicode_escape') for t, n in parts) + s[x.end():]
        return patch

    def shadow_plane(self, cpp):
        """shadowPlaneFile + shadowPlane (shimmer8, 25.12) line by line; every text that is put in is read out of the C++, a function with other code than this one is an error"""
        code = self.need(re.search(r'static bool shadowPlaneFile\(.*?\n\}\nstatic bool shadowPlane\(std::string& s\) \{\n.*?\n\}\n', cpp, re.S), 'shadowPlane')[0]
        lit = re.compile(r'"((?:\\.|[^"\\])*)"'); bones = fnv(re.sub(r'\s+', ' ', lit.sub('""', re.sub(r'//[^\n"]*\n', '\n', code))).encode())
        self.need(bones == self.PLANE or None, 'the steps of shadowPlane: %016x' % bones)
        q = lambda s: s.encode().decode('unicode_escape'); between = lambda a, b: [q(x) for x in lit.findall(code[code.index(a):code.index(b, code.index(a))])]
        stay = between('for (const char* k :', '})'); lin = between('line = ', ';\n'); new = between('s.replace(at, len,', ');\n')[0]
        slopes = between('s.insert(clip,', ';\n')
        pieces = [q(m[1]) if m[1] is not None else None for m in re.finditer(r'"((?:\\.|[^"\\])*)"|\bslot\b', code[code.index('s.insert(fn,'):code.index('    return true;', code.index('s.insert(fn,'))])]

        def patch(file, s):
            n = file.find('6T3.pso'); cmp = s.find('.SampleCmpLevelZero(S')
            if n < 0 or re.search('[0-9]', file).start() != n or file.startswith(tuple(stay)) or '.SampleCmpLevelZero(' not in s or cmp <= 0:
                return s
            slot = s[cmp - 1]; line = slot.join(lin); at, clip, fun = s.find(line), s.find('    clip('), s.find('PSOUT main(')
            if min(at, clip, fun) < 0 or fun > clip:
                return s
            end, p, a = [], [], s.find(' r1.yz = (v', clip)
            while 0 <= a < at:
                b, c = s.find(' r2.z = (v', a), s.find(' r1.w = (v', a)
                if len(p) == 4 or b < 0 or c < 0 or b > c or c > a + 160 or s[a + 21] != ';' or s[b + 19] != ';' or s[c + 19] != ';':
                    return s
                p.append('float3(%s / %s, %s)' % (s[a + 9:a + 21], s[c + 8:c + 19], s[b + 8:b + 19])); end.append(c + 20); a = s.find(' r1.yz = (v', a + 1)
            if len(p) != 4:
                return s
            s = s[:at] + new + s[at + len(line):]
            for i in (3, 2, 1, 0):
                s = s[:end[i]] + ' shc_ = %d;' % i + s[end[i]:]
            top = '    int shc_ = 0;' + ''.join(' const float3 sh%d_ = %s;' % (i, p[i]) for i in range(4)) + ''.join(slopes)
            s = s[:clip] + top + s[clip:]
            return s[:fun] + ''.join(slot if x is None else x for x in pieces) + s[fun:]
        return patch

    @staticmethod
    def need(m, what):
        if not m:
            raise SystemExit('package_blobs: bsp_r4host.cpp is not what this tool knows (%s)\nPACKAGE BLOBS FAIL (1)' % what)
        return m

    def text(self, file, raw):
        s = raw.decode('latin-1')
        if '.pso.' in file:
            if self.depth:
                s = self.depth(s)
            if 'oC0.w' in s:
                s = s.replace(*self.alpha, 1)
            if self.plane:
                s = self.plane(file, s)
            if file in self.skirted:
                s = s.replace(*self.skirt, 1)
            if file in self.covered:
                s = s.replace('OUT.oC0 = oC0;', self.cover + 'OUT.oC0 = oC0;', 1)
        else:
            s = self.vs(s)
        return s.encode('latin-1')

    @staticmethod
    def variant(raw):
        """vsVariant, normal as whole numbers: the vertex format of the bushes (shader_sweep.inl: the only one of the game)"""
        return re.sub(rb'float4 (v\d+) : NORMAL0;', rb'int4 \1 : NORMAL0;', raw)


def sm5(folder):
    for d in ('', 'shaders_sm5', 'bin/renderer/analysis/shaders_sm5', 'BSP64/bin/renderer/analysis/shaders_sm5'):
        p = os.path.join(folder, d)
        if os.path.isfile(os.path.join(p, 'ship0F3.pso.hlsl')):
            return p
    raise SystemExit('package_blobs: no shaders_sm5 with ship0F3.pso.hlsl in %s' % folder)


def wanted(d, host=None):
    """{(folder, file): (key, text, target)} of the blobs a package brings"""
    host = host or Host(); out = {}
    for f in sorted(os.listdir(d)):
        if f.endswith(('.pso.hlsl', '.vso.hlsl')):
            with open(os.path.join(d, f), 'rb') as h:
                raw = h.read()
            ps = f.endswith('.pso.hlsl'); out['cso_v4' if ps else 'cso', f] = host.text(f, raw), 'ps_5_0' if ps else 'vs_5_0'
            if f.startswith('bush') and not ps and b' : NORMAL0;' in raw:
                out['cso_int', f[:-5]] = host.variant(host.text(f, raw)), 'vs_5_0'
    return {n: (k, *v) for (n, v), k in zip(out.items(), keys(list(out.values())))}


def compile_all(todo, jobs):
    """{name: bytes, or the compiler's words}"""
    def one(v):
        try:
            return compile_hlsl(v[1], 'main', v[2], O3 | STRICT)
        except Refused as e:
            return str(e)
    with ThreadPoolExecutor(jobs) as pool:
        return dict(zip(todo, pool.map(one, todo.values())))


def files(d):
    return [(s, f) for s in FOLDERS if os.path.isdir(os.path.join(d, s)) for f in sorted(os.listdir(os.path.join(d, s)))]


def data(d, s, f):
    with open(os.path.join(d, s, f), 'rb') as h:
        return h.read()


def check(folder, jobs=4, host=None):
    """[faults]; prints nothing"""
    d = sm5(folder); host = host or Host(); want = wanted(d, host); bad = []; seen = set(); old = {}; left = 0
    for s, f in files(d):
        m = BY_TEXT.match(f); n = (s, m[1]) if m else None
        if m and n not in want:
            bad.append('LEFTOVER %s/%s: no shader of this package' % (s, f))
        elif m and want[n][0] != m[2]:
            bad.append('STALE %s/%s: made from another text of %s (now %s)' % (s, f, m[1], want[n][0]))
        elif m:
            seen.add(n)
            if not whole(data(d, s, f)):
                bad.append('DAMAGED %s/%s: not a whole DXBC file' % (s, f))
        else:
            o = re.fullmatch(r'(.+\.hlsl)\.cso(\.coverage1|\.skirt1)?', f); n = (s, o[1]) if o else (s, f[:-4].replace(OLD_VARIANT, ''))
            suffix = '.coverage1' if n[1] in host.covered else '.skirt1' if n[1] in host.skirted else None   # the names compileCached opened before 24.12
            if n in want and (o and o[2] == suffix or f.endswith(OLD_VARIANT + '.cso')):
                old[n] = f, data(d, s, f)
            else:
                left += 1   # the viewer's cso/*.pso, a name of before a patch, copies of an installer: no renderer opens them
    made = compile_all({n: want[n] for n in old}, jobs)
    for n, (f, blob) in sorted(old.items()):
        if made[n] != blob:
            bad.append('STALE %s/%s: not what %s compiles to' % (n[0], f, n[1]))
    if old or left:
        bad.append('OLD NAMES: %d blobs are named without their text (%d of them right), %d other files: stage this package' % (len(old), sum(made[n] == b for n, (_f, b) in old.items()), left))
    miss = sorted(n for n in want if n not in seen and n not in old)
    if miss:
        bad.append('MISSING %d of %d shaders have no blob (compiled at the first start): %s' % (len(miss), len(want), ' '.join('/'.join(n) for n in miss[:8]) + (' ..' if len(miss) > 8 else '')))
    return bad


def stage(folder, jobs=4, host=None):
    """(made, kept, taken out); a text the compiler refuses ends it"""
    d = sm5(folder); home = next((json.load(open(p)).get('shaders') for p in (os.path.join(REPO, 'local.json'), 'C:/BSP/BSP_Source/local.json') if os.path.isfile(p)), None)
    if home and os.path.exists(home) and os.path.samefile(d, os.path.join(home, 'shaders_sm5')):
        raise SystemExit('package_blobs: %s is the stock shader folder (its cso belong to the viewer): stage a package' % d)
    want = wanted(d, host); have = {}
    for n, (k, _t, _p) in want.items():
        p = os.path.join(d, n[0], '%s.%s.cso' % (n[1], k))
        if os.path.isfile(p):
            with open(p, 'rb') as h:
                if whole(h.read()):
                    have[n] = p
    made = compile_all({n: v for n, v in want.items() if n not in have}, jobs); no = ['%s: %s' % ('/'.join(n), b) for n, b in made.items() if isinstance(b, str)]
    if no:
        raise SystemExit('package_blobs: the compiler refuses %d shaders: %s' % (len(no), no[0]))
    for n, b in made.items():
        p = os.path.join(d, n[0], '%s.%s.cso' % (n[1], want[n][0])); os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p + '.new', 'wb') as h:
            h.write(b)
        os.replace(p + '.new', p); have[n] = p
    keep = {os.path.normcase(os.path.abspath(p)) for p in have.values()}; out = [p for s, f in files(d) for p in [os.path.join(d, s, f)] if os.path.normcase(os.path.abspath(p)) not in keep]
    for p in out:
        os.remove('\\\\?\\' + os.path.abspath(p))   # an installer's copies of copies (x.cso.__pre_sync.__pre_sync..) are longer than 260 letters
    return len(made), len(have) - len(made), len(out)


def same_keys(folder, need):
    """the renderer's own list (BSP_SHADER_NEED of a sweep) has every key made here"""
    asked = {}
    for ln in open(need, encoding='utf-8'):
        c = ln.rstrip('\n').split('\t')
        if len(c) > 6 and c[0][0] != '#':
            asked.setdefault(c[1], set()).add(c[0])
    bad = []; want = wanted(sm5(folder))
    for (s, f), (k, _t, _p) in want.items():
        name = f + '|NORMAL0int4' if s == 'cso_int' else f
        if k not in asked.get(name, ()):
            bad.append('%s: key %s here, %s asked for by the renderer' % (name, k, ' '.join(sorted(asked.get(name, ['nothing'])))))
    return bad, len(want)


def dates(sources):
    """a file date may name the user's cache folder of this build, nothing else"""
    bad = []
    for f, t in sources.items():
        for m in re.finditer(r'last_write_time\(([^,)]*)', re.sub(r'(?m)//.*$', '', t)):
            if m[1] != 'exe':
                bad.append('%s: last_write_time(%s): a blob is chosen by its text, not by a date' % (f, m[1]))
    return bad


def selftest(folder):
    src = sm5(folder); fails = []

    def said(ok, what, note=''):
        print('%s %s%s' % ('ok  ' if ok else 'FAIL', what, ' -> ' + note if note else '')); fails.extend([] if ok else [what])
    host = {f: open(os.path.join(HOST, f), encoding='utf-8', errors='replace').read() for f in os.listdir(HOST) if f.endswith(('.cpp', '.inl'))}
    bad = dates(host); said(not bad, 'no blob of the renderer is chosen by a file date', ' '.join(bad[:1]))
    bad = dates({'x.inl': 'if (fs::last_write_time(cache, ec) >= fs::last_write_time(src, ec)) return b;'}); said(bool(bad), 'plant: a blob chosen by its date', ' '.join(bad[:1]))
    try:
        Host(host['bsp_r4host.cpp'].replace('    if (airfield) {', '    source += "x";\n    if (airfield) {', 1)); said(False, 'plant: a new patch in compileCached')
    except SystemExit as e:
        said('does not know' in str(e), 'plant: a new patch in compileCached', str(e).split('\n')[0][:110])
    ship = open(os.path.join(src, 'ship0T3.vso.hlsl'), 'rb').read(); said(b'one rounding' in Host(host['bsp_r4host.cpp']).text('ship0T3.vso.hlsl', ship), 'a vertex shader carries the depth from w')
    try:
        Host(host['bsp_r4host.cpp'].replace('depthFromW(s); return s; }', 'depthFromW(s); s += "x"; return s; }', 1)); said(False, 'plant: a new patch in vsText')
    except SystemExit as e:
        said('vsText' in str(e), 'plant: a new patch in vsText', str(e).split('\n')[0][:110])
    tmp = tempfile.mkdtemp(prefix='blobs_')
    try:
        d = os.path.join(tmp, 'shaders_sm5'); os.makedirs(d); some = ['ship0F3.pso.hlsl', 'ship0T3.vso.hlsl', 'bush0T3.vso.hlsl', 'airfield0T3.pso.hlsl', 'fogsurface0F3.pso.hlsl']
        for f in some:
            shutil.copyfile(os.path.join(src, f), os.path.join(d, f))
        stage(tmp); bad = check(tmp); said(not bad, 'a staged package', ' '.join(bad[:1])); before = set(files(d))
        future = os.path.join(d, *next(x for x in before if x[1].startswith('bush') and x[0] == 'cso')); os.utime(future, (4e9, 4e9))
        with open(os.path.join(d, 'bush0T3.vso.hlsl'), 'ab') as h:
            h.write(b'// changed\n')
        os.utime(os.path.join(d, 'bush0T3.vso.hlsl'), (1e9, 1e9))
        bad = check(tmp); said(any(b.startswith('STALE cso/bush0T3') for b in bad) and any(b.startswith('STALE cso_int/bush0T3') for b in bad), 'plant: the text changed, its blobs newer by date (the fault of 24.12)', bad[0] if bad else '')
        made = stage(tmp); bad = check(tmp); said(made == (2, len(some) - 1, 2) and not bad, 'staged again: only the changed shader is compiled', 'made %d, kept %d, out %d' % made)
        v = next(x for x in files(d) if x[0] == 'cso_v4' and x[1].startswith('ship0F3')); p = os.path.join(d, *v); b = open(p, 'rb').read()
        open(p, 'wb').write(b[:-9]); bad = check(tmp); said(any('DAMAGED' in x for x in bad), 'plant: a blob cut short', bad[0] if bad else ''); os.remove(p)
        bad = check(tmp); said(any('MISSING 1 ' in x for x in bad), 'plant: a blob missing', bad[0] if bad else '')
        open(os.path.join(d, 'cso_v4', 'ship0F3.pso.hlsl.cso'), 'wb').write(b); bad = check(tmp); said(not any('STALE' in x for x in bad) and any('OLD NAMES: 1 ' in x for x in bad), 'an old name with the right bytes is no stale blob', bad[0] if bad else '')
        w = next(x for x in files(d) if x[0] == 'cso_v4' and x[1].startswith('airfield')); shutil.copyfile(os.path.join(d, *w), os.path.join(d, 'cso_v4', 'ship0F3.pso.hlsl.cso'))
        bad = check(tmp); said(any(x.startswith('STALE cso_v4/ship0F3') for x in bad), 'plant: an old name with other bytes', bad[0] if bad else '')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return fails


def main(a):
    jobs = int(a.pop(a.index('--jobs') + 1)) if '--jobs' in a else 4; a = [x for x in a if x != '--jobs']
    if not a or a[0] not in ('check', 'stage', 'keys', 'selftest') or len(a) < {'selftest': 1, 'keys': 3}.get(a[0], 2):
        print(__doc__); return 2
    if a[0] == 'stage':
        print('blobs: %d made, %d kept, %d files taken out' % stage(a[1], jobs)); bad = check(a[1], jobs)
    elif a[0] == 'keys':
        bad, n = same_keys(a[1], a[2]); print('%d keys compared' % n)
    elif a[0] == 'check':
        bad = check(a[1], jobs)
    else:
        bad = selftest(a[1] if len(a) > 1 else json.load(open(next(p for p in (os.path.join(REPO, 'local.json'), 'C:/BSP/BSP_Source/local.json') if os.path.isfile(p))))['shaders'])
    if a[0] != 'selftest':
        print('\n'.join('  ' + b for b in bad[:60]))
    print('PACKAGE BLOBS %s' % ('FAIL (%d)' % len(bad) if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
