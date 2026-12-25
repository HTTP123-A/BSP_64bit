# terrain_look.py - check of [v] look_terrain (lookrender 23.12; src/x64/renderer/src/host_dx11/bsp_r4host_look_terrain.inl): the text patch of the
# main-view terrain pixel shaders (bterrain0 / bterrain2b0 / bterrain2c0, T3 and F3) that compileCached applies at level 1 (Low) and 2 (High).
#   1. the patch: this script rebuilds it from the .inl's own constants (kTargets, kCbOld / kCbNew, kFogRe, kClipRe, kFuncs) and, with --cxx (default
#      when MSVC is installed), also runs the .inl's C++ patch() / levelFor() (cl.exe, a scratch harness): the two texts must be the same byte for byte;
#   2. the inputs the .inl names (position - eye, world height) are the ones the stock VS writes (lines asserted in the .vso texts);
#   3. D3DCompile (d3dcompiler_47, ps_5_0, OPTIMIZATION_LEVEL3 | ENABLE_STRICTNESS, as compileSrc) of levels 0 / 1 / 2 of every target, after
#      patchAlphaTest (as compileCached); level 0 must be the stock blob byte for byte (and its text the stock text);
#   4. plants: (a) the level gate broken (level 0 patched like level 1) -> text and blob differ from stock, must be caught; (b) a wrong
#      position input in kTargets -> the VS assertion must fail; (c) a target text without its fog lines -> patch() must refuse (no half patch);
#   5. instruction slots (D3DDisassemble) per target and level.
#   6. look_dlss 24/12, what stands on the land (trees, houses: kVsTargets, patchVs): same text / blob checks for the vertex shaders; the haze formula
#      is the ground's (else trees float as dark dots on a pale shore); every main-view VS with the game's fog is a target or named in NOT_LAND;
#      plants: (d) another scale height in the VS haze, (e) a family missing from kVsTargets, (f) vsVariant (integer normals: bushes) without the patch.
#   python -B tools/checks/terrain_look.py [--sm5 DIR] [--no-cxx]     exit 0 = ok
# Stock texts: --sm5, else <BSP_GAME_EXE>/../shaders/shaders_sm5, else C:/BSP/BSP_Source/assets/shaders/shaders_sm5 (read only).
import ctypes as c, glob, os, re, subprocess, sys, tempfile
from types import SimpleNamespace as NS
c.windll.kernel32.SetErrorMode(3)
c.windll.kernel32.SetPriorityClass(c.windll.kernel32.GetCurrentProcess(), 0x40)   # idle
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
HOST = os.path.join(R, 'src/x64/renderer/src/host_dx11')
INL = os.path.join(HOST, 'bsp_r4host_look_terrain.inl')
if '--sm5' in sys.argv: SM5 = sys.argv[sys.argv.index('--sm5') + 1]
elif os.environ.get('BSP_GAME_EXE'): SM5 = os.path.join(os.path.dirname(os.path.dirname(os.environ['BSP_GAME_EXE'])), 'shaders', 'shaders_sm5')
else: SM5 = 'C:/BSP/BSP_Source/assets/shaders/shaders_sm5'
TMP = os.environ.get('TEMP') or tempfile.gettempdir()
bad = []
DUMP = sys.argv[sys.argv.index('--dump') + 1] if '--dump' in sys.argv else None   # --dump DIR: the Low / High blobs as Linux shader cache entries
dump_texts = []   # (file, level, the patched text as compileCached makes it from the shipped bytes)

# ---- the .inl's constants
inl = open(INL, encoding='utf-8').read()
def raw(name, delim):
    m = re.search(r'static const char %s\[\] = R"%s\((.*?)\)%s";' % (name, delim, delim), inl, re.S); assert m, name; return m[1]
def lit(name):
    m = re.search(r'static const char %s\[\] = "((?:[^"\\]|\\.)*)";' % name, inl); assert m, name
    assert '\\' not in m[1], name + ': escapes not handled'; return m[1]
FOG_RE, CLIP_RE, FUNCS = raw('kFogRe', 'RE'), raw('kClipRe', 'RE'), raw('kFuncs', 'HLSL')
CB_OLD, CB_NEW, INS = lit('kCbOld'), lit('kCbNew'), lit('kInsertBefore')
TARGETS = dict(re.findall(r'\{"(bterrain\w+)", "(v\d\.\w+)"\}', re.search(r'kTargets\[\]\[2\] = \{(.*?)\};', inl)[1]))
assert set(TARGETS) == {'bterrain0', 'bterrain2b0', 'bterrain2c0'}, TARGETS
FILES = ['%s%s3.pso.hlsl' % (t, k) for t in TARGETS for k in 'TF']

VS_TARGETS = re.findall(r'"(\w+)"', re.search(r'kVsTargets\[\] = \{(.*?)\};', inl, re.S)[1])
VS_REL, VS_FOG, VS_FUNC = raw('kVsRelRe', 'RE'), raw('kVsFogRe', 'RE'), raw('kVsFunc', 'HLSL')
VFILES = ['%s%s3.vso.hlsl' % (t, k) for t in VS_TARGETS for k in 'TF']
isvs = lambda f: '.vso' in f
def haze_errors(vsfunc):   # the haze of the VS = the haze of the ground (same mean density, same exponent)
    e = []
    od = 'float od = h > 1.0 ? (1.0 - exp(-h * (1.0 / 700.0))) * (700.0 / h) : 1.0;'
    for w, t in (('ground', FUNCS), ('objects', vsfunc)):
        if t.count(od) != 1 or t.count('float h = max(wy, 0.0);') != 1: e.append('%s: haze density is not "%s"' % (w, od))
    if 'float a = 1.0 - exp(-d * od * hz);' not in FUNCS: e.append('ground: haze amount changed')
    if 'return 1.0 - (1.0 - fog) * exp(-length(rel) * od * hz);' not in vsfunc: e.append('objects: haze amount changed')
    return e
# main-view (mode 0) VS with the game's fog that are NOT on the land: ships, planes and their parts, the sea, the sky, effects, HUD / map, people
NOT_LAND = re.compile(r'(airplane\w*|alphachannel|cloud_\w+|decal|pimpdecal|dolphin|flag|gun\w*|map_\w+|noshadow\w*|ocean\w*|particle\w+|rope\w*|rotor\w+|ship\w*|shore|'
                      r'skined|soldier|textured|textured_editor|texturedalpha|texturedindexed|texturedvc|texturedvc_editor|texturedvcindexed|waterfall|\w+_editor)0$')
def cover_errors(targets):
    e = []
    for p in sorted(glob.glob(os.path.join(SM5, '*T3.vso.hlsl'))):
        n = os.path.basename(p)[:-len('T3.vso.hlsl')]
        if not n.endswith('0') or n.startswith('bterrain') or n in targets or NOT_LAND.match(n): continue
        if 'C[35].' in open(p).read(): e.append('%s: has the game fog, is neither in kVsTargets nor in NOT_LAND' % n)
    return e
bad += haze_errors(VS_FUNC) + cover_errors(VS_TARGETS)

# patchAlphaTest of bsp_r4host.cpp (compileCached runs it on every PS before the look patch)
host = open(os.path.join(HOST, 'bsp_r4host.cpp'), encoding='utf-8').read()
m = re.search(r'static const std::string from = "([^"]+)", to = "([^"]+)";', host); assert m, 'patchAlphaTest not found'
AT_FROM, AT_TO = m[1], m[2]
def alpha_test(s): return s.replace(AT_FROM, AT_TO, 1) if AT_FROM in s and 'oC0.w' in s else s

def patch(s, file, level, targets=TARGETS):   # = lookt::patch (None = refused)
    key = file.split('.')[0][:-2]
    if key not in targets or level <= 0: return s
    rel = targets[key]
    if s.count(CB_OLD) != 1: return None
    ins = s.find(INS)
    fog = list(re.finditer(FOG_RE, s)); clip = list(re.finditer(CLIP_RE, s))
    if ins < 0 or len(fog) != 1 or len(clip) != 1: return None
    f = fog[0]
    if '    %s.xyz = (%s.xyzw * %s.xyzw).xyz;\n' % (f[6], f[2], f[3]) not in s: return None
    cb = s.find(CB_OLD)
    if not (cb < ins < f.start()): return None
    call = '\n    %s.xyz = lt_shade(%s.xyz, %s.xyz, %s.xyz, %s.x, %s, %s.%s);   // look_terrain (stock: lerp(albedo * light, fog colour, fog))\n' % (
        f[1], f[2], f[3], f[4], f[5], rel, clip[0][1], clip[0][2])
    return s[:cb] + CB_NEW + s[cb + len(CB_OLD):ins] + '#define LT_LEVEL %d\n' % level + FUNCS + s[ins:f.start()] + call + s[f.end():]

def patch_vs(s):   # = lookt::patchVs (None = refused)
    a = list(re.finditer(VS_REL, s)); b = list(re.finditer(VS_FOG, s)); ins = s.find(INS)
    if len(a) != 1 or len(b) != 1 or ins < 0 or not (ins < a[0].end() <= b[0].start() + 1): return None
    w, o = a[0][2], '%s.%s' % (b[0][1], b[0][2])
    return (s[:ins] + VS_FUNC + s[ins:a[0].end()] + '    const float3 lt_rel = %s.xyz - C[6].xyz; const float lt_wy = %s.y;   // look_terrain\n' % (w, w) +
            s[a[0].end():b[0].end()] + "    %s = lt_fog(%s, lt_rel, lt_wy, g_fix.z);   // look_terrain (stock: the game's fog only)\n" % (o, o) + s[b[0].end():])

# ---- 2. the inputs against the stock VS: (VS lines that must be there, PS register of the output)
VS_EVIDENCE = {
    'bterrain0':   (['r0.xyz = (r5.xyzw + (-C[6].xyzw)).xyz;', 'o3.yzw = (r0.xxyz).yzw;', 'OUT.t2 = o3;', 'o6.z = (r5.yyyy).z;', 'OUT.t5 = o6;'], 'v2.yzw', 'v5.z'),
    'bterrain2b0': (['r0.xyz = (r2.xyzw + (-C[6].xyzw)).xyz;', 'o5.xyz = (r0.xyzw).xyz;', 'OUT.t4 = o5;', 'o8.y = (r2.yyyy).y;', 'OUT.t7 = o8;'], 'v4.xyz', 'v7.y'),
    'bterrain2c0': (['r2.xzw = (r2.xyyz + (-C[6].xyyz)).xzw;', 'o4.yzw = (r2.xxzw).yzw;', 'OUT.t3 = o4;', 'o7.z = (r2.yyyy).z;', 'OUT.t6 = o7;'], 'v3.yzw', 'v6.z'),
}
def vs_errors(targets):
    out = []
    for key, (lines, rel, wy) in VS_EVIDENCE.items():
        for k in 'TF':
            vs = open(os.path.join(SM5, '%s%s3.vso.hlsl' % (key, k))).read(); ps = open(os.path.join(SM5, '%s%s3.pso.hlsl' % (key, k))).read()
            out += ['%s%s3.vso: missing "%s"' % (key, k, l) for l in lines if l not in vs]
            if targets[key] != rel: out.append('%s: kTargets position input %s, the VS writes position - eye to %s' % (key, targets[key], rel))
            cl = re.findall(CLIP_RE, ps)
            if len(cl) != 1 or '%s.%s' % cl[0] != wy: out.append('%s%s3.pso: water clip input %s, the VS writes the world height to %s' % (key, k, cl, wy))
    return out
bad += vs_errors(TARGETS)
# every function of the host that makes a text of a land VS patches it: compileCached and vsVariant (integer inputs)
def path_errors(host):
    e = []
    for fn in ('compileCached', 'vsVariant'):
        m = re.search(r'^static [^\n;]*\b%s\([^\n]*\{\r?\n(.*?)^\}' % fn, host, re.S | re.M)
        if not m or not re.search(r'\b(readText|vsText)\(', m[1]) or 'lookt::patchVs(' not in m[1]: e.append('%s makes a VS text without lookt::patchVs' % fn)
    return e
HOST_CPP = open(os.path.join(HOST, 'bsp_r4host.cpp'), encoding='utf-8', errors='replace').read()
bad += path_errors(HOST_CPP)

# ---- 1. C++ patch() == this script's patch()
PFILES = FILES; FILES = PFILES + VFILES
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'shader_cache')); import package_blobs
FROMW = package_blobs.Host().vs   # vsText of the host: the look patch meets the text with the depth from w (25.12)
src = {f: FROMW(open(os.path.join(SM5, f)).read()) if isvs(f) else alpha_test(open(os.path.join(SM5, f)).read()) for f in FILES}
texts = {(f, lv): (src[f] if lv == 0 else patch_vs(src[f])) if isvs(f) else patch(src[f], f, lv) for f in FILES for lv in (0, 1, 2)}
for (f, lv), t in texts.items():
    if t is None: bad.append('%s level %d: patch refused the stock text' % (f, lv))
cxx = 'skipped (--no-cxx)'; n_int = 0
if '--no-cxx' not in sys.argv:
    vcv = sorted(glob.glob('C:/Program Files*/Microsoft Visual Studio/*/*/VC/Auxiliary/Build/vcvars64.bat'))
    if not vcv: bad.append('C++ patch not checked: no vcvars64.bat (MSVC); run with --no-cxx to skip on purpose'); cxx = 'MSVC missing'
    else:
        d = tempfile.mkdtemp(prefix='terrain_look_', dir=TMP)
        open(os.path.join(d, 'h.cpp'), 'w').write(r'''#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include "bsp_r4host_look_terrain.inl"
int main(int argc, char** argv) {   // in file, name, [v] level, out file ... (groups of 4)
    int rc = 0;
    for (int i = 1; i + 3 < argc; i += 4) {
        std::ifstream f(argv[i], std::ios::binary); std::stringstream ss; ss << f.rdbuf(); std::string s = ss.str(), err;
        lookt::g_level = atoi(argv[i + 2]); const int lv = lookt::levelFor(argv[i + 1]);
        const bool ok = lookt::isVsTarget(argv[i + 1]) ? !lv || lookt::patchVs(s, err) : lookt::patch(s, argv[i + 1], lv, err);
        std::ofstream o(argv[i + 3], std::ios::binary); o << s;
        printf("%s %s level %d ok %d %s\n", argv[i + 1], argv[i + 2], lv, ok, err.c_str()); if (!ok) rc = 1;
    }
    return rc;
}
''')
        r = subprocess.run('call "%s" >nul 2>&1 && cl /nologo /std:c++17 /EHsc /O1 /W4 /WX /wd4505 /I "%s" h.cpp >cl.log 2>&1' % (vcv[-1], HOST), shell=True, cwd=d)
        if r.returncode: bad.append('C++ harness does not compile:\n' + open(os.path.join(d, 'cl.log'), errors='replace').read()[-2000:]); cxx = 'compile FAILED'
        else:
            args = []; exe = os.path.join(d, 'h.exe')
            for f in FILES:
                open(os.path.join(d, f), 'w', newline='').write(src[f])
                for lv in (0, 1, 2): args += [os.path.join(d, f), f, str(lv), os.path.join(d, '%s.%d.out' % (f, lv))]
            out = [subprocess.run([exe] + args[i:i + 48], capture_output=True, text=True) for i in range(0, len(args), 48)]   # command line length
            r = NS(returncode=max(x.returncode for x in out), stdout=''.join(x.stdout for x in out))
            same = 0
            for f in FILES:
                for lv in (0, 1, 2):
                    got = open(os.path.join(d, '%s.%d.out' % (f, lv)), newline='').read()
                    if got != texts[(f, lv)]: bad.append('%s level %d: C++ patch() text differs from the script\'s' % (f, lv))
                    else: same += 1
            if r.returncode: bad.append('C++ patch() refused: ' + r.stdout.strip())
            # plant (c): fog lines gone -> C++ patch() must refuse and leave the text alone
            fm = re.search(FOG_RE, src[FILES[0]]); cut = src[FILES[0]][:fm.start()] + fm[0].replace(' * (-', ' * (+') + src[FILES[0]][fm.end():]
            open(os.path.join(d, 'cut.hlsl'), 'w', newline='').write(cut)
            r2 = subprocess.run([os.path.join(d, 'h.exe'), os.path.join(d, 'cut.hlsl'), FILES[0], '2', os.path.join(d, 'cut.out')], capture_output=True, text=True)
            refused = r2.returncode == 1 and open(os.path.join(d, 'cut.out'), newline='').read() == cut and 'fog lines not found' in r2.stdout
            print('plant (c) C++ patch() on a text without the fog lines: %s (%s)' % ('CAUGHT' if refused else 'NOT CAUGHT', r2.stdout.strip()))
            if not refused: bad.append('plant (c): C++ patch() did not refuse a text without fog lines')
            cxx = '%d/%d texts the same as the script\'s' % (same, len(texts))
            if DUMP:   # what compileCached hands the compiler: the shipped bytes (CRLF), patchAlphaTest, lookt::patch (C++), never the text-mode copy above
                for f in FILES:
                    rb = open(os.path.join(SM5, f), 'rb').read()
                    if not isvs(f): rb = alpha_test(rb.decode('latin-1')).encode('latin-1')
                    ip = os.path.join(d, f + '.raw'); open(ip, 'wb').write(rb)
                    for lv in ((1,) if isvs(f) else (1, 2)):
                        op = os.path.join(d, '%s.%d.raw.out' % (f, lv))
                        r3 = subprocess.run([os.path.join(d, 'h.exe'), ip, f, str(lv), op], capture_output=True, text=True)
                        tx = open(op, 'rb').read()
                        if r3.returncode or b'look_terrain' not in tx: bad.append('dump %s level %d: C++ patch() of the shipped bytes refused: %s' % (f, lv, r3.stdout.strip()))
                        else:
                            dump_texts.append((f, lv, tx))
                            if isvs(f) and b' : NORMAL0;' in tx:   # vsVariant: the bushes' vertex format (integer normals; the only one, shader_sweep.inl)
                                dump_texts.append((f, lv, re.sub(rb'float4 (v\d+) : NORMAL0;', rb'int4 \1 : NORMAL0;', tx))); n_int += 1
        for p in glob.glob(os.path.join(d, '*')): os.remove(p)
        os.rmdir(d)
print('C++ patch():', cxx)

# ---- 3. compile
P = c.c_void_p
D3DC = c.windll.d3dcompiler_47
def vt(obj, i, ret, *args): return c.WINFUNCTYPE(ret, P, *args)(c.cast(obj, c.POINTER(c.POINTER(P))).contents[i])
def blob_bytes(b): return c.string_at(vt(b, 3, P)(b), vt(b, 4, c.c_size_t)(b))
def compile_ps(text, name):
    b, e = P(), P(); s = text.encode()
    hr = D3DC.D3DCompile(s, len(s), name.encode(), None, None, b'main', b'vs_5_0' if isvs(name) else b'ps_5_0', (1 << 15) | (1 << 11), 0, c.byref(b), c.byref(e))
    if hr: return None, blob_bytes(e).decode(errors='replace') if e else hex(hr & 0xffffffff)
    code = blob_bytes(b); vt(b, 2, c.c_ulong)(b)
    if e: vt(e, 2, c.c_ulong)(e)
    return code, None
def slots(code):
    d = P(); assert D3DC.D3DDisassemble(code, len(code), 0, None, c.byref(d)) == 0
    t = blob_bytes(d).decode(errors='replace'); vt(d, 2, c.c_ulong)(d)
    m = re.search(r'Approximately (\d+) instruction slots used', t); return int(m[1]) if m else -1

print('%-24s %7s %7s %7s   %s' % ('target', 'stock', 'Low', 'High', 'level 0'))
for f in FILES:
    stock, err = compile_ps(src[f], f)
    if not stock: bad.append('%s stock: compile failed %s' % (f, err)); continue
    n = [slots(stock)]
    l0 = texts[(f, 0)]
    blob0, _ = compile_ps(l0, f)
    same = l0 == src[f] and blob0 == stock
    if not same: bad.append('%s: level 0 is not the stock text / blob' % f)
    for lv in (1, 2):
        code, err = compile_ps(texts[(f, lv)], f) if texts[(f, lv)] else (None, 'refused')
        if not code: bad.append('%s level %d: compile failed: %s' % (f, lv, (err or '')[-1500:])); n.append(-1); continue
        if code == stock: bad.append('%s level %d: blob is the stock blob (patch had no effect)' % (f, lv))
        n.append(slots(code))
    shipped = os.path.join(SM5, 'cso' if isvs(f) else 'cso_v4', f + '.cso')
    note = 'text + blob == stock' if same else 'DIFFERS'
    if os.path.exists(shipped): note += ', shipped cso_v4 %s' % ('same' if open(shipped, 'rb').read() == stock else 'differs (other compiler build)')
    print('%-24s %7d %7d %7d   %s' % (f, n[0], n[1], n[2], note))

def fnv(b):
    h = 1469598103934665603
    for x in b: h = ((h ^ x) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return h
if DUMP:   # shader_cache.inl key(): "bspsc1" \0 target \0 entry \0 flags \0 (no defines) \0 source; as smoke_look.py --dump
    os.makedirs(DUMP, exist_ok=True); fl = (1 << 15) | (1 << 11); nd = 0
    for f, lv, tx in dump_texts:
        b, e = P(), P()
        hr = D3DC.D3DCompile(tx, len(tx), f.encode(), None, None, b'main', b'vs_5_0' if isvs(f) else b'ps_5_0', fl, 0, c.byref(b), c.byref(e))
        if hr: bad.append('dump %s level %d: compile failed %s' % (f, lv, blob_bytes(e).decode(errors='replace')[-800:] if e else hex(hr & 0xffffffff))); continue
        code = blob_bytes(b); k = '%016x' % fnv(b'bspsc1\0' + (b'vs_5_0' if isvs(f) else b'ps_5_0') + b'\0main\0' + str(fl).encode() + b'\0\0' + tx)
        if not os.path.exists(os.path.join(DUMP, k + '.dxbc')):
            open(os.path.join(DUMP, k + '.dxbc'), 'wb').write(code)
            with open(os.path.join(DUMP, 'index.tsv'), 'a', newline='\n') as fh: fh.write('%s\t%s\tmain\t%s\t%d\t%d\n' % (k, f, 'vs_5_0' if isvs(f) else 'ps_5_0', fl, len(code)))
        nd += 1
    want = 2 * len(PFILES) + len(VFILES) + n_int
    print('dump: %d terrain entries (levels 1 / 2 of %d PS, one text of %d VS, %d with integer normals) -> %s' % (nd, len(PFILES), len(VFILES), n_int, DUMP))
    if nd != want: bad.append('dump: %d entries, want %d' % (nd, want))

# ---- 4. plants
# (a) the level gate broken: level 0 gets the level-1 text
f = FILES[2]
leak = patch(src[f], f, 1)   # what a gate leak would hand compileCached at Off
lb, _ = compile_ps(leak, f); sb, _ = compile_ps(src[f], f)
caught = leak != src[f] and lb != sb
print('plant (a) level gate leak (Off compiled as Low) on %s: %s' % (f, 'CAUGHT (text and blob differ from stock)' if caught else 'NOT CAUGHT'))
if not caught: bad.append('plant (a) not caught')
# (b) a wrong position input in kTargets (2b0 -> v3.yzw, its normal)
wrong = dict(TARGETS); wrong['bterrain2b0'] = 'v3.yzw'
caught = bool(vs_errors(wrong))
print('plant (b) kTargets bterrain2b0 = v3.yzw: %s' % ('CAUGHT' if caught else 'NOT CAUGHT'))
if not caught: bad.append('plant (b) not caught')

caught = bool(haze_errors(VS_FUNC.replace('700.0', '900.0')))
print('plant (d) another scale height for the objects: %s' % ('CAUGHT' if caught else 'NOT CAUGHT'))
if not caught: bad.append('plant (d) not caught')
caught = any('tree0' in x for x in cover_errors([t for t in VS_TARGETS if t != 'tree0']))
print('plant (e) tree0 missing from kVsTargets: %s' % ('CAUGHT' if caught else 'NOT CAUGHT'))
if not caught: bad.append('plant (e) not caught')

k = HOST_CPP.rindex('lookt::patchVs(')   # the one of vsVariant
caught = path_errors(HOST_CPP[:k] + 'noPatch(' + HOST_CPP[k + 15:]) == ['vsVariant makes a VS text without lookt::patchVs']
print('plant (f) the integer variant from the stock text: %s' % ('CAUGHT' if caught else 'NOT CAUGHT'))
if not caught: bad.append('plant (f) not caught')

print('terrain_look: %s' % ('FAIL\n  ' + '\n  '.join(bad) if bad else 'ok'))
sys.exit(1 if bad else 0)
