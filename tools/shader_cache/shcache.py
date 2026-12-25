"""shcache.py - the shader cache of the Linux renderer: merge, check, judge a flight (Ultra task 4, 23.12.2026). See README.md.

  merge OUT DUMP...              one cache folder from dump folders (each: index.tsv + *.dxbc). Every entry is checked (row, size, content hash, DXBC);
                                 the same key with other bytes in two dumps is an error; damaged ones are named and left out -> FAIL
  check CACHE NEED               every shader of NEED (a program's list, BSP_SHADER_NEED) is in CACHE, whole and of the same source
  flight LOG... [--need NEED]    the renderer's log(s) of Linux flights (bsp_r4lib.log): lists every shader asked for with its answer; FAIL on any miss, naming
                                 shader and effect, and on a log that shows no request at all. --need: also a request the sweep does not know (NOT SWEPT)
                                 [--list FILE] writes the list
  swept FLIGHT_CACHE NEED        a Windows dump flight's folder: every key of it must be one the sweep asks for (else shader_sweep.inl has a hole)
  bad NEED                       the shaders Windows' compiler refuses, against known_bad.txt
  plants CACHE NEED              on copies of the real cache: one entry removed, one damaged, one source changed -> check must name each; and a flight log
  selftest                       the same on a small made-up cache (no files needed)
Last line of each: SHADER CACHE <VERB> PASS|FAIL. Exit 0 / 1."""
import os, re, shutil, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'linux_pkg'))
import bsppkg
from bsppkg import cache_rows, cache_problems, fnv64, shader_label

HEAD = '# shader cache index 2: key, name, entry, target, flags, bytes, blob, src, defs (shader_cache.inl)\n'
LINE = re.compile(r'SHADER CACHE (HIT|MISS|BAD)\s+(.*)')
HIT = re.compile(r'([0-9a-f]{16}) (.+) \(entry (\w+), (\w+)\)')
MISS = re.compile(r'(.+?) \(entry (\w+), (\w+), key ([0-9a-f]{16})\): (.*)')


def verdict(verb, bad, note=''):
    print('SHADER CACHE %s %s%s' % (verb, 'FAIL (%d)' % len(bad) if bad else 'PASS', ' - ' + note if note else ''))
    return 1 if bad else 0


def show(bad, n=80):
    for x in bad[:n]:
        print('  ' + x)
    if len(bad) > n:
        print('  ... and %d more' % (len(bad) - n))


def write_index(d, rows):
    with open(os.path.join(d, 'index.tsv'), 'w', newline='\n', encoding='utf-8') as f:
        f.write(HEAD)
        for k in sorted(rows):
            f.write('\t'.join([k] + rows[k][:8]) + '\n')


def merge(out, dumps):
    os.makedirs(out, exist_ok=True)
    if os.listdir(out):
        sys.exit('merge: %s is not empty' % out)
    rows, blobs, bad = {}, {}, []
    for d in dumps:
        idx = cache_rows(os.path.join(d, 'index.tsv'))[0]; n = 0
        wrong = {re.search(r'[0-9a-f]{16}', x)[0]: x for x in cache_problems(d) if x.split(' ')[0] in ('MISSING', 'CORRUPT', 'OLD') and re.search(r'[0-9a-f]{16}', x)}
        bad += ['%s: %s' % (d, x) for x in wrong.values()]
        for k, r in idx.items():
            if k in wrong:
                continue
            if k in rows:
                if rows[k][3:8] != r[3:8]:
                    bad.append('%s: DIFFERENT %s: key %s has other bytes than in an earlier dump (two compilers?)' % (d, shader_label(r), k))
                continue
            rows[k] = r; n += 1
            if r[4] != '0':
                shutil.copyfile(os.path.join(d, k + '.dxbc'), os.path.join(out, k + '.dxbc'))
        print('%s: %d rows, %d new, %d refused' % (d, len(idx), n, len(wrong)))
    write_index(out, rows)
    show(bad)
    return verdict('MERGE', bad, '%d entries in %s' % (len(rows), out))


def check(cache, need, quiet=False):
    bad = [x for x in cache_problems(cache, need=need) if not x.startswith('UNASKED')]
    want = cache_rows(need)[0]
    if not quiet:
        show(bad)
        return verdict('CHECK', bad, '%d shaders wanted, %d entries' % (len(want), len(cache_rows(os.path.join(cache, 'index.tsv'))[0])))
    return bad


def read_flight(logs):
    """({key: (answer, name, entry, target, why)}, sessions): sessions = starts of the renderer that read the cache"""
    asked, sessions = {}, 0
    for p in logs:
        for ln in open(p, encoding='utf-8', errors='replace'):
            sessions += 'shader cache: mode read' in ln and 'folder' in ln
            m = LINE.search(ln)
            if not m:
                continue
            if m[1] == 'MISS':
                x = MISS.match(m[2])
                if x:
                    asked[x[4]] = ('miss', x[1], x[2], x[3], x[5].strip())
                else:
                    asked['?' + m[2]] = ('miss', m[2], '', '', 'unreadable line')
            else:
                x = HIT.match(m[2])
                if x and asked.get(x[1], ('',))[0] != 'miss':
                    asked[x[1]] = (m[1].lower(), x[2], x[3], x[4], '')
    return asked, sessions


def flight(logs, need=None, listfile=None, quiet=False):
    asked, sessions = read_flight(logs)
    bad = ['MISS %s (entry %s, %s), key %s: %s' % (a[1], a[2], a[3], k, a[4]) for k, a in sorted(asked.items(), key=lambda x: x[1][1]) if a[0] == 'miss']
    if not sessions:
        bad.append('no "shader cache: mode read" line: not the log of a Linux flight of this renderer')
    elif not any(a[0] == 'hit' for a in asked.values()):
        bad.append('no shader was asked for: no picture was drawn, or an older program without the HIT lines')
    if need:
        want = cache_rows(need)[0]
        bad += ['NOT SWEPT %s (entry %s, %s), key %s: the flight asked for it, shader_sweep.inl does not' % (a[1], a[2], a[3], k) for k, a in sorted(asked.items()) if k not in want]
    if listfile:
        with open(listfile, 'w', newline='\n', encoding='utf-8') as f:
            f.write('# answer, key, name, entry, target, why\n')
            for k, a in sorted(asked.items(), key=lambda x: (x[1][0] != 'miss', x[1][1])):
                f.write('\t'.join((a[0], k) + a[1:]) + '\n')
    if quiet:
        return bad
    n = {x: sum(a[0] == x for a in asked.values()) for x in ('hit', 'miss', 'bad')}
    show(bad)
    return verdict('FLIGHT', bad, '%d different shaders asked for: %d hit, %d miss, %d known not to compile; %d start(s)' % (len(asked), n['hit'], n['miss'], n['bad'], sessions))


def swept(cache, need):
    want = cache_rows(need)[0]; got = cache_rows(os.path.join(cache, 'index.tsv'))[0]
    bad = ['NOT SWEPT %s: key %s: the flight compiled it, shader_sweep.inl does not ask for it' % (shader_label(r), k) for k, r in sorted(got.items(), key=lambda x: x[1]) if k not in want]
    show(bad)
    return verdict('SWEPT', bad, '%d shaders of the flight, %d of the sweep' % (len(got), len(want)))


def known_bad(need):
    now = {r[0] for r in cache_rows(need)[0].values() if r[8] == 'bad'}
    old = {ln.strip() for ln in open(os.path.join(HERE, 'known_bad.txt'), encoding='utf-8') if ln.strip() and not ln.startswith('#')}
    bad = ['NEW %s does not compile (not in known_bad.txt)' % x for x in sorted(now - old)] + ['GONE %s compiles now: take it out of known_bad.txt' % x for x in sorted(old - now)]
    show(bad)
    return verdict('BAD', bad, '%d shaders the compiler refuses' % len(now))


def plants(cache, need):
    """copies of the cache's index with real links/copies of three victims only: the check reads every entry, so the folder is copied once"""
    t = tempfile.mkdtemp(prefix='shplant_'); res = []
    try:
        d = os.path.join(t, 'c'); shutil.copytree(cache, d)
        want = cache_rows(need)[0]; rows = cache_rows(os.path.join(d, 'index.tsv'))[0]
        live = [k for k in sorted(want, key=lambda k: want[k]) if k in rows and rows[k][4] != '0']
        pick = [next((k for k in live if want[k][0] == n), None) for n in ('sun', 'flags', 'thin_gs')]
        pick = [a or b for a, b in zip(pick, live)]
        if check(d, need, True):
            print('PLANTS NOT RUN: the cache is not whole before them'); return 1

        def plant(name, k, word, do, undo):
            do(); got = check(d, need, True); undo()
            ok = len(got) == 1 and got[0].startswith(word) and want[k][0] in got[0]
            res.append(ok); print('PLANT %s: %s -> %s' % ('CAUGHT' if ok else 'MISSED', name, got[:2]))
        k = pick[0]; f = os.path.join(d, k + '.dxbc'); b = open(f, 'rb').read()

        def rm():
            os.remove(f); r = dict(rows); del r[k]; write_index(d, r)

        def back():
            open(f, 'wb').write(b); write_index(d, rows)
        plant('entry of %s removed (file and row)' % want[k][0], k, 'MISSING', rm, back)
        plant('entry of %s removed (file only)' % want[k][0], k, 'MISSING', lambda: os.remove(f), back)
        k2 = pick[1]; f2 = os.path.join(d, k2 + '.dxbc'); b2 = open(f2, 'rb').read(); m = len(b2) // 2
        plant('one byte of %s damaged' % want[k2][0], k2, 'CORRUPT', lambda: open(f2, 'wb').write(b2[:m] + bytes([b2[m] ^ 0x40]) + b2[m + 1:]), lambda: open(f2, 'wb').write(b2))
        k3 = pick[2]   # the source changed after the dump: the program wants another key of the same shader
        n2 = os.path.join(t, 'need2.tsv'); new = '%016x' % (int(k3, 16) ^ 1)
        with open(n2, 'w', newline='\n', encoding='utf-8') as o:
            for ln in open(need, encoding='utf-8'):
                c = ln.rstrip('\r\n').split('\t')
                if c[0] == k3:
                    c[0] = new; c[7] = '%016x' % (int(c[7], 16) ^ 1)
                o.write('\t'.join(c) + '\n')
        got = check(d, n2, True); ok = len(got) == 1 and got[0].startswith('STALE') and want[k3][0] in got[0]
        res.append(ok); print('PLANT %s: source of %s changed, entry not made again -> %s' % ('CAUGHT' if ok else 'MISSED', want[k3][0], got[:2]))
        # a flight log
        lg = os.path.join(t, 'bsp_r4lib.log')
        start = '[0] shader cache: mode read, folder /x/shader_cache\n'
        hit = '[0] SHADER CACHE HIT %s %s (entry %s, %s)\n' % (k2, want[k2][0], want[k2][1], want[k2][2])
        miss = '[0] SHADER CACHE MISS %s (entry %s, %s, key %s): no entry; LOST: sun glare and light shafts; /x/%s.dxbc; make it on Windows\n' % (want[k][0], want[k][1], want[k][2], k, k)
        for name, text, word in (('a flight without a miss', start + hit, None), ('a flight that misses %s' % want[k][0], start + hit + miss, 'MISS ' + want[k][0]),
                                 ('a log without any request', start, 'no shader'), ('a request the sweep does not know', start + hit + hit.replace(k2, new), 'NOT SWEPT')):
            open(lg, 'w').write(text); got = flight([lg], need, quiet=True); ok = not got if word is None else bool(got) and got[0].startswith(word)
            res.append(ok); print('%s: %s -> %s' % (('ok' if ok else 'FAIL') if word is None else 'PLANT ' + ('CAUGHT' if ok else 'MISSED'), name, got[:1]))
    finally:
        shutil.rmtree(t, ignore_errors=True)
    return verdict('PLANTS', [x for x in res if not x], '%d of %d as wanted' % (sum(res), len(res)))


def selftest():
    t = tempfile.mkdtemp(prefix='shself_')
    try:
        rows, need = {}, os.path.join(t, 'need.tsv'); c = os.path.join(t, 'c'); os.makedirs(c)
        for i, n in enumerate(('sun', 'flags', 'thin_gs', 'a.pso.hlsl')):
            b = b'DXBC' + bytes(range(100 + i)); k = fnv64(n.encode()); open(os.path.join(c, k + '.dxbc'), 'wb').write(b)
            rows[k] = [n, 'main', 'ps_5_0', '0', str(len(b)), fnv64(b), fnv64(b'src' + n.encode()), '']
        write_index(c, rows)
        with open(need, 'w', newline='\n') as f:
            f.write('# made up\n' + ''.join('\t'.join([k] + r + ['hit']) + '\n' for k, r in rows.items()))
        r = plants(c, need)
        r |= merge(os.path.join(t, 'm'), [c, c])
        return verdict('SELFTEST', ['x'] if r else [])
    finally:
        shutil.rmtree(t, ignore_errors=True)


def main(a):
    opt = {}
    for k in ('--need', '--list'):
        if k in a:
            i = a.index(k); opt[k] = a[i + 1]; del a[i:i + 2]
    v = a[0] if a else ''
    if v == 'merge' and len(a) > 2:
        return merge(a[1], a[2:])
    if v == 'check' and len(a) == 3:
        return check(a[1], a[2])
    if v == 'flight' and len(a) > 1:
        return flight(a[1:], opt.get('--need'), opt.get('--list'))
    if v == 'swept' and len(a) == 3:
        return swept(a[1], a[2])
    if v == 'bad' and len(a) == 2:
        return known_bad(a[1])
    if v == 'plants' and len(a) == 3:
        return plants(a[1], a[2])
    if v == 'selftest':
        return selftest()
    print(__doc__)
    return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
