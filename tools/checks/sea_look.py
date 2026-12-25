# sea_look.py - check of [v] ocean_v5_look (lookrender 23/12): the sea colour of the menu renders, PS_OceanV5 built with /D V5_LOOK=1 (Low) / 2 (High).
# Owner rule: Off (ocean_v5_look=0) must give exactly the stock pixels. The look code sits under #if V5_LOOK, so the Off blobs ARE the stock blobs:
#   1. compiles every PS_OceanV5 variant (V5_LOOK 0 / 1 / 2 x V5_WAKE 0 / 1 x V5_ATEST 1 / 0 = 12 blobs) exactly as renderer/build.py does
#      (fxc /T ps_5_0 /O3), and the Off ones once more with /Ges (D3DCOMPILE_ENABLE_STRICTNESS, the bspCompile flags);
#   2. identity: the four Off blobs (both flag sets) must be byte-identical to the same four built from the b20rel tree (git show b20rel:<ocean_v5/*>);
#   3. the look blobs keep the rules of tools/checks/ocean_ps_check.py that the host relies on: no per-sample shading, discard only in the
#      V5_ATEST=1 ones, the hash lattice (t11) read; and the cost (instruction slots / samples / loads, Low and High vs Off);
#   4. --plant: a line of look code put outside the #if V5_LOOK guard (a changed Off path) in a temp copy -> this check must FAIL (exit 0 = caught).
#   python -B tools/checks/sea_look.py [--ref b20rel] [--hlsl FILE] [--plant]      exit 0 = ok, 1 = violation
import glob, os, re, shutil, subprocess, sys, tempfile
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
REL = 'src/x64/renderer/src/host_dx11/ocean_v5'
HL = os.path.join(ROOT, REL, 'ocean_v5_game.hlsl')
if '--hlsl' in sys.argv: HL = os.path.abspath(sys.argv[sys.argv.index('--hlsl') + 1])
REF = sys.argv[sys.argv.index('--ref') + 1] if '--ref' in sys.argv else '7ec933ecc'   # the stock sea of 25.12 (its highlights x v5Cloud.x, the sun behind cloud); before: b20rel
FXC = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]
IDLE = 0x40   # IDLE_PRIORITY_CLASS: the main PC is shared

if '--plant' in sys.argv:   # the Fresnel tweak of the look moved out of its guard: the Off blob changes -> must be caught
    tmp = tempfile.mkdtemp(prefix='sea_look_plant_', dir=os.environ.get('TEMP')); dst = os.path.join(tmp, 'ocean_v5'); shutil.copytree(os.path.dirname(HL), dst)
    f = os.path.join(dst, os.path.basename(HL)); t = open(f, encoding='utf-8').read(); OLD = '        float3 cv = lerp(water, refl * C[90].x, F) + specC;'
    if OLD not in t: print('plant: the cv line is not in %s' % HL); sys.exit(1)
    open(f, 'w', encoding='utf-8', newline='').write(t.replace(OLD, '        F = lerp(F, max(F, fresnelSchlick(v5Rough.w, nv)), 0.35);\n' + OLD, 1))
    r = subprocess.run([sys.executable, '-B', os.path.abspath(__file__), '--hlsl', f, '--ref', REF], capture_output=True, text=True, cwd=ROOT); shutil.rmtree(tmp, ignore_errors=True)
    print(r.stdout.strip()); print('plant (look Fresnel outside #if V5_LOOK): %s' % ('CAUGHT' if r.returncode else 'NOT CAUGHT')); sys.exit(0 if r.returncode else 1)

bad = []
def fxc(hl, defs, out, strict=False, asm=None):
    c = [FXC, '/nologo', '/T', 'ps_5_0', '/O3', '/E', 'PS_OceanV5'] + (['/Ges'] if strict else []) + sum((['/D', d] for d in defs), []) + ['/Fo', out] + (['/Fc', asm] if asm else []) + [hl]
    r = subprocess.run(c, capture_output=True, cwd=os.path.dirname(hl), creationflags=IDLE)
    if r.returncode or not os.path.exists(out): return (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-400:] or 'exit %d' % r.returncode
    return None

with tempfile.TemporaryDirectory(dir=os.environ.get('TEMP')) as d:
    # the reference tree: every file of ocean_v5/ at REF (the includes too)
    refDir = os.path.join(d, 'ref', 'ocean_v5'); os.makedirs(refDir)
    ls = subprocess.run(['git', 'ls-tree', '--name-only', REF, REL + '/'], capture_output=True, text=True, cwd=ROOT)
    if ls.returncode or not ls.stdout.strip(): print('sea_look: FAIL cannot list %s at %s: %s' % (REL, REF, ls.stderr.strip())); sys.exit(1)
    for p in ls.stdout.split():
        b = subprocess.run(['git', 'show', '%s:%s' % (REF, p)], capture_output=True, cwd=ROOT).stdout
        open(os.path.join(refDir, os.path.basename(p)), 'wb').write(b)
    refHl = os.path.join(refDir, 'ocean_v5_game.hlsl')
    cost = {}
    for wake in (0, 1):
        for at in (1, 0):
            base = ['V5_WAKE=%d' % wake, 'V5_ATEST=%d' % at]; tag = 'wake=%d atest=%d' % (wake, at)
            for strict in (False, True):   # Off == stock, build.py flags and bspCompile flags
                a, b = os.path.join(d, 'off.cso'), os.path.join(d, 'ref.cso')
                for x in (a, b):
                    if os.path.exists(x): os.remove(x)
                e1 = fxc(HL, base + ['V5_LOOK=0'], a, strict); e2 = fxc(refHl, base, b, strict)
                fl = '/O3' + (' /Ges' if strict else '')
                if e1 or e2: bad.append('%s %s: fxc failed: %s' % (tag, fl, e1 or ('ref: ' + e2))); continue
                A, B = open(a, 'rb').read(), open(b, 'rb').read()
                same = A == B
                print('Off == %s  %-18s %-9s %s (%d / %d bytes)' % (REF, tag, fl, 'IDENTICAL' if same else 'DIFFERENT', len(A), len(B)))
                if not same: bad.append('%s %s: the Off blob differs from %s (%d vs %d bytes)' % (tag, fl, REF, len(A), len(B)))
            for look in (0, 1, 2):
                o, asm = os.path.join(d, 'l.cso'), os.path.join(d, 'l.asm')
                for x in (o, asm):
                    if os.path.exists(x): os.remove(x)
                e = fxc(HL, base + ['V5_LOOK=%d' % look], o, False, asm)
                if e: bad.append('%s look=%d: fxc failed: %s' % (tag, look, e)); continue
                t = open(asm, errors='replace').read()
                if 'SV_SampleIndex' in t or 'linear sample' in t or 'constant sample' in t: bad.append('%s look=%d: shades per MSAA sample' % (tag, look))
                has = any(l.strip().startswith(('discard', 'discard_')) for l in t.splitlines())
                if has != bool(at): bad.append('%s look=%d: discard %s' % (tag, look, 'present (no early Z)' if has else 'missing (alpha test lost)'))
                if 't11' not in t: bad.append('%s look=%d: no hash lattice (t11) read' % (tag, look))
                slots = int(re.search(r'(\d+) instruction slots', t)[1])
                n = lambda op: len(re.findall(r'^\s*(?:' + op + r')\w*\b', t, re.M))
                cost[(wake, at, look)] = (slots, n('sample|gather'), n('ld'), os.path.getsize(o))
    print('cost (fxc /O3 listing): instruction slots / sample+gather / ld / blob bytes')
    for wake in (0, 1):
        for at in (1, 0):
            r = [cost.get((wake, at, l)) for l in (0, 1, 2)]
            if None in r: continue
            print('  wake=%d atest=%d  Off %-22s Low %-22s (+%d slots)  High %-22s (+%d slots, +%d samples)' % (wake, at, r[0], r[1], r[1][0] - r[0][0], r[2], r[2][0] - r[0][0], r[2][1] - r[0][1]))
            if r[1][1] != r[0][1] or r[1][2] != r[0][2]: bad.append('wake=%d atest=%d: Low reads textures the stock PS does not (%s vs %s)' % (wake, at, r[1], r[0]))
            if r[2][1] > r[0][1] + 1: bad.append('wake=%d atest=%d: High has more than one extra sample (%s vs %s)' % (wake, at, r[2], r[0]))
for b in bad: print('sea_look: FAIL ' + b)
print('sea_look: %s (%s)' % ('ok' if not bad else 'FAIL', os.path.relpath(HL, ROOT) if HL.startswith(ROOT) else HL))
sys.exit(1 if bad else 0)
