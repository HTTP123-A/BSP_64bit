"""bsppkg.py - checks of the Linux player package (plan M7, docs/proposals/linux_native_plan.md).

One file, no libraries, runs on the machine that packs (Windows or Linux) and on the player's machine (python3 of Ubuntu):
  python3 bsppkg.py verify  <folder>   layout + manifest hashes + every ELF file (glibc, libstdc++, needed libraries)
  python3 bsppkg.py selftest <folder>  verify + what this machine must have (SDL2, Vulkan loader and driver, Pulse/ALSA, glibc)
  python3 bsppkg.py elf <file>         what the reader sees in one ELF file
Exit 0 = pass, 1 = a problem was found, 2 = bad usage. Lines: OK / WARN / FAIL, then one verdict line.

The ELF reader reads the dynamic section from the program headers only (no objdump, no readelf), so the same check runs
where there are no binutils. It lists the library versions the file asks for (the same data as `objdump -T`'s GLIBC_x.y)."""
import hashlib, glob, os, re, struct, subprocess, sys

GLIBC_MAX = (2, 35)        # Ubuntu 22.04: a package that needs more does not start there
GLIBCXX_MAX = (3, 4, 30)   # libstdc++ of Ubuntu 22.04 (gcc 12)
CXXABI_MAX = (1, 3, 13)
BASE_LIBS = {'libc.so.6', 'libm.so.6', 'libdl.so.2', 'libpthread.so.0', 'librt.so.1', 'libutil.so.1', 'libresolv.so.2',
             'ld-linux-x86-64.so.2', 'libgcc_s.so.1', 'libstdc++.so.6'}   # glibc and the compiler runtime: always on the system
OWN_PREFIXES = ('libbink64', 'libdxvk_')   # a needed library with such a name must be in the package
MANIFEST = 'MANIFEST.tsv'
NATIVE = 'bin/bsp_native'
CHECK = 'check/bsppkg.py'
# every package has these; the globs need at least one file
NOTICES = 'THIRD_PARTY_NOTICES.txt'          # the third-party notice (src/x64/package/, taa 48a14f339), at the package root as on Windows
NOTICES_CHECK = 'check/notices_check.py'       # tools/build/notices_check.py: code of a component in a program needs its section in the notice
# lib/libbink64.so is FFmpeg code (LGPL 2.1): the package carries the licence text, bink64's README and its whole source (L20.1)
BINK_LGPL = 'licenses/bink64/COPYING.LGPLv2.1'
BINK_FILES = [BINK_LGPL, 'licenses/bink64/README.txt', 'licenses/bink64/bink64_source.tar.gz']
STAMP = 'BUILD.txt'   # optional: the tree commit and the core / rows the program was linked from (release.py build --linux checks it)
REQUIRED = ['bsp.sh', NATIVE, 'lib/libbink64.so', CHECK, 'shader_cache/index.tsv', NOTICES, NOTICES_CHECK] + BINK_FILES
REQUIRED_GLOBS = ['lib/libdxvk_d3d11.so*', 'lib/libdxvk_dxgi.so*', 'shader_cache/*.dxbc']
# the real package (linux_m1 M7) has game/: the boot's own files. Nothing else may be in it - above all no game data (models, terrain, ...:
# private models never leave the owner's game folder; bsp.sh reads that folder from BSP_GAME_DIR)
GAME_REQUIRED = ['game/bsp_guest.exe', 'game/PATCHES.tsv', 'game/clean/replace.ini', 'game/bsp_ultra.ini']
GAME_ALLOWED = re.compile(r'game/(bsp_guest\.exe|PATCHES\.tsv|clean/replace\.ini|bsp_ultra\.ini|boot/[^/]+\.ini|analysis/(shaders_(bin|sm5)|shader_overlays)/.+)$')
TOP_ALLOWED = re.compile(r'(bsp\.sh|bin/bsp_native|lib/[^/]+|shader_cache/[^/]+|check/bsppkg\.py|check/notices_check\.py|THIRD_PARTY_NOTICES\.txt|BUILD\.txt|licenses/bink64/(COPYING\.LGPLv2\.1|README\.txt|bink64_source\.tar\.gz)|game/.+)$')


class ElfError(Exception):
    pass


def _ver(name, prefix):
    m = re.fullmatch(prefix + r'_(\d+(?:\.\d+)+)', name)
    return tuple(int(x) for x in m.group(1).split('.')) if m else None


def elf_info(path):
    """dict: type, machine, needed[], soname, rpath[], versions{library: [version names]}"""
    with open(path, 'rb') as f:
        d = f.read()
    try:
        if d[:4] != b'\x7fELF':
            raise ElfError('not an ELF file')
        if d[4] != 2 or d[5] != 1:
            raise ElfError('not a 64-bit little-endian ELF file')
        e_type, e_machine = struct.unpack_from('<HH', d, 16)
        e_phoff, = struct.unpack_from('<Q', d, 32)
        e_phentsize, e_phnum = struct.unpack_from('<HH', d, 54)
        loads, dyn = [], None
        for i in range(e_phnum):
            p_type, _fl, p_off, p_va, _pa, p_fsz, _msz, _al = struct.unpack_from('<IIQQQQQQ', d, e_phoff + i * e_phentsize)
            if p_type == 1:
                loads.append((p_va, p_off, p_fsz))
            elif p_type == 2:
                dyn = (p_off, p_fsz)

        def off(va):
            for v, o, s in loads:
                if v <= va < v + s:
                    return o + va - v
            raise ElfError('address 0x%x is in no segment' % va)

        info = {'type': e_type, 'machine': e_machine, 'needed': [], 'soname': None, 'rpath': [], 'versions': {}}
        if dyn is None:
            return info
        tags = []
        for p in range(dyn[0], dyn[0] + dyn[1], 16):
            tag, val = struct.unpack_from('<qQ', d, p)
            if tag == 0:
                break
            tags.append((tag, val))
        strtab = next((v for t, v in tags if t == 5), None)

        def s(i):
            a = off(strtab) + i
            return d[a:d.index(b'\0', a)].decode('utf-8', 'replace')
        if strtab is None:
            return info
        for t, v in tags:
            if t == 1:
                info['needed'].append(s(v))
            elif t == 14:
                info['soname'] = s(v)
            elif t in (15, 29):
                info['rpath'] += [x for x in s(v).split(':') if x]
        vn = next((v for t, v in tags if t == 0x6ffffffe), None)
        vnum = next((v for t, v in tags if t == 0x6fffffff), 0)
        if vn is not None:
            pos = off(vn)
            for _ in range(vnum):
                _v, cnt, fil, aux, nxt = struct.unpack_from('<HHIII', d, pos)
                names, ap = [], pos + aux
                for _a in range(cnt):
                    _h, _fl, _ot, nm, anx = struct.unpack_from('<IHHII', d, ap)
                    names.append(s(nm))
                    ap += anx
                info['versions'].setdefault(s(fil), []).extend(names)
                if not nxt:
                    break
                pos += nxt
        return info
    except (struct.error, IndexError, ValueError) as e:
        raise ElfError('damaged ELF file (%s)' % e)


def max_version(info, prefix):
    v = [x for x in (_ver(n, prefix) for names in info['versions'].values() for n in names) if x]
    return max(v) if v else None


def too_new(info, prefix, limit):
    return sorted(n for names in info['versions'].values() for n in names if (_ver(n, prefix) or (0,)) > limit)


def elf_problems(rel, info, has_lib, own_libs):
    """problems of one ELF file; has_lib(name) tells if a needed library is on the system (None = unknown, not checked)"""
    p = []
    if info['machine'] != 62:
        p.append('%s: machine %d, not x86-64' % (rel, info['machine']))
    if info['type'] not in (2, 3):
        p.append('%s: ELF type %d is not an executable or a shared object' % (rel, info['type']))
    bad = too_new(info, 'GLIBC', GLIBC_MAX)
    if bad:
        p.append('%s: needs %s (limit GLIBC_%s: Ubuntu 22.04)' % (rel, ' '.join(bad), '.'.join(map(str, GLIBC_MAX))))
    if rel == NATIVE:
        for n in info['needed']:
            if n.startswith(('libstdc++', 'libgcc_s')):
                p.append('%s: needs %s, libstdc++ / libgcc must be linked in (static)' % (rel, n))
    else:
        for pre, lim in (('GLIBCXX', GLIBCXX_MAX), ('CXXABI', CXXABI_MAX)):
            bad = too_new(info, pre, lim)
            if bad:
                p.append('%s: needs %s (limit %s_%s: libstdc++ of Ubuntu 22.04)' % (rel, ' '.join(bad), pre, '.'.join(map(str, lim))))
    for r in info['rpath']:
        if not r.startswith('$ORIGIN'):
            p.append('%s: rpath %s is not relative to the file ($ORIGIN)' % (rel, r))
    for n in info['needed']:
        if n in own_libs:
            continue
        if n.startswith(OWN_PREFIXES):
            p.append('%s: needs %s, which is not in the package' % (rel, n))
        elif has_lib is not None and n not in BASE_LIBS and not has_lib(n):
            p.append('%s: needs %s: not in the package and not on this machine' % (rel, n))
    return p


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()


def package_files(root):
    out = []
    for dp, _dn, fn in os.walk(root):
        for f in fn:
            rel = os.path.relpath(os.path.join(dp, f), root).replace('\\', '/')
            if rel != MANIFEST:
                out.append(rel)
    return sorted(out)


def write_manifest(root):
    with open(os.path.join(root, MANIFEST), 'w', newline='\n') as f:
        f.write('# path\tbytes\tsha256 (written by pack.py; bsp.sh --selftest compares)\n')
        for rel in package_files(root):
            p = os.path.join(root, rel)
            f.write('%s\t%d\t%s\n' % (rel, os.path.getsize(p), sha256(p)))


def layout_problems(root):
    p = []
    for rel in REQUIRED:
        if not os.path.isfile(os.path.join(root, rel)):
            p.append('%s: missing' % rel)
    for g in REQUIRED_GLOBS:
        if not glob.glob(os.path.join(root, g)):
            p.append('%s: no file' % g)
    mf = os.path.join(root, MANIFEST)
    if not os.path.isfile(mf):
        return p + ['%s: missing' % MANIFEST]
    listed = {}
    with open(mf, encoding='utf-8') as f:
        for ln in f:
            if ln.startswith('#') or not ln.strip():
                continue
            c = ln.rstrip('\n').split('\t')
            if len(c) != 3:
                p.append('%s: bad line %r' % (MANIFEST, ln[:60]))
                continue
            listed[c[0]] = (c[1], c[2])
    for rel, (size, h) in sorted(listed.items()):
        fp = os.path.join(root, rel)
        if not os.path.isfile(fp):
            p.append('%s: listed in the manifest but missing' % rel)
        elif str(os.path.getsize(fp)) != size:
            p.append('%s: size %d, manifest says %s' % (rel, os.path.getsize(fp), size))
        elif sha256(fp) != h:
            p.append('%s: content differs from the manifest (sha256)' % rel)
    for rel in package_files(root):
        if rel not in listed:
            p.append('%s: in the folder but not in the manifest' % rel)
    files = package_files(root)
    for rel in files:
        if not TOP_ALLOWED.match(rel) or (rel.startswith('game/') and not GAME_ALLOWED.match(rel)):
            p.append('%s: not a package file (game data stays in the game folder, BSP_GAME_DIR)' % rel)
    if any(r.startswith('game/') for r in files):
        p += ['%s: missing' % r for r in GAME_REQUIRED if r not in files]
    p += bink_problems(root)
    sc = os.path.join(root, 'shader_cache', 'index.tsv')
    if os.path.isfile(sc):
        with open(sc, encoding='utf-8', errors='replace') as f:
            for ln in f:
                k = ln.split('\t')[0].strip()
                if k and not k.startswith('#') and not os.path.isfile(os.path.join(root, 'shader_cache', k + '.dxbc')):
                    p.append('shader_cache/%s.dxbc: listed in index.tsv but missing' % k)
    if os.name == 'posix':
        for rel in ('bsp.sh', NATIVE):
            fp = os.path.join(root, rel)
            if os.path.isfile(fp) and not os.access(fp, os.X_OK):
                p.append('%s: not executable' % rel)
    return p


def bink_problems(root):
    """LGPL 2.1 for lib/libbink64.so: the licence text, a source archive with bink64's glue and FFmpeg's bink decoder, a notice section"""
    p = []
    lic = os.path.join(root, BINK_LGPL)
    if os.path.isfile(lic):
        t = open(lic, encoding='latin-1').read()
        if 'GNU LESSER GENERAL PUBLIC LICENSE' not in t or 'Version 2.1' not in t:
            p.append('%s: not the text of the GNU LGPL version 2.1' % BINK_LGPL)
    src = os.path.join(root, BINK_FILES[2])
    if os.path.isfile(src):
        import tarfile
        try:
            with tarfile.open(src) as tf:
                names = set(tf.getnames())
            for need in ('bink64/glue/bink64.h', 'bink64/ffmpeg/libavcodec/bink.c', 'bink64/COPYING.LGPLv2.1', 'bink64/BUILD_LINUX.sh'):
                if need not in names:
                    p.append('%s: %s is not in it (the LGPL source of lib/libbink64.so)' % (BINK_FILES[2], need))
        except (tarfile.TarError, OSError) as e:
            p.append('%s: not a readable archive (%s)' % (BINK_FILES[2], e))
    nt = os.path.join(root, NOTICES)
    if os.path.isfile(nt) and os.path.isfile(os.path.join(root, 'lib/libbink64.so')):
        t = open(nt, encoding='utf-8', errors='replace').read()
        if not re.search(r'^.*lib/libbink64\.so.*LGPL.*$|^.*LGPL.*lib/libbink64\.so.*$', t, re.M) or BINK_LGPL not in t:
            p.append('%s: no section for lib/libbink64.so (LGPL 2.1, %s)' % (NOTICES, BINK_LGPL))
    return p


def elf_files(root):
    return [r for r in package_files(root) if r == NATIVE or r.startswith('lib/')]


def verify(root, has_lib=None):
    """(problems, system_needs, glibc_need): problems of layout and ELF files; the needed libraries that are not in the package; highest GLIBC needed"""
    p = layout_problems(root)
    own = {os.path.basename(r) for r in elf_files(root)}
    for r in os.listdir(os.path.join(root, 'lib')) if os.path.isdir(os.path.join(root, 'lib')) else []:
        own.add(r)
    nc = os.path.join(root, NOTICES_CHECK)
    if os.path.isfile(nc) and os.path.isfile(os.path.join(root, NOTICES)):   # the notice covers every component the programs carry
        import importlib.util
        spec = importlib.util.spec_from_file_location('notices_check', nc); m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
        p += ['notices: ' + x for x in m.check(root, [os.path.join(root, r) for r in elf_files(root)])]
    sysneed, gl = set(), None
    for rel in elf_files(root):
        fp = os.path.join(root, rel)
        if rel != NATIVE and not (os.path.basename(rel).endswith('.so') or '.so.' in os.path.basename(rel)):
            continue
        try:
            info = elf_info(fp)
        except ElfError as e:
            p.append('%s: %s' % (rel, e))
            continue
        p += elf_problems(rel, info, has_lib, own)
        sysneed |= {n for n in info['needed'] if n not in own and n not in BASE_LIBS}
        m = max_version(info, 'GLIBC')
        if m and (gl is None or m > gl):
            gl = m
    return p, sorted(sysneed), gl


# ---- this machine
def syslib_dirs(env):
    d = [x for x in env.get('BSP_SYSLIB_DIRS', '').split(':') if x]
    if d:
        return d   # the caller names the folders (test or an unusual distribution)
    d = ['/lib', '/lib64', '/usr/lib', '/usr/lib64', '/usr/local/lib', '/lib/x86_64-linux-gnu', '/usr/lib/x86_64-linux-gnu']
    return d + [x for x in env.get('LD_LIBRARY_PATH', '').split(':') if x]


def ldconfig_names(env):
    if env.get('BSP_SYSLIB_DIRS'):
        return set()
    for c in ('ldconfig', '/sbin/ldconfig', '/usr/sbin/ldconfig'):
        try:
            r = subprocess.run([c, '-p'], capture_output=True, text=True, timeout=30)
        except (OSError, subprocess.SubprocessError):
            continue
        if r.returncode == 0:
            return {ln.split(' ')[0].strip() for ln in r.stdout.splitlines() if ' => ' in ln}
    return set()


def make_has_lib(env):
    names, dirs = ldconfig_names(env), syslib_dirs(env)
    return lambda n: n in names or any(os.path.exists(os.path.join(d, n)) for d in dirs)


def host_glibc():
    try:
        return tuple(int(x) for x in os.confstr('CS_GNU_LIBC_VERSION').split()[1].split('.'))
    except (AttributeError, ValueError, OSError, IndexError):
        return None


def icd_files(env):
    d = [env.get('BSP_ICD_DIRS', '')] if env.get('BSP_ICD_DIRS') else [
        '/usr/share/vulkan/icd.d', '/etc/vulkan/icd.d', '/usr/local/share/vulkan/icd.d',
        os.path.join(env.get('XDG_DATA_HOME') or os.path.join(env.get('HOME', ''), '.local/share'), 'vulkan/icd.d')]
    out = []
    for x in d:
        out += glob.glob(os.path.join(x, '*.json'))
    for k in ('VK_ICD_FILENAMES', 'VK_DRIVER_FILES'):
        out += [f for f in env.get(k, '').split(':') if f and os.path.isfile(f)]
    return out


def ldd_problems(root, env):
    """the real loader's view, where there is one: ldd on every ELF file with the package's lib folder in the path"""
    if not sys.platform.startswith('linux'):
        return []
    e = dict(env)
    e['LD_LIBRARY_PATH'] = os.path.join(root, 'lib') + (':' + env['LD_LIBRARY_PATH'] if env.get('LD_LIBRARY_PATH') else '')
    p = []
    for rel in elf_files(root):
        try:
            r = subprocess.run(['ldd', os.path.join(root, rel)], capture_output=True, text=True, timeout=60, env=e)
        except (OSError, subprocess.SubprocessError):
            return []
        p += ['%s: ldd: %s' % (rel, ln.strip()) for ln in r.stdout.splitlines() if 'not found' in ln]
    return p


def selftest(root, env=None, out=print, glibc=None):
    """prints the report, returns the number of FAIL lines"""
    env = os.environ if env is None else env
    has = make_has_lib(env)
    probs, sysneed, need = verify(root, has)
    fails = 0

    def say(kind, what):
        nonlocal fails
        out('%-4s %s' % (kind, what))
        if kind == 'FAIL':
            fails += 1
    for x in probs:
        say('FAIL', x)
    for x in ldd_problems(root, env):
        say('FAIL', x)
    if not probs:
        say('OK', 'package: %d files, manifest hashes equal, ELF files fit glibc %s' % (len(package_files(root)), '.'.join(map(str, GLIBC_MAX))))
    hg = glibc if glibc is not None else host_glibc()
    if hg is None:
        say('WARN', 'cannot read this machine\'s glibc version')
    elif need and hg < need:
        say('FAIL', 'this machine has glibc %s, the package needs GLIBC_%s' % ('.'.join(map(str, hg)), '.'.join(map(str, need))))
    else:
        say('OK', 'glibc %s%s' % ('.'.join(map(str, hg)), ' (package needs %s)' % '.'.join(map(str, need)) if need else ''))
    for lib, hint in (('libSDL2-2.0.so.0', 'SDL2 (apt: libsdl2-2.0-0)'), ('libvulkan.so.1', 'Vulkan loader (apt: libvulkan1)')):
        say('OK' if has(lib) else 'FAIL', '%s: %s' % (hint, 'found' if has(lib) else 'MISSING'))
    icd = icd_files(env)
    say('OK' if icd else 'FAIL', 'Vulkan driver (icd.d): %s' % (('%d found' % len(icd)) if icd else 'MISSING (apt: mesa-vulkan-drivers, or the NVIDIA driver)'))
    if has('libpulse.so.0'):
        say('OK', 'Pulse audio (libpulse.so.0): found')
    elif has('libasound.so.2'):
        say('WARN', 'Pulse audio (apt: libpulse0) MISSING; ALSA found')
    else:
        say('WARN', 'Pulse audio (apt: libpulse0) and ALSA MISSING: no sound')
    for n in sysneed:
        if n not in BASE_LIBS and n not in ('libSDL2-2.0.so.0', 'libvulkan.so.1') and not has(n):
            say('FAIL', 'a package file needs %s: MISSING on this machine' % n)
    if not (env.get('DISPLAY') or env.get('WAYLAND_DISPLAY')):
        say('WARN', 'no DISPLAY / WAYLAND_DISPLAY: only headless runs')
    say('SKIP', 'boot and menu picture checks (plan M1, M2): bsp_native has no boot mode yet')
    out('BSP SELFTEST %s' % ('PASS' if not fails else 'FAIL (%d problem%s)' % (fails, '' if fails == 1 else 's')))
    return fails


def main(av):
    if len(av) == 3 and av[1] == 'elf':
        i = elf_info(av[2])
        print('machine %d type %d soname %s' % (i['machine'], i['type'], i['soname']))
        print('needed ' + ' '.join(i['needed']))
        print('rpath ' + ' '.join(i['rpath']))
        for k, v in sorted(i['versions'].items()):
            print('version %s: %s' % (k, ' '.join(v)))
        return 0
    if len(av) == 3 and av[1] in ('verify', 'selftest') and os.path.isdir(av[2]):
        root = av[2]
        if av[1] == 'selftest':
            return 1 if selftest(root) else 0
        probs, sysneed, need = verify(root)
        for x in probs:
            print('FAIL ' + x)
        print('system libraries the package needs (checked by --selftest): ' + (' '.join(sysneed) or 'none'))
        print('PKG %s (%d files, highest GLIBC %s)' % ('PASS' if not probs else 'FAIL (%d)' % len(probs), len(package_files(root)), '.'.join(map(str, need)) if need else 'none'))
        return 1 if probs else 0
    print(__doc__.split('\n\n')[0] + '\nusage: bsppkg.py verify|selftest <folder> | elf <file>')
    return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv))
