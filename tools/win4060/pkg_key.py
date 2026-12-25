"""pkg_key.py - the name of a flight package on a test machine: <root>\\pkg_<key>. One rule for w4060_run.sh and the release kit (tools/release/flights.py).

  python -B tools/win4060/pkg_key.py [--full] PACKAGE_DIR      prints the 12 digits
The key covers SHA256.txt (without it: the exe) and name AND content of every file of BSP64/user, BSP64/bin/boot and of bin/*.ini, bin/*/*.ini: variant
packages share their SHA256.txt. Why a file of its own (review4): the line of w4060_run.sh that read the contents stood behind a '#' since 0f8aaf459, so two
variants with the same file names had one key and the second flew the first one's scripts; flights.py read SHA256.txt alone, never found its package and called
every release flight WRONG PACKAGE. Test: test_pkg_key.py
kitv 24.12 (three waiting flights read the 1.4 GB TRAIN3_data package on the main PC's slow disk at once, for every flight): the hash of a big file is
kept in a cache (PACKAGE_DIR/.pkg_key_cache.json, else C:/BSP/ops/pkg_key_cache/) with its size and mtime, and taken from there while both are the same.
Small files (<= ALWAYS bytes) and every file of user/scripts (the variant scripts) are hashed every time. --full ignores the cache (w4060_run.sh uses it
when it stages a package on a machine: a file changed with its old mtime and size is caught at least then)."""
import hashlib, json, os, sys
ALWAYS = 256 * 1024
EXE = 'Battlestations Pacific x64.exe'


def sha(p):
    h = hashlib.sha256()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()


def variant_files(bsp):
    """[relative path, with /] sorted by its bytes"""
    out = set()
    for top in ('user', 'bin/boot'):
        for d, _, names in os.walk(os.path.join(bsp, top)): out.update(os.path.relpath(os.path.join(d, n), bsp).replace('\\', '/') for n in names)
    for d in ('bin', *('bin/' + n for n in (os.listdir(bsp + '/bin') if os.path.isdir(bsp + '/bin') else []))):
        if os.path.isdir(os.path.join(bsp, d)): out.update(d + '/' + n for n in os.listdir(os.path.join(bsp, d)) if n.endswith('.ini'))
    return sorted((f for f in out if os.path.isfile(os.path.join(bsp, f))), key=os.fsencode)


def _cache_files(pkg):
    a = os.path.abspath(pkg); alt = os.path.join(os.environ.get('BSP_PKG_KEY_CACHE') or 'C:/BSP/ops/pkg_key_cache', hashlib.sha1(a.lower().encode()).hexdigest()[:16] + '.json')
    return os.path.join(a, '.pkg_key_cache.json'), alt


def _load(pkg):
    for f in _cache_files(pkg):
        try:
            with open(f, encoding='utf-8') as h: return json.load(h)
        except (OSError, ValueError): pass
    return {}


def _save(pkg, c):
    for f in _cache_files(pkg):
        try:
            os.makedirs(os.path.dirname(f), exist_ok=True); t = '%s.%d' % (f, os.getpid())
            with open(t, 'w', encoding='utf-8') as h: json.dump(c, h)
            os.replace(t, f); return
        except OSError:
            try: os.remove(t)
            except OSError: pass


def key(pkg, full=False):
    old = {} if full else _load(pkg); new = {}; s = os.path.join(pkg, 'SHA256.txt'); bsp = os.path.join(pkg, 'BSP64')

    def fsha(rel):
        p = os.path.join(bsp, rel); st = os.stat(p); stamp = [st.st_size, st.st_mtime_ns]
        c = old.get(rel)
        if c and c[:2] == stamp and st.st_size > ALWAYS and not rel.startswith('user/scripts/'): x = c[2]
        else: x = sha(p)
        new[rel] = stamp + [x]; return x
    h = hashlib.sha256()
    if os.path.isfile(s):
        with open(s, 'rb') as f: h.update(f.read())
    else: h.update(fsha(EXE).encode())
    for f in variant_files(bsp): h.update(b'%s %s\n' % (fsha(f).encode(), os.fsencode(f)))
    if new != old: _save(pkg, new)
    return h.hexdigest()[:12]


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if x != '--full']
    if len(a) != 1: sys.exit(__doc__)
    try: print(key(a[0], full='--full' in sys.argv))
    except OSError as e: sys.exit('pkg_key: %s' % e)
