# ocean_ps_check.py - check: the sea pixel shader runs once per pixel and its early-Z variants have no discard.
# Bug classes (oceanopt 19/12, Lenovo GPU profile: the sea is 40 % of the frame on a 3072x1920 MSAA x4 target):
#   - a PS that reads SV_SampleIndex or has a sample-rate input shades every MSAA sample: 4x the cost of the biggest draw;
#   - discard in the sea PS while the sea writes depth = late Z: sea pixels behind ships / outside the stencil are shaded for nothing.
#     The host binds the V5_ATEST=0 variants (no discard) when the game's alpha test passes alpha 1.0; they must stay discard-free.
# Compiles the four PS_OceanV5 variants exactly as renderer/build.py does (fxc /O3) and reads the assembly.
#   - (hash lattice, 19/12) the noise hash of integer lattice points comes from the 513x513 table at t11 (CS_HashLattice): no PS variant may
#     compute hash21 / wkHash in ALU except Worley's off-lattice second hash (wkHashOff, 9 per Worley, 16 Worleys = 144 in the wake PS);
#     every PS variant must read t11. Sources: hash21( / wkHash( may only be called by the lattice fill, wkHashOff and the non-lattice fallback.
#   python -B tools/checks/ocean_ps_check.py [--root WT] [--hlsl FILE]     exit 0 = ok, 1 = violation
import glob, os, re, subprocess, sys, tempfile
ROOT = os.environ.get('BSP_WT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
if '--root' in sys.argv: ROOT = os.path.abspath(sys.argv[sys.argv.index('--root') + 1])
HL = ROOT + '/src/x64/renderer/src/host_dx11/ocean_v5/ocean_v5_game.hlsl'
if '--hlsl' in sys.argv: HL = os.path.abspath(sys.argv[sys.argv.index('--hlsl') + 1])
fxc = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]
VARIANTS = (('PS_OceanV5', [], True, 0), ('PS_OceanV5 wake', ['/D', 'V5_WAKE=1'], True, 144),
            ('PS_OceanV5 no-discard', ['/D', 'V5_ATEST=0'], False, 0), ('PS_OceanV5 wake no-discard', ['/D', 'V5_WAKE=1', '/D', 'V5_ATEST=0'], False, 144))   # last: ALU hashes allowed (Worley off-lattice)
bad = []
with tempfile.TemporaryDirectory() as d:
    for name, defs, want, aluMax in VARIANTS:
        asm = os.path.join(d, 'a.asm')
        r = subprocess.run([fxc, '/nologo', '/T', 'ps_5_0', '/O3', '/E', 'PS_OceanV5'] + defs + ['/Fc', asm, HL], capture_output=True, cwd=os.path.dirname(HL))
        if r.returncode: bad.append('%s: fxc failed: %s' % (name, (r.stdout + r.stderr).decode('mbcs', 'replace')[-300:])); continue
        t = open(asm, errors='replace').read()
        if 'SV_SampleIndex' in t or 'linear sample' in t or 'constant sample' in t: bad.append('%s: shades per MSAA sample (SV_SampleIndex / sample interpolation)' % name)
        has = any(l.strip().startswith(('discard', 'discard_')) for l in t.splitlines())
        if has != want: bad.append('%s: discard %s, expected %s' % (name, 'present' if has else 'absent', 'present' if want else 'absent (early Z)'))
        alu = len(re.findall(r'456\.2', t))   # the hash's literal 456.21: one per ALU hash
        if alu > aluMax: bad.append('%s: %d ALU noise hashes (allowed %d: Worley off-lattice only) - a lattice hash went back to ALU' % (name, alu, aluMax))
        if 't11' not in t: bad.append('%s: does not read the hash lattice (t11)' % name)
src = open(HL, encoding='utf-8', errors='replace').read() + open(os.path.join(os.path.dirname(HL), 'wake_s2.hlsli'), encoding='utf-8', errors='replace').read()
for n, line in enumerate(src.splitlines(), 1):
    code = line.split('//')[0]
    if re.search(r'\b(hash21|wkHash)\s*\(', code) and not re.search(r'^\s*float (hash21|wkHash|wkHashL|wkHashOff)\(|hash21\(float2\(id\.xy\)', code):
        bad.append('source line %d calls the ALU hash outside the lattice fill / wkHashOff: %s' % (n, code.strip()[:120]))
print('\n'.join(bad) if bad else 'ocean_ps_check: ok (4 variants: per pixel; discard only where the alpha test needs it)')
sys.exit(1 if bad else 0)
