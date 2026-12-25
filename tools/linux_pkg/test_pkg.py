"""test_pkg.py - the check of the Linux package, with planted faults (python -B tools/linux_pkg/test_pkg.py).
Builds small ELF files by hand (no compiler, no Linux needed), packs them with pack.py, and runs verify / selftest / bsp.sh on the folder.
Every plant is a fault a real package could have; each must be CAUGHT. Last line: LINUX_PKG PASS or LINUX_PKG FAIL.
A real package from big / A40 is checked the same way: python3 tools/linux_pkg/bsppkg.py verify <folder>."""
import io, os, re, shutil, struct, subprocess, sys, tempfile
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
        self.shaders = {'aaaa1111': b'DXBC1', 'bbbb2222': b'DXBC2'}   # what Windows made
        self.need = None      # what the program asks for: {key: source hash}; None = exactly the shaders above
        self.damage = None    # key of an entry whose bytes change after the index was written
        self.need_native = None   # the sha256 the list names (None: this program's)
        self.game = None   # {relative path: bytes}: the --game folder (the real package's boot files)
        self.ngx = False   # bsp_native linked with the DLSS SDK (NGX's own strings in it, m2_build.sh LB_DLSS)
        self.dlss = None   # file name of the DLSS runtime given as --dlss (None: no --dlss)

    def build(self):
        d = self.d
        make_elf(d('in/bsp_native'), etype=2, **self.native)
        if self.ngx:
            with open(d('in/bsp_native'), 'ab') as f:
                f.write(b'\0' + bsppkg.NGX_MARKERS[0] + b'\0')
        make_elf(d('in/libbink64.so'), **self.bink)
        make_elf(d('in/dxvk/libdxvk_d3d11.so'), **self.d3d11)
        make_elf(d('in/dxvk/libdxvk_dxgi.so'), **self.dxgi)
        with open(d('in/sc/index.tsv'), 'w') as f:
            for k, v in self.shaders.items():
                f.write('%s\tname_%s\tmain\tps_5_0\t0\t%d\t%s\t%s\t\n' % (k, k[0], len(v), bsppkg.fnv64(v), 'src1'))
        for k, v in self.shaders.items():
            with open(d('in/sc/%s.dxbc' % k), 'wb') as f:
                f.write(v if k != self.damage else v[:-1] + b'!')
        with open(d('in/need.tsv'), 'w') as f:
            f.write('# native %s\n' % (self.need_native or bsppkg.sha256(d('in/bsp_native'))))
            for k, src in (self.need or {k: 'src1' for k in self.shaders}).items():
                f.write('%s\tname_%s\tmain\tps_5_0\t0\t0\t\t%s\t\thit\n' % (k, k[0], src))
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
        if self.dlss:   # NVIDIA's runtime: base libraries only, NVSDK_NGX_ strings (notices_check sees DLSS in it)
            make_elf(d('in', self.dlss), needed=['libc.so.6', 'libdl.so.2'], soname=self.dlss, verneed={'libc.so.6': ['GLIBC_2.2.5', 'GLIBC_2.3']})
            with open(d('in', self.dlss), 'ab') as f:
                f.write(b'\0NVSDK_NGX_VULKAN_CreateFeature\0')
            extra += ['--dlss', d('in', self.dlss)]
        buf = io.StringIO()
        old = sys.stdout
        sys.stdout = buf
        try:
            rc = pack.main(['--native', d('in/bsp_native'), '--bink', d('in/libbink64.so'), '--dxvk', d('in/dxvk'),
                            '--shader-cache', d('in/sc'), '--need', d('in/need.tsv'), '--out', out] + extra)
        except SystemExit as e:   # pack.py refused (sys.exit with the reason): no package
            rc = e.code
            buf.write(str(e.code))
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
        cond = bool(cond)
        res.append(cond)
        print('%s: %s' % ('ok  ' if cond else 'FAIL', name))

    def plant(name, cond):
        cond = bool(cond)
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
        # lxcache 23.12: Linux cannot compile a shader: an incomplete, damaged or stale cache is no package
        def refused(word, name):
            t = str(fx.build()[1])
            return 'SHADER CACHE REFUSED' in t and (word in t or word in said[0]) and name in t + said[0]
        said = ['']

        def catch(*a, **k):
            said[0] += ' '.join(map(str, a)) + '\n'
        for what, word, name, change in (
                ('one shader the program asks for is not in the cache', 'MISSING', 'name_c', dict(need={'aaaa1111': 'src1', 'bbbb2222': 'src1', 'cccc3333': 'src1'})),
                ('one shader whose source changed after the dump', 'STALE', 'name_b', dict(need={'aaaa1111': 'src1', 'bbbb9999': 'src2'})),
                ('one damaged entry', 'CORRUPT', 'name_a', dict(damage='aaaa1111')),
                ('the list of another program', 'not the list of this program', '', dict(need_native='0' * 64))):
            for k, v in change.items():
                setattr(fx, k, v)
            said[0] = ''; pack.print = catch
            try:
                got = refused(word, name)
            finally:
                del pack.print
            plant('pack.py refuses: ' + what, got)
            fx.need = fx.damage = fx.need_native = None
        fx.need = {'aaaa1111': 'src1'}; p = fresh(); fx.need = None
        check('an entry the program never asks for is left out of the package', not bad(p) and not os.path.exists(os.path.join(p, 'shader_cache/bbbb2222.dxbc')))
        p = fresh(); open(os.path.join(p, 'shader_cache/aaaa1111.dxbc'), 'wb').write(b'DXBCx'); bsppkg.write_manifest(p)
        plant('verify: a damaged shader (manifest rewritten)', any('CORRUPT name_a' in x for x in bad(p)))
        p = fresh(); os.remove(os.path.join(p, 'shader_cache/need.tsv')); bsppkg.write_manifest(p)
        plant('verify: no list of the shaders the program wants', any('need.tsv' in x for x in bad(p)))
        p = fresh(); open(os.path.join(p, 'bin/bsp_native'), 'ab').write(b'x'); bsppkg.write_manifest(p)
        plant('verify: another program than the one the list came from', any('another program' in x for x in bad(p)))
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
        # lxverify 24.12: one flipped bit after a copy (pctest's bad RAM), in the program, a data file or the manifest itself
        p = fresh(); mid = bsppkg.sha256(os.path.join(p, bsppkg.MANIFEST))
        check('files: a good copy with the build host\'s id', bsppkg.check_files(p, mid[:12])[0] == [])
        for what, c in bsppkg.plant_files(p):
            plant('files: one flipped bit in ' + what, c)
        plant('files: another package\'s id', any('the build host gave' in x for x in bsppkg.check_files(p, '0' * 12)[0]))
        plant('files: an empty id (the build host gave none)', bool(bsppkg.check_files(p, '')[0]))
        reads = iter(['a' * 64, 'b' * 64]); real = bsppkg.read_disk; bsppkg.read_disk = lambda x: next(reads)
        try:
            plant('files: a file that reads different each time = the machine, not the file', 'READS DIFFER' in bsppkg.why_differs('x', 'c' * 64, 'd' * 64))
        finally:
            bsppkg.read_disk = real
        copy = pack.shutil.copyfile

        def flip(s, d):
            copy(s, d)
            if d.endswith('bsp_native'):
                b = bytearray(open(d, 'rb').read()); b[len(b) // 2] ^= 2; open(d, 'wb').write(b)
        pack.shutil.copyfile = flip
        try:
            _p, rc, text = fx.build()   # build() gives pack.py's sys.exit back as (rc, text)
            got = rc not in (0, None) and 'COPY DAMAGED' in text and 'bsp_native' in text
        finally:
            pack.shutil.copyfile = copy
        plant('pack.py: one bit flips while the program is copied into the package', got)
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

        # NVIDIA DLSS (B: pack.py --dlss, C: optional at start). The runtime ships like nvngx_dlss.dll on Windows; a program with NGX code needs it
        RT = 'libnvidia-ngx-dlss.so.310.9.16'; RTP = 'lib/' + RT
        fx.ngx, fx.dlss = True, RT
        p, rc, text = fx.build(); dl = p
        check('NGX program + --dlss: PKG PASS, runtime in lib/ under its versioned name, in the manifest',
              rc == 0 and 'PKG PASS' in text and os.path.isfile(os.path.join(p, RTP)) and RTP in bsppkg.manifest_files(p))
        check('DLSS package: selftest passes, NGX of the driver missing only warns', run_selftest(p, system(tmp))[0] == 0)
        p = fresh(); os.remove(os.path.join(p, RTP))
        n, lines = run_selftest(p, system(tmp))
        check('DLSS runtime missing (manifest kept): verify passes, selftest passes with one WARN line (fallback FSR 2 / TAA)',
              not bad(p) and n == 0 and sum(1 for l in lines if l.startswith('WARN') and 'DLSS runtime missing' in l) == 1)
        plant('files: a copy without the DLSS runtime is damaged (only an installed package may lack it)', bsppkg.check_files(p)[0] == ['%s: listed in the manifest but missing' % RTP])
        os.remove(os.path.join(p, 'lib/libbink64.so'))
        plant('DLSS runtime missing AND a non-optional lib missing (libbink64.so): still FAIL', run_selftest(p, system(tmp))[0] > 0 and any('libbink64.so' in x for x in bad(p)))
        p = fresh(); os.remove(os.path.join(p, RTP)); bsppkg.write_manifest(p)
        plant('NGX program, runtime missing and the manifest rewritten (a pack without it)', any('NGX' in x and 'libnvidia-ngx-dlss' in x for x in bad(p)))
        p = fresh(); n = os.path.join(p, bsppkg.NOTICES); t = open(n, encoding='utf-8').read(); open(n, 'w', encoding='utf-8').write(t.replace('libnvidia-ngx-dlss.so', 'the runtime')); bsppkg.write_manifest(p)
        plant('the notice does not name the Linux DLSS runtime file', any('no NVIDIA DLSS section' in x for x in bad(p)))
        p = fresh(); n = os.path.join(p, bsppkg.NOTICES); t = open(n, encoding='utf-8').read(); open(n, 'w', encoding='utf-8').write(t.replace('NVIDIA DLSS', 'XX')); bsppkg.write_manifest(p)
        plant('the notice has no NVIDIA DLSS section (notices check of the runtime / program)', any('notices:' in x and 'DLSS' in x for x in bad(p)))
        fx.dlss = None
        _p, rc, text = fx.build()
        plant('NGX program and no --dlss: pack.py makes no package (as pack_player.py without nvngx_dlss.dll)', rc not in (0, None) and 'no package' in text and not os.path.isfile(os.path.join(_p, bsppkg.MANIFEST)))
        fx.ngx, fx.dlss = False, RT
        _p, rc, text = fx.build()
        plant('--dlss for a program without NGX code: refused', rc not in (0, None) and 'dead weight' in text)
        fx.ngx, fx.dlss = True, 'libnvidia-ngx-dlss.so'
        _p, rc, text = fx.build()
        plant('--dlss runtime without its version in the name (NGX would not find it): refused', rc not in (0, None) and 'versioned name' in text)
        fx.ngx, fx.dlss = False, None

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
            # D: the player's menu choice reaches the Linux renderer: bsp.sh merges [render] of <run>/boot/bsp_user.ini (linuxopts) into options= and asks DXVK for the
            # NVX extensions. A copy of the DLSS package whose bin/bsp_native is a script that writes its environment; first-start selftest marked done
            fx.game, fx.ngx, fx.dlss = dict(GAME), True, RT
            base = fx.build()[0]; fx.game, fx.ngx, fx.dlss = None, False, None
            sl = lambda x: x.replace('\\', '/')
            gd = os.path.join(tmp, 'gamedir'); os.makedirs(os.path.join(gd, 'scripts'), exist_ok=True)

            def launch(user_ini, env_opts=None, strip_merge=False):
                """(options= of the d3d9.ini bsp.sh wrote, environment bsp_native got)"""
                q = os.path.join(tmp, 'pkg_d'); w = os.path.join(tmp, 'run_d')
                shutil.rmtree(q, ignore_errors=True); shutil.rmtree(w, ignore_errors=True); shutil.copytree(base, q)
                with open(os.path.join(q, bsppkg.NATIVE), 'w', newline='\n') as f:
                    f.write('#!/bin/sh\nenv > "${G64_HOME}env.txt"\n')
                if strip_merge:   # the plant: bsp.sh as it was before the merge (the player's keys never read)
                    b = open(os.path.join(q, 'bsp.sh'), encoding='utf-8').read(); i = b.index('    UOPT=$('); j = b.index('\n', i) + 1
                    open(os.path.join(q, 'bsp.sh'), 'w', encoding='utf-8', newline='\n').write(b[:i] + '    UOPT=\n' + b[j:])
                st = os.path.join(w, 'state', 'bsp'); os.makedirs(st)
                open(os.path.join(st, 'selftest_ok_' + bsppkg.sha256(os.path.join(q, bsppkg.MANIFEST))[:16]), 'w').close()
                sv = os.path.join(w, 'save'); os.makedirs(sv)
                if user_ini is not None:
                    os.makedirs(os.path.join(w, 'run', 'boot'))   # where the game's Options pages write it (video_page.cpp userIni)
                    open(os.path.join(w, 'run', 'boot', 'bsp_user.ini'), 'wb').write(user_ini.encode())
                e = {k: v for k, v in os.environ.items() if not k.startswith(('DXVK_', 'BSP_', 'G64_'))}
                e.update(XDG_DATA_HOME=sl(os.path.join(w, 'state')), BSP_GAME_DIR=sl(gd), BSP_RUN_DIR=sl(os.path.join(w, 'run')), BSP_SAVE_DIR=sl(sv))
                if env_opts:
                    e['BSP_RENDER_OPTIONS'] = env_opts
                subprocess.run([bash, os.path.join(q, 'bsp.sh')], capture_output=True, text=True, env=e)
                try:
                    o = [l[8:].strip() for l in open(os.path.join(w, 'run', 'd3d9.ini')) if l.startswith('options=')][0]
                    en = dict(l.rstrip('\n').split('=', 1) for l in open(os.path.join(w, 'run', 'env.txt')) if '=' in l)
                except (OSError, IndexError):
                    return '', {}
                return o, en
            SHIPPED = re.search(r'^    OPT="([^"]*)"', open(os.path.join(HERE, 'bsp.sh'), encoding='utf-8').read(), re.M).group(1)   # whatever ships today
            UI = '; bsp_user.ini - written by Options\r\n[realism]\r\ndlss=performance\r\n[render]\r\ndlss=quality\r\nbad=a,b\r\n;x=1\r\n[sea]\r\nfoam=0\r\n'
            o, en = launch(UI)
            check('player [render] dlss=quality: options= ends with it (CRLF file, other sections / comments / commas left out), DXVK_NATIVE_NVX=1, '
                  'BSP_DLSS_PATH=<package>/lib',
                  o == SHIPPED + ',dlss=quality' and en.get('DXVK_NATIVE_NVX') == '1' and en.get('BSP_DLSS_PATH', '').endswith('pkg_d/lib'))
            o, en = launch(UI, 'dlss=off')
            check('BSP_RENDER_OPTIONS after the player (dlss=off wins): no DXVK_NATIVE_NVX', o.endswith(',dlss=quality,dlss=off') and 'DXVK_NATIVE_NVX' not in en and en)
            o, en = launch('[render]\r\ndlss=balanced\r\nupscaler=dlss\r\n')   # what the menu row Upscaler writes for DLSS Balanced
            check('menu Upscaler = DLSS Balanced: both keys in options=, DXVK_NATIVE_NVX=1', o.endswith(',dlss=balanced,upscaler=dlss') and en.get('DXVK_NATIVE_NVX') == '1')
            o, en = launch('[render]\nupscaler=dlss\n')
            check('player upscaler=dlss (LF file): DXVK_NATIVE_NVX=1', o.endswith(',upscaler=dlss') and en.get('DXVK_NATIVE_NVX') == '1')
            o, en = launch('[render]\nupscaler=4\n')   # the number of the same word (temporal::parseUpscaler)
            check('player upscaler=4 (= dlss): DXVK_NATIVE_NVX=1', o.endswith(',upscaler=4') and en.get('DXVK_NATIVE_NVX') == '1')
            o, en = launch(None)
            check('no player file: options = OPT only, no DXVK_NATIVE_NVX (stock DXVK device)', o == SHIPPED and 'DXVK_NATIVE_NVX' not in en and en)
            o, en = launch(UI, strip_merge=True)
            plant('bsp.sh without the merge: the menu choice dlss=quality does not reach the renderer', bool(en) and not o.endswith('dlss=quality') and 'DXVK_NATIVE_NVX' not in en)
        else:
            print('SKIP: no bash, bsp.sh not run')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    ok = all(res) and all(caught) and len(caught) >= 15
    print('LINUX_PKG %s (%d checks, %d plants caught of %d)' % ('PASS' if ok else 'FAIL', sum(res), sum(caught), len(caught)))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
