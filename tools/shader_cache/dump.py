"""dump.py OUT [--r4test EXE] [--shaders DIR] [--seed DIR] - the whole shader cache of this tree's renderer, made on Windows without a game and without a flight.

1 OUT/analysis   the shader texts exactly as the packages have them (m7_pack.sh, pack_player.py): local.json "shaders" + this tree's own
                 src/x64/renderer/shaders/*/*.hlsl over them. No .cso: with a cache mode the renderer does not read them.
2 OUT/cache      r4test.exe --shader-dump with BSP_SHADER_CACHE=dump: the renderer's sweep (shader_sweep.inl) compiles every shader it can ask for.
                 Entries already there (or in --seed) and undamaged are kept, so a second run compiles only what changed.
   OUT/need.tsv  what it asked for
3 checks         shcache.py bad (against known_bad.txt), check; then a run with BSP_SHADER_CACHE=read must find everything; prewarm_check.py.
r4test.exe: of a finished build of this tree (<out>/player/tree_*/renderer/tests/r4test.exe), else build_r4test.py.
One process, idle priority. About 1.5 to 4 minutes the first time (some 2900 D3DCompile calls), seconds with a warm OUT. Last line: SHADER DUMP PASS | FAIL."""
import glob, json, os, shutil, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import prewarm_check
import shcache


def stage(shaders, out):
    """the packages' shader texts in out (rebuilt when anything differs in name, size or bytes)"""
    want = {}
    for sub in ('shaders_bin', 'shaders_sm5'):
        for dp, dn, fn in os.walk(os.path.join(shaders, sub)):
            dn[:] = [d for d in dn if not d.startswith('cso')]
            for f in fn:
                want[os.path.relpath(os.path.join(dp, f), shaders)] = os.path.join(dp, f)
    for f in glob.glob(os.path.join(REPO, 'src/x64/renderer/shaders/*/*.hlsl')):
        rel = os.path.join('shaders_sm5', os.path.basename(f))
        if rel not in want:
            sys.exit('dump: %s is no shader of %s' % (f, shaders))
        want[rel] = f
    n = 0
    for dp, _dn, fn in os.walk(out):
        for f in fn:
            if os.path.relpath(os.path.join(dp, f), out) not in want:
                os.remove(os.path.join(dp, f))
    for rel, src in want.items():
        d = os.path.join(out, rel)
        b = open(src, 'rb').read()
        if os.path.isfile(d) and open(d, 'rb').read() == b:
            continue
        os.makedirs(os.path.dirname(d), exist_ok=True); open(d, 'wb').write(b); n += 1
    print('texts: %d files, %d new or changed' % (len(want), n))


def sweep(exe, out, mode):
    need = os.path.join(out, 'need%s.tsv' % ('' if mode == 'dump' else '_read')); log = os.path.join(out, 'sweep_%s.log' % mode)
    for f in (need, log):
        if os.path.exists(f):
            os.remove(f)
    env = dict(os.environ, BSP_SHADER_CACHE=mode, BSP_SHADER_CACHE_DIR=os.path.join(out, 'cache'), BSP_SHADER_NEED=need); t = time.time()
    r = subprocess.run([exe, '--shader-dump', os.path.join(out, 'analysis'), log], env=env, cwd=out, stdout=subprocess.DEVNULL, creationflags=0x40 | 0x08000000)
    said = [ln.rstrip() for ln in open(log, encoding='utf-8', errors='replace') if 'shader sweep' in ln or 'SHADER SWEEP' in ln or 'shader cache:' in ln] if os.path.exists(log) else ['no log']
    print('\n'.join(x[15:] for x in said[-6:])); print('%s: %.0f s, exit %d' % (mode, time.time() - t, r.returncode))
    return r.returncode == 0 and any('SHADER SWEEP PASS' in x for x in said), need


def main(a):
    sys.stdout.reconfigure(line_buffering=True)
    opt = {}
    for k in ('--r4test', '--shaders', '--seed'):
        if k in a:
            i = a.index(k); opt[k] = a[i + 1]; del a[i:i + 2]
    if len(a) != 1:
        print(__doc__); return 2
    out = os.path.abspath(a[0]); os.makedirs(out, exist_ok=True)
    exe = opt.get('--r4test') or next(iter(sorted(glob.glob(os.path.join(REPO, 'out/player/tree_*/renderer/tests/r4test.exe')))), None)
    if not exe:
        sys.exit('dump: no r4test.exe: build this tree, or build_r4test.py and --r4test')
    sh = opt.get('--shaders')
    if not sh:
        lj = next((p for p in (os.path.join(REPO, 'local.json'), 'C:/BSP/BSP_Source/local.json') if os.path.isfile(p)), None); sh = json.load(open(lj))['shaders'] if lj else sys.exit('dump: --shaders')
    if opt.get('--seed') and not os.path.exists(os.path.join(out, 'cache')):
        shutil.copytree(opt['--seed'], os.path.join(out, 'cache'))
    stage(sh, os.path.join(out, 'analysis'))
    ok, need = sweep(os.path.abspath(exe), out, 'dump')
    if not os.path.exists(need):
        print('SHADER DUMP FAIL: no list'); return 1
    bad = shcache.known_bad(need); bad |= shcache.check(os.path.join(out, 'cache'), need)
    ok2, _ = sweep(os.path.abspath(exe), out, 'read')
    good = ok and ok2 and not bad and not prewarm_check.main([out, os.path.abspath(exe)])   # ng2_hitch: what is made before play is what the draws ask for
    print('SHADER DUMP %s: %s' % ('PASS' if good else 'FAIL', os.path.join(out, 'cache'))); return 0 if good else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
