"""test_pkg.py - the check of the Linux package, with planted faults (python -B tools/linux_pkg/test_pkg.py).
Builds small ELF files by hand (no compiler, no Linux needed), packs them with pack.py, and runs verify / selftest / bsp.sh on the folder.
Every plant is a fault a real package could have; each must be CAUGHT. Last line: LINUX_PKG PASS or LINUX_PKG FAIL.
A real package from big / A40 is checked the same way: python3 tools/linux_pkg/bsppkg.py verify <folder>."""
import io, os, shutil, struct, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import bsppkg, pack

P = struct.pack
GOOD_LIBC = ['GLIBC_2.2.5', 'GLIBC_2.14', 'GLIBC_2.34', 'GLIBC_2.35']


def make_elf(path, needed=(), soname=None, verneed=None, rpath=None, machine=62, etype=3):
    """a minimal ELF64 shared object: one load segment, a dynamic section with NEEDED / SONAME / RUNPATH / VERNEED"""
    strs = bytearray(b'\0')

    def S(x):
        i = len(strs)
        strs.extend(x.encode() + b'\0')
        return i
    dyn = [(1, S(n)) for n in needed]
    if soname:
        dyn.append((14, S(soname)))
    if rpath:
        dyn.append((29, S(rpath)))
    items = [(S(f), [S(n) for n in names]) for f, names in (verneed or {}).items()]
    off_str = 64 + 2 * 56
    off_vn = (off_str + len(strs) + 7) & ~7
    vn = bytearray()
    for fi, (fo, no) in enumerate(items):
        vn += P('<HHIII', 1, len(no), fo, 16, 16 + 16 * len(no) if fi < len(items) - 1 else 0)
        for ai, n in enumerate(no):
            vn += P('<IHHII', 0, 0, 2 + ai, n, 16 if ai < len(no) - 1 else 0)
    off_dyn = (off_vn + len(vn) + 7) & ~7
    dyn.append((5, off_str))
    if items:
        dyn += [(0x6ffffffe, off_vn), (0x6fffffff, len(items))]
    dyn.append((0, 0))
    dynb = b''.join(P('<qQ', t, v) for t, v in dyn)
    total = off_dyn + len(dynb)
    b = bytearray(b'\x7fELF' + bytes([2, 1, 1, 0]) + bytes(8) + P('<HHIQQQIHHHHHH', etype, machine, 1, 0, 64, 0, 0, 64, 56, 2, 0, 0, 0))
    b += P('<IIQQQQQQ', 1, 5, 0, 0, 0, total, total, 0x1000) + P('<IIQQQQQQ', 2, 6, off_dyn, off_dyn, off_dyn, len(dynb), len(dynb), 8)
    b += strs
    b += bytes(off_vn - len(b)) + vn
    b += bytes(off_dyn - len(b)) + dynb
    with open(path, 'wb') as f:
        f.write(b)


class Fixture:
    """inputs of pack.py in a temp folder; the options change one thing each"""
    def __init__(self, root):
        self.root = root
        d = self.d = lambda *x: os.path.join(root, *x)
        os.makedirs(d('in/dxvk'))
        os.makedirs(d('in/sc'))
        self.native = dict(needed=['libc.so.6', 'libm.so.6', 'libdl.so.2'], verneed={'libc.so.6': GOOD_LIBC})
        self.bink = dict(needed=['libm.so.6', 'libc.so.6'], soname='libbink64.so', verneed={'libc.so.6': GOOD_LIBC})
        self.d3d11 = dict(needed=['libdxvk_dxgi.so', 'libstdc++.so.6', 'libc.so.6'], soname='libdxvk_d3d11.so',
                          verneed={'libc.so.6': GOOD_LIBC, 'libstdc++.so.6': ['GLIBCXX_3.4.30', 'CXXABI_1.3.13']})
        self.dxgi = dict(needed=['libSDL2-2.0.so.0', 'libc.so.6'], soname='libdxvk_dxgi.so', verneed={'libc.so.6': GOOD_LIBC})
        self.shaders = {'aaaa1111': b'DXBC1', 'bbbb2222': b'DXBC2'}
        self.game = None   # {relative path: bytes}: the --game folder (the real package's boot files)

    def build(self):
        d = self.d
        make_elf(d('in/bsp_native'), etype=2, **self.native)
        make_elf(d('in/libbink64.so'), **self.bink)
        make_elf(d('in/dxvk/libdxvk_d3d11.so'), **self.d3d11)
        make_elf(d('in/dxvk/libdxvk_dxgi.so'), **self.dxgi)
        with open(d('in/sc/index.tsv'), 'w') as f:
            for k in self.shaders:
                f.write('%s\tname\tmain\tps_5_0\t0\t5\n' % k)
        for k, v in self.shaders.items():
            with open(d('in/sc/%s.dxbc' % k), 'wb') as f:
                f.write(v)
        out = d('pkg')
        shutil.rmtree(out, ignore_errors=True)
        shutil.rmtree(d('in/game'), ignore_errors=True)
        extra = []
        if self.game:
            for rel, b in self.game.items():
                os.makedirs(os.path.dirname(d('in/game', rel)), exist_ok=True)
                with open(d('in/game', rel), 'wb') as f:
                    f.write(b)
            extra = ['--game', d('in/game')]
        buf = io.StringIO()
        old = sys.stdout
        sys.stdout = buf
        try:
            rc = pack.main(['--native', d('in/bsp_native'), '--bink', d('in/libbink64.so'), '--dxvk', d('in/dxvk'),
                            '--shader-cache', d('in/sc'), '--out', out] + extra)
        finally:
            sys.stdout = old
        return out, rc, buf.getvalue()


def system(root, sdl=True, vulkan=True, icd=True, pulse=True, alsa=False):
    """a made-up machine: folders of libraries and drivers, passed as the environment of selftest"""
    s, ic = os.path.join(root, 'sys'), os.path.join(root, 'icd')
    shutil.rmtree(s, ignore_errors=True)
    shutil.rmtree(ic, ignore_errors=True)
    os.makedirs(s)
    os.makedirs(ic)
    for ok, n in ((sdl, 'libSDL2-2.0.so.0'), (vulkan, 'libvulkan.so.1'), (pulse, 'libpulse.so.0'), (alsa, 'libasound.so.2')):
        if ok:
            open(os.path.join(s, n), 'w').close()
    if icd:
        open(os.path.join(ic, 'x_icd.json'), 'w').close()
    return {'BSP_SYSLIB_DIRS': s, 'BSP_ICD_DIRS': ic, 'DISPLAY': ':0', 'PATH': os.environ.get('PATH', '')}


def run_selftest(pkg, env, glibc=(2, 35)):
    lines = []
    n = bsppkg.selftest(pkg, env, lines.append, glibc)
    return n, lines


def main():
    res, caught = [], []
    tmp = tempfile.mkdtemp(prefix='bsp_pkg_test_')

    def check(name, cond):
        res.append(cond)
        print('%s: %s' % ('ok  ' if cond else 'FAIL', name))

    def plant(name, cond):
        caught.append(cond)
        print('%s: %s' % ('PLANT CAUGHT' if cond else 'PLANT MISSED', name))
    try:
        fx = Fixture(tmp)
        pkg, rc, text = fx.build()
        check('pack + verify of a good package (PKG PASS)', rc == 0 and 'PKG PASS' in text)
        check('good package: selftest on a complete machine passes', run_selftest(pkg, system(tmp))[0] == 0)
        n, lines = run_selftest(pkg, system(tmp, pulse=False))
        check('missing Pulse only warns and is listed', n == 0 and any(l.startswith('WARN') and 'Pulse' in l for l in lines))
        n, lines = run_selftest(pkg, system(tmp, sdl=False))
        check('missing SDL2 is listed (FAIL)', n >= 1 and any('SDL2' in l and l.startswith('FAIL') for l in lines))
        n, lines = run_selftest(pkg, system(tmp, vulkan=False, icd=False))
        check('missing Vulkan loader and driver are listed (2 FAIL)', n == 2)
        n, lines = run_selftest(pkg, system(tmp), glibc=(2, 31))
        check('a host glibc older than the package needs is listed', n == 1 and any('glibc 2.31' in l for l in lines))

        # plants on the package folder: each must make verify fail
        def fresh():
            return fx.build()[0]

        def bad(p):
            return bsppkg.verify(p)[0]
        p = fresh(); os.remove(os.path.join(p, 'lib/libbink64.so'))
        plant('one .so missing (libbink64.so), manifest kept', any('libbink64.so' in x for x in bad(p)) and run_selftest(p, system(tmp))[0] > 0)
        p = fresh(); os.remove(os.path.join(p, 'lib/libbink64.so')); bsppkg.write_manifest(p)
        plant('one .so missing and the manifest rewritten', any('libbink64.so' in x for x in bad(p)))
        p = fresh(); os.remove(os.path.join(p, 'lib/libdxvk_dxgi.so'))
        plant('dxvk .so missing (libdxvk_dxgi.so)', any('libdxvk_dxgi' in x for x in bad(p)))
        p = fresh(); open(os.path.join(p, 'lib/libbink64.so'), 'ab').write(b'x')
        plant('a file changed after packing (sha256)', any('libbink64.so' in x for x in bad(p)))
        fx.native['verneed'] = {'libc.so.6': GOOD_LIBC + ['GLIBC_2.36', 'GLIBC_2.38']}
        p = fresh(); b = bad(p)
        plant('bsp_native needs GLIBC_2.38', any('GLIBC_2.38' in x and 'bsp_native' in x for x in b))
        fx.native['verneed'] = {'libc.so.6': GOOD_LIBC}
        fx.bink['verneed'] = {'libc.so.6': GOOD_LIBC + ['GLIBC_2.36']}
        p = fresh()
        plant('libbink64.so needs GLIBC_2.36', any('GLIBC_2.36' in x for x in bad(p)))
        fx.bink['verneed'] = {'libc.so.6': GOOD_LIBC}
        fx.native['needed'] = ['libstdc++.so.6', 'libc.so.6']
        p = fresh()
        plant('bsp_native needs a dynamic libstdc++', any('static' in x for x in bad(p)))
        fx.native['needed'] = ['libc.so.6']
        fx.d3d11['verneed'] = {'libc.so.6': GOOD_LIBC, 'libstdc++.so.6': ['GLIBCXX_3.4.32']}
        p = fresh()
        plant('dxvk lib needs GLIBCXX_3.4.32 (gcc 13)', any('GLIBCXX_3.4.32' in x for x in bad(p)))
        fx.d3d11['verneed'] = {'libc.so.6': GOOD_LIBC}
        fx.dxgi['needed'] = ['libdxvk_missing.so', 'libc.so.6']
        p = fresh()
        plant('a package .so needs another own library that is not there', any('libdxvk_missing' in x for x in bad(p)))
        fx.dxgi['needed'] = ['libSDL2-2.0.so.0', 'libc.so.6']
        fx.bink['rpath'] = '/home/x/build/lib'
        p = fresh()
        plant('an absolute rpath of the build machine', any('rpath' in x for x in bad(p)))
        fx.bink['rpath'] = '$ORIGIN'
        p = fresh()
        check('an $ORIGIN rpath is fine', not bad(p))
        fx.bink['rpath'] = None
        fx.native['machine'] = 3
        p = fresh()
        plant('an ELF for another CPU', any('x86-64' in x for x in bad(p)))
        fx.native['machine'] = 62
        p = fresh(); os.remove(os.path.join(p, 'shader_cache/bbbb2222.dxbc'))
        plant('one shader of the cache missing', any('bbbb2222' in x for x in bad(p)))
        p = fresh(); shutil.rmtree(os.path.join(p, 'shader_cache'))
        plant('no shader cache at all', any('shader_cache' in x for x in bad(p)))
        p = fresh(); os.remove(os.path.join(p, 'bsp.sh'))
        plant('launcher missing', any('bsp.sh' in x for x in bad(p)))
        p = fresh(); open(os.path.join(p, 'lib/libbink64.so'), 'wb').write(b'not an elf')
        plant('a .so that is not an ELF file', any('ELF' in x for x in bad(p)))
        p = fresh(); os.remove(os.path.join(p, 'THIRD_PARTY_NOTICES.txt'))
        plant('THIRD_PARTY_NOTICES.txt missing', any('THIRD_PARTY_NOTICES.txt' in x for x in bad(p)))
        p = fresh(); n = os.path.join(p, 'THIRD_PARTY_NOTICES.txt'); open(n, 'w').write('no sections'); open(os.path.join(p, 'bin/bsp_native'), 'ab').write('FSR2_PreparedInputColor'.encode('utf-32-le')); bsppkg.write_manifest(p)
        plant('the program carries FSR2 code, the notice has no FSR2 section', any('notices:' in x and 'FSR2' in x for x in bad(p)))
        # L20.1: lib/libbink64.so is LGPL 2.1 (FFmpeg): licence text, source archive (with its build lines) and a notice section go along
        p = fresh()
        check('the package carries the bink64 LGPL text, README and source', all(os.path.isfile(os.path.join(p, r)) for r in bsppkg.BINK_FILES))
        p = fresh(); os.remove(os.path.join(p, bsppkg.BINK_LGPL)); bsppkg.write_manifest(p)
        plant('bink64 LGPL text missing (manifest rewritten)', any(bsppkg.BINK_LGPL in x for x in bad(p)))
        p = fresh(); open(os.path.join(p, bsppkg.BINK_LGPL), 'w').write('MIT licence'); bsppkg.write_manifest(p)
        plant('bink64 licence file is not the LGPL 2.1 text', any('not the text of the GNU LGPL' in x for x in bad(p)))
        p = fresh(); n = os.path.join(p, bsppkg.NOTICES); t = open(n, encoding='utf-8').read(); open(n, 'w', encoding='utf-8').write(t.replace('lib/libbink64.so', 'lib/libother.so')); bsppkg.write_manifest(p)
        plant('the notice has no section for lib/libbink64.so', any('no section for lib/libbink64.so' in x for x in bad(p)))
        p = fresh(); import tarfile as _tf; a = os.path.join(p, bsppkg.BINK_FILES[2])
        with _tf.open(a, 'w:gz') as tf:
            ti = _tf.TarInfo('bink64/README.txt'); ti.size = 1; tf.addfile(ti, io.BytesIO(b'x'))
        bsppkg.write_manifest(p)
        plant('bink64 source archive without the source', any('glue/bink64.h' in x for x in bad(p)))
        p = fresh(); open(os.path.join(p, bsppkg.STAMP), 'w').write('tree x'); bsppkg.write_manifest(p)
        check('BUILD.txt is a package file', not bad(p))
        p = fresh(); open(os.path.join(p, 'extra.bin'), 'w').write('x')
        plant('a file that is not in the manifest', any('extra.bin' in x for x in bad(p)))
        # the real package (M7): game/ with the boot's files; game data (a model) must never be in it
        GAME = {'bsp_guest.exe': b'MZ', 'PATCHES.tsv': b'x', 'clean/replace.ini': b'x', 'bsp_ultra.ini': b'x', 'analysis/shaders_bin/a.bin': b'x'}
        fx.game = dict(GAME)
        p = fresh()
        check('a package with game/ (boot files) passes verify', not bad(p))
        fx.game = dict(GAME, **{'models/ships/yamato.mdl': b'private'})
        p = fresh()
        plant('game data (a model) packed into game/', any('models/ships/yamato.mdl' in x and 'game data' in x for x in bad(p)))
        fx.game = dict(GAME); del fx.game['bsp_guest.exe']
        p = fresh()
        plant('game/ without bsp_guest.exe', any('game/bsp_guest.exe: missing' in x for x in bad(p)))
        fx.game = None
        p = fresh(); os.makedirs(os.path.join(p, 'terrain')); open(os.path.join(p, 'terrain/x.ter'), 'w').write('x'); bsppkg.write_manifest(p)
        plant('game data at the top of the package (manifest rewritten)', any('terrain/x.ter' in x for x in bad(p)))

        # the launcher: the same checks through bash (skipped where there is no bash)
        bash = shutil.which('bash')
        if bash:
            p = fresh()
            env = dict(os.environ, XDG_DATA_HOME=os.path.join(tmp, 'home'), **system(tmp))
            r = subprocess.run([bash, os.path.join(p, 'bsp.sh'), '--selftest'], capture_output=True, text=True, env=env)
            check('bsp.sh --selftest: BSP SELFTEST PASS, exit 0', r.returncode == 0 and 'BSP SELFTEST PASS' in r.stdout)
            os.remove(os.path.join(p, 'lib/libbink64.so'))
            r = subprocess.run([bash, os.path.join(p, 'bsp.sh'), '--selftest'], capture_output=True, text=True, env=env)
            plant('bsp.sh --selftest with one .so missing: exit 1, names the file', r.returncode == 1 and 'libbink64.so' in r.stdout)
            r = subprocess.run([bash, os.path.join(p, 'bsp.sh')], capture_output=True, text=True, env=env)
            plant('bsp.sh first start with one .so missing: stops before bsp_native', r.returncode == 1 and 'found problems' in r.stdout)
        else:
            print('SKIP: no bash, bsp.sh not run')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    ok = all(res) and all(caught) and len(caught) >= 15
    print('LINUX_PKG %s (%d checks, %d plants caught of %d)' % ('PASS' if ok else 'FAIL', sum(res), sum(caught), len(caught)))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
