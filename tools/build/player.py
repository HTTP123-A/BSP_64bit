# player.py - G2 prototype (docs/proposals/g2_one_tree.md): builds the PLAYER boot.exe and bsp_r4.dll from this repository alone, with exactly the commands,
# flags and link order that autotrain's xbuild (autotrain/compile_tree.py + autotrain/build.py link) used for B10.11, then compares with the freeze of the same tree (B10.13 = train G20).
#   python -B tools/build/player.py [--jobs 8] [guest] [core] [stage] [overlay] [modules] [runtime] [lib] [renderer] [link] [compare]   (no step = all)
# Inputs (all inside the repository; out/prebuilt only holds env64.txt, the MSVC environment):
#   src/x64             = auto/B1013 3754c05f9 (B10.13) merged with history (step B, g2b); holds clean/own, clean/port.py, runtime, eh, imports, d3d9,
#                         patches, boot, renderer. G2_TREE=vendor/autotrain_x G2_REF=G17 rebuilds B10.11 from the old archive copy (auto/X 207a4e870)
#   vendor/bsp_src/src  = world_readers_x64 25d6bca (the BSP_SRC that port.py turns into clean/gen_src)
#   vendor/src32/src    = 05203d8 (BSP_SRC32: ocean + shared, read by renderer/build.py)
#   guest               = tools/lifter/patches/image.py -> out/bsp_guest.exe (= 0d5fa0cd..); reads the game's exe BSP_GAME_EXE (default assets/ref/bsp_hybrid.exe)
#   core                = tools/build/core_c.py gen k2 compile lib -> game_core.lib (d16f2960.. sources minus the 27,815 K2 dead functions = the K2 lib of B10.16/B10.17)
#   out/prebuilt        = env64.txt (MSVC 14.44.35207, SDK 10.0.26100.0)
# Everything is written under out/player. The staged tree has a path of the same length as the reference tree, so the one __FILE__ string that ends up in
# boot.exe (gen_src/dll/features/subai.cpp) has the same length and every later byte keeps its place.
import concurrent.futures as F, glob, hashlib, json, os, re, shutil, struct, subprocess, sys, threading, time
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
REF_TREE = 'C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain_x'
TREE = REPO + '/' + os.environ.get('G2_TREE', 'src/x64')                                            # the tree that is built
REF_FREEZE = r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\autotrain\obj\trains\%s\freeze' % os.environ.get('G2_REF', 'G24')   # B10.15
def ref_pdb():
    """the PDB path written into the reference boot.exe (B10.11/13: trains\\X\\freeze, B10.15: trains\\G24\\freeze); kept so the debug directory matches"""
    try: return re.search(rb'[A-Za-z]:\\[ -~]{1,240}?\\boot\.pdb(?=\0)', open(REF_FREEZE + '\\boot.exe', 'rb').read()).group().decode()
    except (OSError, AttributeError): return 'boot.pdb'
OUT = REPO + '/out/player'; T = OUT + '/tree'; T += '_' * (len(REF_TREE) - len(T)); assert len(T) == len(REF_TREE)
FREEZE = OUT + '/freeze'
args = sys.argv[1:]; J = int(args[args.index('--jobs') + 1]) if '--jobs' in args else 8; J = min(J, 8)
STEPS = [a for a in args if not a.startswith('--') and not a.isdigit()] or ['names', 'abi', 'guest', 'core', 'stage', 'overlay', 'modules', 'runtime', 'lib', 'renderer', 'films', 'link', 'compare']
HIDDEN, IDLE, LOW = 0x08000000, 0x40, 0x4000
SLOTS = threading.Semaphore(J)
def log(*a):
    s = time.strftime('%H:%M:%S ') + ' '.join(map(str, a)); print(s, flush=True); open(OUT + '/player.log', 'a').write(s + '\n')

def robocopy(a, b, *more):
    r = subprocess.run(['robocopy', a.replace('/', '\\'), b.replace('/', '\\'), '/MIR', '/NFL', '/NDL', '/NJH', '/NJS', '/NP', '/R:1', '/W:1', *more], capture_output=True)
    if r.returncode >= 8: sys.exit('robocopy %s: %s' % (a, r.stdout.decode('mbcs', 'replace')[-800:]))
def stage():
    keep = [T + '/' + d for d in ('obj', 'clean/obj', 'clean/gen_src', 'clean/wrap', 'game_core', 'clean/clean.lib', 'proto/env64.txt')]
    robocopy(TREE, T, '/XD', *[k.replace('/', '\\') for k in keep[:-2]], '/XF', *[k.replace('/', '\\') for k in keep[-2:]])
    robocopy(REPO + '/vendor/bsp_src/src', OUT + '/bsp_src')
    robocopy(REPO + '/vendor/src32/src', OUT + '/src32/src')
    sys.path.insert(0, REPO + '/tools/build'); import core_c
    for src, dst in ((core_c.LIB, 'game_core/game_core.lib'), (REPO + '/out/bsp_guest.exe', 'obj/bsp_guest.exe'), (REPO + '/out/prebuilt/env64.txt', 'proto/env64.txt')):
        os.makedirs(os.path.dirname(T + '/' + dst), exist_ok=True)
        if not os.path.exists(src): sys.exit('missing %s: run the steps guest and core first' % src)
        if not os.path.exists(T + '/' + dst) or open(T + '/' + dst, 'rb').read() != open(src, 'rb').read(): shutil.copy2(src, T + '/' + dst)
    log('staged', T)

def guest():
    """bsp_guest.exe = the game's exe + every run-time code change of bsp_ultra.dll (tools/lifter/patches/image.py); kept when up to date"""
    exe = os.environ.get('BSP_GAME_EXE', REPO + '/assets/ref/bsp_hybrid.exe')
    if not os.path.exists(exe): sys.exit('guest: the game exe %s is missing: set BSP_GAME_EXE (bsp_hybrid.exe, MD5 70602C3A..)' % exe)
    e = dict(os.environ, BSP_GAME_EXE=exe); p = REPO + '/tools/lifter/patches/image.py'
    if subprocess.run([sys.executable, '-B', p, '--check'], env=e, capture_output=True).returncode:
        r = subprocess.run([sys.executable, '-B', p], env=e, capture_output=True, creationflags=HIDDEN | IDLE)
        log('guest', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-400:]); r.returncode and sys.exit('image.py failed')
    log('guest: out/bsp_guest.exe sha256', hashlib.sha256(open(REPO + '/out/bsp_guest.exe', 'rb').read()).hexdigest()[:16])

def core():
    """game_core.lib from tools/lifter (tools/build/core_c.py: gen_all + gen_more, compile with the GEN flags, lib); objects are kept when unchanged"""
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/core_c.py', '--jobs', str(J), 'gen', 'k2', 'compile', 'lib', 'compare'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('core', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-900:]); r.returncode and sys.exit('core_c.py failed')

def port_module():
    os.environ['BSP_SRC'] = (OUT + '/bsp_src').replace('/', '\\'); os.environ['BSP_SRC32'] = OUT + '/src32'
    sys.path.insert(0, T + '\\clean'); sys.argv = ['port.py']; os.chdir(T)
    import port                                                                # the vendored port.py (auto/X 207a4e870 + the G2 entries() fix)
    return port

# ---- the compiler, as autotrain/cache.py ran it (command unchanged, /sourceDependencies added in front) but without the shared cache
_fsha = {}
def file_sha(p):
    """sha1 of a file, remembered per (path, size, mtime) for this run"""
    try: st = os.stat(p)
    except OSError: return 'missing'
    k = (p.lower(), st.st_size, st.st_mtime_ns)
    if k not in _fsha: _fsha[k] = hashlib.sha1(open(p, 'rb').read()).hexdigest()
    return _fsha[k]
def deps_sha(note):
    """the headers (and pch) one compile read, from cl's /sourceDependencies note: their contents now"""
    try: d = json.load(open(note))['Data']
    except (OSError, ValueError, KeyError): return None
    files = sorted(set(d.get('Includes', [])) | ({d['PCH']} if d.get('PCH') else set()))
    return hashlib.sha1('\0'.join(f + '=' + file_sha(f) for f in files).encode()).hexdigest()
STATS = {'cached': 0, 'ran': 0}                                        # compile_cmd: cl runs saved / done
class Result:
    def __init__(s, code, out=b'', err=b''): s.returncode, s.stdout, s.stderr = code, out, err
def compile_cmd(command, cwd, env):
    text_only = '/E' in command
    obj = next((c[3:] for c in command if c[:3] == '/Fo'), None)
    key = hashlib.sha1('\0'.join(command).encode()).hexdigest()
    if not text_only and obj:
        src = next(c for c in command[1:] if c.lower().endswith(('.cpp', '.asm')) and c[0] != '/'); src = src if os.path.isabs(src) else os.path.join(cwd, src)
        key = hashlib.sha1((key + '\0' + hashlib.sha1(open(src, 'rb').read()).hexdigest()).encode()).hexdigest()
        o = obj if os.path.isabs(obj) else os.path.join(cwd, obj)
        # .key = command + source text, then the headers the last compile read (a header-only change, e.g. K3's *_calls.h, must recompile)
        if os.path.exists(o) and os.path.exists(o + '.key'):
            old = open(o + '.key').read().split('\n')
            if old[0] == key and len(old) > 1 and old[1] == (deps_sha(os.path.join(OUT, 'notes', key + '.json')) or 'no-notes'): STATS['cached'] += 1; return Result(0)
    pre = None                                                           # 16/12: the /E text of a module (port.py entries) is kept too: same command + source + headers = no cl run
    if text_only and command[0].lower().endswith('cl.exe'):
        src = next((c for c in command[1:] if c.lower().endswith('.cpp') and c[0] != '/'), None)
        if src:
            src = src if os.path.isabs(src) else os.path.join(cwd, src)
            key = hashlib.sha1((key + '\0E\0' + hashlib.sha1(open(src, 'rb').read()).hexdigest()).encode()).hexdigest(); pre = os.path.join(OUT, 'pre', key)
            if os.path.exists(pre + '.txt') and os.path.exists(pre + '.key') and open(pre + '.key').read() == (deps_sha(os.path.join(OUT, 'notes', key + '.json')) or 'none'):
                STATS['cached'] += 1; return Result(0, open(pre + '.txt', 'rb').read())
    real = command[:1] + (['/sourceDependencies', os.path.join(OUT, 'notes', key + '.json')] if command[0].lower().endswith('cl.exe') else []) + command[1:]
    os.makedirs(OUT + '/notes', exist_ok=True)
    with SLOTS: r = subprocess.run(real, cwd=cwd, env=env, stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN | IDLE)
    STATS['ran'] += 1
    if not text_only and obj and not r.returncode:
        open((obj if os.path.isabs(obj) else os.path.join(cwd, obj)) + '.key', 'w').write(key + '\n' + (deps_sha(os.path.join(OUT, 'notes', key + '.json')) or 'no-notes'))
    d = deps_sha(os.path.join(OUT, 'notes', key + '.json')) if pre else None   # kept only with a header list: without it a header change could not be seen
    if pre and d and not r.returncode and r.stdout:
        os.makedirs(os.path.dirname(pre), exist_ok=True); open(pre + '.txt', 'wb').write(r.stdout); open(pre + '.key', 'w').write(d)
    return Result(r.returncode, r.stdout, r.stderr)

def modules(port):
    """autotrain/compile_tree.py library(): port.overlay, one precompiled pre_x64.h per set of switches, every module and extra"""
    PRE = port.C + r'\pre_x64.h'; heads = {}; lock = threading.Lock()
    def precompiled(defines):
        key = hashlib.sha1('\0'.join(defines).encode()).hexdigest()[:16]
        with lock:
            if key in heads: return heads[key]
            folder = port.C + r'\obj\pch'; os.makedirs(folder, exist_ok=True); source, pch, obj = (folder + '\\' + key + e for e in ('.cpp', '.pch', '.obj'))
            open(source, 'w').write('// precompiled pre_x64.h\n')
            r = compile_cmd([port.CL] + [d for d in defines if not d.startswith('/FI')] + ['/Yc' + PRE, '/FI' + PRE, '/Fp' + pch, '/Fo' + obj, source], T, port.env)
            heads[key] = None if r.returncode else (pch, obj)
            if r.returncode: log('no precompiled header', r.stdout[-600:])
            return heads[key]
    def cached_cl(a):
        if '/E' not in a and '/FI' + PRE in a:
            p = precompiled([x for x in a if x[:2] != '/I' and x[:3] != '/Fo' and x[0] == '/'])
            if p: a = ['/Yu' + PRE, '/Fp' + p[0]] + a
        # (the drive rewrite of the /E text for trees outside C: is gone: vendored port.py entries() keeps #line names on any drive,
        #  tools/build/test_port_entries.py proves the same 1,746 rows for the 39 src modules)
        return compile_cmd([port.CL] + a, port.C, port.env)
    port.cl = cached_cl; os.makedirs(port.C + '/obj', exist_ok=True)
    names = list(port.MOD) + sorted({x for m in port.MOD.values() for x in m.get('extra', [])}); bad = {}; t = time.time(); n = 0
    with F.ThreadPoolExecutor(J) as pool:
        for name, _, error in pool.map(lambda x: port.extra(x) if x.endswith('.cpp') else port.build(x), names):
            n += 1
            if error: bad[name] = error; log('FAILED', name, error[:400])
            if n % 200 == 0: log('modules %d / %d, %.0f s' % (n, len(names), time.time() - t))
    json.dump({'bad': bad, 'pch': [p[1] for p in heads.values() if p]}, open(OUT + '/modules.json', 'w'), indent=1)
    log('modules', len(port.MOD), 'units', len(names), 'failed', len(bad), 'pch', len(heads), 'cl runs', STATS['ran'], 'kept', STATS['cached'])

def build_space():
    """the head of the vendored build.py (flags, tool, rt list, link line), as compile_tree.runtime() reads it"""
    text = open(T + '/build.py').read(); space = {'__file__': T.replace('/', '\\') + '\\build.py', '__name__': 'build'}
    exec(compile(text[:text.index("os.makedirs('game_core/obj'")], 'build.py', 'exec'), space)
    exec(next(l for l in text.split('\n') if l.startswith('rt=[')), space)
    space['lib'] = 'game_core/game_core.lib'; open(T + '/clean/clean.lib', 'ab').close()
    exec(next(l for l in text.split('\n') if l.startswith("L=[tool('link.exe')")), space)
    return space
def runtime():
    os.chdir(T); s = build_space(); os.makedirs('obj/rt', exist_ok=True)
    def one(u):
        src, obj, _ = u
        c = [s['tool']('ml64.exe'), '/nologo', '/c', '/Fo' + obj, src] if src.endswith('.asm') else [s['tool']('cl.exe'), '/nologo', '/c', src, '/Fo' + obj] + s['HOST']
        r = compile_cmd(c, T, s['env']); return src, '' if not r.returncode else (r.stdout + r.stderr).decode('mbcs', 'replace')[-800:]
    with F.ThreadPoolExecutor(J) as p: bad = {a: b for a, b in p.map(one, s['rt']) if b}
    for a, b in bad.items(): log('FAILED', a, b[:400])
    log('runtime units', len(s['rt']), 'failed', len(bad))
    if 'res' in s: s['res'](); log('resource', s['RES'], 'from obj/bsp_guest.exe')     # G6.1 (src/x64 build.py res())

def lib(port):
    """port.py lib: clean.lib = every module object in modules.json order, then the extra objects sorted. 'Committed' = present in TREE (a git checkout: tracked files only)"""
    own = {f[len('clean/'):] for f in subprocess.run(['git', '-C', TREE, 'ls-files', '-z', '--', 'clean/own'], capture_output=True, check=True).stdout.decode().split('\0') if f}
    if not own: own = {os.path.relpath(os.path.join(d, f), TREE + '/clean').replace('\\', '/') for d, _, fs in os.walk(TREE + '/clean/own') for f in fs}
    C = port.C; NO = [n for n, m in port.MOD.items() if not os.path.exists(C + '\\obj\\' + n + '.obj') or 'own' in m and 'own/' + m['own'] not in own]
    O = [C + '\\obj\\' + n + '.obj' for n in port.MOD if n not in NO] + sorted({C + '\\obj\\x_' + os.path.basename(x)[:-4] + '.obj' for n, m in port.MOD.items() if n not in NO for x in m.get('extra', [])})
    open(C + '/obj/lib.rsp', 'w').write('\n'.join('"%s"' % o for o in O))
    r = subprocess.run([next(p + '\\lib.exe' for p in port.P if os.path.exists(p + '\\lib.exe')), '/nologo', '/OUT:' + C + '\\clean.lib', '@' + C + '\\obj\\lib.rsp'], env=port.env, capture_output=True, creationflags=HIDDEN | LOW)
    log('clean.lib', len(O), 'objects, left out:', ' '.join(NO) or 'none', r.stdout.decode('mbcs', 'replace')[-400:]); r.returncode and sys.exit('lib failed')

def link():
    os.chdir(T); s = build_space(); os.makedirs(FREEZE, exist_ok=True); pch = json.load(open(OUT + '/modules.json'))['pch']
    F_ = FREEZE.replace('\\', '/')
    line = [re.sub(r'^/(OUT|PDB|MAP):.*', lambda m: '/%s:%s/boot.%s' % (m[1], F_, {'OUT': 'exe', 'PDB': 'pdb', 'MAP': 'map'}[m[1]]), x) for x in s['L'][2:]] + pch + ['/PDBALTPATH:' + ref_pdb()]
    open(OUT + '/link.rsp', 'w').write('\n'.join('"%s"' % x for x in line)); t = time.time()
    r = subprocess.run([s['L'][0], '/nologo', '@' + OUT + '/link.rsp'], cwd=T, env=s['env'], capture_output=True, creationflags=HIDDEN | LOW)
    text = '\n'.join(l for l in (r.stdout + r.stderr).decode('mbcs', 'replace').split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)
    log('link %d s, code %d' % (time.time() - t, r.returncode), text[-1500:]); r.returncode and sys.exit('link failed')
    shutil.copy2(T + '/obj/bsp_guest.exe', FREEZE + '/bsp_guest.exe')

def renderer():
    os.chdir(T); r = subprocess.run([sys.executable, '-B', 'renderer/build.py'], cwd=T, env=dict(os.environ, BSP_SRC32=OUT + '/src32'), capture_output=True, creationflags=HIDDEN | IDLE)
    log('renderer code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace')[-600:])
    if r.returncode: sys.exit('renderer failed')
    os.makedirs(FREEZE, exist_ok=True); shutil.copy2(T + '/renderer/bsp_r4.dll', FREEZE + '/bsp_r4.dll')

def abi():
    """fault sim B (tools/faultsim/abi): abi_check.py, strict by default (FS_ABI_STRICT=0 = report only): a CERTAIN layout row not in baseline.tsv stops the build"""
    strict = os.environ.get('FS_ABI_STRICT', '1') != '0'
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/faultsim/abi/abi_check.py', '--out', REPO + '/out/abi_check.tsv'] + (['--strict'] if strict else []), cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('abi code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-300:]); r.returncode and sys.exit('abi_check.py --strict failed: see out/abi_check.tsv')

def names():
    """tools/build/exe_names.py check (lane E): headers made from exe.tsv are current, no new raw game addresses in src/game or src/x64/clean/own"""
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/exe_names.py', 'check'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('names code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-600:])
    if r.returncode: sys.exit('exe_names.py check failed')
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/inputs_check.py'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('inputs code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-600:])   # IC_ numbers once each, ours match Inputs.lua
    if r.returncode: sys.exit('inputs_check.py failed')
    r = subprocess.run([sys.executable, '-B', REPO + '/tools/build/k3_names_check.py'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)
    log('k3 names', r.returncode, r.stdout.decode('mbcs', 'replace').strip()[-300:]); r.returncode and sys.exit('k3_names_check.py failed')

def films():
    """bink64.dll (LGPL, the film decoder) from imports/films/bink64 (ffmpeg files + glue): build_bink64.py in the staged tree -> freeze"""
    d = T + '/imports/films/bink64'; dll = FREEZE + '/bink64.dll'
    src = [f for f in glob.glob(d + '/**/*', recursive=True) if os.path.isfile(f) and not f.endswith('.dll')]
    if os.path.exists(dll) and os.path.getmtime(dll) > max(os.path.getmtime(f) for f in src): log('films: bink64.dll up to date'); return
    r = subprocess.run([sys.executable, '-B', d + '/build_bink64.py'], cwd=T, capture_output=True, creationflags=HIDDEN | IDLE)
    log('films code', r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace')[-400:])
    if r.returncode: sys.exit('bink64 failed')
    os.makedirs(FREEZE, exist_ok=True); shutil.copy2(d + '/bink64.dll', dll)

# ---- comparison with the B10.11 freeze
def pe_mask(b):
    """offsets that differ between two links of the same input: COFF time stamp, checksum, debug directory time stamps, CodeView GUID + age"""
    b = bytearray(b); pe = struct.unpack_from('<I', b, 0x3C)[0]; b[pe + 8:pe + 12] = bytes(4); opt = pe + 24; b[opt + 64:opt + 68] = bytes(4)
    n = struct.unpack_from('<H', b, pe + 6)[0]; so = opt + struct.unpack_from('<H', b, pe + 20)[0]
    secs = [struct.unpack_from('<8sIIII', b, so + 40 * i) for i in range(n)]
    def off(rva):
        for name, vs, va, rs, ro in secs:
            if va <= rva < va + max(vs, rs): return ro + rva - va
    drva, dsize = struct.unpack_from('<II', b, opt + 112 + 8 * 6)
    if drva:
        d = off(drva)
        for k in range(dsize // 28):
            e = d + 28 * k; b[e + 4:e + 8] = bytes(4); typ, size, rva, ptr = struct.unpack_from('<IIII', b, e + 12)
            if typ == 2 and b[ptr:ptr + 4] == b'RSDS': b[ptr + 4:ptr + 24] = bytes(20)
            elif typ in (13, 16, 20): b[ptr:ptr + size] = bytes(size)       # POGO / repro hash / ex-dllcharacteristics: may carry a hash of the input
    return bytes(b), [(nm.rstrip(b'\0').decode(), va, rs, ro) for nm, vs, va, rs, ro in secs]
def compare():
    lines = []
    for name in ('boot.exe', 'bsp_r4.dll', 'bsp_guest.exe'):
        a, b = FREEZE + '/' + name, REF_FREEZE + '\\' + name
        if not os.path.exists(a): lines.append('%s: not built' % name); continue
        x, y = open(a, 'rb').read(), open(b, 'rb').read()
        if x == y: lines.append('%s: IDENTICAL bytes (%d)' % (name, len(x))); continue
        if len(x) != len(y): lines.append('%s: size differs %d vs reference %d' % (name, len(x), len(y))); continue
        (mx, secs), (my, _) = pe_mask(x), pe_mask(y)
        if mx == my: lines.append('%s: identical except time stamps / PDB GUID (%d bytes)' % (name, len(x))); continue
        diff = [i for i in range(len(mx)) if mx[i] != my[i]] if len(mx) < 50_000_000 else None
        if diff is None:
            import numpy as np; d = np.nonzero(np.frombuffer(mx, np.uint8) != np.frombuffer(my, np.uint8))[0]; diff = d.tolist()
        runs = [];
        for i in diff:
            if runs and i - runs[-1][1] <= 16: runs[-1][1] = i
            else: runs.append([i, i])
        lines.append('%s: %d bytes differ in %d places after masking time stamps' % (name, len(diff), len(runs)))
        for s0, s1 in runs[:12]:
            sec = next((nm for nm, va, rs, ro in secs if ro <= s0 < ro + rs), 'header')
            lines.append('   %s +%X..%X  ours %r  ref %r' % (sec, s0, s1, x[max(0, s0 - 8):s1 + 9][:90], y[max(0, s0 - 8):s1 + 9][:90]))
    open(OUT + '/compare.txt', 'w').write('\n'.join(lines) + '\n'); [log(l) for l in lines]

if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True); log('steps', STEPS, 'jobs', J)
    if 'names' in STEPS: names()
    if 'abi' in STEPS: abi()
    if 'guest' in STEPS: guest()
    if 'core' in STEPS: core()
    if 'stage' in STEPS: stage()
    port = port_module() if any(s in STEPS for s in ('overlay', 'modules', 'lib')) else None
    if 'overlay' in STEPS: port.overlay()
    if 'modules' in STEPS: modules(port)
    if 'runtime' in STEPS: runtime()
    if 'lib' in STEPS: lib(port)
    if 'renderer' in STEPS: renderer()     # before the link: boot.exe links renderer/bsp_r4static.lib (G6.3)
    if 'films' in STEPS: films()
    if 'link' in STEPS: link()
    if 'compare' in STEPS: compare()
