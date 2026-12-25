# ocean_ps_check.py - check: the sea pixel shader runs once per pixel and its early-Z variants have no discard.
# Bug classes (oceanopt 19/12, Lenovo GPU profile: the sea is 40 % of the frame on a 3072x1920 MSAA x4 target):
#   - a PS that reads SV_SampleIndex or has a sample-rate input shades every MSAA sample: 4x the cost of the biggest draw;
#   - discard in the sea PS while the sea writes depth = late Z: sea pixels behind ships / outside the stencil are shaded for nothing.
#     The host binds the V5_ATEST=0 variants (no discard) when the game's alpha test passes alpha 1.0; they must stay discard-free.
# Compiles the four PS_OceanV5 variants exactly as renderer/build.py does (fxc /O3) and reads the assembly.
#   - (hash lattice, 19/12; new hash 25/12) the noise hash of integer lattice points comes from the 513x513 table at t11 (CS_HashLattice): no PS
#     variant may compute a hash in ALU: neither the integer hash hash22 / wkHash2L (its factor 1664525) nor the old frac hash (456.21), which
#     repeats after 50 x 100 cells at integer points (the star grid in the wake). Every PS variant must read t11. wkHash( may only be called by
#     the dither of CS_WakeFoam (not scanned), hash22( only by the lattice fill.
#   - (wakebuf, 19/12; one path since then) the wake PS 'PS_OceanV5 wake' (/D V5_WAKE=1, alpha test) and its
#     no-discard twin (+ V5_ATEST=0): the per-ship wake terms come from the world-space wake buffer (Texture2DArray at t16, filled by CS_WakeBuf),
#     so these two variants fail when the asm has a `loop` (the per-ship loop came back), dynamic indexing of cb3 (cb3[r..]: per-ship data read
#     per pixel), or no t16 (the buffer is not read). Same 144 ALU hashes allowed No ALU hash either, t11 still required..
#   - (wakebuf v2, 19/12) CS_WakeBuf fills only the 8 x 8 tiles the PS can read this frame; the PS must take the tile mask (t17,
#     R8_UINT, CORE bit) before it samples t16, else it reads tiles the fill skipped (stale texels of another frame / camera): a wake
#     variant without a t17 read fails. (Runtime twin: BSPCHECK wakebuf, culled fill vs full fill + tile-mask scan at V5 init.)
#     A variant that fxc cannot compile is reported as "fxc failed" (the other variants are still checked) and fails the check.
#   Sources scanned for ALU hash calls: ocean_v5_game.hlsl, wake_s2.hlsli and wake_buf.hlsli (when present).
#   - (J1 wake foam, 22/12; owner: blocky / pixelated battleship foam) no angle is read from the nearest texel: the course axis of the foam
#     history (tWakeFoam alpha, t14) and the wakebuf angles (k5: thNear, thArm, thFw, t16) are Gathered and blended as axes (wkAxisBlend).
#     Fails on a `tWakeFoam.Load(` / `tWakeBuf.Load(` in the sources, on an `ld` of t14 / t16 in a wake variant's asm, or on a wake variant
#     without a gather4 of t14 and of t16. Plant: --plant restores the old nearest-texel line (v7, ocean_v5_game.hlsl) in a temp copy and
#     expects this check to FAIL (exit 0 = the plant was caught).
#   python -B tools/checks/ocean_ps_check.py [--root WT] [--hlsl FILE] [--plant]     exit 0 = ok, 1 = violation
import glob, os, re, shutil, subprocess, sys, tempfile
ROOT = os.environ.get('BSP_WT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
if '--root' in sys.argv: ROOT = os.path.abspath(sys.argv[sys.argv.index('--root') + 1])
HL = ROOT + '/src/x64/renderer/src/host_dx11/ocean_v5/ocean_v5_game.hlsl'
if '--hlsl' in sys.argv: HL = os.path.abspath(sys.argv[sys.argv.index('--hlsl') + 1])
if '--plant' in sys.argv:   # J1 plant: the v7 nearest-texel angle read back -> this check must fail
    src = os.path.dirname(HL); tmp = tempfile.mkdtemp(prefix='ocean_ps_plant_'); dst = os.path.join(tmp, 'ocean_v5'); shutil.copytree(src, dst)
    f = os.path.join(dst, os.path.basename(HL)); t = open(f, encoding='utf-8').read(); NEW = 'fa.a = wkFoamAxis(fuvW, tw);'
    if NEW not in t: print('plant: the J1 line is not in %s' % HL); sys.exit(1)
    open(f, 'w', encoding='utf-8', newline='').write(t.replace(NEW, 'fa = tWakeFoam.Load(int3(int2(fuv * tw), 0));'))
    r = subprocess.run([sys.executable, '-B', os.path.abspath(__file__), '--hlsl', f], capture_output=True, text=True); shutil.rmtree(tmp, ignore_errors=True)
    print(r.stdout.strip()); print('plant (nearest-texel angle Load restored): %s' % ('CAUGHT' if r.returncode else 'NOT CAUGHT')); sys.exit(0 if r.returncode else 1)
fxc = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]
VARIANTS = (('PS_OceanV5', [], True, 0), ('PS_OceanV5 wake', ['/D', 'V5_WAKE=1'], True, 0),
            ('PS_OceanV5 no-discard', ['/D', 'V5_ATEST=0'], False, 0), ('PS_OceanV5 wake no-discard', ['/D', 'V5_WAKE=1', '/D', 'V5_ATEST=0'], False, 0))   # last: ALU hashes allowed
bad = []
with tempfile.TemporaryDirectory() as d:
    for name, defs, want, aluMax in VARIANTS:
        asm = os.path.join(d, 'a.asm')
        if os.path.exists(asm): os.remove(asm)   # never read the asm of the previous variant
        r = subprocess.run([fxc, '/nologo', '/T', 'ps_5_0', '/O3', '/E', 'PS_OceanV5'] + defs + ['/Fc', asm, HL], capture_output=True, cwd=os.path.dirname(HL))
        if r.returncode or not os.path.exists(asm): bad.append('%s: fxc failed (exit %d): %s' % (name, r.returncode, (r.stdout + r.stderr).decode('mbcs', 'replace').strip()[-300:])); continue
        t = open(asm, errors='replace').read()
        if 'SV_SampleIndex' in t or 'linear sample' in t or 'constant sample' in t: bad.append('%s: shades per MSAA sample (SV_SampleIndex / sample interpolation)' % name)
        has = any(l.strip().startswith(('discard', 'discard_')) for l in t.splitlines())
        if has != want: bad.append('%s: discard %s, expected %s' % (name, 'present' if has else 'absent', 'present' if want else 'absent (early Z)'))
        alu = len(re.findall(r'456\.2|1664525', t))   # the literals of the old and the new hash
        if alu > aluMax: bad.append('%s: %d ALU noise hashes (allowed %d) - a lattice hash went back to ALU' % (name, alu, aluMax))
        if 't11' not in t: bad.append('%s: does not read the hash lattice (t11)' % name)
        if 'V5_WAKE=1' in defs:   # one path (19/12): every wake variant reads the buffer   # wakebuf: no per-ship work per pixel
            loops = len(re.findall(r'^\s*loop\b', t, re.M)); dyn = re.findall(r'cb3\[r\d[^\]]*\]', t)
            if loops: bad.append('%s: %d loop instruction(s) in the asm - the per-ship loop is back (the wake buffer must replace it)' % (name, loops))
            if dyn: bad.append('%s: %d dynamic cb3 reads (e.g. %s) - per-ship constants indexed per pixel' % (name, len(dyn), dyn[0]))
            if 't16' not in t: bad.append('%s: does not read the wake buffer (t16)' % name)
            for tx, what in (('t14', 'foam history course axis'), ('t16', 'wakebuf angles k5')):   # J1: no nearest-texel angle read
                if re.search(r'^\s*ld\w*\b[^\n]*\b%s\.' % tx, t, re.M): bad.append('%s: an ld (nearest-texel Load) of %s (%s) - the angle must be Gathered and blended (wkAxisBlend)' % (name, tx, what))
                if not re.search(r'^\s*gather4\w*\b[^\n]*\b%s\.' % tx, t, re.M): bad.append('%s: no gather4 of %s (%s): the blended angle read is gone' % (name, tx, what))
            if 't17' not in t: bad.append('%s: does not read the tile mask (t17) - it would sample tiles CS_WakeBuf skipped this frame' % name)
for f in (HL, os.path.join(os.path.dirname(HL), 'wake_s2.hlsli'), os.path.join(os.path.dirname(HL), 'wake_buf.hlsli'), os.path.join(os.path.dirname(HL), 'rain_fx.hlsli')):   # rain_fx: V4 rain rings (lattice hash only)
    if f.endswith(('wake_buf.hlsli', 'rain_fx.hlsli')) and not os.path.exists(f): continue
    for n, line in enumerate(open(f, encoding='utf-8', errors='replace').read().splitlines(), 1):
        code = line.split('//')[0]
        if re.search(r'\b(tWakeFoam|tWakeBuf)\.Load\s*\(', code): bad.append('%s line %d reads a wake texture with Load (nearest texel; J1: angles are Gathered + wkAxisBlend): %s' % (os.path.basename(f), n, code.strip()[:120]))
        if re.search(r'\b(hash21|hash22|wkHash)\s*\(', code) and not re.search(r'^\s*float2? (hash22|wkHash)\(|hash22\(int2\(id\.xy\)', code):
            bad.append('%s line %d calls the ALU hash outside the lattice fill: %s' % (os.path.basename(f), n, code.strip()[:120]))
print('\n'.join(bad) if bad else 'ocean_ps_check: ok (%d variants: per pixel; discard only where the alpha test needs it; the 2 wake variants: no per-ship loop, no dynamic cb3, read t16 + the tile mask t17; no nearest-texel angle read of t14 / t16)' % len(VARIANTS))
sys.exit(1 if bad else 0)
