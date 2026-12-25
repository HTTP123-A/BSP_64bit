"""bsppkg.py - checks of the Linux player package (plan M7, docs/proposals/linux_native_plan.md).

One file, no libraries, runs on the machine that packs (Windows or Linux) and on the player's machine (python3 of Ubuntu):
  python3 bsppkg.py verify  <folder>   layout + manifest hashes + every ELF file (glibc, libstdc++, needed libraries)
  python3 bsppkg.py films <game data>  the 169 film files are there: every data folder of a release, before it is handed over (films-plant: its own faults)
  python3 bsppkg.py selftest <folder>  verify + what this machine must have (SDL2, Vulkan loader and driver, Pulse/ALSA, glibc)
  python3 bsppkg.py elf <file>         what the reader sees in one ELF file
  python3 bsppkg.py files <folder> [--id HEX] [--list FILE]   every file = its manifest, read from the disk, nothing else: a second or so. After EVERY copy to
                                       another machine (pctest has bad RAM: 6 of 38,289 files of its game data were written with flipped bits). --id: the start of the
                                       manifest's sha256 as the build host gave it (a damaged manifest proves nothing). --list: a manifest kept outside
                                       (game data, a shader cache). A file that differs is read twice more: DAMAGED = the same wrong bytes each time,
                                       READS DIFFER = this machine's memory lies, ask another one. Last line FILES PASS n files id X | FILES FAIL (n)
  python3 bsppkg.py list <folder>      such a manifest of any folder, on stdout (on the machine that holds the source, never on pctest)
  python3 bsppkg.py plant <folder>     one flipped bit in the program (biggest file), one in a data file, one in the manifest: each must be caught (works on copies)
Exit 0 = pass, 1 = a problem was found, 2 = bad usage. Lines: OK / WARN / FAIL, then one verdict line.

The ELF reader reads the dynamic section from the program headers only (no objdump, no readelf), so the same check runs
where there are no binutils. It lists the library versions the file asks for (the same data as `objdump -T`'s GLIBC_x.y)."""
import concurrent.futures, hashlib, glob, os, re, shutil, struct, subprocess, sys, tempfile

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
# NVIDIA DLSS (only a bsp_native linked with the DLSS SDK, m2_build.sh LB_DLSS): its runtime lib/libnvidia-ngx-dlss.so.<version> (NGX
# looks for that versioned name in its feature path, bsp.sh BSP_DLSS_PATH=lib/), as nvngx_dlss.dll beside the exe on Windows. OPTIONAL at start:
# listed in the manifest and missing = one WARN line, the renderer falls back to FSR 2 / TAA (the game still starts); every other file still FAILs.
DLSS_RT = re.compile(r'lib/libnvidia-ngx-dlss\.so\.\d+(\.\d+)*$')
DLSS_WARN = 'DLSS runtime missing (%s): DLSS falls back to FSR 2 / TAA'
# strings only NVIDIA's libnvsdk_ngx.a leaves in a program (not the renderer's own code, which names the runtime file in every build)
NGX_MARKERS = (b'Loaded NGXCore from global search paths', b'__NGX_LOG_PATH_OVERRIDE')
STAMP = 'BUILD.txt'   # optional: the tree commit and the core / rows the program was linked from (release.py build --linux checks it)
REQUIRED = ['bsp.sh', NATIVE, 'lib/libbink64.so', CHECK, 'shader_cache/index.tsv', 'shader_cache/need.tsv', NOTICES, NOTICES_CHECK] + BINK_FILES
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


def read_disk(path):
    """sha256 of the file read from the disk (the file cache dropped first, where the system can)"""
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        if hasattr(os, 'posix_fadvise'):
            os.posix_fadvise(f.fileno(), 0, 0, os.POSIX_FADV_DONTNEED)
        for b in iter(lambda: f.read(1 << 20), b''):
            h.update(b)
    return h.hexdigest()


def why_differs(path, first, want):
    """a file whose hash is not the manifest's, read twice more: is the file wrong, or this machine's memory?"""
    r = [first, read_disk(path), read_disk(path)]
    if len(set(r)) == 1:
        return 'DAMAGED: content differs from the manifest (sha256), the same in 3 reads'
    return 'READS DIFFER (%s; the manifest says %s): this machine\'s memory or disk is bad, ask another machine' % (' '.join(x[:8] for x in r), want[:8])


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


def read_manifest(path):
    """({file: (bytes, sha256)}, problems)"""
    listed, p = {}, []
    with open(path, encoding='utf-8', errors='replace') as f:
        for ln in f:
            if ln.startswith('#') or not ln.strip():
                continue
            c = ln.rstrip('\n').split('\t')
            if len(c) != 3:
                p.append('%s: bad line %r' % (MANIFEST, ln[:60]))
                continue
            listed[c[0]] = (c[1], c[2])
    return listed, p


def file_problems(root, listed, read=sha256, may_miss=None):
    """every file of the folder against the manifest: missing (but a name that may_miss matches), other size, other content, not listed"""
    p, there = [], [r for r in sorted(listed) if os.path.isfile(os.path.join(root, r))]
    with concurrent.futures.ThreadPoolExecutor(8) as ex:   # thousands of small files: most of the time is waiting for the disk
        have = dict(zip(there, ex.map(lambda r: read(os.path.join(root, r)), there)))
    for rel, (size, h) in sorted(listed.items()):
        fp = os.path.join(root, rel)
        if not os.path.isfile(fp):
            if not (may_miss and may_miss.match(rel)):
                p.append('%s: listed in the manifest but missing' % rel)
        elif str(os.path.getsize(fp)) != size:
            p.append('%s: size %d, manifest says %s' % (rel, os.path.getsize(fp), size))
        elif have[rel] != h:
            p.append('%s: %s' % (rel, why_differs(fp, have[rel], h)))
    for rel in package_files(root):
        if rel not in listed:
            p.append('%s: in the folder but not in the manifest' % rel)
    return p


def check_files(root, want_id=None, mf=None):
    """(problems, number of files, sha256 of the manifest): `files`"""
    mf = mf or os.path.join(root, MANIFEST)
    if not os.path.isfile(mf):
        return ['%s: missing' % mf], 0, ''
    mid = read_disk(mf); listed, p = read_manifest(mf)
    if want_id is not None and not (len(want_id) >= 12 and mid.startswith(want_id.lower())):
        p.append('%s: id %s, the build host gave %s' % (MANIFEST, mid[:12], want_id[:12] or 'none'))
    if not listed:
        p.append('%s: names no file' % MANIFEST)
    return p + file_problems(root, listed, read_disk), len(listed), mid


def plant_files(root):
    """one flipped bit in the program, in a data file, in the manifest: [(what, caught)]. The folder itself is not written: a shadow of links in a temp folder"""
    listed = read_manifest(os.path.join(root, MANIFEST))[0]; mid = sha256(os.path.join(root, MANIFEST)); out = []
    size = lambda r: int(listed[r][0])
    prog = NATIVE if NATIVE in listed else max(listed, key=size)
    data = max((r for r in listed if r != prog and not r.startswith(('bin/', 'lib/', 'check/')) and size(r)), key=lambda r: (r.endswith('.dxbc'), size(r)))
    for rel in (prog, data, MANIFEST):
        t = tempfile.mkdtemp(prefix='bsp_plant_')
        try:
            for r in list(listed) + [MANIFEST]:
                d = os.path.join(t, r); os.makedirs(os.path.dirname(d), exist_ok=True); s = os.path.abspath(os.path.join(root, r))
                if r == rel or os.name != 'posix':
                    shutil.copyfile(s, d)
                else:
                    os.symlink(s, d)
            clean = check_files(t, mid)[0]
            with open(os.path.join(t, rel), 'r+b') as f:
                n = os.path.getsize(os.path.join(t, rel)) // 2; f.seek(n); b = f.read(1); f.seek(n); f.write(bytes([b[0] ^ 0x02]))
            got = check_files(t, mid)[0]
            out.append((rel, not clean and any(x.startswith(rel + ':') for x in got) and (rel == MANIFEST or len(got) == 1)))
        finally:
            shutil.rmtree(t, ignore_errors=True)
    return out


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
    listed, q = read_manifest(mf)
    p += q + file_problems(root, listed, may_miss=DLSS_RT)   # the DLSS runtime may be missing here (optional_missing: a WARN, the renderer falls back); a copy (check_files) must have it
    files = package_files(root)
    for rel in files:
        if not TOP_ALLOWED.match(rel) or (rel.startswith('game/') and not GAME_ALLOWED.match(rel)):
            p.append('%s: not a package file (game data stays in the game folder, BSP_GAME_DIR)' % rel)
    if any(r.startswith('game/') for r in files):
        p += ['%s: missing' % r for r in GAME_REQUIRED if r not in files]
    p += bink_problems(root)
    p += dlss_problems(root, listed)
    if os.path.isfile(os.path.join(root, 'shader_cache', 'index.tsv')):
        p += ['shader_cache: ' + x for x in cache_problems(os.path.join(root, 'shader_cache'), native=os.path.join(root, NATIVE), exact=True)]
    if os.name == 'posix':
        for rel in ('bsp.sh', NATIVE):
            fp = os.path.join(root, rel)
            if os.path.isfile(fp) and not os.access(fp, os.X_OK):
                p.append('%s: not executable' % rel)
    return p


# ---- the shader cache (lxcache 23.12). Linux has no HLSL compiler: a shader that is not in the cache is an effect that is not drawn.
# index.tsv: key, name, entry, target, flags, bytes, blob, src, defs (renderer/src/host_dx11/shader_cache.inl; bytes 0 = Windows' compiler refuses it too)
# need.tsv:  the same columns + answer: every shader THIS package's program can ask for, written by the program itself (shader_sweep.inl, pack.py),
#            first line "# native <sha256 of bin/bsp_native>": a list of another program proves nothing about this one.
_FNV = {}   # sha256 -> FNV: the plain loop takes about a second for 10 MB, and the plants check one cache many times


def fnv64(b):
    d = hashlib.sha256(b).digest()
    if d not in _FNV:
        h = 1469598103934665603
        for c in b:
            h = ((h ^ c) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
        _FNV[d] = '%016x' % h
    return _FNV[d]


def cache_rows(path):
    """({key: [name, entry, target, flags, bytes, blob, src, defs, answer]}, comment lines); a later row of a key wins"""
    rows, head = {}, []
    with open(path, encoding='utf-8', errors='replace') as f:
        for ln in f:
            ln = ln.rstrip('\r\n')
            if ln.startswith('#'):
                head.append(ln)
            elif ln.strip():
                c = ln.split('\t')
                rows[c[0]] = (c[1:] + [''] * 9)[:9]
    return rows, head


def shader_label(r):
    return '%s (entry %s, %s%s)' % (r[0], r[1], r[2], ', ' + r[7] if r[7] else '')


def cache_problems(d, need=None, native=None, exact=False):
    """problems of a shader cache folder against need.tsv (default: the one in the folder); native: the program the list must come from;
    exact: nothing else may be in the folder"""
    idx = cache_rows(os.path.join(d, 'index.tsv'))[0]
    need = need or os.path.join(d, 'need.tsv')
    p, looked = [], set()

    def entry(k, r):   # the entry of key k is whole
        looked.add(k)
        f = os.path.join(d, k + '.dxbc')
        if r[4] == '0':
            return None
        if not os.path.isfile(f):
            return 'MISSING %s: listed in index.tsv but there is no %s.dxbc' % (shader_label(r), k)
        if not r[5]:
            return 'OLD INDEX %s: %s has no content hash (index of before 23.12)' % (shader_label(r), k)
        b = open(f, 'rb').read()
        if len(b) != int(r[4] or 0) or fnv64(b) != r[5]:
            return 'CORRUPT %s: %s.dxbc is not the bytes index.tsv names' % (shader_label(r), k)
        return None
    if not os.path.isfile(need):
        p.append('no need.tsv: nobody asked the program which shaders it wants')
        want = {}
    else:
        want, head = cache_rows(need)
        if not want:
            p.append('need.tsv is empty')
        if native:
            h = next((x.split()[-1] for x in head if x.startswith('# native ')), None)
            if h != sha256(native):
                p.append('need.tsv is the list of another program (%s), not of %s' % ((h or 'no "# native" line')[:16], NATIVE))
    same = {}
    for k, r in idx.items():
        same.setdefault((r[0], r[1], r[2], r[3], r[7]), []).append(k)
    for k, r in sorted(want.items(), key=lambda x: x[1]):
        if k in idx:
            e = entry(k, idx[k])
            if e:
                p.append(e)
            continue
        old = [x for x in same.get((r[0], r[1], r[2], r[3], r[7]), []) if idx[x][6] and idx[x][6] != r[6]]
        p.append('%s %s: key %s is not in the cache%s' % ('STALE' if old else 'MISSING', shader_label(r), k, ' (it has %s, made from another source)' % old[0] if old else ''))
    for k, r in sorted(idx.items()):
        if k not in looked:
            e = entry(k, r)
            if e:
                p.append(e)
            elif exact and want:
                p.append('UNASKED %s: key %s is in the cache but this program never asks for it' % (shader_label(r), k))
    for f in sorted(os.listdir(d)):
        if f.endswith('.dxbc') and f[:-5] not in idx:
            p.append('CORRUPT %s: a file without a row in index.tsv' % f)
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


def manifest_files(root):
    try:
        with open(os.path.join(root, MANIFEST), encoding='utf-8') as f:
            return [ln.split('\t')[0] for ln in f if not ln.startswith('#') and ln.count('\t') == 2]
    except OSError:
        return []


def optional_missing(root):
    """the optional files (DLSS runtime) the manifest lists that are not in the folder"""
    return [r for r in manifest_files(root) if DLSS_RT.match(r) and not os.path.isfile(os.path.join(root, r))]


def has_ngx(path):
    try:
        with open(path, 'rb') as f:
            b = f.read()
    except OSError:
        return False
    return any(m in b for m in NGX_MARKERS)


def dlss_problems(root, listed):
    """bsp_native with NGX code ships its runtime (in the manifest; the file itself is optional at start), a runtime has the code that uses it,
    and the notice names the Linux runtime file (NVIDIA RTX SDK licence: notices kept, terms passed on; THIRD_PARTY_NOTICES.txt NVIDIA DLSS)"""
    p, rt = [], sorted(r for r in listed if DLSS_RT.match(r))
    ngx = has_ngx(os.path.join(root, NATIVE))
    if ngx and not rt:
        p.append('%s carries NGX (DLSS) code but the package has no lib/libnvidia-ngx-dlss.so.<version> (pack.py --dlss)' % NATIVE)
    if rt and not ngx and os.path.isfile(os.path.join(root, NATIVE)):
        p.append('%s: in the package, but %s has no NGX (DLSS) code to use it' % (rt[0], NATIVE))
    nt = os.path.join(root, NOTICES)
    if rt and os.path.isfile(nt):
        t = open(nt, encoding='utf-8', errors='replace').read()
        miss = [w for w in ('NVIDIA DLSS', 'NVIDIA Corporation', 'libnvidia-ngx-dlss.so') if w not in t]
        if miss:
            p.append('%s: no NVIDIA DLSS section for %s (needs: %s)' % (NOTICES, rt[0], ' / '.join(miss)))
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
    d = [x for x in env.get('BSP_SYSLIB_DIRS', '').split(os.pathsep) if x]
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


# ---- the films of the game folder (names only; the files are the owner's game). Until L20.15 no Linux data folder had movies/, and nothing said so: the game skips a film that is not there
FILMS_BSM = 'm0101 m0102 m0103 m0104 m0105 m0201 m0202 m0203 m0301 m0302 m0401 m0403 m0404 m0501 m0503 m0601 m0602 m0603 m0701 m0702 m0703 m0801 m0803 m0901 m0902 m1001 m1002b m1002c m1002d m1003 m1101 m1102'.split()                                # each with its subtitles, .mws
FILMS = ['%s' % n for n in 'bsm_theme.bik fe_bg_01.bik fe_bg_02.bik fe_bg_03.bik fe_bg_04.bik fe_bg_05.bik fe_eidos.bik fe_eidos_hun.bik jp_intro.bik jp_outro.bik legalpceu.bik legalpcjap.bik legalpcusa.bik pacifictheme.bik phoenix_bsm.bik us_intro.bik us_outro.bik us_outro.mws usn_1_end.bik'.split()] + ['footage_%s%02d.bik' % (s, i) for s in ('ijn', 'usn') for i in range(1, 15)] + \
    ['tutorials/tutorial_%02d.bik' % i for i in range(1, 60) if i != 41] + ['campaigns/bsm/%s.%s' % (n, e) for n in FILMS_BSM for e in ('bik', 'mws')]


def game_folder(env):
    """the folder of the game's data, as bsp.sh finds it; '' = none is set"""
    if env.get('BSP_GAME_DIR'): return env['BSP_GAME_DIR']
    try: rows = [l.rstrip('\n')[9:] for l in open(os.path.join(env.get('XDG_DATA_HOME') or os.path.join(env.get('HOME', ''), '.local', 'share'), 'bsp', 'bsp.conf'), encoding='utf-8') if l.startswith('game_dir=')]
    except OSError: rows = []
    return rows[-1] if rows else ''


def films_missing(game):
    """names of FILMS that are not in game/movies (capitals do not matter) or are empty"""
    top = next((os.path.join(game, d) for d in (os.listdir(game) if os.path.isdir(game) else ()) if d.lower() == 'movies'), None); have = set()
    for d, _, fs in os.walk(top) if top else ():
        have |= {os.path.relpath(os.path.join(d, f), top).replace(os.sep, '/').lower() for f in fs if os.path.getsize(os.path.join(d, f))}
    return [n for n in FILMS if n not in have]


def films_line(game):
    """(right, what a player reads)"""
    miss = films_missing(game)
    if not miss: return True, 'films: all %d files are in %s/movies' % (len(FILMS), game)
    return False, 'FILMS ARE MISSING: %d of %d files are not in %s/movies (%s%s): the game runs, but without start films, menu background and campaign films. Copy the folder movies of the Windows game there' % (
        len(miss), len(FILMS), game, ', '.join(miss[:3]), ' ...' if len(miss) > 3 else '')


def films_plant():
    """each fault put into a made-up folder has to be seen"""
    import shutil, tempfile
    d = tempfile.mkdtemp(prefix='films_'); at = lambda n: os.path.join(d, 'Movies', *n.split('/'))
    try:
        cases = [('no folder movies', not films_line(d)[0])]
        for n in FILMS:
            os.makedirs(os.path.dirname(at(n)), exist_ok=True); open(at(n), 'wb').write(b'x')
        cases.append(('all there is right', films_line(d)[0]))
        os.remove(at('campaigns/bsm/m0603.bik')); cases.append(('one film away', films_missing(d) == ['campaigns/bsm/m0603.bik'])); open(at('campaigns/bsm/m0603.bik'), 'wb').write(b'x')
        open(at('fe_bg_01.bik'), 'wb').close(); cases.append(('one of 0 bytes', films_missing(d) == ['fe_bg_01.bik']))
    finally: shutil.rmtree(d, ignore_errors=True)
    for n, ok in cases: print('  %-20s %s' % (n, 'ok' if ok else 'NOT CAUGHT'))
    return all(ok for _, ok in cases)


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
    for r in optional_missing(root):
        say('WARN', DLSS_WARN % r)
    if any(DLSS_RT.match(r) for r in manifest_files(root)):   # NGX itself is part of the NVIDIA driver: without it DLSS is off, nothing fails
        say('OK' if has('libnvidia-ngx.so.1') else 'WARN', 'NVIDIA NGX of the driver (libnvidia-ngx.so.1): %s' % ('found' if has('libnvidia-ngx.so.1') else 'MISSING: no DLSS on this machine, FSR 2 / TAA instead'))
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
    game = game_folder(env)
    if game:                                                     # a warning: missing films do not keep anybody from playing. A release asks 'films', which fails
        ok, line = films_line(game); say('OK' if ok else 'WARN', line)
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
    if len(av) == 3 and av[1] == 'list' and os.path.isdir(av[2]):
        print('# path\tbytes\tsha256 (bsppkg.py list)')
        for rel in package_files(av[2]):
            fp = os.path.join(av[2], rel); print('%s\t%d\t%s' % (rel, os.path.getsize(fp), read_disk(fp)))
        return 0
    if len(av) in (3, 5, 7) and av[1] == 'files' and os.path.isdir(av[2]) and set(av[3::2]) <= {'--id', '--list'}:
        o = dict(zip(av[3::2], av[4::2])); p, n, mid = check_files(av[2], o.get('--id'), o.get('--list'))
        for x in p[:40]:
            print('FAIL ' + x)
        print('FILES %s %d files id %s' % ('PASS' if not p else 'FAIL (%d)' % len(p), n, mid))
        return 1 if p else 0
    if len(av) == 3 and av[1] == 'plant' and os.path.isfile(os.path.join(av[2], MANIFEST)):
        r = plant_files(av[2])
        print('FILES PLANT %s: one flipped bit in %s' % ('CAUGHT' if all(c for _, c in r) else 'MISSED', ', '.join('%s (%s)' % (w, 'caught' if c else 'MISSED') for w, c in r)))
        return 0 if all(c for _, c in r) else 1
    if len(av) == 3 and av[1] == 'films' and os.path.isdir(av[2]):
        ok, line = films_line(av[2]); print(('OK   ' if ok else 'FAIL ') + line); return 0 if ok else 1
    if len(av) == 2 and av[1] == 'films-plant': return 0 if films_plant() else 1
    if len(av) == 3 and av[1] in ('verify', 'selftest') and os.path.isdir(av[2]):
        root = av[2]
        if av[1] == 'selftest':
            return 1 if selftest(root) else 0
        probs, sysneed, need = verify(root)
        for x in probs:
            print('FAIL ' + x)
        for r in optional_missing(root):
            print('WARN ' + DLSS_WARN % r)
        print('system libraries the package needs (checked by --selftest): ' + (' '.join(sysneed) or 'none'))
        print('PKG %s (%d files, highest GLIBC %s)' % ('PASS' if not probs else 'FAIL (%d)' % len(probs), len(package_files(root)), '.'.join(map(str, need)) if need else 'none'))
        return 1 if probs else 0
    print(__doc__.split('\n\n')[0] + '\nusage: bsppkg.py verify|selftest|list|plant <folder> | files <folder> [--id HEX] [--list FILE] | elf <file>')
    return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv))
